import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession, type GameMap, type GameState } from "../harness/game-session"

// #257: give-only givers hide once their item is owned, story givers say it is already owned,
// a full Bag loses nothing, and the FRLG rooftop Eevee and Magikarp salesman are in Kanto.

// The game prints apostrophes as ’, so the expected texts avoid them.
const ALREADY_OWNED = "need another one."
const BAG_FULL = "The BAG is full"

/**
 * Reads a script through until control returns, giving every distinct message. A advances messages and
 * answers a YES/NO with YES; B declines a nickname.
 */
const readScript = async (game: GameSession, description: string): Promise<string> => {
  const messages: string[] = []
  for (let attempt = 0; attempt < 360; attempt++) {
    const state = await game.state.read()
    const text = state.dialogue.fullText
    const shown = state.dialogueOpen || state.dialogue.awaitingButton
    if (shown && text !== "" && text !== messages.at(-1)) messages.push(text)
    if (state.ready && !state.scriptActive && !state.controlsLocked && !state.dialogueOpen)
      return messages.join("\n")
    if (attempt % 3 === 2) await game.controls.press(text.includes("nickname") ? "b" : "a")
    await game.wait.frames(10)
  }
  throw new Error(`${description}: ${JSON.stringify(await game.state.read())}`)
}

const talk = async (game: GameSession, description: string): Promise<string> => {
  await game.player.interact()
  await game.dialogue.waitForOpen()
  return readScript(game, description)
}

const objectAt = (state: GameState, map: GameMap, localId: number) =>
  state.objects.find(
    (object) =>
      object.localId === localId &&
      object.mapGroup === state.map.mapGroup &&
      object.mapNum === state.map.mapNum &&
      state.map.name === map,
  )

describe.sequential("Wayfarer item givers", () => {
  let game: GameSession

  beforeAll(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("hides the Rustboro Cutter once HM Cut is held from elsewhere", async () => {
    const position = { map: "rustboro-cutters-house", x: 7, y: 6 } as const
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position },
      determinism: { textSpeed: "instant" },
    })
    expect(objectAt(await game.state.read(), position.map, 1)?.visible).toBe(true)

    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position },
      bag: { hms: { cut: 1 } },
      determinism: { textSpeed: "instant" },
    })
    expect(objectAt(await game.state.read(), position.map, 1)?.visible ?? false).toBe(false)

    // The Cutter who gave it keeps his after-lines.
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position },
      bag: { hms: { cut: 1 } },
      story: { flags: { hoennReceivedHmCut: true } },
      determinism: { textSpeed: "instant" },
    })
    expect(objectAt(await game.state.read(), position.map, 1)?.visible).toBe(true)
  })

  it("hides the Ice Path HM Waterfall ball once Waterfall is held", async () => {
    const position = { map: "ice-path-1f", x: 41, y: 12 } as const
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position },
      determinism: { textSpeed: "instant" },
    })
    expect(objectAt(await game.state.read(), position.map, 2)?.visible).toBe(true)

    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position },
      bag: { hms: { waterfall: 1 } },
      determinism: { textSpeed: "instant" },
    })
    expect(objectAt(await game.state.read(), position.map, 2)?.visible ?? false).toBe(false)
  })

  it("has Mr. Stone say the Exp. Share is already held and close the favor", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "rustboro-devon-corp-3f", x: 17, y: 6 } },
      story: {
        flags: { hoennDeliveredStevenLetter: true, hoennReceivedExpShare: false },
        vars: { hoennDevonCorp3fState: 1 },
      },
      bag: { items: { expShare: 1 } },
      determinism: { textSpeed: "instant" },
    })
    const transcript = await talk(game, "Mr. Stone's thanks")
    expect(transcript).toContain(ALREADY_OWNED)
    await expect(game.story.flag("hoennReceivedExpShare")).resolves.toBe(true)
    await expect(game.inventory.count("expShare")).resolves.toBe(1)
  })

  it("keeps the Goldenrod Bicycle on offer while the Key Items pocket is full", async () => {
    const position = { map: "goldenrod-bike-shop", x: 4, y: 5 } as const
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position },
      bag: { fullPockets: ["keyItems"] },
      determinism: { textSpeed: "instant" },
    })
    const full = await talk(game, "the bike shop with a full pocket")
    expect(full).toContain(BAG_FULL)
    await expect(game.story.flag("receivedBicycle")).resolves.toBe(false)

    // The same save, one slot freed: he offers again and the Bicycle is given.
    await game.inventory.freeSlot("keyItems")
    await talk(game, "the bike shop with room")
    await expect(game.story.flag("receivedBicycle")).resolves.toBe(true)
    await expect(game.inventory.count("bicycle")).resolves.toBe(1)
  })

  it("gives the Celadon rooftop Eevee once, from the ball on the table", async () => {
    const position = { map: "celadon-apartments-roof-house", x: 7, y: 4 } as const
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "left", position },
      story: { flags: { gotCeladonRoofEevee: false } },
      determinism: { textSpeed: "instant" },
    })
    const before = (await game.state.read()).party.length
    expect(objectAt(await game.state.read(), position.map, 2)?.visible).toBe(true)
    await talk(game, "the rooftop Eevee")
    const after = await game.state.read()
    expect(after.party.length).toBe(before + 1)
    expect(after.party.at(-1)?.species).toBe("eevee")
    await expect(game.story.flag("gotCeladonRoofEevee")).resolves.toBe(true)
    expect(objectAt(after, position.map, 2)?.visible ?? false).toBe(false)
  })

  it("sells one Magikarp for ₽500 at the Route 4 Pokémon Center", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "left", position: { map: "route-4-pokemon-center", x: 2, y: 3 } },
      story: { flags: { boughtRoute4Magikarp: false } },
      determinism: { textSpeed: "instant" },
    })
    const before = await game.state.read()
    expect(before.money).toBeGreaterThanOrEqual(500)
    const sale = await talk(game, "the Magikarp sale")
    expect(sale).toContain("MAGIKARP - for just")
    const after = await game.state.read()
    expect(after.money).toBe(before.money - 500)
    expect(after.party.length).toBe(before.party.length + 1)
    expect(after.party.at(-1)?.species).toBe("magikarp")
    await expect(game.story.flag("boughtRoute4Magikarp")).resolves.toBe(true)

    const again = await talk(game, "the salesman after the sale")
    expect(again).toContain("give refunds")
    expect((await game.state.read()).money).toBe(after.money)
  })
})
