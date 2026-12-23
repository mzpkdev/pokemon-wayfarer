import { describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type GameMap } from "../harness/game-session/catalog"

// .product/specs/wayfarer-regional-start-choice.md#origin-neutral-townsfolk: people met along the way
// don't guess where the player started. A Hoenn start is one their old Johto lines got wrong.

type Facing = "up" | "left" | "right"

/** Presses A through the open message, collecting its pages until it closes. */
const readAll = async (game: GameSession): Promise<string> => {
  let seen = ""
  for (let press = 0; press < 16; press++) {
    const state = await game.state.read()
    if (state.dialogueOpen && !seen.endsWith(state.dialogue.fullText))
      seen += `${state.dialogue.fullText}\n`
    if (press > 0 && state.ready) break
    await game.controls.press("a", { holdFrames: 2, releaseFrames: 2 })
    await game.wait.frames(30)
  }
  return seen
}

const talkTo = async (game: GameSession, map: GameMap, x: number, y: number, facing: Facing) => {
  await game.wait.forReady()
  await game.player.warp(map, x, y, facing)
  await game.wait.forReady()
  return readAll(game)
}

describe("Wayfarer: origin-neutral townsfolk", () => {
  it(
    "has Kanto and Johto townsfolk talk to a Hoenn starter without guessing an origin",
    { timeout: 300_000 },
    async () => {
      const game = await GameSession.launch()
      try {
        await game.arrange({
          checkpoint: "hoenn-before-rescue",
          player: { facing: "up", position: { map: "route-103", x: 10, y: 4 } },
          determinism: { textSpeed: "instant" },
        })
        const fisher = await talkTo(game, "vermilion-port-outside", 21, 6, "right")
        expect(fisher).toContain("from all over")
        expect(fisher).not.toContain("came from JOHTO")
        const guard = await talkTo(game, "saffron-route5-gate", 5, 6, "left")
        expect(guard).toContain("heart of KANTO")
        const officer = await talkTo(game, "ecruteak-route38-gate", 6, 4, "up")
        expect(officer).toContain("ECRUTEAK")
        expect(officer).not.toContain("NEW BARK")
      } finally {
        await game.close()
      }
    },
  )
})
