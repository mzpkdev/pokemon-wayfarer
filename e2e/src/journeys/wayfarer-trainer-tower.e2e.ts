import { afterEach, beforeEach, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import type { Direction, GameMap, Item } from "../harness/game-session/catalog"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

const MAP_OFFSET = 7

type Point = { x: number; y: number }

const steps: readonly { direction: Direction; dx: number; dy: number }[] = [
  { direction: "up", dx: 0, dy: -1 },
  { direction: "down", dx: 0, dy: 1 },
  { direction: "left", dx: -1, dy: 0 },
  { direction: "right", dx: 1, dy: 0 },
]

const floors: readonly GameMap[] = [
  "sevii-trainer-tower-1-f",
  "sevii-trainer-tower-2-f",
  "sevii-trainer-tower-3-f",
  "sevii-trainer-tower-4-f",
  "sevii-trainer-tower-5-f",
  "sevii-trainer-tower-6-f",
  "sevii-trainer-tower-7-f",
  "sevii-trainer-tower-8-f",
]

type Format = {
  name: string
  // The entry's place in the receptionist's list.
  choice: number
  // The battles on each floor, from 1F to 8F.
  battles: readonly number[]
  prize: Item
}

const formats: readonly Format[] = [
  { name: "Double", choice: 1, battles: [1, 1, 1, 1, 1, 1, 1, 1], prize: "dragonScale" },
  { name: "Knockout", choice: 2, battles: [3, 3, 3, 3, 3, 3, 3, 3], prize: "metalCoat" },
  { name: "Mixed", choice: 3, battles: [1, 1, 1, 1, 1, 3, 1, 3], prize: "kingsRock" },
]

describe("Wayfarer Trainer Tower run lifecycle", () => {
  let game: GameSession

  beforeEach(async () => {
    game = await GameSession.launch()
  })

  afterEach(async () => {
    await game.close()
  })

  it("starts through the lobby entry and abandons through the exterior door", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      party: [{ species: "lapras", level: 55 }],
      player: {
        facing: "up",
        position: { map: "sevii-trainer-tower-lobby", x: 9, y: 8 },
      },
      determinism: { textSpeed: "instant" },
    })

    await game.player.move("up")
    await game.wait.until(
      (state) => state.dialogueOpen && state.dialogue.text.startsWith("Would you like"),
      "Trainer Tower challenge prompt",
    )
    await game.controls.press("a")
    await game.wait.frames(30)
    await game.controls.press("a")
    await game.wait.frames(30)
    await game.controls.press("a") // Single Battle
    await game.wait.until(
      (state) => state.dialogueOpen && state.dialogue.text.startsWith("On your marks"),
      "Trainer Tower start clock",
    )
    await game.controls.press("a")
    await game.wait.frames(30)
    await game.controls.press("a")
    await game.wait.forReady()

    await game.player.warp("sevii-trainer-tower-lobby", 9, 14, "down")
    await game.player.move("down")
    await game.wait.frames(16)
    await game.player.move("down")
    await game.wait.until(
      (state) => state.dialogueOpen && state.dialogue.text.startsWith("Leave the challenge"),
      "active Trainer Tower exit confirmation",
    )
    expect((await game.state.read()).map.name).toBe("sevii-trainer-tower-lobby")

    await game.controls.press("a")
    await game.wait.frames(30)
    await game.controls.press("a")
    await game.wait.forMap("sevii-seven-island-trainer-tower")
    expect((await game.state.read()).dialogueOpen).toBe(false)

    await game.player.warp("sevii-trainer-tower-lobby", 9, 14, "down")
    await game.player.move("down")
    await game.wait.frames(16)
    await game.player.move("down")
    await game.wait.forMap("sevii-seven-island-trainer-tower")
  })

  // Walks the terrain the game has loaded. Once a floor's battle is won it also walks around the people standing there,
  // so a room with no way through fails here. Until then they may stand in the way: reaching them starts the battle.
  const climber = async () => {
    const { client } = (game as unknown as { running: RunningSkyEmu }).running
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())

    const walkable = async (beaten: boolean): Promise<(point: Point) => boolean> => {
      const layout = await client.readBytes(symbols.address("gBackupMapLayout"), 12)
      const view = new DataView(layout.buffer, layout.byteOffset, layout.byteLength)
      const width = view.getInt32(0, true)
      const height = view.getInt32(4, true)
      const blocks: number[] = []
      for (let row = 0; row < height; row++)
        blocks.push(
          ...(await client.readBytes(view.getUint32(8, true) + row * width * 2, width * 2)),
        )
      const { objects } = await game.state.read()
      const people = new Set(
        objects
          .filter(({ visible, localId }) => visible && localId !== 0xff)
          .map(({ x, y }) => `${x},${y}`),
      )
      return ({ x, y }) => {
        const block = blocks[((y + MAP_OFFSET) * width + x + MAP_OFFSET) * 2 + 1]!
        return (block & 0x0c) === 0 && !(beaten && people.has(`${x},${y}`))
      }
    }

    const nextStep = async (from: Point, to: Point, beaten: boolean): Promise<Direction> => {
      const open = await walkable(beaten)
      const seen = new Set([`${from.x},${from.y}`])
      let edge: { point: Point; first: Direction | null }[] = [{ point: from, first: null }]
      while (edge.length > 0) {
        const next: typeof edge = []
        for (const { point, first } of edge)
          for (const { direction, dx, dy } of steps) {
            const point2 = { x: point.x + dx, y: point.y + dy }
            const key = `${point2.x},${point2.y}`
            if (seen.has(key)) continue
            if (point2.x === to.x && point2.y === to.y) return first ?? direction
            if (point2.x < 0 || point2.y < 0 || point2.x >= 18 || point2.y >= 17 || !open(point2))
              continue
            seen.add(key)
            next.push({ point: point2, first: first ?? direction })
          }
        edge = next
      }
      throw new Error(`No way from ${from.x},${from.y} to ${to.x},${to.y}`)
    }

    const winBattles = async (): Promise<number> => {
      let battles = 0
      for (let attempt = 0; attempt < 4_000; attempt++) {
        const state = await game.state.read()
        if (state.battle.ui === "action-menu") {
          battles++
          await game.battle.win()
          for (let press = 0; (await game.state.read()).battle.active; press++) {
            if (press === 300) throw new Error("The won battle did not close")
            await game.wait.frames(20)
            await game.controls.press("a")
          }
        } else if (
          state.ready &&
          !state.battle.active &&
          !state.scriptActive &&
          !state.controlsLocked
        )
          return battles
        else if (state.battle.ui === "text" || (!state.battle.active && state.scriptActive))
          await game.controls.press("a", { holdFrames: 1, releaseFrames: 7 })
        else await game.wait.frames(4)
      }
      throw new Error(
        `The floor's battles did not finish: ${JSON.stringify(await game.state.read())}`,
      )
    }

    // Returns the battles fought on the way to the target or, when it is the stairs, out of the room.
    const walkTo = async (target: Point, alreadyFought = 0): Promise<number> => {
      const room = (await game.state.read()).map.name
      let battles = alreadyFought
      for (let count = 0; count < 120; count++) {
        const { map, player } = await game.state.read()
        if (map.name !== room || (player.x === target.x && player.y === target.y)) return battles
        const direction = await nextStep(player, target, battles > 0)
        await game.controls.press(direction, { holdFrames: 6, releaseFrames: 14 })
        battles += await winBattles()
      }
      throw new Error(`${room}: never reached ${target.x},${target.y}`)
    }

    // A stairway opens on the push into it, whose direction depends on the stairs.
    const climbStairs = async (stairs: Point, next: GameMap, alreadyFought = 0): Promise<number> => {
      const battles = await walkTo(stairs, alreadyFought)
      for (const direction of ["up", "right", "left"] as const) {
        if ((await game.state.read()).map.name === next) break
        await walkTo(stairs, battles)
        await game.controls.press(direction, { holdFrames: 16, releaseFrames: 4 })
        for (let frame = 0; frame < 90 && (await game.state.read()).map.name !== next; frame += 6)
          await game.wait.frames(6)
      }
      await game.wait.forMap(next)
      return battles
    }

    return { climbStairs, walkTo, winBattles }
  }

  // Takes the challenge with a party of two and climbs to 1F.
  const startChallenge = async (choice: number) => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      party: [
        { species: "lapras", level: 100, moves: ["surf"] },
        { species: "pidgey", level: 100, moves: ["tackle"] },
      ],
      player: { facing: "up", position: { map: "sevii-trainer-tower-lobby", x: 9, y: 8 } },
      determinism: { rngSeed: 1, textSpeed: "instant" },
    })
    const climb = await climber()

    await game.player.move("up")
    await game.wait.until(
      (state) => state.dialogueOpen && state.dialogue.text.startsWith("Would you like"),
      "Trainer Tower challenge prompt",
    )
    await game.controls.press("a")
    await game.wait.frames(30)
    await game.controls.press("a")
    await game.wait.frames(30)
    for (let entry = 0; entry < choice; entry++) {
      await game.controls.press("down")
      await game.wait.frames(8)
    }
    await game.controls.press("a")
    await game.wait.until(
      (state) => state.dialogueOpen && state.dialogue.text.startsWith("On your marks"),
      "Trainer Tower start clock",
    )
    await climb.winBattles()
    await climb.climbStairs({ x: 9, y: 2 }, floors[0]!)
    return climb
  }

  it("turns a player with one usable Pokémon back from the Double pair", async () => {
    const { walkTo, winBattles } = await startChallenge(1)
    const { client } = (game as unknown as { running: RunningSkyEmu }).running
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    // struct Pokemon is 100 bytes, with its current HP at 0x56.
    await client.writeBytes(symbols.address("gPlayerParty") + 100 + 0x56, new Uint8Array(2))
    await game.wait.until((state) => state.partyVitals[1]!.hp === 0, "fainted second Pokémon")

    await walkTo({ x: 8, y: 12 })
    await game.controls.press("right", { holdFrames: 6, releaseFrames: 14 })
    await game.wait.until(
      (state) => state.dialogue.text.startsWith("You need two usable"),
      "Double battle refusal",
    )
    expect(await winBattles()).toBe(0)
    await expect(game.state.read()).resolves.toMatchObject({ player: { x: 8, y: 12 } })
  })

  for (const format of formats) {
    it(`climbs all eight ${format.name} floors to the owner's prize`, async () => {
      const { climbStairs, walkTo, winBattles } = await startChallenge(format.choice)
      const fought: number[] = []
      for (const [floor, next] of [...floors.slice(1), "sevii-trainer-tower-roof" as const].entries()) {
        let battles = 0
        // The pair watch two lanes, each with its own trigger: take the lower one on every other floor.
        if (format.name === "Double" && floor % 2 === 1) {
          await walkTo({ x: 8, y: 13 })
          battles = await walkTo({ x: 9, y: 13 })
          expect(battles).toBe(1)
        }
        fought.push(await climbStairs({ x: 15, y: 6 }, next, battles))
      }
      expect(fought).toEqual(format.battles)

      await walkTo({ x: 9, y: 8 })
      await game.controls.press("up", { holdFrames: 2, releaseFrames: 14 })
      const before = await game.inventory.count(format.prize)
      await game.player.interact()
      await game.wait.until((state) => state.dialogueOpen, "Trainer Tower owner")
      await winBattles()
      expect(await game.inventory.count(format.prize)).toBe(before + 1)
    }, 600_000)
  }
})
