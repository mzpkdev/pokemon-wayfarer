import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeEach, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Blue succeeds Giovanni at the Viridian Gym (frlg-kanto-viridian-finale.md, Blue succeeds Giovanni) once Giovanni has
// departed and the first Indigo win is committed, and offers his rematch there (gym-leader-rematches.md). Before
// both, the Gym has no Blue and its guide says Giovanni has left. The world shows his object only while he dwells at
// home in the Gym, so the seated journey stands his record there before walking in: a walker's own trips are the
// world simulation's to test.
const gym = "viridian-gym" as const
const city = "viridian-city" as const

const lines = {
  guideDeparted: "GIOVANNI has left",
  guideBlue: "BLUE runs this GYM now!",
  offer: "Want to have a rematch with me?",
  offerOpening: "So you made it through",
  post: "running it now.",
  statue: "LEADER: GIOVANNI",
}

// LOCALID_VIRIDIAN_GYM_BLUE, on the dais beside Giovanni's old post (2, 2).
const blueObject = { localId: 11, x: 3, y: 2 }
const notableTrainerBlue = 9
// TRAINER_BLUE_DOJO_HNS, the rematch's encounter.
const blueDojo = 638
// gTrainerBattleParameter.params.opponentA, after the packed flag byte and objEventLocalIdA.
const opponentAOffset = 2
// The prize (GetTrainerMoneyToGive): 4 × the authored party's last level × the class's rate. TRAINER_BLUE_DOJO_HNS's
// last POKéMON is Arcanine at 69 in trainers_hns.party, and a Kanto LEADER's rate is 25.
const rematchPrize = 4 * 69 * 25

// struct WayfarerWorldRecord's bits (include/wayfarer_world_data.h), two little-endian words.
const worldDestHome = 2
const worldStateDwelling = 1
const worldActivityHome = 8
const worldSpotNone = 0x3fff
const worldTrainerCount = 25

const evidenceDirectory = process.env.E2E_EVIDENCE_DIR

const gameOf = (game: GameSession): RunningSkyEmu =>
  (game as unknown as { running: RunningSkyEmu }).running

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

const readWord = async (game: GameSession, address: number, size: 2 | 4): Promise<number> => {
  const bytes = await gameOf(game).client.readBytes(address, size)
  const view = new DataView(bytes.buffer, bytes.byteOffset, size)
  return size === 4 ? view.getUint32(0, true) : view.getUint16(0, true)
}

const hauntSlotsBytes = 16 * 3 // NOTABLE_HAUNT_OPEN_SLOTS of struct NotableHauntSlot

// Empties the haunt slots: a trainer placed at a haunt is away from their Gym and offers nothing, and placement draws
// from the RNG.
const clearHaunts = async (game: GameSession): Promise<void> => {
  const symbols = await readSkyEmuSymbols(requireSymbolsPath())
  const haunts =
    (await readWord(game, symbols.address("gSaveBlock3Ptr"), 4)) +
    (await readWord(game, symbols.address("gE2ENotableHauntsOffset"), 2))
  await gameOf(game).client.writeBytes(haunts, new Uint8Array(hauntSlotsBytes))
}

// Blue's world record (save blocks move on a warp, so it is written just before walking in): dwelling at home in the Viridian Gym, seated, with the longest dwell, so the heartbeat of the
// Gym's own load keeps him there.
const standBlueInGym = async (game: GameSession): Promise<void> => {
  const symbols = await readSkyEmuSymbols(requireSymbolsPath())
  const trainers = symbols.address("gWayfarerWorldTrainers")
  const size = await readWord(game, symbols.address("gE2EWayfarerWorldTrainerSize"), 2)
  const characterOffset = await readWord(
    game,
    symbols.address("gE2EWayfarerWorldTrainerCharacterOffset"),
    2,
  )
  const gymNodeOffset = await readWord(
    game,
    symbols.address("gE2EWayfarerWorldTrainerGymNodeOffset"),
    2,
  )
  let slot = -1
  for (let index = 0; index < worldTrainerCount && slot < 0; index++) {
    if ((await readWord(game, trainers + index * size + characterOffset, 2)) === notableTrainerBlue)
      slot = index
  }
  expect(slot).toBeGreaterThanOrEqual(0)
  const gymNode = await readWord(game, trainers + slot * size + gymNodeOffset, 2)
  const record =
    (await readWord(game, symbols.address("gPokemonStoragePtr"), 4)) +
    (await readWord(game, symbols.address("gE2EWayfarerWorldRecordsOffset"), 4)) +
    slot * 8
  // node:12 destKind:2 destId:14 state:3 waited:1 | arrival:3 crossing:8 step:2 activity:4 dwell:6 lifeEvent:2
  // lifeSteps:2 stayBits:2 seated:1 reserved:2
  const first = gymNode | (worldDestHome << 12) | (worldSpotNone << 14) | (worldStateDwelling << 28)
  const second = (worldActivityHome << 13) | (63 << 17) | (1 << 29)
  const bytes = new Uint8Array(8)
  const view = new DataView(bytes.buffer)
  view.setUint32(0, first >>> 0, true)
  view.setUint32(4, second >>> 0, true)
  await gameOf(game).client.writeBytes(record, bytes)
}

// Whether the Gym object with this local id is spawned and visible; objects spawn only near the player.
const gymObjectShown = async (game: GameSession, localId: number): Promise<boolean> => {
  const symbols = await readSkyEmuSymbols(requireSymbolsPath())
  for (let index = 0; index < 16; index++) {
    const bytes = await gameOf(game).client.readBytes(
      symbols.address("gObjectEvents") + index * 0x24,
      0x24,
    )
    if (bytes[0]! & 1 && bytes[8] === localId && bytes[9] === 1 && bytes[0xa] === 70)
      return !(bytes[1]! & 0x20)
  }
  return false
}

// Presses through whatever the script shows until the field is free again; returns each distinct text seen.
const settle = async (game: GameSession, description: string): Promise<string[]> => {
  const seen: string[] = []
  for (let attempt = 0; attempt < 600; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.fullText && seen.at(-1) !== state.dialogue.fullText)
      seen.push(state.dialogue.fullText)
    if (state.ready && !state.dialogueOpen && !state.scriptActive && !state.battle.active)
      return seen
    if (state.choice.kind === "yes-no")
      throw new Error(`${description}: an unexpected YES/NO: ${JSON.stringify(seen)}`)
    // A in battle (the win shortcut ends it once the action menu takes an input); B outside it, so a press that
    // lands as the field frees up doesn't talk to the leader again.
    if (state.battle.active || state.dialogueOpen || state.scriptActive || state.controlsLocked) {
      await game.wait.frames(20)
      await game.controls.press(state.battle.active ? "a" : "b")
    } else await game.wait.frames(12)
  }
  throw new Error(
    `${description} did not release the field: ${JSON.stringify(await game.state.read())}`,
  )
}

// Presses through the talk until the battle's action menu.
const pressToBattle = async (game: GameSession, description: string): Promise<void> => {
  for (let attempt = 0; attempt < 1500; attempt++) {
    const state = await game.state.read()
    if (state.battle.ui === "action-menu") return
    if (state.battle.active || state.dialogueOpen || state.scriptActive)
      await game.controls.press("a", { holdFrames: 1, releaseFrames: 1 })
    else await game.wait.frames(4)
  }
  throw new Error(
    `${description} never reached a battle: ${JSON.stringify(await game.state.read())}`,
  )
}

// Talks and reads until the offer's YES/NO; returns each distinct text seen.
const talkUntilChoice = async (game: GameSession, description: string): Promise<string[]> => {
  const seen: string[] = []
  await game.player.interact()
  for (let attempt = 0; attempt < 400; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.fullText && seen.at(-1) !== state.dialogue.fullText)
      seen.push(state.dialogue.fullText)
    if (state.choice.kind === "yes-no") return seen
    if (state.ready && !state.dialogueOpen && !state.scriptActive && seen.length > 0)
      throw new Error(`${description} ended without a YES/NO: ${JSON.stringify(seen)}`)
    if (state.dialogueOpen || state.scriptActive)
      await game.controls.press("a", { holdFrames: 1, releaseFrames: 1 })
    await game.wait.frames(20)
  }
  throw new Error(`${description} never reached a YES/NO: ${JSON.stringify(seen)}`)
}

// Talks with no YES/NO expected; returns each distinct text seen until the field is free.
const talkThrough = async (game: GameSession, description: string): Promise<string> => {
  await game.player.interact()
  await game.wait.frames(60)
  return (await settle(game, description)).join("\n")
}

const arrangeInCity = async (game: GameSession, indigoWon: boolean): Promise<void> => {
  await game.arrange({
    checkpoint: "new-bark-after-intro",
    player: { facing: "up", position: { map: city, x: 43, y: 15 } },
    party: [{ species: "lapras", level: 100, moves: ["surf"] }],
    story: {
      flags: { disableEncounters: true, disableTrainers: true, viridianGiovanniDeparted: true },
    },
    circuit: { badges: { kanto: 8 }, clears: { indigo: indigoWon } },
    determinism: { rngSeed: 1, textSpeed: "instant" },
  })
  await clearHaunts(game)
}

// Walks in through the Gym door: the map load runs the world's heartbeat, which decides Blue's object.
const enterGym = async (game: GameSession): Promise<void> => {
  await game.player.move("up")
  await game.wait.forMap(gym)
  await game.wait.frames(90)
  expect((await game.state.read()).map).toMatchObject({ name: gym, mapGroup: 70, mapNum: 1 })
}

describe.sequential("Wayfarer Viridian Gym rematch", () => {
  let game: GameSession

  beforeEach(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("Giovanni gone without the Indigo win: no Blue, and the guide says Giovanni has left", async () => {
    // His record is the world's: unseated, no record of his shows the Gym's Blue object (the unit tests stand him on
    // the Gym's node to prove it).
    await arrangeInCity(game, false)
    await enterGym(game)
    await game.player.warp(gym, blueObject.x, blueObject.y + 1, "up")
    await game.wait.frames(60)
    await capture(game, "viridian-rematch-0-unseated")
    expect(await gymObjectShown(game, blueObject.localId)).toBe(false)
    await game.player.warp(gym, 16, 21, "up")
    await game.wait.frames(60)
    const guide = await talkThrough(game, "the guide, Blue unseated")
    expect(guide).toContain(lines.guideDeparted)
    expect(guide).not.toContain(lines.guideBlue)
  })

  it("Blue holds the Gym after the Indigo win: his offer, NO keeps it, a win pays and ends the day's offer", async () => {
    await arrangeInCity(game, true)
    await standBlueInGym(game)
    await enterGym(game)

    await game.player.warp(gym, 16, 21, "up")
    await game.wait.frames(60)
    expect(await talkThrough(game, "the guide, Blue seated")).toContain(lines.guideBlue)
    await game.player.warp(gym, 15, 21, "up")
    await game.wait.frames(60)
    expect(await talkThrough(game, "the statue")).toContain(lines.statue)

    await game.player.warp(gym, blueObject.x, blueObject.y + 1, "up")
    await game.wait.frames(60)
    expect(await gymObjectShown(game, blueObject.localId)).toBe(true)
    const offer = await talkUntilChoice(game, "Blue's offer")
    await capture(game, "viridian-rematch-1-blue-offer")
    expect(offer.join("\n")).toContain(lines.offerOpening)
    expect(offer.join("\n")).toContain(lines.offer)
    await game.controls.press("b")
    const declined = await settle(game, "Blue's declined offer")
    expect(declined.join("\n")).not.toContain(lines.offer)

    const moneyBefore = (await game.state.read()).money
    await talkUntilChoice(game, "Blue's second offer")
    await game.controls.press("a")
    await pressToBattle(game, "Blue's rematch")
    await capture(game, "viridian-rematch-2-blue-battle")
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    expect(
      await readWord(game, symbols.address("gTrainerBattleParameter") + opponentAOffset, 2),
    ).toBe(blueDojo)
    await game.battle.win()
    await settle(game, "Blue's rematch win")
    expect((await game.state.read()).money).toBe(moneyBefore + rematchPrize)

    // Won today: his greeting and own line, with no offer.
    const after = await talkThrough(game, "Blue after the rematch")
    expect(after).toContain(lines.post)
    expect(after).not.toContain(lines.offer)
  })
})
