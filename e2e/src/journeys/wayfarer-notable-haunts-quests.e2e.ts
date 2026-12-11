import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type ArrangeGame } from "../harness/game-session/features/arrange"
import { type GameMap } from "../harness/game-session/catalog"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Notable haunt quests through to their reward (the notable haunts spec: "Quests", "Catch me one", "Quiz", "One on
// one", "Bring me", "Rewards and claims"). Each journey pins a day and world progress 0 that places a trainer at
// the haunt (game/tools/notable_haunts/placement.py gives the same days at no badges), stands the player in front
// of them, and plays the quest. At world progress 0 each trainer's first reward-pool entry, an item, is open.
const trainerLocalId = 0xfb // LOCALID_NOTABLE_HAUNT_TRAINER
const openSlots = 16 // NOTABLE_HAUNT_OPEN_SLOTS
const hauntSlotBytes = 3 // struct NotableHauntSlot
const hauntMask = 0x7f // NotableHauntSlot.haunt
const claimedBit = 0x80 // NotableHauntSlot.claimed
const askedBit = 0x01 // NotableHauntSlot.asked, the third byte's lowest bit
const rewardCountersOffset = openSlots * hauntSlotBytes // NotableHauntState.rewardCounters, after the slots
const trainerBytes = 5 // (NOTABLE_HAUNT_TRAINER_COUNT + 7) / 8
const questPoints = 10 // NOTABLE_FRIENDSHIP_QUEST_POINTS

const brock = 1
const misty = 2
const giovanni = 8
const bugsy = 16

type Haunt = {
  haunt: number
  map: GameMap
  stand: { x: number; y: number }
  day: number
  trainer: number
}
const pewterMuseum: Haunt = {
  haunt: 4,
  map: "pewter-museum",
  stand: { x: 7, y: 4 },
  day: 4,
  trainer: giovanni,
}
const route1: Haunt = { haunt: 1, map: "route-1", stand: { x: 26, y: 34 }, day: 4, trainer: bugsy }
const viridianForest: Haunt = {
  haunt: 3,
  map: "viridian-forest",
  stand: { x: 39, y: 53 },
  day: 2,
  trainer: brock,
}
const seafoam: Haunt = {
  haunt: 17,
  map: "seafoam-islands-1f-frlg",
  stand: { x: 8, y: 18 },
  day: 5,
  trainer: misty,
}

// The game prints an apostrophe as ’.
const lines = {
  quizDone: "All correct. You really know your stuff.",
  quizLoss: "Not quite. Brush up and try again.",
  catchDone: "That’s a fine one. Thanks for showing me.",
  // Route 1 has its own done line, which takes the place of Bring me's.
  bringDone: "Thanks. Training out here is hard on my team.",
  quizProposal: "Three questions on type matchups.",
  catchProposal: "A wild PIKACHU lives around here.",
  bringProposal: "Got a healing item on you? Bring me one.",
  oneOnOneProposal: "Your best POKéMON against",
}

const evidenceDirectory = process.env.E2E_EVIDENCE_DIR

const gameOf = (game: GameSession): RunningSkyEmu =>
  (game as unknown as { running: RunningSkyEmu }).running

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

type Drive = {
  answer?: "yes" | "no"
  // The option to take at each multichoice prompt, by the prompt's index in the talk.
  choose?: (prompt: number) => number
  battle?: "win" | "lose"
}
type Talk = { text: string; prompts: number; screens: string[] }

// Talks to the object in front of the player and drives the talk to its end: answers YES / NO, takes a
// multichoice option, picks the first entry on a pick screen (the Bag, the storage screen, the choose-party
// screen) with A, and ends a battle as asked. Returns each distinct text seen (line breaks as spaces), how many
// multichoice prompts were answered, and the screens that opened; captures each box and screen.
const talk = async (game: GameSession, name: string, drive: Drive = {}): Promise<Talk> => {
  const seen: string[] = []
  const screens: string[] = []
  let prompts = 0
  let battled = false
  let picked = false
  await game.player.interact()
  await game.wait.frames(10)
  for (let attempt = 0; attempt < 1200; attempt++) {
    const state = await game.state.read()
    const mode = state.ui.mode
    if (mode !== "overworld" && mode !== "dialogue" && screens.at(-1) !== mode) {
      screens.push(mode)
      await game.wait.frames(30)
      await capture(game, `${name}-screen-${screens.length}-${mode}`)
    }
    if (mode === "battle") {
      if (!battled && drive.battle) {
        battled = true
        await game.wait.frames(60)
        await capture(game, `${name}-battle`)
        await (drive.battle === "win" ? game.battle.win() : game.battle.lose())
      }
      // Finish the battle's own messages after the forced outcome.
      await game.controls.press("a")
      await game.wait.frames(20)
      continue
    }
    const text = state.dialogue.fullText?.replace(/\s+/g, " ")
    if (text && seen.at(-1) !== text) {
      seen.push(text)
      picked = false
      await game.wait.frames(8)
      await capture(game, `${name}-${seen.length}`)
    }
    if (state.ready && !state.dialogueOpen && !state.scriptActive && !state.controlsLocked)
      return { text: seen.join("\n"), prompts, screens }
    if (state.choice.kind === "yes-no") {
      await game.wait.frames(8)
      await capture(game, `${name}-${seen.length}-yes-no`)
      await game.controls.press((drive.answer ?? "yes") === "yes" ? "a" : "b")
      await game.wait.frames(20)
    } else if (state.choice.kind === "multichoice") {
      const option = drive.choose?.(prompts) ?? 0
      await game.wait.frames(8)
      await capture(game, `${name}-${seen.length}-choice-${prompts}`)
      for (let i = state.choice.cursor ?? 0; i < option; i++) {
        await game.controls.press("down")
        await game.wait.frames(6)
      }
      prompts++
      await game.controls.press("a")
      await game.wait.frames(20)
    } else if (state.dialogue.awaitingButton) {
      // Only a message that waits for a button takes A, so no press runs on into the next line.
      await game.controls.press("a")
      await game.wait.frames(12)
    } else if (mode === "storage" || mode === "party-menu") {
      // A pick screen's menus take several presses: the first entry, then its first action.
      await game.controls.press("a")
      await game.wait.frames(20)
    } else if (state.phase === "boot") {
      // Off the field with no mode of its own: the Bag, which takes its pick with one A once it has faded in.
      if (!picked) {
        picked = true
        await game.wait.frames(40)
        await game.controls.press("a")
      }
      await game.wait.frames(20)
    } else await game.wait.frames(12)
  }
  throw new Error(`${name} did not release the field: ${JSON.stringify(await game.state.read())}`)
}

describe.sequential("Wayfarer notable haunt quests", () => {
  let game: GameSession
  let client: RunningSkyEmu["client"]
  let hauntsAddress: number
  let scoreAddress: number
  let numberShownAddress: number
  let rewardCountersAddress: number

  const arrange = async (haunt: Haunt, overrides: Partial<ArrangeGame> = {}): Promise<void> => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: {
        facing: "up",
        position: { map: haunt.map, x: haunt.stand.x, y: haunt.stand.y + 1 },
      },
      party: [{ species: "lapras", level: 100 }],
      story: { flags: { disableTrainers: true } },
      determinism: { rngSeed: 1, textSpeed: "instant" },
      ...overrides,
    })
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    client = gameOf(game).client
    const saveBlock3 = new DataView(
      (await client.readBytes(symbols.address("gSaveBlock3Ptr"), 4)).buffer,
    ).getUint32(0, true)
    const offset = async (name: string): Promise<number> =>
      new DataView((await client.readBytes(symbols.address(name), 2)).buffer).getUint16(0, true)
    hauntsAddress = saveBlock3 + (await offset("gE2ENotableHauntsOffset"))
    scoreAddress = saveBlock3 + (await offset("gE2ENotableFriendshipScoreOffset"))
    numberShownAddress = saveBlock3 + (await offset("gE2ENotableNumberShownOffset"))
    rewardCountersAddress = hauntsAddress + rewardCountersOffset
    // The number handover counts as shown, so a +10 that reaches Friend plays no extra line.
    await client.writeBytes(numberShownAddress, new Uint8Array(trainerBytes).fill(0xff))
    await game.dailySlots.pin({ day: haunt.day, worldProgress: 0 })
    await game.player.warp(haunt.map, haunt.stand.x, haunt.stand.y + 1, "up")
    await game.wait.frames(30)
    const state = await game.state.read()
    expect(state.map.name).toBe(haunt.map)
    expect(state.objects.find((object) => object.localId === trainerLocalId)?.visible).toBe(true)
    expect((await slotOf(haunt.haunt))?.characterId).toBe(haunt.trainer)
  }

  const score = async (characterId: number): Promise<number> =>
    (await client.readBytes(scoreAddress + characterId - 1, 1))[0]!
  // A trainer's reward counter: 4 bits each, two to a byte, by characterId.
  const rewardCounter = async (characterId: number): Promise<number> => {
    const byte = (await client.readBytes(rewardCountersAddress + ((characterId - 1) >> 1), 1))[0]!
    return (characterId - 1) & 1 ? byte >> 4 : byte & 0x0f
  }
  const slotOf = async (
    haunt: number,
  ): Promise<{ claimed: boolean; asked: boolean; characterId: number } | undefined> => {
    const slots = await client.readBytes(hauntsAddress, openSlots * hauntSlotBytes)
    for (let i = 0; i < openSlots; i++) {
      const first = slots[i * hauntSlotBytes]!
      const second = slots[i * hauntSlotBytes + 1]!
      const third = slots[i * hauntSlotBytes + 2]!
      if ((first & hauntMask) === haunt)
        return {
          claimed: (first & claimedBit) !== 0,
          asked: (third & askedBit) !== 0,
          characterId: second & 0x3f,
        }
    }
    return undefined
  }
  const expectPaid = async (haunt: Haunt, scoreBefore: number): Promise<void> => {
    expect((await slotOf(haunt.haunt))?.claimed).toBe(true)
    expect(await rewardCounter(haunt.trainer)).toBe(1)
    expect(await score(haunt.trainer)).toBe(scoreBefore + questPoints)
  }

  beforeAll(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("asks Giovanni's three type-matchup questions at the Pewter Museum and pays a NUGGET for all three", async () => {
    await arrange(pewterMuseum)
    const before = await score(giovanni)
    // The quiz asks the same questions while the aces don't change, so a wrong answer is tried again with the
    // next option; a wrong answer ends the attempt with the loss line and leaves the quest open.
    const answers: number[] = []
    let losses = 0
    let result: Talk | undefined
    for (let attempt = 0; attempt < 13; attempt++) {
      result = await talk(game, `quiz-${attempt + 1}`, { choose: (prompt) => answers[prompt] ?? 0 })
      expect(result.text).toContain(lines.quizProposal)
      if (result.text.includes(lines.quizDone)) break
      expect(result.text).toContain(lines.quizLoss)
      expect((await slotOf(pewterMuseum.haunt))?.claimed).toBe(false)
      expect(await score(giovanni)).toBe(before)
      losses++
      const failed = result.prompts - 1
      answers[failed] = (answers[failed] ?? 0) + 1
    }
    expect(result?.prompts).toBe(3)
    expect(result?.text).toContain(lines.quizDone)
    expect(result?.text).toMatch(/received (a |the )?NUGGET|obtained (a |the )?NUGGET|NUGGET/)
    expect(await game.inventory.count("nugget")).toBe(1)
    await expectPaid(pewterMuseum, before)
    // Paid this placement: the next talk is the greeting, QUIRK and BYE.
    const after = await talk(game, "quiz-after")
    expect(after.text).not.toContain(lines.quizProposal)
    expect(losses).toBeLessThanOrEqual(9)
  })

  it("keeps Bugsy's Bring me open on Route 1 while the Bag has no room for his reward", async () => {
    await arrange(route1, { bag: { items: { potion: 2 }, fullPockets: ["items"] } })
    const before = await score(bugsy)
    const full = await talk(game, "bring-full")
    expect(full.text).toContain(lines.bringProposal)
    expect(full.text).toContain(lines.bringDone)
    // SILVER POWDER waits: nothing is claimed, the POTION stays, and the next talk proposes again.
    expect(await game.inventory.count("silverPowder")).toBe(0)
    expect(await game.inventory.count("potion")).toBe(2)
    expect((await slotOf(route1.haunt))?.claimed).toBe(false)
    expect(await rewardCounter(bugsy)).toBe(0)
    expect(await score(bugsy)).toBe(before)
  })

  it("takes a POTION for Bugsy's Bring me on Route 1 and pays SILVER POWDER", async () => {
    await arrange(route1, { bag: { items: { potion: 2 } } })
    const before = await score(bugsy)
    const result = await talk(game, "bring")
    expect(result.text).toContain(lines.bringProposal)
    expect(result.text).toContain(lines.bringDone)
    expect(await game.inventory.count("silverPowder")).toBe(1)
    expect(await game.inventory.count("potion")).toBe(1)
    await expectPaid(route1, before)
  })

  it("answers NOT_READY for Bring me with no healing item, and opens no Bag", async () => {
    await arrange(route1, { bag: { items: {} } })
    const result = await talk(game, "bring-none")
    expect(result.text).toContain(lines.bringProposal)
    expect(result.text).not.toContain(lines.bringDone)
    expect((await slotOf(route1.haunt))?.claimed).toBe(false)
  })

  it("asks for a PIKACHU in Viridian Forest, then pays Brock for showing one", async () => {
    await arrange(viridianForest, {
      pc: {
        currentBox: 0,
        observedSlots: [{ box: 0, slot: 0, mon: { species: "pikachu", level: 12 } }],
      },
    })
    const before = await score(brock)
    const ask = await talk(game, "catch-ask")
    expect(ask.text).toContain(lines.catchProposal)
    expect((await slotOf(viridianForest.haunt))?.asked).toBe(true)
    expect(ask.screens).toEqual([])
    // The showing: the storage screen opens in place of the proposal, and the PIKACHU stays in its box.
    const show = await talk(game, "catch-show")
    expect(show.text).not.toContain(lines.catchProposal)
    expect(show.screens).toContain("storage")
    expect(show.text).toContain(lines.catchDone)
    expect(await game.inventory.count("pewterCrunchies")).toBe(1)
    expect((await game.storage.slot(0, 0)).mon).toMatchObject({ species: "pikachu" })
    await expectPaid(viridianForest, before)
    expect((await slotOf(viridianForest.haunt))?.asked).toBe(false)
  })

  it("fights Misty's lead ace one on one at the Seafoam Islands and pays MYSTIC WATER for the win", async () => {
    await arrange(seafoam, {
      party: [
        { species: "lapras", level: 100 },
        { species: "pikachu", level: 30 },
      ],
    })
    const before = await score(misty)
    // A loss leaves the quest open and costs nothing.
    const lost = await talk(game, "one-on-one-loss", { battle: "lose" })
    expect(lost.text).toContain(lines.oneOnOneProposal)
    expect(lost.screens).toContain("party-menu")
    expect(lost.screens).toContain("battle")
    expect((await slotOf(seafoam.haunt))?.claimed).toBe(false)
    expect(await score(misty)).toBe(before)
    // A win completes it.
    const won = await talk(game, "one-on-one-win", { battle: "win" })
    expect(won.screens).toContain("battle")
    expect(await game.inventory.count("mysticWater")).toBe(1)
    await expectPaid(seafoam, before)
    // The party is whole again.
    const state = await game.state.read()
    expect(state.party.length).toBe(2)
  })
})
