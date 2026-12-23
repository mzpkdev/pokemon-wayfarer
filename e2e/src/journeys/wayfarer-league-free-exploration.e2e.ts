import { describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type GameMap } from "../harness/game-session/catalog"

// .product/specs/league-free-exploration.md: Hoenn places that only waited for a League win are open on
// a save with no League win at all.

type Step = "up" | "right"

const expansionAttendant = 5

const startInHoenn = async (): Promise<GameSession> => {
  const game = await GameSession.launch()
  await game.arrange({
    checkpoint: "hoenn-before-rescue",
    player: { facing: "up", position: { map: "route-103", x: 10, y: 4 } },
    determinism: { textSpeed: "instant" },
  })
  return game
}

/** Takes steps in one direction until the player is in `target`, or fails after `maxSteps`. */
const walkInto = async (
  game: GameSession,
  step: Step,
  target: GameMap,
  maxSteps: number,
): Promise<void> => {
  for (let taken = 0; taken < maxSteps; taken++) {
    await game.controls.press(step, { holdFrames: 18, releaseFrames: 2 })
    // A warp fades out before the new map loads, so look a few times after each step.
    for (let look = 0; look < 6; look++) {
      await game.wait.frames(20)
      if ((await game.state.read()).map.name === target) {
        await game.wait.forReady()
        return
      }
    }
  }
  const { map, player } = await game.state.read()
  throw new Error(
    `walking ${step} never reached ${target}: stopped in ${map.name} at (${player.x}, ${player.y})`,
  )
}

describe("Wayfarer: League-free exploration", () => {
  it("enters Altering Cave from Route 103", { timeout: 180_000 }, async () => {
    const game = await startInHoenn()
    try {
      await game.player.warp("route-103", 45, 7, "up")
      await game.wait.forReady()
      await walkInto(game, "up", "altering-cave", 3)
    } finally {
      await game.close()
    }
  })

  it(
    "walks through the Fossil Maniac's tunnel into the Desert Underpass",
    { timeout: 180_000 },
    async () => {
      const game = await startInHoenn()
      try {
        await game.player.warp("fossil-maniacs-tunnel", 6, 3, "up")
        await game.wait.forReady()
        // His cave-in remark is armed by the first visit, not by a League win.
        expect(await game.story.var("hoennFossilManiacState")).toBe(1)
        await walkInto(game, "up", "desert-underpass", 3)
      } finally {
        await game.close()
      }
    },
  )

  it(
    "walks past the Safari Zone's construction site into the southeast expansion",
    { timeout: 180_000 },
    async () => {
      const game = await startInHoenn()
      try {
        await game.player.warp("safari-zone-south", 35, 16, "right")
        await game.wait.forReady()
        await walkInto(game, "right", "safari-zone-southeast", 6)
        // The expansion's attendant stands a few steps in, at (12, 16).
        for (let step = 0; step < 6; step++) {
          await game.controls.press("right", { holdFrames: 18, releaseFrames: 2 })
          await game.wait.frames(20)
        }
        const attendant = (await game.state.read()).objects.find(
          (object) => object.localId === expansionAttendant && object.mapNum === 13,
        )
        expect(attendant?.visible).toBe(true)
      } finally {
        await game.close()
      }
    },
  )

  it("has Trick House puzzle 8 ready once puzzle 7 is done", { timeout: 180_000 }, async () => {
    const game = await startInHoenn()
    try {
      // Puzzle 7 finished: level 7, back from the corridor (state 5). Without a League win Emerald
      // says the next puzzle is still being made (state 3); Wayfarer has it ready (state 0).
      await game.story.setVar("hoennTrickHouseLevel", 7)
      await game.story.setVar("hoennTrickHouseEntranceState", 5)
      await game.player.warp("trick-house-entrance", 6, 6, "up")
      await game.wait.forReady()
      expect(await game.story.var("hoennTrickHouseEntranceState")).toBe(0)
    } finally {
      await game.close()
    }
  })
})
