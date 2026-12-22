import { expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"

// Sevii marts and the Trainer Tower lobby clerk follow Trainer Rating tiers
// (.product/specs/global-tr-pokemarts.md#sevii-island-profiles): on a new save the first item on
// each clerk's list is a Poké Ball, where the old fixed lists opened with Ultra Balls.
const marts = [
  { map: "sevii-three-island-mart", x: 3, y: 3, facing: "left" },
  { map: "sevii-four-island-mart", x: 3, y: 3, facing: "left" },
  { map: "sevii-six-island-mart", x: 3, y: 3, facing: "left" },
  { map: "sevii-seven-island-mart", x: 3, y: 3, facing: "left" },
  { map: "sevii-trainer-tower-lobby", x: 14, y: 11, facing: "up" },
] as const

for (const { map, x, y, facing } of marts)
  it(`sells a Poké Ball, not an Ultra Ball, first at ${map} on a new save`, async () => {
    const game = await GameSession.launch()
    try {
      await game.arrange({
        checkpoint: "new-bark-after-intro",
        player: { facing, position: { map, x, y } },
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
