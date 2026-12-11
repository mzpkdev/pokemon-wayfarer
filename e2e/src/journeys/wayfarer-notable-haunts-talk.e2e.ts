import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type GameMap } from "../harness/game-session/catalog"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Notable haunts on the map and their talk flow (the notable haunts spec: "Talk flow", "Presentation", and
// Engine notes "On the map"). The journey pins the day and world progress; each map load places the day's
// trainers (the host mirror, game/tools/notable_haunts/placement.py, gives the same days at no badges). The
// placed trainer stands at the haunt's standing tile with their buddy beside them, and talking runs the
// greeting by friendship stage, the proposal or QUIRK, and BYE.
const trainerLocalId = 0xfb // LOCALID_NOTABLE_HAUNT_TRAINER
const buddyLocalId = 0xfc // LOCALID_NOTABLE_HAUNT_BUDDY
const giovanni = 8 // NOTABLE_TRAINER_GIOVANNI
const bugsy = 16 // NOTABLE_TRAINER_BUGSY
const pewterMuseum = { haunt: 4, stand: { x: 7, y: 4 }, buddy: { x: 8, y: 4 } } // NOTABLE_HAUNT_PEWTER_MUSEUM
const route1 = { haunt: 1, stand: { x: 26, y: 34 } } // NOTABLE_HAUNT_ROUTE_1
// Day 4 at no badges: Giovanni at the Pewter Museum, Bugsy on Route 1. Day 5: the museum is closed.
const placedDay = 4
const closedMuseumDay = 5
const met = 10 // NOTABLE_FRIENDSHIP_MET
const friend = 20 // NOTABLE_FRIENDSHIP_FRIEND
const close = 60 // NOTABLE_FRIENDSHIP_CLOSE
const openSlots = 16 // NOTABLE_HAUNT_OPEN_SLOTS
const hauntSlotBytes = 3 // struct NotableHauntSlot
const hauntMask = 0x7f // NotableHauntSlot.haunt
const claimedBit = 0x80 // NotableHauntSlot.claimed, above the 7-bit haunt number

const giovanniLines = {
  meetOrHeard: /I am GIOVANNI\. Remember the name\.|I have heard your name\. Often\./,
  again: "I am beginning to remember your face.",
  hello: "You keep turning up.",
  close: "You have earned my trust.",
  ask: "I have a proposition.",
  proposal: "type matchups",
  yes: "A wise decision.",
  no: "regret wasting my time.",
  quirk: /Ah, [A-Z]+\. The only one who never disappoints me\./,
  bye: "We will meet again.",
}
// Route 1's Bring me proposal, the same for whoever stands there.
const route1Proposal = "Got a healing item on you? Bring me one."

const evidenceDirectory = process.env.E2E_EVIDENCE_DIR

const gameOf = (game: GameSession): RunningSkyEmu =>
  (game as unknown as { running: RunningSkyEmu }).running

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

// Talks to the object in front of the player and presses through the talk, answering a YES / NO prompt with
// `answer`; returns each distinct text seen, with its line breaks as spaces, and captures each box and the
// YES / NO prompt.
const talk = async (
  game: GameSession,
  name: string,
  answer: "yes" | "no" = "yes",
): Promise<string> => {
  const seen: string[] = []
  let buttonSequence = -1
  await game.player.interact()
  await game.wait.frames(10)
  for (let attempt = 0; attempt < 600; attempt++) {
    const state = await game.state.read()
    const text = state.dialogue.fullText?.replace(/\s+/g, " ")
    if (text && seen.at(-1) !== text) {
      seen.push(text)
      await game.wait.frames(8)
      await capture(game, `${name}-${seen.length}`)
    }
    if (state.ready && !state.dialogueOpen && !state.scriptActive && !state.controlsLocked)
      return seen.join("\n")
    if (state.choice.kind === "yes-no") {
      await game.wait.frames(8)
      await capture(game, `${name}-${seen.length}-yes-no`)
      await game.controls.press(answer === "yes" ? "a" : "b")
      await game.wait.frames(20)
    } else if (state.dialogueOpen || state.scriptActive || state.controlsLocked) {
      await game.wait.frames(20)
      // The YES / NO window may have opened while waiting: answer it on the next pass, never with this A.
      const waiting = await game.state.read()
      // A script waits for a button once per message; a second wait on the same message (a msgbox's own wait, then
      // another waitbuttonpress) would have the player press for a box they already read, so it fails the journey.
      if (waiting.dialogue.awaitingButton) {
        if (waiting.dialogue.sequence === buttonSequence)
          throw new Error(`${name}: a second button wait on the same message: ${text}`)
        buttonSequence = waiting.dialogue.sequence
      }
      if (waiting.choice.kind !== "yes-no") await game.controls.press("a")
    } else await game.wait.frames(12)
  }
  throw new Error(`${name} did not release the field: ${JSON.stringify(await game.state.read())}`)
}

describe.sequential("Wayfarer notable haunts on the map", () => {
  let game: GameSession
  let client: RunningSkyEmu["client"]
  let hauntsAddress: number
  let scoreAddress: number
  let introducedAddress: number
  let numberShownAddress: number

  const setBit = async (address: number, characterId: number, on: boolean): Promise<void> => {
    const byte = address + ((characterId - 1) >> 3)
    const bits = (await client.readBytes(byte, 1))[0]!
    const bit = 1 << ((characterId - 1) & 7)
    await client.writeBytes(byte, new Uint8Array([on ? bits | bit : bits & ~bit]))
  }
  // The score and the introduced bit; the number handover counts as shown, so reaching Friend plays no line.
  const setFriendship = async (
    characterId: number,
    score: number,
    introduced: boolean,
  ): Promise<void> => {
    await client.writeBytes(scoreAddress + characterId - 1, new Uint8Array([score]))
    await setBit(introducedAddress, characterId, introduced)
    await setBit(numberShownAddress, characterId, true)
  }
  const score = async (characterId: number): Promise<number> =>
    (await client.readBytes(scoreAddress + characterId - 1, 1))[0]!
  // The saved slot of an open haunt: its trainer, and the claim bit the quest sets when it pays.
  const slotOf = async (
    haunt: number,
  ): Promise<{ address: number; characterId: number } | undefined> => {
    const slots = await client.readBytes(hauntsAddress, openSlots * hauntSlotBytes)
    for (let i = 0; i < openSlots; i++) {
      if ((slots[i * hauntSlotBytes]! & hauntMask) === haunt)
        return {
          address: hauntsAddress + i * hauntSlotBytes,
          characterId: slots[i * hauntSlotBytes + 1]! & 0x3f,
        }
    }
    return undefined
  }
  const objectAt = async (map: GameMap, localId: number) => {
    const state = await game.state.read()
    expect(state.map.name).toBe(map)
    return state.objects.find((object) => object.localId === localId)
  }
  const warp = async (map: GameMap, x: number, y: number): Promise<void> => {
    await game.player.warp(map, x, y, "up")
    await game.wait.frames(30)
  }

  beforeAll(async () => {
    game = await GameSession.launch()
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "pewter-museum", x: 7, y: 6 } },
      party: [{ species: "lapras", level: 100 }],
      story: { flags: { disableTrainers: true } },
      determinism: { rngSeed: 1, textSpeed: "instant" },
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
    introducedAddress = saveBlock3 + (await offset("gE2ENotableIntroducedOffset"))
    numberShownAddress = saveBlock3 + (await offset("gE2ENotableNumberShownOffset"))
    return () => game.close()
  })

  it("shows Giovanni and his buddy at the Pewter Museum and talks by friendship stage", async () => {
    await game.dailySlots.pin({ day: placedDay, worldProgress: 0 })
    await setFriendship(giovanni, 0, false)
    await warp("pewter-museum", 7, 5)

    expect((await slotOf(pewterMuseum.haunt))?.characterId).toBe(giovanni)
    const trainer = await objectAt("pewter-museum", trainerLocalId)
    const buddy = await objectAt("pewter-museum", buddyLocalId)
    expect(trainer).toMatchObject({ ...pewterMuseum.stand, visible: true, facing: "down" })
    expect(buddy).toMatchObject({ ...pewterMuseum.buddy, visible: true })
    await capture(game, "haunt-1-pewter-museum")

    // Stranger: MEET (or HEARD, for the famous), then the proposal, YES, and BYE.
    const stranger = await talk(game, "haunt-2-stranger", "yes")
    expect(stranger).toMatch(giovanniLines.meetOrHeard)
    expect(stranger).toContain(giovanniLines.ask)
    expect(stranger).toContain(giovanniLines.proposal)
    expect(stranger).toContain(giovanniLines.yes)
    expect(stranger).toContain(giovanniLines.bye)
    // Talking adds no friendship.
    expect(await score(giovanni)).toBe(0)

    // Still a Stranger, now introduced: AGAIN; NO answers and the next talk proposes again.
    const again = await talk(game, "haunt-3-again", "no")
    expect(again).toContain(giovanniLines.again)
    expect(again).toContain(giovanniLines.proposal)
    expect(again).toContain(giovanniLines.no)
    expect(await score(giovanni)).toBe(0)

    // Met greets with AGAIN, Friend with HELLO.
    await setFriendship(giovanni, met, true)
    expect(await talk(game, "haunt-4-met", "no")).toContain(giovanniLines.again)
    await setFriendship(giovanni, friend, true)
    const hello = await talk(game, "haunt-5-friend", "no")
    expect(hello).toContain(giovanniLines.hello)
    expect(hello).toContain(giovanniLines.proposal)

    // Close, once the quest has paid this placement: the greeting, QUIRK naming the buddy, and BYE. The claim
    // bit survives the map load, as the same trainer holds the haunt.
    await setFriendship(giovanni, close, true)
    const slot = (await slotOf(pewterMuseum.haunt))!
    const byte = (await client.readBytes(slot.address, 1))[0]!
    await client.writeBytes(slot.address, new Uint8Array([byte | claimedBit]))
    await warp("pewter-museum", 7, 5)
    const quirk = await talk(game, "haunt-6-close-claimed")
    expect(quirk).toContain(giovanniLines.close)
    expect(quirk).toMatch(giovanniLines.quirk)
    expect(quirk).not.toContain(giovanniLines.proposal)
    expect(quirk).toContain(giovanniLines.bye)
    expect(await score(giovanni)).toBe(close)

    // The buddy answers with its cry and no text.
    await warp("pewter-museum", 8, 5)
    await game.player.interact()
    await game.wait.frames(90)
    expect((await game.state.read()).dialogueOpen).toBe(false)
  })

  it("shows Bugsy and his buddy on Route 1 and proposes the Bring me quest", async () => {
    await warp("route-1", route1.stand.x, route1.stand.y + 1)

    expect((await slotOf(route1.haunt))?.characterId).toBe(bugsy)
    expect(await objectAt("route-1", trainerLocalId)).toMatchObject({
      ...route1.stand,
      visible: true,
    })
    expect((await objectAt("route-1", buddyLocalId))?.visible).toBe(true)
    await capture(game, "haunt-7-route-1")

    // The greeting, ASK, the proposal, the trainer's NO, and BYE.
    const route1Talk = await talk(game, "haunt-8-route-1", "no")
    expect(route1Talk).toContain(route1Proposal)
    expect(route1Talk.split("\n").length).toBeGreaterThanOrEqual(4)
  })

  it("shows no one at a haunt that is closed today", async () => {
    await game.dailySlots.pin({ day: closedMuseumDay, worldProgress: 0 })
    await warp("pewter-museum", 7, 6)
    expect(await slotOf(pewterMuseum.haunt)).toBeUndefined()
    expect(await objectAt("pewter-museum", trainerLocalId)).toBeUndefined()
    expect(await objectAt("pewter-museum", buddyLocalId)).toBeUndefined()
  })
})
