import * as fs from "node:fs"
import * as path from "node:path"
import { afterEach, beforeEach, describe, expect, it } from "webanvil/test"

import { GameSession, type ArrangeGame, type GameMap } from "../harness/game-session"

const circuitState = async (
  game: GameSession,
  badges: NonNullable<ArrangeGame["circuit"]>["badges"],
  clears: NonNullable<ArrangeGame["circuit"]>["clears"] = {},
) => {
  await game.arrange({
    checkpoint: "new-bark-after-intro",
    party: [{ species: "lapras", level: 100 }],
    circuit: { badges, clears },
  })
  return game.state.read()
}

const finishFieldScript = async (game: GameSession, description: string): Promise<void> => {
  for (let attempt = 0; attempt < 360; attempt++) {
    const state = await game.state.read()
    if (state.ready && !state.scriptActive && !state.dialogueOpen && !state.battle.active) return
    if (state.battle.active) throw new Error(`${description} unexpectedly entered battle`)
    if (state.dialogueOpen || state.scriptActive) {
      await game.wait.frames(20)
      await game.controls.press("a")
    } else await game.wait.frames(10)
  }
  throw new Error(`${description} did not release control`)
}

const finishVictoryScript = async (game: GameSession, description: string): Promise<void> => {
  for (let attempt = 0; attempt < 360; attempt++) {
    const state = await game.state.read()
    if (!state.battle.active && state.ready && !state.dialogueOpen) return
    if (state.battle.ui === "action-menu") {
      if (state.battle.cursor === 1 || state.battle.cursor === 3) await game.controls.press("left")
      if (state.battle.cursor === 2 || state.battle.cursor === 3) await game.controls.press("up")
      await game.controls.press("a")
    } else if (
      state.dialogueOpen ||
      state.scriptActive ||
      state.controlsLocked ||
      state.battle.ui === "text" ||
      state.battle.ui === "other"
    ) {
      await game.wait.frames(20)
      await game.controls.press("a")
    } else await game.wait.frames(10)
  }
  throw new Error(
    `${description} did not return to the overworld: ${JSON.stringify(await game.state.read())}`,
  )
}

const declineDojoBattle = async (game: GameSession): Promise<void> => {
  await game.player.interact()
  await game.wait.until((state) => state.controlsLocked || state.dialogueOpen, "Blue Dojo prompt")
  for (let attempt = 0; attempt < 360; attempt++) {
    const state = await game.state.read()
    if (state.battle.active) throw new Error("Declining Blue unexpectedly started a battle")
    if (state.ready) return
    await game.controls.press("b")
    await game.wait.frames(10)
  }
  throw new Error(`Blue Dojo decline did not finish: ${JSON.stringify(await game.state.read())}`)
}

const finishDojoWin = async (game: GameSession): Promise<void> => {
  const before = await game.inventory.battlePoints()
  await game.battle.win()
  await finishVictoryScript(game, "Blue Dojo victory and BP")
  await expect(game.inventory.battlePoints()).resolves.toBe(before + 10)
}

const enterDojo = async (game: GameSession): Promise<void> => {
  await game.player.warp("fighting-dojo-vip", 18, 21, "up")
  await game.wait.forMap("fighting-dojo-vip")
}

const finishPendingArrange = async (
  game: GameSession,
  arrange: Promise<void>,
  description: string,
): Promise<void> => {
  let complete = false
  let failure: unknown
  void arrange.then(
    () => {
      complete = true
    },
    (error: unknown) => {
      failure = error
    },
  )
  for (let attempt = 0; attempt < 360 && !complete && !failure; attempt++) {
    const state = await game.state.read()
    if (state.dialogueOpen || state.scriptActive || state.controlsLocked || !state.ready)
      await game.controls.press("a")
    else await game.wait.frames(10)
  }
  if (failure) throw failure
  if (!complete) throw new Error(`${description} did not finish arranging the map`)
  await arrange
}

const startTrainerBattle = async (
  game: GameSession,
  description: string,
  interact = true,
): Promise<void> => {
  if (interact) await game.player.interact()
  for (let attempt = 0; attempt < 360; attempt++) {
    const state = await game.state.read()
    if (state.battle.ui === "action-menu") return
    // Inside a battle, advance text only; a press while the action menu
    // opens would pick FIGHT before the menu is ever observed.
    if (state.battle.active) {
      if (state.battle.ui === "text") await game.controls.press("a")
      else await game.wait.frames(4)
    } else if (state.dialogueOpen || state.scriptActive || state.controlsLocked || !state.ready)
      await game.controls.press("a")
    else await game.wait.frames(10)
  }
  throw new Error(`${description} did not start: ${JSON.stringify(await game.state.read())}`)
}

const finishGiovanniFinale = async (game: GameSession): Promise<void> => {
  for (const flag of [
    "celadonHideoutGiovanniTrainerDefeated",
    "celadonHideoutScopeReceived",
    "silphGiovanniDefeated",
    "silphLiberated",
  ] as const)
    await game.story.setFlag(flag, true)
  await game.player.warp("viridian-gym", 2, 3, "up")
  await game.wait.forMap("viridian-gym")
  await startTrainerBattle(game, "Viridian Giovanni finale")
  await expect(game.state.read()).resolves.toMatchObject({
    battle: { enemy: { species: "marowak" } },
  })
  await game.battle.win()
  await finishVictoryScript(game, "Viridian Giovanni finale")
  await expect(game.story.flag("badge16")).resolves.toBe(true)
  await expect(game.story.flag("viridianGiovanniDeparted")).resolves.toBe(true)
  await expect(game.inventory.count("tmEarthquake")).resolves.toBe(1)
}

// Indigo and Hoenn take part only by invitation (.product/specs/leagues.md#invitations): the journey
// places the league's call now instead of waiting seven in-game days, and accepts it on the phone. The
// phone is put back as it was, so the league's later result call stays out of these journeys
// (wayfarer-league-invitations.e2e.ts covers it).
const acceptInvitation = async (game: GameSession, league: "indigo" | "hoenn"): Promise<void> => {
  const hadPhone = await game.story.flag("hasMatchCall")
  await game.leagues.forceInvitation(league)
  const call = await game.leagues.answerCall("accept")
  expect(call.join("\n")).toContain("you’re invited")
  await expect(game.state.read()).resolves.toMatchObject({
    circuit: { event: { acceptedLeague: league } },
  })
  if (!hadPhone) await game.story.setFlag("hasMatchCall", false)
}

const walkTo = async (game: GameSession, x: number, y: number): Promise<void> => {
  const map = (await game.state.read()).map.name
  for (let attempt = 0; attempt < 240; attempt++) {
    const state = await game.state.read()
    if (state.map.name !== map) throw new Error(`Left ${map} while walking to ${x},${y}`)
    if (state.player.x === x && state.player.y === y) {
      await game.wait.frames(16)
      return
    }
    await game.player.move(
      state.player.x < x
        ? "right"
        : state.player.x > x
          ? "left"
          : state.player.y < y
            ? "down"
            : "up",
    )
  }
  throw new Error(`Could not walk to ${x},${y}: ${JSON.stringify(await game.state.read())}`)
}

const walkNorthToMap = async (
  game: GameSession,
  map: GameMap,
  expectAutomaticBattle = false,
): Promise<void> => {
  for (let attempt = 0; attempt < 200; attempt++) {
    if ((await game.state.read()).map.name === map) {
      // The room's on-frame entrance script starts one tick after the map first
      // reports ready. That tick can fall between polls, so a started script
      // also counts as arrival.
      await game.wait.until(
        (state) => state.map.name === map && (state.ready || state.scriptActive),
        `ready map ${map} or its entrance script`,
      )
      await game.wait.frames(2)
      if (expectAutomaticBattle) {
        await startTrainerBattle(game, `enter ${map}`, false)
        return
      }
      await finishFieldScript(game, `enter ${map}`)
      return
    }
    await game.player.move("up")
  }
  throw new Error(`Did not reach ${map}: ${JSON.stringify(await game.state.read())}`)
}

const rooms = {
  indigo: ["indigo-lorelei", "indigo-bruno", "indigo-agatha", "indigo-lance", "indigo-blue"],
  masters: ["league-will", "league-koga", "league-bruno", "league-karen", "league-lance"],
  hoenn: ["league-sidney", "league-phoebe", "league-glacia", "league-drake", "league-wallace"],
} as const

const hallFieldMask = (1 << 0) | (1 << 1) | (1 << 2) | (1 << 6) | (1 << 7) | (1 << 9)
const hallSideMask = (1 << 4) | (1 << 9)
const hallWeatherMask = (1 << 5) | (1 << 7)

const hallConditions = {
  indigo: [{ weather: 1 << 7 }, { weather: 1 << 5 }, { field: 1 << 1 }, { side: 1 << 4 }, {}],
  hoenn: [{ field: 1 << 0 }, { hazard: 1 }, { field: 1 << 7 }, { side: 1 << 9 }, {}],
  masters: [{ field: 1 << 9 }, { field: 1 << 6 }, { hazard: 2 }, { field: 1 << 2 }, {}],
} as const

const expectHallCondition = async (
  game: GameSession,
  stage: keyof typeof hallConditions,
  match: number,
): Promise<void> => {
  const battle = (await game.state.read()).battle
  const expected = hallConditions[stage][match]!
  const field = "field" in expected ? expected.field : 0
  const side = "side" in expected ? expected.side : 0
  const hazard = "hazard" in expected ? expected.hazard : 0
  expect(battle.active).toBe(true)
  expect(battle.fieldStatuses & hallFieldMask).toBe(field)
  expect(battle.sideStatuses.map((status) => status & hallSideMask)).toEqual([side, side])
  expect(battle.hazardMasks).toEqual([hazard, hazard])
  if ("weather" in expected) expect(battle.weather & hallWeatherMask).toBe(expected.weather)
}

const hallBoards = {
  indigo: [
    "Lorelei",
    "Snow",
    "Bruno",
    "Sandstorm",
    "Agatha",
    "Trick Room",
    "Lance",
    "Tailwind",
    "Champion",
    "Neutral",
  ],
  hoenn: [
    "Sidney",
    "Magic Room",
    "Phoebe",
    "Sticky Web",
    "Glacia",
    "Misty Terrain",
    "Drake",
    "Sea of Fire",
    "Champion",
    "Neutral",
  ],
  masters: [
    "Will",
    "Psychic Terrain",
    "Koga",
    "Grassy Terrain",
    "Bruno",
    "Stealth Rock",
    "Karen",
    "Wonder Room",
    "Champion",
    "Neutral",
  ],
} as const

const captureHall = async (game: GameSession, filename: string): Promise<void> => {
  if (!process.env.SKYEMU_CAPTURE_DIR) return
  await fs.promises.mkdir(process.env.SKYEMU_CAPTURE_DIR, { recursive: true })
  await fs.promises.writeFile(
    path.join(process.env.SKYEMU_CAPTURE_DIR, `${filename}.png`),
    await game.screenshot(),
  )
}

const readHallBoard = async (game: GameSession, stage: keyof typeof hallBoards): Promise<void> => {
  for (let attempt = 0; attempt < 240; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.fullText.includes(hallBoards[stage][0]!)) {
      const text = state.dialogue.fullText
      let previous = -1
      for (const label of hallBoards[stage]) {
        const at = text.indexOf(label, previous + 1)
        expect(at, `${stage} board omitted ${label}: ${text}`).toBeGreaterThan(previous)
        previous = at
      }
      await game.wait.until((visible) => visible.dialogueOpen, `${stage} hall board visible`)
      await game.wait.frames(4)
      await captureHall(game, `${stage}-hall-board`)
      return
    }
    if (state.dialogueOpen || state.scriptActive || state.controlsLocked)
      await game.controls.press("a")
    else await game.wait.frames(10)
  }
  throw new Error(`${stage} hall board did not open: ${JSON.stringify(await game.state.read())}`)
}
const admitIndigo = async (game: GameSession, replay = false): Promise<number> => {
  if ((await game.state.read()).circuit.event.acceptedLeague !== "indigo")
    await acceptInvitation(game, "indigo")
  const start = await game.state.read()
  if (start.map.name === "indigo-league-lobby" && (start.player.x !== 32 || start.player.y !== 4)) {
    await walkTo(game, 19, 12)
    await walkTo(game, 31, 12)
    await walkTo(game, 31, 4)
    await walkTo(game, 32, 4)
  }
  const rating = (await game.state.read()).circuit.trainerRating
  await walkTo(game, 32, 3)
  await finishFieldScript(game, "Indigo event acceptance")
  await expect(game.state.read()).resolves.toMatchObject({
    circuit: { event: { acceptedLeague: "indigo", worldProgress: rating } },
  })
  await walkNorthToMap(game, "indigo-lorelei")
  await expect(game.state.read()).resolves.toMatchObject({
    circuit: { run: { active: true, stage: "indigo", replay, ratingAtEntry: rating } },
  })
  if (process.env.SKYEMU_CAPTURE_DIR && !replay) {
    await fs.promises.mkdir(process.env.SKYEMU_CAPTURE_DIR, { recursive: true })
    const eventId = (await game.state.read()).circuit.event.id
    await fs.promises.writeFile(
      path.join(process.env.SKYEMU_CAPTURE_DIR, `indigo-selected-${rating}-${eventId}.png`),
      await game.screenshot(),
    )
  }
  return rating
}

const admitMasters = async (game: GameSession, replay = false): Promise<number> => {
  const rating = (await game.state.read()).circuit.trainerRating
  await walkTo(game, 3, 3)
  await game.player.interact()
  for (let attempt = 0; attempt < 240; attempt++) {
    const state = await game.state.read()
    if (state.map.name === "league-will") {
      await finishFieldScript(game, "Masters Will entrance")
      await expect(game.state.read()).resolves.toMatchObject({
        circuit: { run: { active: true, stage: "masters", replay, ratingAtEntry: rating } },
      })
      return rating
    }
    if (state.battle.active) throw new Error("Masters admission entered a battle")
    if (state.dialogueOpen || state.scriptActive || state.controlsLocked || !state.ready)
      await game.controls.press("a")
    else await game.wait.frames(10)
  }
  throw new Error(
    `Masters admission did not reach Will: ${JSON.stringify(await game.state.read())}`,
  )
}

const finishRoomChain = async (
  game: GameSession,
  stage: "indigo" | "masters",
  rating: number,
  replay = false,
  champion: "win" | "lose" = "win",
): Promise<void> => {
  const accepted = (await game.state.read()).circuit.event
  expect(accepted.acceptedLeague).toBe(stage)
  expect(accepted.lineup.map((member) => member.characterId).every((id) => id > 0)).toBe(true)
  expect(new Set(accepted.lineup.map((member) => member.characterId)).size).toBe(5)
  for (const [index, map] of rooms[stage].entries()) {
    await expect(game.state.read()).resolves.toMatchObject({
      map: { name: map },
      circuit: { run: { active: true, stage, replay, ratingAtEntry: rating } },
    })
    await expect(game.state.read()).resolves.toMatchObject({
      circuit: { event: { id: accepted.id, worldProgress: rating, lineup: accepted.lineup } },
    })
    if (stage === "indigo")
      expect((await game.state.read()).map.weather).toBe(index === 0 ? 4 : index === 1 ? 8 : 0)
    if (stage === "indigo" && index < 2 && !replay && process.env.SKYEMU_CAPTURE_DIR) {
      await game.wait.frames(45)
      await captureHall(game, index === 0 ? "lorelei-hall-snow" : "bruno-hall-sandstorm")
    }
    const automaticBattle = (await game.state.read()).battle.active
    if (!automaticBattle) {
      await walkTo(
        game,
        6,
        stage === "indigo" ? (index === 4 ? 9 : index === 3 ? 9 : 6) : index === 4 ? 9 : 7,
      )
      if (stage === "indigo") await game.player.move("up")
      await startTrainerBattle(game, `${stage} ${map}`)
    }
    await expect(game.state.read()).resolves.toMatchObject({
      battle: {
        enemy: {
          species: accepted.lineup[index]!.leadSpecies,
        },
      },
      circuit: { run: { active: true, stage, replay, ratingAtEntry: rating } },
    })
    await expectHallCondition(game, stage, index)
    // Starting the Champion battle is not a committed Indigo victory.
    if (stage === "indigo" && index === 4 && !replay)
      await expect(game.story.flag("hideDojoBlue")).resolves.toBe(true)
    if (index === 4 && champion === "lose") {
      await game.battle.lose()
      for (let attempt = 0; attempt < 900; attempt++) {
        const state = await game.state.read()
        if (state.ready && state.map.name === "indigo-league-lobby") return
        await game.wait.frames(30)
        await game.controls.press("a")
      }
      throw new Error(
        `Lost ${stage} Champion did not return: ${JSON.stringify(await game.state.read())}`,
      )
    }
    await game.battle.win()
    if (index === 4) break
    await finishVictoryScript(game, `${stage} ${map} victory`)
    if (stage === "indigo")
      expect((await game.state.read()).map.weather).toBe(index === 0 ? 4 : index === 1 ? 8 : 0)
    if (stage === "indigo" && index < 2 && !replay && process.env.SKYEMU_CAPTURE_DIR) {
      await game.wait.frames(45)
      await captureHall(game, index === 0 ? "lorelei-snow-return" : "bruno-sandstorm-return")
    }
    const expectedLeagueState = index + (stage === "indigo" ? 1 : 2)
    await expect(game.story.var("leagueState")).resolves.toBe(expectedLeagueState)
    if (index === 0 || index === 2 || (stage === "indigo" && index === 1)) {
      await game.saveAndReload()
      await expect(game.story.var("leagueState")).resolves.toBe(expectedLeagueState)
      await expect(game.state.read()).resolves.toMatchObject({
        circuit: { run: { active: true, stage, replay, ratingAtEntry: rating } },
      })
      if (stage === "indigo")
        expect((await game.state.read()).map.weather).toBe(index === 0 ? 4 : index === 1 ? 8 : 0)
      if (stage === "indigo" && index < 2 && !replay && process.env.SKYEMU_CAPTURE_DIR) {
        await game.wait.frames(45)
        await captureHall(game, index === 0 ? "lorelei-snow-reload" : "bruno-sandstorm-reload")
      }
    }
    if (stage === "indigo") {
      await walkTo(game, 5, index === 3 ? 9 : 6)
      await walkTo(game, 5, index === 3 ? 6 : 3)
      await walkTo(game, 6, index === 3 ? 6 : 3)
    } else {
      await walkTo(game, 5, 7)
      await walkTo(game, 5, 3)
      await walkTo(game, 6, 3)
    }
    await walkNorthToMap(game, rooms[stage][index + 1]!, stage === "indigo" && index + 1 === 4)
  }
  const expectedReturn =
    stage === "indigo" ? "indigo-league-lobby" : "sevii-seven-island-house-room1"
  for (let attempt = 0; attempt < 900; attempt++) {
    const state = await game.state.read()
    if (state.ready && state.map.name === expectedReturn && state.circuit.clears[stage]) {
      expect(state.circuit.run.active).toBe(false)
      await expect(game.story.var("leagueState")).resolves.toBe(1)
      await game.saveAndReload()
      const expectedReload = stage === "indigo" ? "indigo-plateau" : expectedReturn
      await expect(game.state.read()).resolves.toMatchObject({
        map: { name: expectedReload },
        circuit: { clears: { [stage]: true }, run: { active: false } },
      })
      return
    }
    await game.wait.frames(30)
    await game.controls.press("a")
  }
  throw new Error(`${stage} ceremony did not return: ${JSON.stringify(await game.state.read())}`)
}

describe.sequential("Wayfarer League Circuit", () => {
  let game: GameSession

  beforeEach(async () => {
    game = await GameSession.launch()
  })

  afterEach(async () => {
    await game.close()
  })

  it("explains all five Indigo hall conditions on the optional lobby sign", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "indigo-league-lobby", x: 30, y: 7 }, facing: "up" },
    })
    await game.player.interact()
    await readHallBoard(game, "indigo")
    await finishFieldScript(game, "Indigo hall board")
  })

  it("explains Hoenn halls when asked at the lobby guard", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "hoenn-league-lobby", x: 9, y: 3 }, facing: "up" },
      circuit: { badges: { hoenn: 8 } },
    })
    // The guards admit, and offer the board, only to a player with an accepted Hoenn event.
    await acceptInvitation(game, "hoenn")
    await game.player.interact()
    await readHallBoard(game, "hoenn")
    await finishFieldScript(game, "Hoenn hall explanation")
  })

  it("explains Masters halls at the caretaker's box before entering", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "sevii-seven-island-house-room1", x: 4, y: 2 }, facing: "up" },
      circuit: {
        badges: { kanto: 8, johto: 8, hoenn: 8 },
        clears: { indigo: true, hoenn: true },
      },
    })
    await game.player.interact()
    await readHallBoard(game, "masters")
    await finishFieldScript(game, "Masters hall board")
  })

  it("does not carry hall conditions into a debug wild battle", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      party: [{ species: "lapras", level: 100 }],
    })
    expect((await game.state.read()).map.weather).toBe(0)
    await game.battle.startWild({ species: "rattata", level: 5, moves: ["tackle"] })
    await startTrainerBattle(game, "neutral debug battle", false)
    const { battle } = await game.state.read()
    expect(battle.weather & hallWeatherMask).toBe(0)
    expect(battle.fieldStatuses & hallFieldMask).toBe(0)
    expect(battle.sideStatuses.map((status) => status & hallSideMask)).toEqual([0, 0])
    expect(battle.hazardMasks).toEqual([0, 0])
  })

  it("keeps Dojo Blue hidden until the committed Indigo clear", async () => {
    const dojoFixture = {
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "fighting-dojo-vip", x: 18, y: 21 }, facing: "up" },
    } as const
    const earthBadgeFlags = {
      badge16: true,
      defeatedViridianGym: true,
      viridianGiovanniDeparted: true,
    } as const
    // Badges, Giovanni, and a regional title projection are not a committed
    // Indigo victory.
    await game.arrange({
      ...dojoFixture,
      story: { flags: { ...earthBadgeFlags, isKantoChampion: true, hideDojoBlue: false } },
      circuit: { badges: { kanto: 8 } },
    })
    await expect(game.story.flag("hideDojoBlue")).resolves.toBe(true)
    await game.saveAndReload()
    await expect(game.story.flag("hideDojoBlue")).resolves.toBe(true)

    await game.arrange({
      ...dojoFixture,
      story: { flags: { ...earthBadgeFlags, hideDojoBlue: true } },
      circuit: { badges: { kanto: 8 }, clears: { indigo: true } },
    })
    await expect(game.story.flag("hideDojoBlue")).resolves.toBe(false)
    await game.saveAndReload()
    await expect(game.story.flag("hideDojoBlue")).resolves.toBe(false)
  })

  it("keeps Blue hidden after Giovanni, then unlocks him on the first Indigo commit", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "viridian-gym", x: 2, y: 3 }, facing: "up" },
      party: [{ species: "lapras", level: 100, moves: ["surf"] }],
      circuit: { badges: { johto: 4, hoenn: 4 } },
      determinism: { textSpeed: "instant" },
    })
    await finishGiovanniFinale(game)
    await enterDojo(game)
    await expect(game.story.flag("hideDojoBlue")).resolves.toBe(true)
    await game.saveAndReload()
    await expect(game.story.flag("hideDojoBlue")).resolves.toBe(true)

    await game.player.warp("indigo-league-lobby", 32, 4, "up")
    await game.wait.forMap("indigo-league-lobby")
    const rating = await admitIndigo(game)
    await finishRoomChain(game, "indigo", rating)
    await expect(game.story.flag("badge16")).resolves.toBe(true)
    // The Kanto Lati waits for Steven's Vermilion choice, which this clear only unlocks.
    await expect(game.story.flag("isKantoChampion")).resolves.toBe(true)
    await expect(game.story.flag("kantoLatiRoaming")).resolves.toBe(false)
    await expect(game.inventory.battlePoints()).resolves.toBe(0)
    await enterDojo(game)
    await expect(game.story.flag("hideDojoBlue")).resolves.toBe(false)
    await startTrainerBattle(game, "Blue Dojo after Giovanni then Indigo")
    await expect(game.state.read()).resolves.toMatchObject({
      battle: { enemy: { species: "scyther" } },
    })
    await finishDojoWin(game)
  }, 600_000)

  it("qualifies Indigo and Hoenn independently at TR 80, then unlocks Masters after both clears", async () => {
    await expect(circuitState(game, { johto: 3, hoenn: 4 })).resolves.toMatchObject({
      circuit: {
        badges: { total: 7 },
        trainerRating: 70,
        leagues: { indigo: "locked", masters: "locked", hoenn: "locked" },
      },
    })
    await expect(circuitState(game, { johto: 4, hoenn: 4 })).resolves.toMatchObject({
      circuit: {
        badges: { total: 8 },
        trainerRating: 80,
        leagues: { indigo: "available", masters: "locked", hoenn: "available" },
      },
    })
    await expect(circuitState(game, { hoenn: 8 })).resolves.toMatchObject({
      circuit: { leagues: { indigo: "locked", masters: "locked", hoenn: "available" } },
    })
    await expect(circuitState(game, { johto: 8 })).resolves.toMatchObject({
      circuit: { leagues: { indigo: "available", masters: "locked", hoenn: "locked" } },
    })
    await expect(circuitState(game, { kanto: 8, johto: 8, hoenn: 8 })).resolves.toMatchObject({
      circuit: {
        badges: { total: 24 },
        trainerRating: 160,
        leagues: { indigo: "available", masters: "locked", hoenn: "available" },
      },
    })
    await game.saveAndReload()
    await expect(game.state.read()).resolves.toMatchObject({
      circuit: {
        badges: { total: 24 },
        trainerRating: 160,
        leagues: { indigo: "available", masters: "locked", hoenn: "available" },
      },
    })

    await game.controls.press("start")
    await game.wait.until((state) => state.ui.mode === "pause-menu", "open pause menu")
    for (let index = 0; index < 8; index++) await game.controls.press("up")
    await game.controls.press("down")
    await game.controls.press("down")
    await game.controls.press("a")
    await game.wait.until(
      (state) => state.ui.mode === "trainer-card" && state.ui.trainerCard === "front",
      "open Trainer Card",
    )
    await game.controls.press("select")
    await game.wait.until(
      (state) => state.ui.mode === "trainer-card" && state.ui.trainerCard === "circuit",
      "open circuit view",
    )
    await expect(game.state.read()).resolves.toMatchObject({
      ui: { mode: "trainer-card", trainerCard: "circuit" },
      circuit: { leagues: { indigo: "available", masters: "locked", hoenn: "available" } },
    })
    await game.controls.press("b")
    await game.wait.until(
      (state) => state.ui.mode === "trainer-card" && state.ui.trainerCard === "front",
      "return to Trainer Card",
    )
    for (let attempt = 0; attempt < 8; attempt++) {
      const state = await game.state.read()
      if (state.ui.mode !== "trainer-card" || state.ui.trainerCard !== "front") break
      await game.controls.press("b")
    }
    await game.wait.until((state) => state.ui.mode === "pause-menu", "close Trainer Card")
    await game.wait.frames(60)
    await game.controls.press("b")
    await game.wait.until(
      (state) => state.ui.mode === "overworld" && state.ready,
      "close pause menu",
    )

    await expect(
      circuitState(game, { johto: 4, hoenn: 4 }, { indigo: true }),
    ).resolves.toMatchObject({
      circuit: { leagues: { indigo: "cleared", masters: "locked", hoenn: "available" } },
    })
    await expect(
      circuitState(game, { johto: 4, hoenn: 4 }, { hoenn: true }),
    ).resolves.toMatchObject({
      circuit: { leagues: { indigo: "available", masters: "locked", hoenn: "cleared" } },
    })
    await expect(
      circuitState(game, { johto: 4, hoenn: 4 }, { indigo: true, hoenn: true }),
    ).resolves.toMatchObject({
      circuit: { leagues: { indigo: "cleared", masters: "available", hoenn: "cleared" } },
    })
    await expect(
      circuitState(game, { johto: 4, hoenn: 4 }, { indigo: true, masters: true, hoenn: true }),
    ).resolves.toMatchObject({
      circuit: { leagues: { indigo: "cleared", masters: "cleared", hoenn: "cleared" } },
    })
  })

  it("persists a 32-bit player rating and freezes it at League admission", async () => {
    const rating = 0x10001
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "indigo-league-lobby", x: 32, y: 4 } },
      party: [{ species: "lapras", level: 100 }],
      story: { vars: { trainerRating: rating } },
      circuit: { badges: { kanto: 8 } },
    })
    expect(await game.story.var("trainerRating")).toBe(rating)
    await expect(game.state.read()).resolves.toMatchObject({ circuit: { trainerRating: rating } })
    await admitIndigo(game)
    const accepted = (await game.state.read()).circuit.event
    await expect(game.state.read()).resolves.toMatchObject({
      circuit: {
        event: { worldProgress: rating, acceptedLeague: "indigo" },
        run: { active: true, ratingAtEntry: rating },
      },
    })
    await game.story.setVar("trainerRating", rating + 123)
    await game.saveAndReload()
    await expect(game.state.read()).resolves.toMatchObject({
      circuit: {
        trainerRating: rating + 123,
        event: { id: accepted.id, worldProgress: rating, lineup: accepted.lineup },
        run: { active: true, ratingAtEntry: rating },
      },
    })
  })

  it("returns to Mt. Silver outside its Pokémon Center with no credits after Red", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "mt-silver-summit", x: 10, y: 7 } },
      party: [{ species: "lapras", level: 100, moves: ["surf"] }],
      circuit: {
        badges: { kanto: 8, johto: 8, hoenn: 8 },
        clears: { indigo: true, masters: true, hoenn: true },
      },
      story: {
        flags: { hideMtSilverRed: false, defeatedRed: false, endNuzlocke: false },
      },
    })
    await startTrainerBattle(game, "Red after circuit completion")
    const redBattle = (await game.state.read()).battle
    expect(redBattle.fieldStatuses & hallFieldMask).toBe(0)
    expect(redBattle.sideStatuses.map((status) => status & hallSideMask)).toEqual([0, 0])
    expect(redBattle.hazardMasks).toEqual([0, 0])
    await game.battle.win()
    for (let attempt = 0; attempt < 600; attempt++) {
      const state = await game.state.read()
      // "boot" covers the Hall of Fame screen, which waits for A; credits would
      // soft-reset to the title screen and never return to Mt. Silver.
      if (
        (await game.story.flag("defeatedRed")) &&
        state.map.name === "mt-silver-outside" &&
        state.ready
      )
        break
      if (state.battle.ui === "action-menu") {
        if (state.battle.cursor === 1 || state.battle.cursor === 3)
          await game.controls.press("left")
        if (state.battle.cursor === 2 || state.battle.cursor === 3) await game.controls.press("up")
        await game.controls.press("a")
      } else if (
        state.dialogueOpen ||
        state.scriptActive ||
        state.battle.ui === "text" ||
        state.battle.ui === "other" ||
        ((await game.story.flag("defeatedRed")) && state.phase === "boot")
      )
        await game.controls.press("a")
      else await game.wait.frames(20)
    }
    if (!(await game.story.flag("defeatedRed")))
      throw new Error(
        `Red completion did not set its authored flag: ${JSON.stringify(await game.state.read())}`,
      )
    if ((await game.state.read()).map.name !== "mt-silver-outside")
      throw new Error(
        `Red's Hall of Fame did not return to Mt. Silver: ${JSON.stringify(await game.state.read())}`,
      )
    await expect(game.state.read()).resolves.toMatchObject({
      phase: "overworld",
      map: { name: "mt-silver-outside" },
      player: { x: 25, y: 15 },
      ready: true,
      circuit: {
        clears: { indigo: true, masters: true, hoenn: true },
        trainerRating: 160,
        run: { active: false },
      },
    })
  }, 600_000)

  it("recovers mixed-order Wattson, Whitney, and Clair states with no Rocket arming", async () => {
    // The Radio Tower takeover reads no badge and is armed by nothing: seven west-Johto
    // badges and Pryce's win, in Mahogany, leave Goldenrod and the call variable alone.
    await finishPendingArrange(
      game,
      game.arrange({
        checkpoint: "new-bark-after-intro",
        player: { position: { map: "mahogany-town", x: 30, y: 13 } },
        story: {
          vars: { numBadges: 12, mahoganyTownState: 3, goldenrodCityState: 1 },
          flags: { defeatedMahoganyGym: true },
        },
        circuit: { badges: { kanto: 5, johto: 7 } },
      }),
      "mixed-order badges without Rocket arming",
    )
    await game.saveAndReload()
    await expect(game.story.var("triggerElmRocketCall")).resolves.toBe(0)
    await expect(game.story.var("goldenrodCityState")).resolves.toBe(1)
    await expect(game.story.var("mahoganyTownState")).resolves.toBe(3)

    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "goldenrod-gym", x: 15, y: 9 } },
      story: {
        vars: { numBadges: 14, goldenrodCityState: 9 },
        flags: { defeatedWhitneyTrainer: true, defeatedGoldenrodGym: false },
      },
      circuit: { badges: { kanto: 8, johto: 2, hoenn: 4 } },
    })
    await game.player.interact()
    await finishFieldScript(game, "Whitney deferred award")
    await expect(game.state.read()).resolves.toMatchObject({
      circuit: { badges: { johto: 3, total: 15 } },
    })
    await expect(game.story.var("goldenrodCityState")).resolves.toBe(9)

    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "dragons-den-shrine", x: 6, y: 15 } },
      story: {
        vars: { blackthornCityState: 2 },
        flags: { hideDragonsDenShrineClair: false, hideDragonsDenCavernClair: true },
      },
      circuit: { badges: { kanto: 8, johto: 8, hoenn: 8 } },
    })
    await expect(game.story.var("blackthornCityState")).resolves.toBe(3)
    await expect(game.story.flag("hideDragonsDenShrineClair")).resolves.toBe(true)
    await expect(game.story.flag("hideDragonsDenCavernClair")).resolves.toBe(false)

    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "mauville-gym", x: 5, y: 3 } },
      story: {
        flags: {
          defeatedPetalburgGym: true,
          hideMauvilleGymWattson: false,
          hideMauvilleCityWattson: true,
        },
      },
      party: [{ species: "lapras", level: 100, moves: ["surf"] }],
      circuit: { badges: { hoenn: 2 } },
    })
    await game.saveAndReload()
    await expect(game.story.flag("hideMauvilleGymWattson")).resolves.toBe(false)
    await startTrainerBattle(game, "Wattson battle after Norman")
    await game.battle.win()
    await finishVictoryScript(game, "Wattson badge and relocation")
    await expect(game.state.read()).resolves.toMatchObject({ circuit: { badges: { hoenn: 3 } } })
    // He does not vanish in front of the player: walking out decides where he stands.
    await expect(game.story.flag("hideMauvilleGymWattson")).resolves.toBe(false)
    await game.player.warp("mauville-city", 8, 7)
    await game.wait.forMap("mauville-city")
    await expect(game.story.flag("hideMauvilleGymWattson")).resolves.toBe(true)
    await expect(game.story.flag("hideMauvilleCityWattson")).resolves.toBe(false)
  })

  for (const route of [
    { name: "mixed eight badges", badges: { johto: 4, hoenn: 4 } },
    { name: "all badges before any clear", badges: { kanto: 8, johto: 8, hoenn: 8 } },
  ] as const) {
    it(`runs FRLG Indigo with one shared Champion commit: ${route.name}`, async () => {
      await game.arrange({
        checkpoint: "new-bark-after-intro",
        player: { facing: "up", position: { map: "indigo-league-lobby", x: 32, y: 4 } },
        party: [{ species: "lapras", level: 100, moves: ["surf"] }],
        circuit: { badges: route.badges },
        story: {
          vars: { ssAquaState: 8 },
        },
      })
      const rating = await admitIndigo(game)
      await game.saveAndReload()
      await expect(game.story.var("leagueState")).resolves.toBe(1)
      await finishRoomChain(game, "indigo", rating)
      await expect(game.story.var("ssAquaState")).resolves.toBe(8)
      await expect(game.story.flag("isKantoChampion")).resolves.toBe(true)
      await expect(game.story.flag("isChampion")).resolves.toBe(true)
      await expect(game.state.read()).resolves.toMatchObject({
        circuit: {
          clears: { indigo: true, masters: false, hoenn: false },
          regionalChampions: { kanto: true, johto: true, hoenn: false },
          trainerRating: rating,
          run: { active: false },
        },
      })
      await expect(game.inventory.battlePoints()).resolves.toBe(0)
      if (route.name === "mixed eight badges") {
        // This route has no Earth Badge or Giovanni victory. The committed
        // Indigo clear alone makes Blue available for a repeatable match.
        await expect(game.story.flag("badge16")).resolves.toBe(false)
        // Dojo entry projects the committed victory onto Blue's visibility.
        await enterDojo(game)
        await expect(game.story.flag("hideDojoBlue")).resolves.toBe(false)
        await declineDojoBattle(game)
        await expect(game.inventory.battlePoints()).resolves.toBe(0)
        await expect(game.story.flag("hideDojoBlue")).resolves.toBe(false)
        await startTrainerBattle(game, "Blue Dojo loss after Indigo")
        await game.battle.lose()
        await finishVictoryScript(game, "Blue Dojo loss")
        await expect(game.inventory.battlePoints()).resolves.toBe(0)
        await enterDojo(game)
        await expect(game.story.flag("hideDojoBlue")).resolves.toBe(false)
        await startTrainerBattle(game, "Blue Dojo battle after Indigo")
        await expect(game.state.read()).resolves.toMatchObject({
          battle: { enemy: { species: "scyther" } },
        })
        await finishDojoWin(game)
        await game.saveAndReload()
        await expect(game.story.flag("hideDojoBlue")).resolves.toBe(false)
        await expect(game.inventory.battlePoints()).resolves.toBe(10)
        await startTrainerBattle(game, "Blue Dojo repeat battle")
        await expect(game.state.read()).resolves.toMatchObject({
          battle: { enemy: { species: "scyther" } },
        })
        await finishDojoWin(game)
        await expect(game.inventory.battlePoints()).resolves.toBe(20)
        await finishGiovanniFinale(game)
        await enterDojo(game)
        await expect(game.story.flag("hideDojoBlue")).resolves.toBe(false)
        await game.saveAndReload()
        await expect(game.story.flag("hideDojoBlue")).resolves.toBe(false)
        await expect(game.inventory.battlePoints()).resolves.toBe(20)
      }
    }, 600_000)
  }

  it("admits Masters after both regional clears and replays without another reward", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "sevii-seven-island-house-room1", x: 4, y: 5 } },
      party: [{ species: "lapras", level: 100, moves: ["surf"] }],
      circuit: { badges: { kanto: 8, johto: 7 }, clears: { indigo: true } },
    })
    const lockedRating = (await game.state.read()).circuit.trainerRating
    await game.player.interact()
    await finishFieldScript(game, "Masters refusal before both regional clears")
    await expect(game.state.read()).resolves.toMatchObject({
      map: { name: "sevii-seven-island-house-room1" },
      circuit: { trainerRating: lockedRating, clears: { masters: false }, run: { active: false } },
    })

    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "sevii-seven-island-house-room1", x: 4, y: 5 } },
      party: [{ species: "lapras", level: 100, moves: ["surf"] }],
      circuit: { badges: { kanto: 8, johto: 8, hoenn: 1 }, clears: { indigo: true, hoenn: true } },
    })
    const rating = await admitMasters(game)
    await game.saveAndReload()
    await expect(game.state.read()).resolves.toMatchObject({
      circuit: { run: { active: true, stage: "masters", replay: false, ratingAtEntry: rating } },
    })
    await finishRoomChain(game, "masters", rating)
    await expect(game.state.read()).resolves.toMatchObject({
      circuit: {
        clears: { indigo: true, masters: true, hoenn: true },
        regionalChampions: { kanto: true, johto: true, hoenn: true },
        trainerRating: rating,
      },
    })

    await walkTo(game, 4, 5)
    const replayRating = await admitMasters(game, true)
    expect(replayRating).toBe(rating)
    await finishRoomChain(game, "masters", replayRating, true)
    await expect(game.state.read()).resolves.toMatchObject({
      circuit: { trainerRating: replayRating, clears: { masters: true }, run: { active: false } },
    })
  }, 600_000)

  it("keeps Hoenn admission levels through five battles, halls, and completion reload", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "hoenn-league-lobby", x: 9, y: 3 } },
      party: [{ species: "lapras", level: 100, moves: ["surf"] }],
      circuit: { badges: { hoenn: 8 } },
      // The Space Center is won and Steven is home, still owing HM Dive.
      story: {
        vars: { hoennStevensHouseState: 1 },
        flags: { hoennHideStevensHouseSteven: false },
      },
    })
    const rating = (await game.state.read()).circuit.trainerRating
    await acceptInvitation(game, "hoenn")
    await game.player.interact()
    await finishFieldScript(game, "Hoenn guards grant admission")
    await walkTo(game, 9, 2)
    await finishFieldScript(game, "Hoenn event acceptance")
    const accepted = (await game.state.read()).circuit.event
    expect(accepted.acceptedLeague).toBe("hoenn")
    expect(accepted.worldProgress).toBe(rating)
    expect(new Set(accepted.lineup.map((member) => member.characterId)).size).toBe(5)
    await walkNorthToMap(game, "hoenn-league-hall5")
    await walkNorthToMap(game, "league-sidney")
    // The room's frame script closes the entrance after the map first becomes ready.
    await game.wait.until(
      async () => (await game.story.var("hoennEliteFourState")) === 1,
      "Sidney entrance door closed",
    )
    await finishFieldScript(game, "Sidney entrance scene")
    await game.saveAndReload()
    const rooms = [
      "league-sidney",
      "league-phoebe",
      "league-glacia",
      "league-drake",
      "league-wallace",
    ] as const
    const halls = [
      "hoenn-league-hall1",
      "hoenn-league-hall2",
      "hoenn-league-hall3",
      "hoenn-league-hall4",
    ] as const
    for (const [index, room] of rooms.entries()) {
      if (index < 4) {
        await walkTo(game, 6, 6)
        await startTrainerBattle(game, room)
      } else {
        await startTrainerBattle(game, "automatic Wallace battle", false)
      }
      await expect(game.state.read()).resolves.toMatchObject({
        map: { name: room },
        battle: {
          enemy: {
            species: accepted.lineup[index]!.leadSpecies,
            level: accepted.lineup[index]!.leadLevel,
          },
        },
        circuit: {
          trainerRating: rating,
          clears: { hoenn: false },
          event: { id: accepted.id, worldProgress: rating, lineup: accepted.lineup },
          run: { active: true, stage: "hoenn", replay: false, ratingAtEntry: rating },
        },
      })
      await expectHallCondition(game, "hoenn", index)
      await game.battle.win()
      if (index === 4) break
      await finishVictoryScript(game, `${room} victory`)
      // Let the queued progress save return to the main loop before sending input.
      const victoryFrame = (await game.state.read()).frame
      await game.wait.until(
        (state) => state.frame > victoryFrame + 1 && state.ready && state.map.name === room,
        `${room} automatic save completed`,
        3_600,
      )
      await game.player.interact()
      await game.wait.until(
        (state) => state.dialogueOpen,
        `${room} defeated trainer dialogue opened`,
      )
      await finishFieldScript(game, `${room} defeated trainer dialogue`)
      await expect(game.state.read()).resolves.toMatchObject({
        map: { name: room },
        circuit: {
          run: { active: true, stage: "hoenn", replay: false, ratingAtEntry: rating },
          event: { id: accepted.id, acceptedLeague: "hoenn", lineup: accepted.lineup },
        },
      })
      await game.saveAndReload()
      await walkTo(game, 5, 6)
      await walkTo(game, 5, 3)
      await walkTo(game, 6, 3)
      await walkNorthToMap(game, halls[index]!)
      if (index < 3) await walkNorthToMap(game, rooms[index + 1]!)
      else {
        // Wallace's room starts its battle script immediately on entry.
        for (let attempt = 0; attempt < 400; attempt++) {
          if ((await game.state.read()).map.name === "league-wallace") break
          await game.player.move("up")
        }
      }
    }
    for (let attempt = 0; attempt < 900; attempt++) {
      const state = await game.state.read()
      if (state.ready && state.map.name === "ever-grande-city" && state.circuit.clears.hoenn) break
      await game.wait.frames(30)
      await game.controls.press("a")
    }
    await expect(game.state.read()).resolves.toMatchObject({
      map: { name: "ever-grande-city" },
      circuit: {
        clears: { indigo: false, masters: false, hoenn: true },
        run: { active: false },
        event: { id: 0, acceptedLeague: null },
      },
    })
    const completedRating = (await game.state.read()).circuit.trainerRating
    await game.saveAndReload()
    await expect(game.state.read()).resolves.toMatchObject({
      circuit: { trainerRating: completedRating, clears: { hoenn: true }, run: { active: false } },
    })

    // The win leaves Steven's Dive owed. He stands at home with his letter and Beldum still away.
    await expect(game.story.var("hoennStevensHouseState")).resolves.toBe(1)
    await game.player.warp("mossdeep-city", 19, 11, "up")
    await game.wait.forReady()
    await game.player.move("up")
    await game.wait.until(
      (state) => state.map.name === "mossdeep-stevens-house" && state.dialogueOpen,
      "Steven's Dive scene",
    )
    expect(
      (await game.state.read()).objects.some((object) => object.localId === 2 && object.visible),
    ).toBe(false)
    await game.wait.until(
      async (state) => {
        if (state.ready && !state.scriptActive && !state.controlsLocked) return true
        await game.controls.press("a")
        await game.wait.frames(20)
        return false
      },
      "Steven's Dive scene ended",
      3_600,
    )
    await expect(game.story.flag("hoennDiveAuthorized")).resolves.toBe(true)
    await expect(game.story.var("hoennStevensHouseState")).resolves.toBe(2)
  }, 600_000)

  it("clears a lost attempt before save/load and admits a fresh retry", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "indigo-league-lobby", x: 32, y: 4 } },
      party: [{ species: "pidgey", level: 1, moves: ["tackle"] }],
      circuit: { badges: { johto: 8 } },
    })
    const rating = await admitIndigo(game)
    const firstEventId = (await game.state.read()).circuit.event.id
    await walkTo(game, 6, 6)
    await startTrainerBattle(game, "losing Indigo attempt")
    for (let attempt = 0; attempt < 900; attempt++) {
      const state = await game.state.read()
      if (state.ready && state.map.name === "indigo-league-lobby") break
      await game.wait.frames(30)
      await game.controls.press("a")
    }
    await expect(game.state.read()).resolves.toMatchObject({
      map: { name: "indigo-league-lobby" },
      circuit: {
        trainerRating: rating,
        clears: { indigo: false },
        run: { active: false },
        event: { id: 0, acceptedLeague: null },
      },
    })
    await game.saveAndReload()
    await expect(game.story.var("leagueState")).resolves.toBe(1)
    expect(await admitIndigo(game)).toBe(rating)
    expect((await game.state.read()).circuit.event.id).toBeGreaterThan(firstEventId)
    await expect(game.story.var("leagueState")).resolves.toBe(1)
  }, 240_000)

  it("does not unlock Dojo Blue when the Indigo Champion battle starts or is lost", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "up", position: { map: "indigo-league-lobby", x: 32, y: 4 } },
      party: [{ species: "lapras", level: 100, moves: ["surf"] }],
      circuit: { badges: { johto: 8 } },
    })
    const rating = await admitIndigo(game)
    await finishRoomChain(game, "indigo", rating, false, "lose")
    await expect(game.state.read()).resolves.toMatchObject({
      map: { name: "indigo-league-lobby" },
      circuit: {
        trainerRating: rating,
        clears: { indigo: false },
        run: { active: false },
        event: { id: 0, acceptedLeague: null },
      },
    })
    await game.saveAndReload()
    await enterDojo(game)
    await expect(game.story.flag("hideDojoBlue")).resolves.toBe(true)
  }, 600_000)

  it("recovers inconsistent saved room progression without awarding a clear", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "indigo-league-lobby", x: 32, y: 4 } },
      party: [{ species: "lapras", level: 100, moves: ["surf"] }],
      circuit: { badges: { johto: 8 } },
    })
    const rating = await admitIndigo(game)
    const accepted = (await game.state.read()).circuit.event
    await game.story.setVar("leagueState", 6)
    await game.saveAndReload()
    await expect(game.state.read()).resolves.toMatchObject({
      map: { name: "indigo-league-lobby" },
      circuit: {
        trainerRating: rating,
        clears: { indigo: false },
        run: { active: false },
        event: accepted,
      },
    })
    await expect(game.story.var("leagueState")).resolves.toBe(1)
  })

  it("rejects a Hall of Fame injection without an admitted run", async () => {
    await finishPendingArrange(
      game,
      game.arrange({
        checkpoint: "new-bark-after-intro",
        player: { position: { map: "indigo-hall-of-fame", x: 5, y: 12 } },
        story: { vars: { leagueState: 6 } },
        party: [{ species: "lapras", level: 100 }],
        circuit: { badges: { kanto: 8, johto: 8, hoenn: 8 } },
      }),
      "invalid Hall of Fame recovery",
    )
    await finishFieldScript(game, "invalid Hall of Fame recovery")
    await expect(game.state.read()).resolves.toMatchObject({
      map: { name: "indigo-league-lobby" },
      circuit: {
        trainerRating: 160,
        clears: { indigo: false, masters: false, hoenn: false },
        run: { active: false },
      },
    })
  })

  it("denies entry below TR 80 and creates no event or run", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "indigo-league-lobby", x: 32, y: 4 } },
      circuit: { badges: { johto: 7 } },
    })
    const rating = (await game.state.read()).circuit.trainerRating
    for (let attempt = 0; attempt < 100; attempt++) {
      const state = await game.state.read()
      if (state.dialogueOpen) break
      await game.player.move("up")
    }
    await finishFieldScript(game, "denied Indigo admission")
    await expect(game.state.read()).resolves.toMatchObject({
      map: { name: "indigo-league-lobby" },
      circuit: {
        trainerRating: rating,
        clears: { indigo: false },
        run: { active: false },
        event: { id: 0, acceptedLeague: null },
      },
    })
  })

  it("keeps one accepted event while declining admission to another League", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { position: { map: "indigo-league-lobby", x: 32, y: 4 }, facing: "up" },
      party: [{ species: "lapras", level: 100 }],
      circuit: { badges: { johto: 4, hoenn: 4 }, clears: { indigo: true, hoenn: true } },
    })
    await acceptInvitation(game, "indigo")
    await walkTo(game, 32, 3)
    await finishFieldScript(game, "Indigo event acceptance")
    const accepted = (await game.state.read()).circuit.event
    expect(accepted.id).toBeGreaterThan(0)
    expect(accepted.acceptedLeague).toBe("indigo")
    await game.saveAndReload()
    await expect(game.state.read()).resolves.toMatchObject({ circuit: { event: accepted } })

    await game.player.warp("sevii-seven-island-house-room1", 4, 5, "up")
    await game.wait.forMap("sevii-seven-island-house-room1")
    await game.player.interact()
    await finishFieldScript(game, "Masters event elsewhere denial")
    await expect(game.state.read()).resolves.toMatchObject({
      map: { name: "sevii-seven-island-house-room1" },
      circuit: {
        leagues: { masters: "locked", hoenn: "cleared" },
        run: { active: false },
        event: accepted,
      },
    })

    await game.player.warp("indigo-league-lobby", 32, 4, "up")
    await game.wait.forMap("indigo-league-lobby")
    await walkTo(game, 32, 3)
    await finishFieldScript(game, "return to accepted Indigo event")
    await walkNorthToMap(game, "indigo-lorelei")
    await expect(game.state.read()).resolves.toMatchObject({
      circuit: { event: accepted, run: { active: true, stage: "indigo" } },
    })
  })
})
