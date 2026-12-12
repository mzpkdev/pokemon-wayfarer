import { beforeEach, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Wayfarer retires the HNS leader cameos. Each save below is one HNS would have shown a cameo on, or one whose
// Dojo seat a cameo already opened: the cameo's tile stays empty, and Brock's trade no longer waits for his seat.
const diglettBrock = { x: 2, y: 3 }
const cafeJasmine = { x: 5, y: 4 }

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

// Answers every prompt with B (NO on a yes/no) until the field is released, and returns the lines shown.
const declineAll = async (game: GameSession): Promise<string[]> => {
  const said: string[] = []
  for (let attempt = 0; attempt < 240; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.fullText && said.at(-1) !== state.dialogue.fullText) said.push(state.dialogue.fullText)
    if (state.ready && !state.scriptActive && !state.dialogueOpen && !state.controlsLocked) return said
    if (state.dialogueOpen || state.scriptActive || state.controlsLocked)
      await game.controls.press("b", { holdFrames: 2, releaseFrames: 2 })
    else await game.wait.frames(6)
  }
  throw new Error(`The talk did not release the field: ${JSON.stringify(await game.state.read())}`)
}

describe.sequential("Wayfarer retired leader cameos", () => {
  let game: GameSession

  beforeEach(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("leaves Brock's Diglett's Cave tile empty, whether or not his cameo was met", async () => {
    for (const met of [false, true]) {
      await game.arrange({
        checkpoint: "new-bark-after-intro",
        player: { position: { map: "digletts-cave-entrance-north", x: 2, y: 5 }, facing: "up" },
        // Unmet: the cameo's flag is clear, as HNS clears it at the badge. Met: the cameo is gone and the seat open.
        story: { flags: { badge1: true, defeatedPewterGym: true, hideDiglettBrock: met, hideDojoBrock: !met } },
        determinism: { textSpeed: "instant" },
      })
      // The tile is also the Diglett's Cave haunt's standing tile: day 2 at 1 badge leaves the haunt closed, so
      // nothing may stand there.
      await game.dailySlots.pin({ day: 2, worldProgress: 10 })
      await game.player.warp("digletts-cave-entrance-north", 2, 5, "up")
      await game.wait.frames(30)
      expect(await visibleObjects(game)).not.toContainEqual(diglettBrock)
    }
  })

  it("never shows Jasmine in the Olivine Cafe after her badge and Vermilion", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "olivine-cafe", x: 5, y: 5 }, facing: "up" },
      story: {
        flags: { badge6: true, visitedVermilionCity: true, hideCafeJasmine: true, hideDojoJasmine: true },
      },
      determinism: { textSpeed: "instant" },
    })
    expect(await game.story.flag("hideCafeJasmine")).toBe(true)
    expect(await visibleObjects(game)).not.toContainEqual(cafeJasmine)
  })

  it("offers Brock's trade after his badge on a save that never met his cameo", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      // Brock stands at (6, 5). His seat was never opened: FLAG_HIDE_DOJO_BROCK is still set.
      player: { facing: "up", position: { map: "pewter-gym", x: 6, y: 6 } },
      story: {
        flags: { disableTrainers: true, badge1: true, defeatedPewterGym: true, hideDojoBrock: true },
      },
      determinism: { textSpeed: "instant" },
    })

    await game.player.interact()
    const said = (await declineAll(game)).join("\n")
    expect(said).toContain("little BONSLY")
    expect(await game.story.flag("pewterGymTradeCompleted")).toBe(false)
    expect(await game.story.flag("hideDojoBrock")).toBe(true)
  })
})
