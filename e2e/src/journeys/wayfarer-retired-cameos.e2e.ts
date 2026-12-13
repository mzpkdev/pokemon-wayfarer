import { beforeEach, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Wayfarer retires the HNS leader cameos and the Dojo rematch room's seats. Each save below is one HNS would have
// shown a cameo or a seat on: the tiles stay empty, and Brock's trade no longer waits for his seat.
const diglettBrock = { x: 2, y: 3 }
const cafeJasmine = { x: 5, y: 4 }
const fountainErika = { x: 11, y: 21 }
const RETIRED_OBJECT_FLAG = 0x407f // FLAG_WAYFARER_RETIRED_OBJECT
const HIDE_FOUNTAIN_ERIKA = 0x0c1

// Turns the current map's saved template at a tile back to an old save's: its HNS hide flag in place of the
// retired flag. The templates sit in SaveBlock1; each is 0x18 bytes, x and y at 4 and 6, the flag at 0x14.
const restoreOldTemplateFlag = async (
  game: GameSession,
  tile: { x: number; y: number },
  flag: number,
) => {
  const symbols = await readSkyEmuSymbols(requireSymbolsPath())
  const client = (game as unknown as { running: RunningSkyEmu }).running.client
  const saveBlock = new DataView(
    (await client.readBytes(symbols.address("gSaveBlock1Ptr"), 4)).buffer,
  ).getUint32(0, true)
  const span = 0x4000
  const bytes = await client.readBytes(saveBlock, span)
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength)
  for (let offset = 0; offset + 0x18 <= span; offset += 4) {
    if (view.getInt16(offset + 4, true) !== tile.x || view.getInt16(offset + 6, true) !== tile.y)
      continue
    if (view.getUint16(offset + 0x14, true) !== RETIRED_OBJECT_FLAG) continue
    await client.writeBytes(saveBlock + offset + 0x14, new Uint8Array([flag & 0xff, flag >> 8]))
    return
  }
  throw new Error(`no retired template at (${tile.x}, ${tile.y})`)
}

const step = async (game: GameSession, direction: "left" | "right") => {
  await game.controls.press(direction, { holdFrames: 16, releaseFrames: 2 })
  await game.wait.forReady()
  await game.wait.frames(10)
}
// The Dojo back room's seats (Brock, Jasmine, Blue), its nurse, and the Battle Point clerk that stays.
const dojoBrock = { x: 41, y: 24 }
const dojoJasmine = { x: 20, y: 33 }
const dojoBlue = { x: 18, y: 20 }
const dojoNurse = { x: 22, y: 5 }
const dojoPowerClerk = { x: 20, y: 5 }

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
    if (state.dialogue.fullText && said.at(-1) !== state.dialogue.fullText)
      said.push(state.dialogue.fullText)
    if (state.ready && !state.scriptActive && !state.dialogueOpen && !state.controlsLocked)
      return said
    if (state.dialogueOpen || state.scriptActive || state.controlsLocked)
      await game.controls.press("b", { holdFrames: 2, releaseFrames: 2 })
    else await game.wait.frames(6)
  }
  throw new Error(`The talk did not release the field: ${JSON.stringify(await game.state.read())}`)
}

// Answers YES until the pick screen opens, picks the first party POKéMON (the party button, the slot, then SELECT),
// then presses A to the end of the talk, answering NO to the day's rematch offer; returns the lines shown after the
// pick.
const pickFirstPartyMon = async (game: GameSession): Promise<string[]> => {
  for (let attempt = 0; attempt < 300 && !(await game.state.read()).storage.open; attempt++) {
    await game.wait.frames(20)
    await game.controls.press("a")
  }
  await game.storage.waitForReady()
  for (let row = 0; row < 5; row++) {
    await game.controls.press("down")
    await game.wait.frames(30)
  }
  await game.controls.press("a")
  await game.wait.until(
    (state) => state.storage.ready && state.storage.cursor.area === 1,
    "the party on the selection screen",
  )
  await game.wait.frames(30)
  await game.controls.press("a")
  await game.wait.until((state) => state.storage.ui === "mon-menu", "the picked POKéMON's menu")
  await game.wait.frames(60)
  await game.controls.press("a")
  await game.storage.waitForClosed()
  const said: string[] = []
  for (let attempt = 0; attempt < 600; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.fullText && said.at(-1) !== state.dialogue.fullText)
      said.push(state.dialogue.fullText)
    if (state.ready && !state.dialogueOpen && !state.scriptActive) return said
    await game.wait.frames(20)
    // The day's rematch offer follows a trade turned down (gym-leader-rematches.md): NO keeps to the talk.
    if (state.choice.kind === "yes-no") {
      await game.controls.press("b")
      continue
    }
    // The field fades back in after the pick screen: a press then would skip the next line unread. After the
    // pick, a box waiting for its button may not report itself open.
    if (state.dialogueOpen || state.dialogue.awaitingButton) await game.controls.press("a")
  }
  throw new Error(`The talk did not release the field: ${JSON.stringify(await game.state.read())}`)
}

describe.sequential("Wayfarer retired leader cameos and Dojo seats", () => {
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
        story: {
          flags: {
            badge1: true,
            defeatedPewterGym: true,
            hideDiglettBrock: met,
            hideDojoBrock: !met,
          },
        },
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
        flags: {
          badge6: true,
          visitedVermilionCity: true,
          hideCafeJasmine: true,
          hideDojoJasmine: true,
        },
      },
      determinism: { textSpeed: "instant" },
    })
    expect(await game.story.flag("hideCafeJasmine")).toBe(true)
    expect(await visibleObjects(game)).not.toContainEqual(cafeJasmine)
  })

  it("continues a save made on Celadon with Erika's cameo standing, and she is gone", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "celadon-city", x: 11, y: 25 }, facing: "up" },
      story: { flags: { hideFountainErika: false } },
      determinism: { textSpeed: "instant" },
    })
    expect(await visibleObjects(game)).not.toContainEqual(fountainErika)

    // An old save: Erika's template holds her HNS flag, which is clear, and a step brings her on screen, so she is
    // live when the game is saved.
    await restoreOldTemplateFlag(game, fountainErika, HIDE_FOUNTAIN_ERIKA)
    await step(game, "right")
    expect(await visibleObjects(game)).toContainEqual(fountainErika)

    await game.saveAndReload()
    await game.wait.frames(30)
    expect(await visibleObjects(game)).not.toContainEqual(fountainErika)
    // Her template took the retired flag too, so walking doesn't bring her back.
    await step(game, "left")
    expect(await visibleObjects(game)).not.toContainEqual(fountainErika)
    expect(await game.story.flag("hideFountainErika")).toBe(false)
  })

  it("shows only the Battle Point shop in the Dojo back room on a save with every seat open", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "fighting-dojo-vip", x: 18, y: 21 }, facing: "up" },
      // Seats an old save opened: Brock's and Jasmine's cameos, and Blue's first Indigo win.
      story: { flags: { hideDojoBrock: false, hideDojoJasmine: false, hideDojoBlue: false } },
      determinism: { textSpeed: "instant" },
    })
    // The haunt is closed on day 2 at 1 badge, so nothing stands at its tile either.
    await game.dailySlots.pin({ day: 2, worldProgress: 10 })
    // Objects only spawn near the camera, so the player stands two tiles below each one checked.
    const near = async (tile: { x: number; y: number }) => {
      await game.player.warp("fighting-dojo-vip", tile.x, tile.y + 2, "up")
      await game.wait.frames(30)
      return visibleObjects(game)
    }
    for (const seat of [dojoBrock, dojoJasmine, dojoBlue])
      expect(await near(seat)).not.toContainEqual(seat)
    const counter = await near(dojoNurse)
    expect(counter).not.toContainEqual(dojoNurse)
    expect(counter).toContainEqual(dojoPowerClerk)
    expect(await game.story.flag("hideDojoBlue")).toBe(false)
  })

  it("offers Brock's trade after his badge on a save that never met his cameo", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      // Brock stands at (6, 5). His seat was never opened: FLAG_HIDE_DOJO_BROCK is still set.
      player: { facing: "up", position: { map: "pewter-gym", x: 6, y: 6 } },
      party: [{ species: "lapras", level: 30, moves: ["surf"] }],
      story: {
        flags: {
          disableTrainers: true,
          badge1: true,
          defeatedPewterGym: true,
          hideDojoBrock: true,
        },
      },
      determinism: { textSpeed: "instant" },
    })

    await game.player.interact()
    const no = await declineAll(game)
    expect(no.join("\n")).toContain("little BONSLY")
    // A NO ends with his farewell, as his other talks after the badge do.
    const declined = no.findIndex((line) => line.includes("WOODY and I will keep training."))
    expect(declined).toBeGreaterThanOrEqual(0)
    expect(no.length).toBeGreaterThan(declined + 1)
    const farewell = no.at(-1)!
    expect(await game.story.flag("pewterGymTradeCompleted")).toBe(false)
    expect(await game.story.flag("hideDojoBrock")).toBe(true)

    // So does a pick of the wrong species, and the offer stays open.
    await game.player.interact()
    const wrong = await pickFirstPartyMon(game)
    expect(wrong.join("\n")).toContain("That’s not what I’m after.")
    expect(wrong.at(-1)).toBe(farewell)
    expect(await game.story.flag("pewterGymTradeCompleted")).toBe(false)
    expect((await game.state.read()).party.map((mon) => mon.species)).toEqual(["lapras"])
  })
})
