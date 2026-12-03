import { beforeEach, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Jasmine's cameo in the Olivine Cafe (local id 4, at 5,4) stands for the
// representative Johto leader: each cameo map checks its own leader the same way.
const jasmine = { x: 5, y: 4 }

const visibleObjects = async (game: GameSession) => {
  const symbols = await readSkyEmuSymbols(requireSymbolsPath())
  const client = (game as unknown as { running: RunningSkyEmu }).running.client
  const objects = []
  for (let index = 0; index < 16; index++) {
    const bytes = await client.readBytes(symbols.address("gObjectEvents") + index * 0x24, 0x24)
    if (!(bytes[0]! & 1)) continue
    const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength)
    objects.push({ x: view.getInt16(0x10, true) - 7, y: view.getInt16(0x12, true) - 7 })
  }
  return objects
}

const settle = async (game: GameSession): Promise<void> => {
  for (let attempt = 0; attempt < 120; attempt++) {
    const state = await game.state.read()
    if (state.ready && !state.scriptActive) return
    if (state.dialogueOpen || state.scriptActive || state.controlsLocked) await game.controls.press("a")
    else await game.wait.frames(12)
  }
  throw new Error(`Jasmine's cameo did not settle: ${JSON.stringify(await game.state.read())}`)
}

const arrangeCafe = (game: GameSession, visitedVermilionCity: boolean) =>
  game.arrange({
    checkpoint: "new-bark-after-intro",
    player: { position: { map: "olivine-cafe", x: 5, y: 5 }, facing: "up" },
    story: {
      flags: {
        badge6: true,
        visitedVermilionCity,
        hideCafeJasmine: true,
        hideDojoJasmine: true,
      },
    },
    determinism: { textSpeed: "instant" },
  })

describe.sequential("Johto leader cameos", () => {
  let game: GameSession

  beforeEach(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("keeps Jasmine at Olivine Gym until the player has reached Kanto", async () => {
    await arrangeCafe(game, false)

    expect(await game.story.flag("hideCafeJasmine")).toBe(true)
    expect(await visibleObjects(game)).not.toContainEqual(jasmine)
  })

  it("shows Jasmine in the cafe after her badge and Vermilion, and sends her to the Dojo", async () => {
    await arrangeCafe(game, true)

    expect(await game.story.flag("hideCafeJasmine")).toBe(false)
    expect(await visibleObjects(game)).toContainEqual(jasmine)

    await game.player.interact()
    await game.dialogue.waitForOpen()
    await settle(game)

    expect(await game.story.flag("hideCafeJasmine")).toBe(true)
    expect(await game.story.flag("hideDojoJasmine")).toBe(false)

    await game.player.warp("olivine-cafe", 5, 5, "up")
    expect(await game.story.flag("hideCafeJasmine")).toBe(true)
    expect(await visibleObjects(game)).not.toContainEqual(jasmine)
  })
})
