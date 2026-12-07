import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// .product/specs/hoenn-berry-trees.md: a berry tree on Hoenn's soft soil draws Emerald's whole
// plant; a tree on a fruit-tree map tile (Kanto) keeps HnS's fruit drawn over the tile.

const BERRY_COUNT = 72
const SPRITE_SIZE = 0x44

describe.sequential("Wayfarer Hoenn berry trees", () => {
  let game: GameSession
  let client: RunningSkyEmu["client"]
  let symbols: Awaited<ReturnType<typeof readSkyEmuSymbols>>

  beforeAll(async () => {
    game = await GameSession.launch()
    client = (game as unknown as { running: RunningSkyEmu }).running.client
    symbols = await readSkyEmuSymbols(requireSymbolsPath())
    return () => game.close()
  })

  const pointers = async (symbol: string): Promise<Set<number>> => {
    const bytes = await client.readBytes(symbols.address(symbol), BERRY_COUNT * 4)
    const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength)
    return new Set(Array.from({ length: BERRY_COUNT }, (_, i) => view.getUint32(i * 4, true)))
  }

  // Counts visible sprites drawing from each berry tree picture set.
  const berryTreeSprites = async () => {
    const soil = await pointers("gBerryTreeSoilPicTablePointers")
    const tile = await pointers("gBerryTreePicTablePointers")
    let onSoil = 0
    let onTile = 0
    for (let index = 0; index < 64; index++) {
      const sprite = await client.readBytes(symbols.address("gSprites") + index * SPRITE_SIZE, SPRITE_SIZE)
      if ((sprite[0x3e]! & 5) !== 1) continue // in use and not invisible
      const images = new DataView(sprite.buffer, sprite.byteOffset, sprite.byteLength).getUint32(0x0c, true)
      if (soil.has(images)) onSoil++
      else if (tile.has(images)) onTile++
    }
    return { onSoil, onTile }
  }

  it("Route 104's soil trees are whole Emerald plants", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "left", position: { map: "route-104", x: 5, y: 23 } },
      determinism: { textSpeed: "instant" },
    })
    await game.wait.frames(90)
    const counts = await berryTreeSprites()
    expect(counts.onSoil).toBeGreaterThan(0)
    expect(counts.onTile).toBe(0)
  })

  it("Route 1's tree keeps HnS's fruit over its tree tile", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "route-1", x: 15, y: 4 } },
      determinism: { textSpeed: "instant" },
    })
    await game.wait.frames(90)
    const counts = await berryTreeSprites()
    expect(counts.onTile).toBeGreaterThan(0)
    expect(counts.onSoil).toBe(0)
  })
})
