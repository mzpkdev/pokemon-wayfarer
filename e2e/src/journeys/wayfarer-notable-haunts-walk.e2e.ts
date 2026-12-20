import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type GameMap } from "../harness/game-session/catalog"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"
import { readAnnouncement, waitAboard } from "../playbooks/wayfarer-ports"

// Haunt quests that run past the talk (the notable haunts spec: "Walk with me", "By sea", "Lost something"). Each
// journey pins the day and world progress so the haunt holds a trainer who can walk (the host mirror,
// game/tools/notable_haunts/placement.py, gives the same days at no badges): Brock at Rock Tunnel on day 7, Misty at
// the Vermilion harbour on day 13, Brock at Mt. Moon's outside on day 8, and Falkner at Johto's Olivine harbour on day 7.
const trainerLocalId = 0xfb // LOCALID_NOTABLE_HAUNT_TRAINER
const followerLocalId = 0xfd // OBJ_EVENT_ID_NPC_FOLLOWER
const brock = 1 // NOTABLE_TRAINER_BROCK
const misty = 2 // NOTABLE_TRAINER_MISTY
const falkner = 15 // NOTABLE_TRAINER_FALKNER
const rockTunnel = {
  haunt: 7,
  stand: { x: 19, y: 3 },
  north: { x: 17, y: 2 },
  south: { x: 18, y: 37 },
}
const harbour = {
  haunt: 10,
  stand: { x: 16, y: 8 },
  // The top row joins Vermilion City, a wrong exit; across these tiles stands a city wall.
  walled: [3, 4, 42],
  // Walking right from here and pressing Up mid-step reaches a crossable tile.
  edgeFrom: { x: 5, y: 0 },
}
// The Olivine harbour, by sea: the S.S. Aqua berths there by day and sails on to Vermilion.
const olivineHarbour = { haunt: 34, stand: { x: 16, y: 8 } }
const mtMoon = {
  haunt: 5,
  stand: { x: 26, y: 15 },
  // In authored order; the active one is (characterId - 1) mod 2.
  spots: [
    { x: 12, y: 5, hint: "by the white rock" },
    { x: 13, y: 24, hint: "by the boulders" },
  ],
}
const openSlots = 16 // NOTABLE_HAUNT_OPEN_SLOTS
const hauntSlotBytes = 3 // struct NotableHauntSlot
const hauntMask = 0x7f // NotableHauntSlot.haunt
const claimedBit = 0x80 // NotableHauntSlot.claimed
const questInProgressOffset = 103 // offsetof(struct NotableHauntState, questInProgress)
const walkKind = 1 // HAUNT_IN_PROGRESS_WALK

const giveUp = "Giving up on the walk?"
const tunnelLines = {
  proposal: "Walk it with me, out to the LAVENDER side?",
  done: "The exit! That's the LAVENDER side. We made it through.",
}
const harbourLines = {
  proposal: "I'm catching the next boat out. Come along?",
  sleep: "Sleep until we reach",
  done: "Here we are! Thanks for the company. Go on, have a look around.",
}
const moonLines = {
  proposal: "Something valuable went missing around here,",
  found: "found the lost keepsake!",
  done: "That's it. I must have dropped it taking in the view.",
}

const evidenceDirectory = process.env.E2E_EVIDENCE_DIR

const gameOf = (game: GameSession): RunningSkyEmu =>
  (game as unknown as { running: RunningSkyEmu }).running

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

// Reads a script through from its first box to the free field, answering each YES / NO prompt in turn from
// `answers` (then YES); returns each distinct text seen, with its line breaks as spaces.
const readThrough = async (
  game: GameSession,
  name: string,
  answers: ("yes" | "no")[] = [],
  until?: () => Promise<boolean>,
): Promise<string> => {
  const seen: string[] = []
  let started = false
  let buttonSequence = -1
  for (let attempt = 0; attempt < 600; attempt++) {
    const state = await game.state.read()
    const text = state.dialogue.fullText?.replace(/\s+/g, " ").replace(/\u2019/g, "'")
    if (text && seen.at(-1) !== text) {
      seen.push(text)
      await game.wait.frames(8)
      await capture(game, `${name}-${seen.length}`)
      // Look again before pressing: the box may already show a newer message than the one just read.
      continue
    }
    const busy = state.dialogueOpen || state.scriptActive || state.controlsLocked || !state.ready
    if (busy) started = true
    if (until ? await until() : started && !busy) return seen.join("\n")
    // Nothing to say: no script ever started.
    if (!until && !started && attempt >= 20) return ""
    if (state.choice.kind === "yes-no") {
      await game.wait.frames(8)
      await game.controls.press((answers.shift() ?? "yes") === "yes" ? "a" : "b")
      await game.wait.frames(20)
    } else if (busy) {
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
      // Only a running script takes the button: during a map change it would talk to whoever stands at the arrival.
      if (waiting.choice.kind !== "yes-no" && (waiting.dialogueOpen || waiting.scriptActive))
        await game.controls.press("a")
    } else await game.wait.frames(12)
  }
  throw new Error(`${name} did not end: ${JSON.stringify(await game.state.read())}`)
}

const talk = async (game: GameSession, name: string, answers: ("yes" | "no")[] = []) => {
  await game.player.interact()
  await game.wait.frames(10)
  return readThrough(game, name, answers)
}

describe.sequential("Wayfarer notable haunt quests", () => {
  let game: GameSession
  let client: RunningSkyEmu["client"]
  let hauntsAddress: number
  let scoreAddress: number

  const slotOf = async (haunt: number): Promise<{ address: number; byte: number } | undefined> => {
    const slots = await client.readBytes(hauntsAddress, openSlots * hauntSlotBytes)
    for (let i = 0; i < openSlots; i++) {
      if ((slots[i * hauntSlotBytes]! & hauntMask) === haunt)
        return { address: hauntsAddress + i * hauntSlotBytes, byte: slots[i * hauntSlotBytes]! }
    }
    return undefined
  }
  const placed = async (haunt: number): Promise<number | undefined> => {
    const slot = await slotOf(haunt)
    return slot && (await client.readBytes(slot.address + 1, 1))[0]! & 0x3f
  }
  const claimed = async (haunt: number): Promise<boolean> =>
    (((await slotOf(haunt))?.byte ?? 0) & claimedBit) !== 0
  const walkInProgress = async (): Promise<number> => {
    const quest = await client.readBytes(hauntsAddress + questInProgressOffset, 2)
    return (quest[1]! & 0x3) === walkKind ? quest[0]! & hauntMask : 0
  }
  const score = async (characterId: number): Promise<number> =>
    (await client.readBytes(scoreAddress + characterId - 1, 1))[0]!
  const object = async (localId: number) =>
    (await game.state.read()).objects.find((o) => o.localId === localId)
  const warp = async (
    map: GameMap,
    x: number,
    y: number,
    facing: "up" | "down" | "left" | "right" = "up",
  ) => {
    await game.player.warp(map, x, y, facing)
    await game.wait.frames(30)
  }
  // Takes a step and lets the follower catch up.
  const step = async (direction: "up" | "down" | "left" | "right") => {
    await game.controls.press(direction, { holdFrames: 16, releaseFrames: 4 })
    await game.wait.frames(24)
  }
  // Presses toward a warp or an edge until a script starts (an arrow warp needs a press while standing on it).
  const stepInto = async (direction: "up" | "down" | "left" | "right") => {
    const before = (await game.state.read()).dialogue.fullText
    for (let attempt = 0; attempt < 4; attempt++) {
      await game.controls.press(direction, { holdFrames: 16, releaseFrames: 4 })
      await game.wait.frames(12)
      const state = await game.state.read()
      if (state.choice.kind !== "none" || state.dialogue.fullText !== before) return
    }
    throw new Error(
      `No exit script stepping ${direction}: ${JSON.stringify(await game.state.read())}`,
    )
  }

  // Each journey starts from the same new game: what one completes changes the next day's draw.
  const arrange = async (map: GameMap, x: number, y: number) => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map, x, y } },
      party: [{ species: "lapras", level: 100, moves: ["surf"] }],
      bag: { items: { ssTicket: 1 } },
      story: {
        vars: { ssAquaState: 8 },
        flags: { disableEncounters: true, disableTrainers: true },
      },
      determinism: { rngSeed: 1, textSpeed: "instant" },
    })
    await locateSaveBlock3()
  }
  const locateSaveBlock3 = async () => {
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    const saveBlock3 = new DataView(
      (await client.readBytes(symbols.address("gSaveBlock3Ptr"), 4)).buffer,
    ).getUint32(0, true)
    const offset = async (name: string): Promise<number> =>
      new DataView((await client.readBytes(symbols.address(name), 2)).buffer).getUint16(0, true)
    hauntsAddress = saveBlock3 + (await offset("gE2ENotableHauntsOffset"))
    scoreAddress = saveBlock3 + (await offset("gE2ENotableFriendshipScoreOffset"))
  }

  beforeAll(async () => {
    game = await GameSession.launch()
    client = gameOf(game).client
    return () => game.close()
  })

  it("walks Rock Tunnel with Brock: a wrong exit asks, and the south door completes the walk", async () => {
    await arrange("rock-tunnel-b1f", rockTunnel.stand.x, rockTunnel.stand.y + 1)
    await game.dailySlots.pin({ day: 7, worldProgress: 0 })
    await warp("rock-tunnel-b1f", rockTunnel.stand.x, rockTunnel.stand.y + 1)
    expect(await placed(rockTunnel.haunt)).toBe(brock)
    expect(await object(trainerLocalId)).toMatchObject({ ...rockTunnel.stand, visible: true })
    await capture(game, "walk-1-brock-at-rock-tunnel")

    // YES starts the walk: Brock's YES and no BYE; he leaves his tile and follows the player.
    const start = await talk(game, "walk-2-start", ["yes"])
    expect(start).toContain(tunnelLines.proposal)
    expect(await walkInProgress()).toBe(rockTunnel.haunt)
    expect(await object(trainerLocalId)).toBeUndefined()
    await step("down")
    expect((await object(followerLocalId))?.visible).toBe(true)
    await capture(game, "walk-3-following")

    // The north door is a wrong exit: NO steps the player back, and the walk goes on. Brock walks right behind, so
    // he takes the player's tile as the player steps back.
    await warp("rock-tunnel-b1f", rockTunnel.north.x, rockTunnel.north.y + 3)
    await step("up")
    await step("up")
    expect(await walkInProgress()).toBe(rockTunnel.haunt)
    expect((await game.state.read()).player).toMatchObject({
      x: rockTunnel.north.x,
      y: rockTunnel.north.y + 1,
    })
    await stepInto("up")
    const stay = await readThrough(game, "walk-4-wrong-exit", ["no"])
    expect(stay).toContain(giveUp)
    const back = await game.state.read()
    expect(back.map.name).toBe("rock-tunnel-b1f")
    expect(back.player.y).toBe(rockTunnel.north.y + 1)
    expect(await walkInProgress()).toBe(rockTunnel.haunt)
    expect(await object(followerLocalId)).toMatchObject(rockTunnel.north)

    // The south door: the done line, PRAISE, the reward, BYE; the follower leaves and the player steps out.
    const before = await score(brock)
    await warp("rock-tunnel-b1f", rockTunnel.south.x, rockTunnel.south.y - 2, "down")
    await step("down")
    await stepInto("down")
    const done = await readThrough(game, "walk-5-exit", [], async () => {
      const state = await game.state.read()
      return state.map.name === "route-10" && state.ready && !state.scriptActive
    })
    expect(done).toContain(tunnelLines.done)
    expect(done.split("\n").length).toBeGreaterThanOrEqual(3)
    expect(await walkInProgress()).toBe(0)
    expect(await object(followerLocalId)).toBeUndefined()
    expect(await claimed(rockTunnel.haunt)).toBe(true)
    expect(await score(brock)).toBe(before + 10)
    // Brock's first reward-pool entry.
    expect(await game.inventory.contains("pewterCrunchies")).toBe(true)
    await capture(game, "walk-6-route-10")
  })

  it("gives up Rock Tunnel's walk at the north door, and a reload ends a walk", async () => {
    await arrange("rock-tunnel-b1f", rockTunnel.stand.x, rockTunnel.stand.y + 1)
    await game.dailySlots.pin({ day: 7, worldProgress: 0 })
    await warp("rock-tunnel-b1f", rockTunnel.stand.x, rockTunnel.stand.y + 1)
    await talk(game, "give-up-1-start", ["yes"])
    expect(await walkInProgress()).toBe(rockTunnel.haunt)

    // YES at the wrong exit: Brock's NO, the walk ends unpaid, and the player leaves.
    await warp("rock-tunnel-b1f", rockTunnel.north.x, rockTunnel.north.y + 2)
    await step("up")
    await stepInto("up")
    const left = await readThrough(game, "give-up-2-yes", ["yes"], async () => {
      const state = await game.state.read()
      return state.map.name === "route-10" && state.ready && !state.scriptActive
    })
    expect(left).toContain(giveUp)
    expect(await walkInProgress()).toBe(0)
    expect(await object(followerLocalId)).toBeUndefined()
    expect(await claimed(rockTunnel.haunt)).toBe(false)

    // Brock is back at his tile and proposes again; a save and reload mid-walk ends it silently.
    await warp("rock-tunnel-b1f", rockTunnel.stand.x, rockTunnel.stand.y + 1)
    expect(await object(trainerLocalId)).toMatchObject({ ...rockTunnel.stand, visible: true })
    await talk(game, "give-up-3-again", ["yes"])
    await step("down")
    expect(await walkInProgress()).toBe(rockTunnel.haunt)
    await game.saveAndReload()
    await game.dailySlots.reapply()
    await locateSaveBlock3()
    await game.wait.frames(30)
    expect(await walkInProgress()).toBe(0)
    expect(await object(followerLocalId)).toBeUndefined()
    expect(await claimed(rockTunnel.haunt)).toBe(false)
  })

  it("sails with Misty from the Vermilion harbour to the ship's next port", async () => {
    await arrange("vermilion-port-outside", harbour.stand.x, harbour.stand.y + 1)
    await game.dailySlots.pin({ day: 13, worldProgress: 0 })
    // The S.S. Aqua at Vermilion's berth by day, as the ferry journeys pin her.
    await game.ferry.pinHosts({ host: 4, param: 1 }, { host: 2 })
    await game.clock.setTimeOfDay({ hour: 9, minute: 0, second: 0 })

    // The sailor's menu before the walk, for its row count.
    await warp("vermilion-port-inside", 8, 9, "down")
    await game.player.interact()
    await game.wait.frames(40)
    const rowsBefore = (await game.state.read()).choice.optionCount
    await game.controls.press("b")
    await readThrough(game, "sea-0-menu-closed")

    await warp("vermilion-port-outside", harbour.stand.x, harbour.stand.y + 1)
    expect(await placed(harbour.haunt)).toBe(misty)
    const start = await talk(game, "sea-1-start", ["yes"])
    expect(start).toContain(harbourLines.proposal)
    expect(await walkInProgress()).toBe(harbour.haunt)

    // Boarding: the Seagallop and S.S. Anne rows are gone while the walk lasts.
    await warp("vermilion-port-inside", 8, 9, "down")
    expect(await object(followerLocalId)).toBeDefined()
    await game.player.interact()
    await game.wait.frames(40)
    expect((await game.state.read()).choice.optionCount).toBe(rowsBefore - 2)
    await game.controls.press("a")
    await waitAboard(game, "ss-aqua-1f")
    await game.wait.frames(30)
    expect(await walkInProgress()).toBe(harbour.haunt)
    await step("down")
    await capture(game, "sea-2-aboard")

    // Cast-off, then the bed's question from Misty: sleeping brings the arrival.
    const now = await game.clock.read()
    await game.clock.setTimeOfDay({ hour: now.hour, minute: now.minute + 31, second: 0 })
    await readAnnouncement(game, "The cast-off was not announced")
    await capture(game, "sea-3-at-sea")
    const follower = (await object(followerLocalId))!
    const player = (await game.state.read()).player
    const toward =
      follower.x < player.x
        ? "left"
        : follower.x > player.x
          ? "right"
          : follower.y < player.y
            ? "up"
            : "down"
    await game.controls.press(toward)
    await game.wait.frames(12)
    const sleep = await talk(game, "sea-4-sleep", ["yes"])
    expect(sleep).toContain(harbourLines.sleep)
    await readThrough(game, "sea-5-arrival")
    expect(await walkInProgress()).toBe(harbour.haunt)

    // Ashore at the next port: the done line, PRAISE, the reward, BYE, and the follower leaves.
    await warp("ss-aqua-1f", 29, 3, "up")
    await game.player.interact()
    const done = await readThrough(game, "sea-6-ashore", [], async () => {
      const state = await game.state.read()
      return state.map.name === "slateport-city-harbor" && state.ready && !state.scriptActive
    })
    expect(done).toContain(harbourLines.done)
    expect(await walkInProgress()).toBe(0)
    expect(await object(followerLocalId)).toBeUndefined()
    // Misty's first reward-pool entry.
    expect(await game.inventory.contains("mysticWater")).toBe(true)
    await capture(game, "sea-7-slateport")
    await game.dailySlots.pin({ day: 13, worldProgress: 0 })
    await warp("vermilion-port-outside", harbour.stand.x, harbour.stand.y + 1)
    expect(await claimed(harbour.haunt)).toBe(true)
  })

  it("sails with Falkner from the Olivine harbour to Vermilion on the S.S. Aqua", async () => {
    const { stand } = olivineHarbour
    await arrange("olivine-port-outside", stand.x, stand.y + 1)
    await game.dailySlots.pin({ day: 7, worldProgress: 0 })
    await game.ferry.pinHosts({ host: 4, param: 1 }, { host: 2 })
    await game.clock.setTimeOfDay({ hour: 9, minute: 0, second: 0 })
    await warp("olivine-port-outside", stand.x, stand.y + 1)
    expect(await placed(olivineHarbour.haunt)).toBe(falkner)
    expect(await object(trainerLocalId)).toMatchObject({ ...stand, visible: true })
    const before = await score(falkner)
    const start = await talk(game, "olivine-1-start", ["yes"])
    expect(start).toContain(harbourLines.proposal)
    expect(await walkInProgress()).toBe(olivineHarbour.haunt)

    // The sailor at Olivine's berth boards the Aqua at once; Falkner follows.
    await warp("olivine-port-inside", 8, 16, "down")
    expect(await object(followerLocalId)).toBeDefined()
    await game.player.interact()
    await waitAboard(game, "ss-aqua-1f")
    await game.wait.frames(30)
    expect(await walkInProgress()).toBe(olivineHarbour.haunt)
    await step("down")
    await capture(game, "olivine-2-aboard")

    // Cast-off, then Falkner's offer of the bed: sleeping brings the arrival at Vermilion.
    const now = await game.clock.read()
    await game.clock.setTimeOfDay({ hour: now.hour, minute: now.minute + 31, second: 0 })
    await readAnnouncement(game, "The cast-off was not announced")
    const follower = (await object(followerLocalId))!
    const player = (await game.state.read()).player
    const toward =
      follower.x < player.x
        ? "left"
        : follower.x > player.x
          ? "right"
          : follower.y < player.y
            ? "up"
            : "down"
    await game.controls.press(toward)
    await game.wait.frames(12)
    const sleep = await talk(game, "olivine-3-sleep", ["yes"])
    expect(sleep).toContain(harbourLines.sleep)
    await readThrough(game, "olivine-4-arrival")
    expect(await walkInProgress()).toBe(olivineHarbour.haunt)

    // Ashore in Kanto: the done line, PRAISE, the reward, BYE, and the follower leaves.
    await warp("ss-aqua-1f", 29, 3, "up")
    await game.player.interact()
    const done = await readThrough(game, "olivine-5-ashore", [], async () => {
      const state = await game.state.read()
      return state.map.name === "vermilion-port-inside" && state.ready && !state.scriptActive
    })
    expect(done).toContain(harbourLines.done)
    expect(await walkInProgress()).toBe(0)
    expect(await object(followerLocalId)).toBeUndefined()
    expect(await score(falkner)).toBe(before + 10)
    // Falkner's first reward-pool entry.
    expect(await game.inventory.contains("sharpBeak")).toBe(true)
    await capture(game, "olivine-6-vermilion")
  })

  it("asks at the harbour's top edge even mid-step, and never under a wall", async () => {
    await arrange("vermilion-port-outside", harbour.stand.x, harbour.stand.y + 1)
    await game.dailySlots.pin({ day: 13, worldProgress: 0 })
    await game.ferry.pinHosts({ host: 4, param: 1 }, { host: 2 })
    await game.clock.setTimeOfDay({ hour: 9, minute: 0, second: 0 })
    await warp("vermilion-port-outside", harbour.stand.x, harbour.stand.y + 1)
    await talk(game, "edge-1-start", ["yes"])
    expect(await walkInProgress()).toBe(harbour.haunt)

    // Under a wall nothing crosses, so nothing asks and the player stays.
    for (const x of harbour.walled) {
      await warp("vermilion-port-outside", x, 0, "up")
      const before = (await game.state.read()).dialogue.fullText
      await game.controls.press("up", { holdFrames: 16, releaseFrames: 4 })
      await game.wait.frames(12)
      const state = await game.state.read()
      expect(state.choice.kind).toBe("none")
      expect(state.dialogue.fullText).toBe(before)
      expect(state.map.name).toBe("vermilion-port-outside")
      expect(state.player).toMatchObject({ x, y: 0 })
    }

    // Moving along the top row (water: the player surfs), Up turns and steps at once. The crossing still
    // asks, NO steps back, and the player and Misty stand on different tiles.
    await warp("vermilion-port-outside", harbour.edgeFrom.x, harbour.edgeFrom.y, "right")
    await client.input({ Right: 1, B: 1 })
    await game.wait.frames(20)
    await client.input({ Right: 0, Up: 1 })
    await game.wait.frames(20)
    await client.input({ Up: 0, B: 0 })
    const stay = await readThrough(game, "edge-2-running", ["no"])
    expect(stay).toContain(giveUp)
    const back = await game.state.read()
    expect(back.map.name).toBe("vermilion-port-outside")
    expect(back.player.y).toBe(1)
    expect(await walkInProgress()).toBe(harbour.haunt)
    const follower = (await object(followerLocalId))!
    expect(follower).toBeDefined()
    expect({ x: follower.x, y: follower.y }).not.toEqual({ x: back.player.x, y: back.player.y })
    await capture(game, "edge-3-stepped-back")
  })

  it("finds Brock's keepsake outside Mt. Moon, and the next talk completes the quest", async () => {
    await arrange("mt-moon-outside", mtMoon.stand.x, mtMoon.stand.y + 1)
    await game.dailySlots.pin({ day: 8, worldProgress: 0 })
    await warp("mt-moon-outside", mtMoon.stand.x, mtMoon.stand.y + 1)
    expect(await placed(mtMoon.haunt)).toBe(brock)
    const spot = mtMoon.spots[(brock - 1) % mtMoon.spots.length]!

    const proposal = await talk(game, "lost-1-yes", ["yes"])
    expect(proposal).toContain(moonLines.proposal)
    expect(proposal).toContain(spot.hint)

    // Facing the spot from below and pressing A finds it.
    await warp("mt-moon-outside", spot.x, spot.y + 1)
    const found = await talk(game, "lost-2-found")
    expect(found).toContain(moonLines.found)
    expect(await claimed(mtMoon.haunt)).toBe(false)

    const before = await score(brock)
    await warp("mt-moon-outside", mtMoon.stand.x, mtMoon.stand.y + 1)
    const done = await talk(game, "lost-3-done")
    expect(done).toContain(moonLines.done)
    expect(await claimed(mtMoon.haunt)).toBe(true)
    expect(await game.inventory.contains("pewterCrunchies")).toBe(true)
    expect(await score(brock)).toBe(before + 10)
    // Nothing more to find.
    await warp("mt-moon-outside", spot.x, spot.y + 1)
    expect(await talk(game, "lost-4-nothing")).not.toContain(moonLines.found)
  })
})
