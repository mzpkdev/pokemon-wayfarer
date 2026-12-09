import * as fs from "node:fs/promises"
import * as path from "node:path"
import { describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { playThroughNewGameIntro, type StartingOrigin } from "../playbooks/new-game-intro"

const origins: StartingOrigin[] = ["johto", "kanto", "hoenn"]

const expectFreshState = async (game: GameSession): Promise<void> => {
  // The DexNav is in the Start menu from the start; nothing else is running.
  expect(await game.story.flag("dexnavGet")).toBe(true)
  expect(await game.story.flag("dexnavSearching")).toBe(false)
  expect(await game.story.flag("dexnavDetectorMode")).toBe(false)
  expect(await game.story.flag("dowsingActive")).toBe(false)
  expect(await game.story.var("dexnavSpecies")).toBe(0)
  expect(await game.story.var("dexnavStepCounter")).toBe(0)
}

describe.sequential("Wayfarer DexNav and Dowsing Machine state", () => {
  for (const origin of origins) {
    it(`starts a ${origin} game with the DexNav on and the dowsing and search flags clear`, async () => {
      const game = await GameSession.launch()
      try {
        await playThroughNewGameIntro(game, origin)
        await game.wait.forReady()
        await expectFreshState(game)
        await game.saveAndReload()
        await game.wait.forReady()
        await expectFreshState(game)
        const directory = process.env.SKYEMU_CAPTURE_DIR
        if (directory && origin === "johto") {
          await game.controls.press("start")
          await game.wait.until((state) => state.ui.mode === "pause-menu", "open pause menu")
          await game.wait.frames(30)
          await fs.mkdir(directory, { recursive: true })
          await fs.writeFile(path.join(directory, "dexnav-start-menu.png"), await game.screenshot())
        }
      } finally {
        await game.close()
      }
    })
  }
})
