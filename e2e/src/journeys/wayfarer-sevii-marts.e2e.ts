import { expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"

// Sevii marts follow Trainer Rating tiers (.product/specs/global-tr-pokemarts.md#sevii-island-profiles):
// on a new save the first item on each clerk's list is a Poké Ball, where the old fixed lists
// opened with Ultra Balls.
const marts = [
  "sevii-three-island-mart",
  "sevii-four-island-mart",
  "sevii-six-island-mart",
  "sevii-seven-island-mart",
] as const

for (const map of marts)
  it(`sells a Poké Ball, not an Ultra Ball, first at ${map} on a new save`, async () => {
    const game = await GameSession.launch()
    try {
      await game.arrange({
        checkpoint: "new-bark-after-intro",
        player: { facing: "left", position: { map, x: 3, y: 3 } },
        determinism: { textSpeed: "instant" },
      })
      const before = await game.state.read()
      const ultraBalls = await game.inventory.count("ultraBall")
      expect(before.money).toBeGreaterThanOrEqual(1200)
      expect(await game.inventory.contains("pokeBall")).toBe(false)
      await game.player.interact()
      // Buy is the first clerk choice and the first listed item is the one bought.
      for (let step = 0; step < 10; step++) {
        await game.wait.frames(30)
        await game.controls.press("a")
        if (await game.inventory.contains("pokeBall")) break
      }
      expect(await game.inventory.contains("pokeBall")).toBe(true)
      expect(await game.inventory.count("ultraBall")).toBe(ultraBalls)
      await game.controls.press("a")
      await game.wait.until((state) => state.money < before.money, "Mart purchase charged", 300)
    } finally {
      await game.close()
    }
  })
