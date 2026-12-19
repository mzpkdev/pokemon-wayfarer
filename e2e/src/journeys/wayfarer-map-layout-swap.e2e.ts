import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import type { Direction, GameMap, Item, StoryFlag, StoryVar } from "../harness/game-session/catalog"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Some maps pick their layout on entry: their transition script calls setmaplayoutindex for the tide, the
// hour or the story. The terrain the player walks on has to be the picked one on arrival, not only after
// a save and reload.

const MAP_OFFSET = 7

type Swap = {
  map: GameMap
  // Where the player lands, and a tile whose metatile differs between the layouts.
  at: readonly [number, number]
  tile: readonly [number, number]
  // A room the player passes on the way in, which settles the state the map reads.
  through?: { map: GameMap; at: readonly [number, number] }
  cases: readonly {
    name: string
    metatile: number
    hour?: number
    vars?: Partial<Record<StoryVar, number>>
    flags?: Partial<Record<StoryFlag, boolean>>
    // Both regional leagues are cleared, so the Masters hosts know the player.
    champion?: boolean
  }[]
}

const tide = (low: number, high: number) => [
  { name: "low tide", metatile: low, hour: 5 },
  { name: "high tide", metatile: high, hour: 11 },
]

const skyPillar = (cracked: number, clean: number) => [
  { name: "before Rayquaza wakes", metatile: clean },
  { name: "after Rayquaza wakes", metatile: cracked, vars: { hoennSkyPillarState: 2 } },
]

const roof = (day: number, night: number) => [
  { name: "day", metatile: day, hour: 12 },
  { name: "night", metatile: night, hour: 23 },
]

const swaps: readonly Swap[] = [
  {
    map: "route-131",
    at: [36, 8],
    tile: [31, 6],
    cases: [{ name: "Sky Pillar's entrance", metatile: 123 }],
  },
  { map: "shoal-cave-entrance", at: [19, 6], tile: [28, 16], cases: tide(624, 621) },
  {
    map: "shoal-cave-inner-room",
    at: [14, 32],
    tile: [15, 17],
    through: { map: "shoal-cave-entrance", at: [19, 6] },
    cases: tide(537, 684),
  },
  { map: "sky-pillar-1f", at: [6, 12], tile: [13, 7], cases: skyPillar(543, 701) },
  { map: "sky-pillar-2f", at: [3, 2], tile: [2, 9], cases: skyPillar(566, 564) },
  { map: "sky-pillar-3f", at: [3, 2], tile: [10, 9], cases: skyPillar(527, 701) },
  { map: "sky-pillar-4f", at: [3, 2], tile: [3, 9], cases: skyPillar(566, 564) },
  { map: "sky-pillar-5f", at: [3, 2], tile: [2, 9], cases: skyPillar(527, 701) },
  { map: "sky-pillar-top", at: [16, 15], tile: [21, 8], cases: skyPillar(567, 564) },
  {
    map: "sootopolis-city",
    at: [8, 36],
    tile: [22, 45],
    cases: [
      { name: "before the crisis", metatile: 633 },
      { name: "during the crisis", metatile: 656, vars: { hoennSootopolisCityState: 3 } },
    ],
  },
  {
    map: "route-111",
    at: [13, 112],
    tile: [18, 56],
    cases: [{ name: "Mirage Tower gone", metatile: 593, vars: { hoennMirageTowerState: 3 } }],
  },
  {
    map: "lake-of-rage",
    at: [39, 42],
    tile: [49, 15],
    cases: [
      { name: "before the Rockets leave", metatile: 299, hour: 5 },
      { name: "low water", metatile: 291, hour: 5, vars: { mahoganyTownState: 14 } },
      { name: "high water", metatile: 299, hour: 11, vars: { mahoganyTownState: 14 } },
    ],
  },
  {
    map: "seafoam-islands-b3f-frlg",
    at: [9, 14],
    tile: [26, 14],
    cases: [
      {
        name: "current running",
        metatile: 781,
        flags: { hideSeafoamB3fBoulder1: true, hideSeafoamB3fBoulder2: true },
      },
      { name: "current stopped", metatile: 826, flags: { seafoamB3fCurrentStopped: true } },
    ],
  },
  {
    map: "seafoam-islands-b4f-frlg",
    at: [8, 16],
    tile: [9, 9],
    cases: [
      {
        name: "current running",
        metatile: 788,
        flags: { hideSeafoamB4fBoulder1: true, hideSeafoamB4fBoulder2: true },
      },
      { name: "current stopped", metatile: 300, flags: { seafoamB4fCurrentStopped: true } },
    ],
  },
  {
    map: "sevii-seven-island-house-room1",
    at: [4, 5],
    tile: [8, 1],
    cases: [
      { name: "Masters door closed", metatile: 272 },
      { name: "Masters door open", metatile: 385, champion: true, vars: { trainerRating: 250 } },
    ],
  },
  {
    map: "sevii-three-island-dunsparce-tunnel",
    at: [3, 4],
    tile: [15, 3],
    cases: [{ name: "dug out", metatile: 641 }],
  },
  { map: "tin-tower-roof", at: [10, 15], tile: [11, 4], cases: roof(788, 826) },
  { map: "mt-silver-summit", at: [10, 20], tile: [13, 4], cases: roof(908, 914) },
  { map: "celadon-apartments-roof", at: [4, 3], tile: [7, 0], cases: roof(808, 856) },
  { map: "celadon-department-store-roof", at: [15, 7], tile: [9, 1], cases: roof(825, 905) },
  { map: "goldenrod-department-store-roof", at: [22, 6], tile: [24, 7], cases: roof(857, 937) },
]

describe.sequential("Wayfarer maps that pick their layout on entry", () => {
  let game: GameSession
  let client: RunningSkyEmu["client"]
  let symbols: Awaited<ReturnType<typeof readSkyEmuSymbols>>

  beforeAll(async () => {
    game = await GameSession.launch()
    client = (game as unknown as { running: RunningSkyEmu }).running.client
    symbols = await readSkyEmuSymbols(requireSymbolsPath())
    return () => game.close()
  })

  // The metatile at the map's own coordinates in the loaded terrain (gBackupMapLayout).
  const metatileAt = async ([x, y]: readonly [number, number]): Promise<number> => {
    const layout = await client.readBytes(symbols.address("gBackupMapLayout"), 12)
    const view = new DataView(layout.buffer, layout.byteOffset, layout.byteLength)
    const width = view.getInt32(0, true)
    const index = (y + MAP_OFFSET) * width + x + MAP_OFFSET
    const block = await client.readBytes(view.getUint32(8, true) + index * 2, 2)
    return (block[0]! | (block[1]! << 8)) & 0x3ff
  }

  // The field refreshes the time of day once an in-game minute.
  const waitForNight = async (night: boolean) => {
    for (let frame = 0; (await game.story.flag("nightOut")) !== night; frame += 30) {
      if (frame > 1_200) throw new Error("The time of day did not change")
      await game.wait.frames(30)
    }
  }

  const surfLeftInto = async (map: GameMap) => {
    for (let attempt = 0; attempt < 8; attempt++) {
      await game.player.move("left")
      await game.wait.frames(8)
      if ((await game.state.read()).map.name === map) break
    }
    await game.wait.forMap(map)
  }

  for (const swap of swaps) {
    for (const state of swap.cases) {
      it(`${swap.map}: ${state.name}`, async () => {
        await game.arrange({
          checkpoint: "new-bark-after-intro",
          // Outdoors, because the tide only turns on the way in from outside.
          player: { facing: "left", position: { map: "route-129", x: 0, y: 20 } },
          story: { flags: { disableEncounters: true, ...state.flags }, vars: { ...state.vars } },
          ...(state.champion ? { circuit: { clears: { indigo: true, hoenn: true } } } : {}),
          determinism: { textSpeed: "instant" },
        })
        if (state.hour !== undefined) {
          await game.clock.setTimeOfDay({ hour: state.hour, minute: 30, second: 0 })
          await waitForNight(state.hour >= 20 || state.hour < 4)
        }
        if (swap.through) await game.player.warp(swap.through.map, ...swap.through.at)
        await game.player.warp(swap.map, ...swap.at)
        await expect(metatileAt(swap.tile)).resolves.toBe(state.metatile)
      })
    }
  }

  it("shows Sky Pillar's entrance when Route 131 is entered from Route 130, and after a reload", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "left", position: { map: "route-130", x: 0, y: 20 } },
      story: { flags: { disableEncounters: true, disableTrainers: true } },
      determinism: { textSpeed: "instant" },
    })
    await surfLeftInto("route-131")
    await expect(metatileAt([31, 6])).resolves.toBe(123)
    await game.saveAndReload()
    await expect(metatileAt([31, 6])).resolves.toBe(123)
  })

  it("sends a known player who walks through the open Masters door back to the caretaker", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "sevii-seven-island-house-room1", x: 4, y: 3 } },
      story: { vars: { trainerRating: 250 } },
      circuit: { clears: { indigo: true, hoenn: true } },
      determinism: { textSpeed: "instant" },
    })
    for (let attempt = 0; attempt < 8; attempt++) {
      await game.player.move("up")
      await game.wait.frames(16)
      if ((await game.state.read()).map.name === "sevii-seven-island-house-room2") break
    }
    await game.wait.until(
      (state) => state.dialogueOpen && state.dialogue.text.startsWith("The way ahead is shut"),
      "Masters antechamber refusal",
    )
    // The first press can land while the text is still printing.
    for (let press = 0; press < 8; press++) {
      await game.controls.press("a")
      await game.wait.frames(30)
      if ((await game.state.read()).map.name === "sevii-seven-island-house-room1") break
    }
    await game.wait.forMap("sevii-seven-island-house-room1")
    await game.wait.forReady()
    await expect(game.state.read()).resolves.toMatchObject({ player: { x: 4, y: 2 } })
  })

  it("lets the player through Dunsparce Tunnel, past its hidden item and the prospector", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "sevii-three-island-dunsparce-tunnel", x: 3, y: 4 } },
      determinism: { textSpeed: "instant" },
    })
    const walk = async (direction: Direction, count: number) => {
      for (let step = 0; step < count; step++)
        await game.controls.press(direction, { holdFrames: 10, releaseFrames: 24 })
    }
    const collect = async (facing: Direction, item: Item) => {
      const before = await game.inventory.count(item)
      await game.controls.press(facing, { holdFrames: 2, releaseFrames: 14 })
      await game.player.interact()
      for (let press = 0; press < 20; press++) {
        await game.wait.frames(30)
        const state = await game.state.read()
        if (state.ready && !state.dialogueOpen && !state.scriptActive) break
        await game.controls.press("a")
      }
      await game.wait.forReady()
      expect(await game.inventory.count(item)).toBe(before + 1)
    }

    await walk("up", 1)
    await walk("right", 17)
    await collect("right", "tmSubstitute")
    await walk("up", 2)
    await walk("right", 3)
    await collect("down", "nugget")
    await walk("right", 2)
    // The far exit opens on the step out of it.
    await walk("down", 5)
    await game.wait.forMap("sevii-three-island-port")
  })

  it("raises Mirage Island when Route 130 is entered from Route 129, only on its day", async () => {
    const openSea = 113
    const island = 145
    const tile = [57, 16] as const
    const startOnRoute129 = () =>
      game.arrange({
        checkpoint: "new-bark-after-intro",
        player: { facing: "left", position: { map: "route-129", x: 0, y: 20 } },
        story: { flags: { disableEncounters: true, disableTrainers: true } },
        party: [{ species: "lapras", level: 50, moves: ["surf"] }],
        determinism: { textSpeed: "instant", rngSeed: 1 },
      })
    const personality = async () => {
      const bytes = await client.readBytes(symbols.address("gPlayerParty"), 2)
      return bytes[0]! | (bytes[1]! << 8)
    }

    await startOnRoute129()
    await game.story.setVar("mirageIslandNumber", (await personality()) ^ 1)
    await surfLeftInto("route-130")
    await expect(metatileAt(tile)).resolves.toBe(openSea)

    await startOnRoute129()
    await game.story.setVar("mirageIslandNumber", await personality())
    await surfLeftInto("route-130")
    await expect(metatileAt(tile)).resolves.toBe(island)
  })
})
