import { beforeEach, describe, expect, it } from "webanvil/test"

import { GameSession, type Direction, type GameMap } from "../harness/game-session"

const kindle = "sevii-one-island-kindle-road"
const exterior = "sevii-mt-ember-exterior"
const summit = "sevii-mt-ember-summit"
const ruby1 = "sevii-mt-ember-ruby-path-1-f"
const rubyB1 = "sevii-mt-ember-ruby-path-b1-f"
const rubyB2 = "sevii-mt-ember-ruby-path-b2-f"
const rubyB3 = "sevii-mt-ember-ruby-path-b3-f"
const rubyB4 = "sevii-mt-ember-ruby-path-b4-f"

describe.sequential("Wayfarer Mt. Ember Strength routes", () => {
  let game: GameSession

  beforeEach(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  const start = async (map: GameMap, x: number, y: number, facing: Direction, strength = true) => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map, x, y }, facing },
      party: [
        { species: "lapras", level: 100, moves: strength ? ["strength", "rockSmash"] : ["surf"] },
      ],
      story: {
        flags: { disableEncounters: true, disableTrainers: true },
        vars: { repelStepCount: 500 },
      },
      determinism: { rngSeed: 1, textSpeed: "instant" },
    })
  }

  const walk = async (route: string) => {
    const directions: Record<string, Direction> = { N: "up", S: "down", E: "right", W: "left" }
    for (const segment of route.split(" ")) {
      const direction = directions[segment[0]!]!
      for (let step = 0; step < Number(segment.slice(1)); step++) {
        // A turn takes 8 frames and a step 16: 12 always reaches the step and never starts a second one.
        await game.controls.press(direction, { holdFrames: 12, releaseFrames: 24 })
      }
    }
  }

  // A push moves the boulder while the player walks in place. Follow it into the vacated tile.
  const push = async (direction: Direction, count = 1) => {
    for (let step = 0; step < count; step++) {
      await game.controls.press(direction, { holdFrames: 10, releaseFrames: 40 })
      await game.controls.press(direction, { holdFrames: 10, releaseFrames: 24 })
    }
  }

  const cross = async (route: string, map: GameMap) => {
    await walk(route)
    await game.wait.frames(100)
    await game.wait.forMap(map)
  }

  const expectObject = async (localId: number, x: number, y: number) => {
    expect((await game.state.read()).objects).toContainEqual(
      expect.objectContaining({ localId, x, y, visible: true }),
    )
  }

  const fieldMove = async (direction: Direction, move = "STRENGTH") => {
    await game.player.move(direction)
    await game.wait.frames(16)
    await game.player.interact()
    await game.wait.until(
      (state) => state.dialogueOpen && state.dialogue.fullText.includes(move),
      move,
    )
    await game.wait.frames(20)
    await game.controls.press("a")
    // A smashed rock may hold a random item, whose last message waits for a button.
    for (let attempt = 0; attempt < 100; attempt++) {
      const state = await game.state.read()
      if (state.ready) return
      if (state.dialogue.awaitingButton) await game.controls.press("a")
      await game.wait.frames(10)
    }
    throw new Error(`${move} did not end: ${JSON.stringify(await game.state.read())}`)
  }

  it("pushes through the exterior and climbs Summit Path to Moltres", async () => {
    await start(exterior, 23, 45, "left")
    await fieldMove("left")
    await push("left", 3)
    await walk("S1 W2")
    await push("left", 3)

    await expectObject(9, 19, 45)
    await expectObject(10, 14, 46)
    await walk("N1 W1 N2 W1 N1 W2 N2 W1 N1 W1 N6 E2 S4 E2 S3 E3 S1 E9")
    await expectObject(9, 22, 45)
    // Cross Jocelyn's patrol when she clears the lane.
    for (let attempt = 0; attempt < 16; attempt++) {
      const { objects, player } = await game.state.read()
      const jocelyn = objects.find((object) => object.localId === 4)
      expect(jocelyn?.x).toBeGreaterThanOrEqual(22)
      expect(jocelyn?.x).toBeLessThanOrEqual(27)
      if (player.y === 33) break
      await walk("N1")
    }
    expect((await game.state.read()).player).toMatchObject({ x: 25, y: 33 })
    await cross("W5 S3 W5 N7 W1 N5", "sevii-mt-ember-summit-path-1-f")
    await cross("N7 E2 N2 E2 N2 E4 N2 E1 N1", "sevii-mt-ember-summit-path-2-f")
    await cross(
      "N7 E2 N6 E4 N6 E2 N4 E4 N2 E3 N4 E5 N1 E1 N3 E5 S1 E5 N1",
      "sevii-mt-ember-summit-path-3-f",
    )
    await cross("N1 E6 S1 E2 S4 E1 S1", exterior)
    await cross("W9 N6 W1 N8", summit)
    await walk("N2 E1")
    await fieldMove("up")
    await push("up")
    await push("left")
    await walk("N1")
    await push("left")
    await push("up")
    await walk("W1 N1")
    await push("right", 2)
    await walk("N2")

    await expectObject(2, 10, 11)
    await expectObject(3, 8, 12)
    await expectObject(1, 9, 6)
    expect((await game.state.read()).player).toMatchObject({ x: 9, y: 7 })
  })

  it("clears the upper exterior's optional Fire Stone path", async () => {
    await start(exterior, 33, 14, "right")
    await fieldMove("right", "ROCK SMASH")
    await walk("S2 E1 S1")
    await fieldMove("right")
    await push("right", 3)
    await walk("N2")
    await expectObject(15, 38, 17)
    await fieldMove("left", "ROCK SMASH")
    // The following Pokémon swaps places with the player to smash the second rock.
    await walk("N1 W1")
    await push("up")
    await push("left")
    await walk("N1")
    await expectObject(11, 36, 13)
    await expectObject(14, 34, 14)
    // Drop back behind the boulders and walk out of the side path.
    await walk("N2 E3 S3")
    expect((await game.state.read()).player).toMatchObject({ x: 38, y: 15 })
    await walk("W1 S2 W4")
    expect((await game.state.read()).player).toMatchObject({ x: 33, y: 17 })
  })

  it("descends to the Ruby and returns to the exterior via the east stairs", async () => {
    await start(exterior, 42, 40, "up")
    await cross("N1", ruby1)
    await cross("N9 W4 N1 W13 N2 W3 N4 W1", rubyB1)
    await cross("W3 N1 W1 N5 W1 N1 W1 N1 W1 N9 E4 N3", rubyB2)
    // B2F's first two boulders open the middle passage to the north bypass.
    await walk("E3 N1 E2 N1 E1 N2 E1")
    await fieldMove("right")
    await push("right", 2)
    await walk("S2 E1")
    await push("right")
    await walk("N2")
    await push("up")

    await expectObject(1, 11, 3)
    await expectObject(2, 13, 5)
    await expectObject(3, 12, 1)
    await cross("E2 S7 W1", rubyB3)
    await walk("E4 S1 E3 N1 E1")
    await fieldMove("right")
    await push("right")
    await walk("N1 E1")
    await push("down")
    await expectObject(1, 11, 5)
    await walk("E3 N1 E2 S1 E2 S2 E1 S7 W3")
    await push("left", 9)
    await expectObject(10, 6, 13)
    await cross("S1 W2 S5", rubyB4)
    await cross("S4 E2 S8 E8", "sevii-mt-ember-ruby-path-b5-f")
    await walk("W3")
    await expectObject(1, 7, 7)
    expect((await game.state.read()).player).toMatchObject({ x: 8, y: 7 })
    await cross("E3", rubyB4)
    await cross("W8 N8 W2 N4", rubyB3)
    // Returning from B4F restores the corridor boulder. Push it the other way.
    await walk("N6 E9")
    await expectObject(10, 15, 13)
    await fieldMove("right")
    await push("right", 3)
    await walk("N1 E2 N6 E4 S1 E3 S1 E1")
    await push("right")
    await expectObject(3, 29, 8)
    await walk("S4 W1")
    await push("left")
    await expectObject(2, 25, 12)
    await cross("S6 W1 S1 W6", "sevii-mt-ember-ruby-path-b1-f-stairs")
    await cross("W1 S4 W2", "sevii-mt-ember-ruby-path-b2-f-stairs")
    await cross("W1 S3 W4", ruby1)
    await cross("W2 S12", exterior)
  })

  it("can turn back to Kindle Road at the first exterior boulder without Strength", async () => {
    await start(kindle, 11, 7, "up", false)
    await cross("N2", exterior)
    await walk("N2 W5 N1 W1")
    await expectObject(9, 22, 45)
    expect((await game.state.read()).player).toMatchObject({ x: 23, y: 45 })
    await cross("S1 E5 S3", kindle)
  })

  it("can leave the summit without Strength and take all three ledges down to Kindle Road", async () => {
    await start(exterior, 29, 8, "up", false)
    await cross("N2", summit)
    await walk("N3")
    await expectObject(3, 9, 12)
    expect((await game.state.read()).player).toMatchObject({ x: 9, y: 13 })
    await cross("S3", exterior)
    await walk("S19")
    expect((await game.state.read()).player).toMatchObject({ x: 29, y: 27 })
    await walk("S5 W3 S4 E2")
    expect((await game.state.read()).player).toMatchObject({ x: 29, y: 36 })
    await walk("E3 S7")
    expect((await game.state.read()).player).toMatchObject({ x: 32, y: 44 })
    await cross("S2 W3 S3", kindle)
  })

  it("can retreat through each Ruby Path entrance without Strength", async () => {
    await start(rubyB1, 6, 2, "up", false)
    await cross("N1", rubyB2)
    await walk("E3 N1 E2 N1 E1 N2 E2")
    await expectObject(1, 9, 3)
    expect((await game.state.read()).player).toMatchObject({ x: 8, y: 3 })
    await cross("W1 S2 W1 S1 W2 S1 W3", rubyB1)
    // B2F normally requires Strength to reach the next ladder. Test the B3F entrance independently.
    await start(rubyB2, 13, 8, "down", false)
    await cross("S1", rubyB3)
    await walk("E4 S1 E3 N1 E2")
    await expectObject(1, 10, 4)
    expect((await game.state.read()).player).toMatchObject({ x: 9, y: 4 })
    await cross("W1 S1 W3 N1 W4", rubyB2)
  })

  it("resets a misplaced summit boulder on re-entry", async () => {
    await start(summit, 9, 13, "up")
    await fieldMove("up")
    await push("up")
    await expectObject(3, 9, 11)
    await cross("S4", exterior)
    await cross("N1", summit)
    await expectObject(3, 9, 12)
  })

  it("can climb directly back through B2F after its boulders reset", async () => {
    await start(rubyB3, 2, 4, "left")
    await cross("W1", rubyB2)
    await walk("N2 E1 N2 W1")
    await fieldMove("left")
    await push("left")
    await walk("N2 W2")
    await push("left", 2)
    await expectObject(1, 7, 3)
    await expectObject(2, 11, 5)
    await cross("S2 W1 S1 W3 S1 W3", rubyB1)
  })
})
