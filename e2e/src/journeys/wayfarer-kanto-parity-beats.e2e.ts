import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession, type GameMap, type GameState } from "../harness/game-session"
import { playThroughNewGameIntro } from "../playbooks/new-game-intro"

// #257: the FRLG bike flow (Vermilion Fan Club voucher, Cerulean Bike Shop door) is Kanto-origin only,
// other origins get the HGSS Rare Candy and a closed shutter; the Saffron Fighting Dojo's Karate Master
// pays out one of Hitmonlee or Hitmonchan for every origin.

const clerkPosition = { x: 9, y: 5 } as const
const dojoMaster = { x: 14, y: 7 } as const
const dojoObjects = { master: 10, hitmonlee: 11, hitmonchan: 12 } as const
const bikeShopDoor = { x: 14, y: 40 } as const

const sceneFinished = (state: GameState): boolean =>
  state.ready && !state.scriptActive && !state.controlsLocked && !state.dialogueOpen

// Presses A through the current scene (YES on a YES/NO) until control returns; gives every line seen.
const readScript = async (game: GameSession, description: string): Promise<string> => {
  const messages: string[] = []
  for (let attempt = 0; attempt < 360; attempt++) {
    const state = await game.state.read()
    const text = state.dialogue.fullText
    if (text !== "" && text !== messages.at(-1)) messages.push(text)
    if (sceneFinished(state)) return messages.join("\n")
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

const objectVisible = (state: GameState, map: GameMap, localId: number): boolean =>
  state.map.name === map &&
  (state.objects.find((object) => object.localId === localId)?.visible ?? false)

const talkToChairman = async (game: GameSession): Promise<string> => {
  await game.player.warp("vermilion-fan-club", 5, 5, "up")
  await game.wait.forReady()
  return talk(game, "the Fan Club chairman")
}

// Steps up from the tile below the city's middle shop door until the map changes or `steps` run out.
const walkUpIntoDoor = async (game: GameSession, steps: number): Promise<GameState> => {
  await game.player.warp("cerulean-city", bikeShopDoor.x, bikeShopDoor.y + 1, "up")
  await game.wait.forReady()
  for (let step = 0; step < steps; step++) {
    await game.player.move("up")
    await game.wait.frames(20)
    if ((await game.state.read()).map.name !== "cerulean-city") break
  }
  await game.wait.frames(90)
  return game.state.read()
}

const waitBattle = async (game: GameSession, description: string): Promise<void> => {
  for (let attempt = 0; attempt < 360; attempt++) {
    const state = await game.state.read()
    if (state.battle.ui === "action-menu") return
    if (state.dialogueOpen || state.scriptActive || state.battle.ui === "text")
      await game.controls.press("a")
    else await game.wait.frames(12)
  }
  throw new Error(
    `${description}: battle did not start: ${JSON.stringify(await game.state.read())}`,
  )
}

describe.sequential("Wayfarer Kanto parity beats: the FRLG bike flow", () => {
  it("a Kanto origin earns the voucher, walks through the Cerulean door and trades it for a Bicycle", async () => {
    const game = await GameSession.launch()
    try {
      await playThroughNewGameIntro(game, "kanto", 1)
      expect((await game.state.read()).origin.id).toBe(3)
      await expect(game.inventory.count("bikeVoucher")).resolves.toBe(0)

      const story = await talkToChairman(game)
      expect(story).toContain("BIKE VOUCHER")
      await expect(game.inventory.count("bikeVoucher")).resolves.toBe(1)
      await expect(game.inventory.count("rareCandy")).resolves.toBe(0)
      await expect(game.story.flag("receivedBikeVoucher")).resolves.toBe(true)

      // The middle shutter is the shop's door now: stepping up into it opens it and warps inside.
      const inside = await walkUpIntoDoor(game, 4)
      expect(inside.map.name).toBe("cerulean-bike-shop")

      await game.player.warp("cerulean-bike-shop", clerkPosition.x, clerkPosition.y, "up")
      await game.wait.forReady()
      const trade = await talk(game, "the Bike Shop clerk")
      expect(trade).toContain("BICYCLE")
      await expect(game.inventory.count("bicycle")).resolves.toBe(1)
      await expect(game.inventory.count("bikeVoucher")).resolves.toBe(0)
      await expect(game.story.flag("gotCeruleanBicycle")).resolves.toBe(true)
      await expect(game.story.flag("receivedBicycle")).resolves.toBe(true)

      // The shop's one exit comes out of the middle door, not the left one.
      await game.player.warp("cerulean-bike-shop", 5, 7, "down")
      await game.wait.forReady()
      for (let step = 0; step < 4; step++) {
        await game.player.move("down")
        await game.wait.frames(30)
        if ((await game.state.read()).map.name === "cerulean-city") break
      }
      await game.wait.forMap("cerulean-city")
      await game.wait.forReady()
      const outside = await game.state.read()
      expect(outside.player.x).toBe(bikeShopDoor.x)
      expect([bikeShopDoor.y, bikeShopDoor.y + 1]).toContain(outside.player.y)
    } finally {
      await game.close()
    }
  }, 900_000)

  for (const [origin, checkpoint] of [
    ["johto", "new-bark-after-intro"],
    ["hoenn", "hoenn-before-rescue"],
  ] as const) {
    it(`a ${origin} origin gets the Rare Candy and a closed Cerulean shutter`, async () => {
      const game = await GameSession.launch()
      try {
        await game.arrange({
          checkpoint,
          player: { facing: "up", position: { map: "vermilion-fan-club", x: 5, y: 5 } },
          determinism: { textSpeed: "instant" },
        })
        expect((await game.state.read()).origin.id).toBe(origin === "johto" ? 1 : 2)
        const candies = await game.inventory.count("rareCandy")
        await talk(game, "the Fan Club chairman")
        await expect(game.inventory.count("rareCandy")).resolves.toBe(candies + 1)
        await expect(game.inventory.count("bikeVoucher")).resolves.toBe(0)
        await expect(game.story.flag("receivedBikeVoucher")).resolves.toBe(false)

        const after = await walkUpIntoDoor(game, 4)
        expect(after.map.name).toBe("cerulean-city")
        expect(after.player.x).toBe(bikeShopDoor.x)
        expect(after.player.y).toBe(bikeShopDoor.y + 1)
      } finally {
        await game.close()
      }
    }, 300_000)
  }
})

describe.sequential("Wayfarer Saffron Fighting Dojo Karate Master", () => {
  let game: GameSession

  beforeAll(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  for (const [origin, checkpoint] of [
    ["johto", "new-bark-after-intro"],
    ["hoenn", "hoenn-before-rescue"],
  ] as const) {
    it(`gives a ${origin} origin one Hitmon only after the fight, then removes only the taken ball`, async () => {
      await game.arrange({
        checkpoint,
        player: { facing: "up", position: { map: "saffron-fighting-dojo", x: 13, y: 6 } },
        party: [{ species: "pikachu", level: 30 }],
        determinism: { textSpeed: "instant" },
      })
      const start = await game.state.read()
      expect(start.map.name).toBe("saffron-fighting-dojo")
      expect(objectVisible(start, "saffron-fighting-dojo", dojoObjects.hitmonlee)).toBe(true)
      expect(objectVisible(start, "saffron-fighting-dojo", dojoObjects.hitmonchan)).toBe(true)
      const partyBefore = start.party.length

      // Before the fight the ball only talks.
      const refusal = await talk(game, "the Hitmonlee ball before the fight")
      expect(refusal).toContain("defeats him")
      expect((await game.state.read()).party.length).toBe(partyBefore)
      await expect(game.story.flag("gotSaffronDojoHitmon")).resolves.toBe(false)

      // Stepping into the Karate Master's line of sight starts the fight; a win lets the player choose.
      await game.player.warp("saffron-fighting-dojo", dojoMaster.x, dojoMaster.y + 3, "up")
      await game.wait.forReady()
      await game.player.move("up")
      await waitBattle(game, "Karate Master")
      await game.battle.win()
      // The win hands back to the script: wait out the battle, then his defeat lines and prize speech.
      const seen: string[] = []
      for (let attempt = 0; attempt < 400; attempt++) {
        const state = await game.state.read()
        if (state.dialogue.fullText && seen.at(-1) !== state.dialogue.fullText)
          seen.push(state.dialogue.fullText)
        if (
          seen.some((line) => line.includes("Choose whichever")) &&
          !state.battle.active &&
          sceneFinished(state)
        )
          break
        if (attempt % 2 === 1) await game.controls.press("a")
        await game.wait.frames(10)
      }
      const defeat = seen.join("\n")
      expect(defeat).toContain("Choose whichever")

      await game.player.warp("saffron-fighting-dojo", 13, 6, "up")
      await game.wait.forReady()
      const prize = await talk(game, "taking Hitmonlee")
      expect(prize, JSON.stringify(await game.state.read())).toContain("HITMONLEE")
      const after = await game.state.read()
      expect(
        after.party.some((mon) => mon.species === "hitmonlee") ||
          after.pc.slots.some((slot) => slot.mon?.species === "hitmonlee"),
      ).toBe(true)
      await expect(game.story.flag("gotSaffronDojoHitmon")).resolves.toBe(true)
      await expect(game.story.flag("hideSaffronDojoHitmonleeBall")).resolves.toBe(true)
      await expect(game.story.flag("hideSaffronDojoHitmonchanBall")).resolves.toBe(false)
      expect(objectVisible(after, "saffron-fighting-dojo", dojoObjects.hitmonlee)).toBe(false)
      expect(objectVisible(after, "saffron-fighting-dojo", dojoObjects.hitmonchan)).toBe(true)

      // The other ball stays, but gives nothing.
      await game.player.warp("saffron-fighting-dojo", 15, 6, "up")
      await game.wait.forReady()
      const partyAfter = after.party.length
      const greedy = await talk(game, "the Hitmonchan ball after the choice")
      expect(greedy).toContain("greedy")
      expect((await game.state.read()).party.length).toBe(partyAfter)

      // Re-entering the Dojo keeps Hitmonlee's ball gone and Hitmonchan's in place.
      await game.player.warp("saffron-city", 34, 30, "down")
      await game.wait.forReady()
      await game.player.warp("saffron-fighting-dojo", 14, 12, "up")
      await game.wait.forReady()
      const again = await game.state.read()
      expect(objectVisible(again, "saffron-fighting-dojo", dojoObjects.hitmonlee)).toBe(false)
      expect(objectVisible(again, "saffron-fighting-dojo", dojoObjects.hitmonchan)).toBe(true)
      expect(objectVisible(again, "saffron-fighting-dojo", dojoObjects.master)).toBe(true)
    })
  }
})
