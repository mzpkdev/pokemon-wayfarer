import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"

// .product/specs/johto-apricorns.md: Johto's trees bear one Apricorn a day, and Kurt turns
// each Apricorn into the ball of its colour.

const pressUntilText = async (game: GameSession, expected: string): Promise<string> => {
  for (let attempt = 0; attempt < 30; attempt++) {
    const text = await game.dialogue.text()
    if (text.includes(expected)) return text
    await game.wait.frames(30)
    await game.controls.press("a")
    await game.wait.frames(8)
  }
  throw new Error(
    `Dialogue did not reach ${JSON.stringify(expected)}: ${JSON.stringify(await game.state.read())}`,
  )
}

const finishScript = async (game: GameSession): Promise<void> => {
  for (let attempt = 0; attempt < 40; attempt++) {
    const state = await game.state.read()
    if (state.ready && !state.dialogueOpen) return
    await game.wait.frames(state.dialogueOpen ? 30 : 12)
    await game.controls.press("a")
  }
  throw new Error(
    `Field script did not return control to the player: ${JSON.stringify(await game.state.read())}`,
  )
}

describe.sequential("Wayfarer Johto Apricorns", () => {
  let game: GameSession

  beforeAll(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("a Route 30 tree bears one Black Apricorn a day", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "route-30", x: 30, y: 5 } },
      determinism: { textSpeed: "instant" },
    })

    await game.player.interact()
    await game.dialogue.waitForOpen()
    await pressUntilText(game, "1 BLACK APRICORN")
    await finishScript(game)
    await expect(game.inventory.count("blackApricorn")).resolves.toBe(1)

    await game.player.interact()
    await game.dialogue.waitForOpen()
    await pressUntilText(game, "There are no APRICORNS")
    await finishScript(game)
    await expect(game.inventory.count("blackApricorn")).resolves.toBe(1)

    const days = await game.story.var("days")
    await game.clock.advanceDays(1)
    for (let frame = 0; (await game.story.var("days")) === days; frame += 60) {
      if (frame > 1_200) throw new Error("The next day did not start")
      await game.wait.frames(60)
    }

    await game.player.interact()
    await game.dialogue.waitForOpen()
    await pressUntilText(game, "1 BLACK APRICORN")
    await finishScript(game)
    await expect(game.inventory.count("blackApricorn")).resolves.toBe(2)
  })

  it("Kurt turns a Pink Apricorn into a Love Ball", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "azalea-kurts-house", x: 15, y: 4 } },
      story: {
        flags: { hideKurtBeforeWell: true, hideKurtAtBench: false },
        vars: { slowpokeWellState: 4 },
      },
      bag: { items: { pinkApricorn: 1 } },
      determinism: { textSpeed: "instant" },
    })

    await game.player.interact()
    await game.dialogue.waitForOpen()
    await pressUntilText(game, "APRICORNS for me?")
    // Into the shop: Love Ball is first, one of it, and yes to the price.
    await finishScript(game)
    await expect(game.inventory.count("loveBall")).resolves.toBe(1)
    await expect(game.inventory.count("pinkApricorn")).resolves.toBe(0)
  })
})
