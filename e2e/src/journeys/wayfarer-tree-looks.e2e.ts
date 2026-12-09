import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// .product/specs/regional-tree-looks.md: Kanto's berry spots are ground under Emerald's plants, seen
// from their own map, across a border and after a reload; an Apricorn tree is its coloured Apricorn,
// gone once picked and back at the daily reset; a berry used on an empty spot is kept.

const MAP_OFFSET = 7
const SPRITE_SIZE = 0x44
const KANTO_PATCH_GROUND = 198
const ROUTE_1_TREE = { x: 15, y: 3 }
const APRICORN_FRAME_BLACK = 6

describe.sequential("Wayfarer tree looks", () => {
  let game: GameSession
  let client: RunningSkyEmu["client"]
  let symbols: Awaited<ReturnType<typeof readSkyEmuSymbols>>

  beforeAll(async () => {
    game = await GameSession.launch()
    client = (game as unknown as { running: RunningSkyEmu }).running.client
    symbols = await readSkyEmuSymbols(requireSymbolsPath())
    return () => game.close()
  })

  // The metatile at buffer coordinates of the loaded map grid (gBackupMapLayout).
  const metatileAt = async (x: number, y: number): Promise<number> => {
    const layout = await client.readBytes(symbols.address("gBackupMapLayout"), 12)
    const view = new DataView(layout.buffer, layout.byteOffset, layout.byteLength)
    const width = view.getInt32(0, true)
    const block = await client.readBytes(view.getUint32(8, true) + (y * width + x) * 2, 2)
    return (block[0]! | (block[1]! << 8)) & 0x3ff
  }

  // Visible sprites drawing from a picture table, with their anim numbers.
  const spritesUsing = async (images: Set<number>) => {
    const found: { anim: number; invisible: boolean }[] = []
    for (let index = 0; index < 64; index++) {
      const sprite = await client.readBytes(symbols.address("gSprites") + index * SPRITE_SIZE, SPRITE_SIZE)
      if ((sprite[0x3e]! & 1) === 0) continue
      const view = new DataView(sprite.buffer, sprite.byteOffset, sprite.byteLength)
      if (images.has(view.getUint32(0x0c, true)))
        found.push({ anim: sprite[0x2a]!, invisible: (sprite[0x3e]! & 4) !== 0 })
    }
    return found
  }

  const emeraldBerryPictures = async (): Promise<Set<number>> => {
    const bytes = await client.readBytes(symbols.address("gBerryTreeSoilPicTablePointers"), 68 * 4)
    const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength)
    return new Set(Array.from({ length: 68 }, (_, i) => view.getUint32(i * 4, true)))
  }

  const nextDay = async () => {
    const days = await game.story.var("days")
    await game.clock.advanceDays(1)
    for (let frame = 0; (await game.story.var("days")) === days; frame += 60) {
      if (frame > 1_200) throw new Error("The next day did not start")
      await game.wait.frames(60)
    }
    await game.wait.frames(10)
  }

  const finishScript = async () => {
    for (let attempt = 0; attempt < 40; attempt++) {
      const state = await game.state.read()
      if (state.ready && !state.dialogueOpen) return
      await game.wait.frames(state.dialogueOpen ? 30 : 12)
      await game.controls.press("a")
    }
    throw new Error(`Field script did not return control: ${JSON.stringify(await game.state.read())}`)
  }

  it("Route 1's berry tree is an Emerald plant on ground, from Viridian City and after a reload", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "route-1", x: ROUTE_1_TREE.x, y: ROUTE_1_TREE.y + 2 } },
      determinism: { textSpeed: "instant" },
    })
    await game.wait.frames(60)
    await expect(metatileAt(ROUTE_1_TREE.x + MAP_OFFSET, ROUTE_1_TREE.y + MAP_OFFSET)).resolves.toBe(KANTO_PATCH_GROUND)
    expect((await spritesUsing(await emeraldBerryPictures())).filter((s) => !s.invisible)).not.toHaveLength(0)

    await game.saveAndReload()
    await expect(metatileAt(ROUTE_1_TREE.x + MAP_OFFSET, ROUTE_1_TREE.y + MAP_OFFSET)).resolves.toBe(KANTO_PATCH_GROUND)

    // Viridian City (56x50) loads Route 1 below it, 2 tiles across.
    await game.player.warp("viridian-city", 24, 49, "down")
    await game.wait.frames(60)
    await expect(metatileAt(ROUTE_1_TREE.x + 2 + MAP_OFFSET, ROUTE_1_TREE.y + 50 + MAP_OFFSET)).resolves.toBe(KANTO_PATCH_GROUND)

    // One step down crosses into Route 1 by a camera transition.
    await game.controls.press("down", { holdFrames: 16 })
    await game.wait.frames(60)
    await expect(metatileAt(ROUTE_1_TREE.x + MAP_OFFSET, ROUTE_1_TREE.y + MAP_OFFSET)).resolves.toBe(KANTO_PATCH_GROUND)
  })

  it("Route 30's tree shows its Black Apricorn, hides it once picked, and grows it back", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "route-30", x: 30, y: 5 } },
      determinism: { textSpeed: "instant" },
    })
    await game.wait.frames(60)
    const apricorns = new Set([symbols.address("sPicTable_ApricornTree")])
    const tree = async () => {
      const found = await spritesUsing(apricorns)
      const north = found.find((s) => s.anim === APRICORN_FRAME_BLACK)
      if (!north) throw new Error(`No Black Apricorn sprite: ${JSON.stringify(found)}`)
      return north
    }
    expect((await tree()).invisible).toBe(false)

    await game.player.interact()
    await finishScript()
    await expect(game.inventory.count("blackApricorn")).resolves.toBe(1)
    expect((await tree()).invisible).toBe(true)

    await nextDay()
    expect((await tree()).invisible).toBe(false)
  })

  it("a berry used on an empty Hoenn patch is kept", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "left", position: { map: "route-104", x: 4, y: 22 } },
      bag: { items: { razzBerry: 2 } },
      determinism: { textSpeed: "instant" },
    })
    await game.wait.frames(60)
    // Start menu → BAG → BERRIES pocket → RAZZ BERRY → USE.
    await game.controls.press("start")
    await game.wait.frames(30)
    await game.startMenu.select("bag")
    await game.wait.frames(90)
    for (const [button, frames] of [
      ["right", 30], ["right", 30], ["right", 30], ["right", 30],
      ["a", 30], ["a", 90],
    ] as const) {
      await game.controls.press(button)
      await game.wait.frames(frames)
    }
    // The Bag answers "there's a time and place for everything" (gStringVar4) instead of planting.
    const message = await client.readBytes(symbols.address("gStringVar4"), 128)
    const time = [0xe8, 0xdd, 0xe1, 0xd9] // "time" in the game's charmap
    expect(message.some((_, i) => time.every((byte, k) => message[i + k] === byte))).toBe(true)
    await expect(game.inventory.count("razzBerry")).resolves.toBe(2)
  })
})
