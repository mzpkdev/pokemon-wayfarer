import { describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type GameMap, type StoryFlag } from "../harness/game-session/catalog"

// .product/specs/ss-ferries.md#hoenn-ferry-talk: the S.S. Tidal sails from the start, so the Hoenn
// signs and people who talked about it being built say it's running, with no League win.

const startInHoenn = async (
  flags: Partial<Record<StoryFlag, boolean>> = {},
): Promise<GameSession> => {
  const game = await GameSession.launch()
  await game.arrange({
    checkpoint: "hoenn-before-rescue",
    player: { facing: "up", position: { map: "route-103", x: 10, y: 4 } },
    story: { flags },
    determinism: { textSpeed: "instant" },
  })
  return game
}

/** Presses A through the open message until `fragment` shows; returns false if it closes first. */
const pageUntil = async (game: GameSession, fragment: string): Promise<boolean> => {
  for (let page = 0; page < 12; page++) {
    const state = await game.state.read()
    if (state.dialogue.fullText.includes(fragment)) return true
    if (!state.dialogueOpen && page > 0) return false
    await game.controls.press("a", { holdFrames: 2, releaseFrames: 2 })
    await game.wait.frames(30)
  }
  return false
}

/** Stands below the sign or person at (x, y - 1), faces up and talks, trying again if they wander. */
const readAbove = async (
  game: GameSession,
  map: GameMap,
  x: number,
  y: number,
  fragment: string,
): Promise<void> => {
  for (let attempt = 0; attempt < 5; attempt++) {
    await game.wait.forReady()
    await game.player.warp(map, x, y, "up")
    await game.wait.forReady()
    const said = await pageUntil(game, fragment)
    for (let press = 0; press < 12 && !(await game.state.read()).ready; press++) {
      await game.controls.press("a", { holdFrames: 2, releaseFrames: 2 })
      await game.wait.frames(30)
    }
    if (said) return
  }
  throw new Error(`${map} (${x}, ${y - 1}) never said ${JSON.stringify(fragment)}`)
}

describe("Wayfarer Hoenn: talk about the S.S. Tidal", () => {
  it(
    "has the signs and people say the ferry is running before any League win",
    { timeout: 300_000 },
    async () => {
      const game = await startInHoenn()
      try {
        await readAbove(game, "slateport-city", 24, 13, "delightful cruise")
        await readAbove(game, "slateport-city", 23, 39, "Boarding of the")
        await readAbove(game, "lilycove-city", 6, 31, "delightful cruise")
        await readAbove(game, "lilycove-city-harbor", 3, 14, "finally in")
        await readAbove(game, "slateport-oceanic-museum-2f", 3, 8, "ship built")
      } finally {
        await game.close()
      }
    },
  )

  it(
    "has Dock say the ferry is ready once the Devon Goods are delivered",
    { timeout: 180_000 },
    async () => {
      // Until then he keeps his Devon Goods lines, League win or not.
      const game = await startInHoenn({ hoennDeliveredDevonGoods: true })
      try {
        await readAbove(game, "slateport-sterns-shipyard-1f", 5, 6, "finally ready")
      } finally {
        await game.close()
      }
    },
  )
})
