import { mkdir, writeFile } from "node:fs/promises"

import { afterAll, beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// TV news (.product/specs/televisions.md#a-broadcast): a new save's TVs report the day's swarm in their
// own region only, with no League clear and no Mauville visit. One TV per metatile the games draw.
// SWARM_SHOTS=<dir> also keeps a screenshot of each screen before and after watching.
const seed = 0x51ab1e5
const firstDay = 22_000
// Shortly before a day with the Lilycove sale and none the day before, under this seed.
const firstSaleSearchDay = 22_024
const greeting = "It's time for POKéMON NEWS!"
const swarmLine = /[A-Z0-9][A-Z0-9 .'é-]*: [^!:]+ are swarming today!/g
const swarms = (said: string): string[] => said.match(swarmLine) ?? []
const tvs = [
  { map: "players-house-1f", x: 5, y: 2, region: "JOHTO" },
  { map: "olivine-house-3", x: 2, y: 2, region: "JOHTO" },
  { map: "goldenrod-name-raters-house", x: 2, y: 2, region: "JOHTO" },
  { map: "route-12-house", x: 2, y: 2, region: "KANTO" },
  { map: "reds-house-1f", x: 4, y: 2, region: "KANTO" },
  { map: "brendans-house-1f", x: 4, y: 5, region: "HOENN" },
  { map: "petalburg-wallys-house", x: 2, y: 2, region: "HOENN" },
] as const

const shot = async (game: GameSession, name: string): Promise<void> => {
  const directory = process.env.SWARM_SHOTS
  if (!directory) return
  await mkdir(directory, { recursive: true })
  await writeFile(`${directory}/${name}.png`, await game.screenshot())
}

// Watches the TV the player faces to the end and returns its messages in order.
const watch = async (game: GameSession, name?: string): Promise<string[]> => {
  const said: string[] = []
  let sequence = (await game.state.read()).dialogue.sequence
  let shown = false
  await game.player.interact()
  for (let attempt = 0; attempt < 400; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.sequence > sequence) {
      sequence = state.dialogue.sequence
      said.push(state.dialogue.fullText)
    }
    if (said.length > 0 && state.ready && !state.scriptActive) return said
    if (name && !shown && said.at(-1)?.includes("swarming")) {
      shown = true
      await shot(game, `${name}-news`)
    }
    // Only while the script runs: a spare press after the last message would switch the TV on again.
    if (state.scriptActive) await game.controls.press("a")
    await game.wait.frames(20)
  }
  throw new Error(`the TV never finished: ${JSON.stringify(said)}`)
}

const bulletin = (said: string[]): string =>
  said.join("\n").replace(/\s+/g, " ").replaceAll("’", "'")

describe.sequential("Wayfarer TV news and daily swarms", () => {
  let game: GameSession
  let swarmDay = 0
  let johtoSwarm = ""
  // Each region's swarm lines as its first TV showed them on the swarm day.
  const regionNews = new Map<string, string[]>()

  beforeAll(async () => {
    game = await GameSession.launch()
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: {
        facing: "up",
        position: { map: "players-house-1f", x: 5, y: 2 },
      },
      determinism: { rngSeed: 1, textSpeed: "instant" },
    })
  })
  afterAll(async () => {
    await game?.close()
  })

  it("reports Johto's swarm at home in New Bark on a new save, and no other region's", async () => {
    for (let day = firstDay; day < firstDay + 30; day++) {
      await game.dailySlots.pin({ day, seed })
      await game.player.warp("players-house-1f", 5, 2, "up")
      await game.wait.forReady()
      const said = bulletin(await watch(game))
      expect(said).toContain(greeting)
      expect(swarms(said).length).toBeLessThanOrEqual(1)
      // The line names the place alone: the news is only ever about its own region.
      expect(said).not.toMatch(/, (KANTO|JOHTO|HOENN|the SEVII ISLANDS|ALOLA|SINJOH):/)
      const [swarm] = swarms(said)
      if (swarm) {
        johtoSwarm = swarm
        regionNews.set("JOHTO", [swarm])
        swarmDay = day
        return
      }
      expect(said).toContain("No swarms have been reported today.")
    }
    throw new Error("Johto had no swarm in 30 days")
  })

  for (const tv of tvs)
    it(`shows only ${tv.region}'s swarm on the TV in ${tv.map}, and it can be watched again`, async () => {
      await game.dailySlots.pin({ day: swarmDay, seed })
      await game.player.warp(tv.map, tv.x, tv.y, "up")
      await game.wait.forReady()
      await shot(game, `${tv.map}-before`)
      const first = bulletin(await watch(game, tv.map))
      await shot(game, `${tv.map}-after`)
      expect(first).toContain(greeting)
      expect(swarms(first).length).toBeLessThanOrEqual(1)
      if (tv.region !== "JOHTO") expect(first).not.toContain(johtoSwarm)
      const seen = regionNews.get(tv.region)
      if (seen) expect(swarms(first)).toEqual(seen)
      else regionNews.set(tv.region, swarms(first))
      expect(bulletin(await watch(game))).toBe(first)
    })

  // News events (.product/specs/news-events.md): no TV is watched before the sale is found open.
  it("opens the Lilycove clear-out sale on its day by itself, and only Hoenn's TVs announce it", async () => {
    const saleWoman = 3
    const saleIsOn = async (day: number): Promise<boolean> => {
      await game.dailySlots.pin({ day, seed })
      await game.player.warp("lilycove-department-store-rooftop", 6, 4, "up")
      await game.wait.forReady()
      const { objects } = await game.state.read()
      return objects.some((object) => object.localId === saleWoman && object.visible)
    }
    let saleDay = firstSaleSearchDay
    while (!(await saleIsOn(saleDay))) {
      saleDay++
      if (saleDay === firstSaleSearchDay + 60) throw new Error("no sale in 60 days")
    }
    await shot(game, "lilycove-sale")

    const news = async (day: number, tv: (typeof tvs)[number]): Promise<string> => {
      await game.dailySlots.pin({ day, seed })
      await game.player.warp(tv.map, tv.x, tv.y, "up")
      await game.wait.forReady()
      return bulletin(await watch(game))
    }
    const hoenn = (day: number) => news(day, tvs[5])
    const today = await hoenn(saleDay)
    expect(today).toContain("In other news")
    expect(today).toContain("clear-out sale has finally arrived!")
    expect(await hoenn(saleDay - 1)).toContain("clear-out sale will be in just this many days: 1!")
    // Johto's TV may add its own world story (tv-world-news.md), but never Hoenn's sale.
    const johto = await news(saleDay, tvs[0])
    expect(johto).not.toContain("clear-out sale")
  })

  // Gabby and Ty film only in Hoenn; their programme airs on any TV, once, after the news.
  it("airs Gabby and Ty's programme after the news on a TV in Johto, and names their route", async () => {
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    const client = (game as unknown as { running: RunningSkyEmu }).running.client
    const word = async (name: string): Promise<number> => {
      const bytes = await client.readBytes(symbols.address(name), 4)
      return new DataView(bytes.buffer, bytes.byteOffset, 4).getUint32(0, true)
    }
    await game.dailySlots.pin({ day: swarmDay, seed })
    await game.player.warp("goldenrod-name-raters-house", 2, 2, "up")
    await game.wait.forReady()
    // struct GabbyAndTyData: PIKACHU and BULBASAUR, POUND, no quote, ROUTE 118, the first battle, on the air.
    const interview = new Uint8Array([25, 0, 1, 0, 1, 0, 0xff, 0xff, 33, 1, 1 << 4, 0])
    await client.writeBytes(
      (await word("gSaveBlock1Ptr")) + (await word("gE2EGabbyAndTyOffset")),
      interview,
    )
    const first = bulletin(await watch(game))
    expect(first).toContain(greeting)
    expect(johtoSwarm).not.toBe("")
    expect(first.indexOf("IN SEARCH OF TRAINERS")).toBeGreaterThan(first.indexOf(johtoSwarm))
    expect(first).toContain("near ROUTE 118.")
    const second = bulletin(await watch(game))
    expect(second).toContain(greeting)
    expect(second).not.toContain("IN SEARCH OF TRAINERS")
  })
})
