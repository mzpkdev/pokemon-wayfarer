import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type BattleSpeed } from "../harness/game-session/features/arrange"
import { type GameState } from "../harness/game-session/features/state"

// BATTLE SPEED (.product/specs/battle-speed.md): a battle runs 1x, 2x or 3x battle ticks per
// frame. It plays the same battle at every speed, music keeps its tempo, one press is one action,
// and the option survives a save.
const speeds = [1, 2, 3] as const satisfies readonly BattleSpeed[]
// Frames the player waits at each menu before pressing. Waiting changes later rolls, so every
// speed waits the same.
const menuWait = 8
// Frames of music measured while the turn runs at speed.
const musicWindow = 40

type TurnRun = {
  rngAtFirstMenu: string
  rngAfterTurn: string
  playerHp: number
  enemyHp: number
  turnFrames: number
  turnLoops: number
  musicClockDelta: number
}

type BattleUi = GameState["battle"]["ui"]

// Polls every frame: a menu found a frame late would count one more choosing frame, and one
// more RNG advance, than at another speed. Messages that wait for a button (the intro's
// "You encountered...") get an A press when pressThroughText is set.
const waitForUi = async (
  game: GameSession,
  ui: BattleUi,
  { pressThroughText = false, maxFrames = 3_000 } = {},
): Promise<void> => {
  for (let elapsed = 0; elapsed <= maxFrames; elapsed++) {
    const current = (await game.state.read()).battle.ui
    if (current === ui) return
    if (pressThroughText && current === "text") await game.controls.press("a")
    else await game.wait.frames(1)
  }
  throw new Error(
    `battle ${ui} not reached in ${maxFrames} frames: ${JSON.stringify((await game.state.read()).battle.dialogue.text)}`,
  )
}

// Runs from the wild battle (or one a failed check left open) through the action menu, so the
// next arrange isn't refused as busy. The grid is FIGHT, BAG / POKEMON, RUN.
const runAway = 3
const leaveBattle = async (game: GameSession): Promise<void> => {
  if (!(await game.state.read()).battle.active) return
  for (let attempt = 0; attempt < 600; attempt++) {
    const state = await game.state.read()
    if (state.ready) return
    const { ui, cursor } = state.battle
    if (ui === "move-menu") await game.controls.press("b")
    else if (ui === "action-menu" && cursor === runAway) await game.controls.press("a")
    else if (ui === "action-menu")
      await game.controls.press(cursor !== null && cursor % 2 === 0 ? "right" : "down")
    else if (ui === "text") await game.controls.press("a")
    else await game.wait.frames(4)
  }
  throw new Error(
    `the battle did not return to the overworld: ${JSON.stringify((await game.state.read()).battle.ui)}`,
  )
}

const arrangeBattle = async (game: GameSession, battleSpeed?: BattleSpeed): Promise<void> => {
  await leaveBattle(game)
  await game.arrange({
    checkpoint: "new-bark-after-intro",
    player: { facing: "up", position: { map: "route-31", x: 23, y: 18 } },
    party: [{ species: "chikorita", level: 40, moves: ["tackle"] }],
    determinism: { rngSeed: 0x5eed, textSpeed: "instant", battleSpeed },
  })
  await game.wait.forReady()
}

// One Tackle turn against a wild Geodude, from its first action menu to the next.
const playTackleTurn = async (
  game: GameSession,
  speed: BattleSpeed,
  { retiredFastBattlesOff = false } = {},
): Promise<TurnRun> => {
  await arrangeBattle(game, speed)
  if (retiredFastBattlesOff) await game.battle.setRetiredFastBattlesOff(true)
  await game.battle.startWild({ species: "geodude", level: 30, moves: ["tackle"] })

  await waitForUi(game, "action-menu", { pressThroughText: true })
  const rngAtFirstMenu = await game.battle.rngState()
  await game.wait.frames(menuWait)
  await game.controls.press("a") // FIGHT
  await waitForUi(game, "move-menu")
  await game.wait.frames(menuWait)

  const start = game.measuredFrames()
  const startLoop = (await game.state.read()).frame
  const musicBefore = await game.battle.musicClock()
  await game.controls.press("a") // Tackle
  await game.wait.frames(musicWindow - (game.measuredFrames() - start))
  const musicClockDelta = (await game.battle.musicClock()) - musicBefore
  await waitForUi(game, "action-menu")
  const turnFrames = game.measuredFrames() - start
  const turnLoops = (await game.state.read()).frame - startLoop

  const run = {
    rngAtFirstMenu,
    rngAfterTurn: await game.battle.rngState(),
    playerHp: await game.battle.battlerHp(0),
    enemyHp: await game.battle.battlerHp(1),
    turnFrames,
    turnLoops,
    musicClockDelta,
  }
  await leaveBattle(game)
  return run
}

describe.sequential("Wayfarer battle speed", () => {
  let game: GameSession
  const runs = new Map<BattleSpeed, TurnRun>()

  beforeAll(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("starts a new game at 2x", async () => {
    await arrangeBattle(game)
    expect(await game.battle.savedSpeed()).toBe(2)
  })

  it("plays the same Tackle turn at 1x, 2x and 3x", async () => {
    for (const speed of speeds) runs.set(speed, await playTackleTurn(game, speed))
    const normal = runs.get(1)!
    console.info(
      "battle speed turns:",
      speeds.map((speed) => ({ speed, ...runs.get(speed)! })),
    )
    expect(normal.enemyHp).toBeGreaterThan(0)
    expect(normal.playerHp).toBeGreaterThan(0)
    for (const speed of speeds) {
      const run = runs.get(speed)!
      expect(run.rngAtFirstMenu, `${speed}x RNG at the first menu`).toBe(normal.rngAtFirstMenu)
      expect(run.rngAfterTurn, `${speed}x RNG after the turn`).toBe(normal.rngAfterTurn)
      expect(run.enemyHp, `${speed}x Geodude HP`).toBe(normal.enemyHp)
      expect(run.playerHp, `${speed}x Chikorita HP`).toBe(normal.playerHp)
    }
  })

  it("runs the turn in fewer frames at higher speeds", () => {
    const [normal, double, triple] = speeds.map((speed) => runs.get(speed)!.turnFrames)
    const frames = `turn frames at 1x/2x/3x: ${normal}/${double}/${triple}; main loops ${speeds.map((speed) => runs.get(speed)!.turnLoops).join("/")}`
    expect(double, frames).toBeLessThan(normal! * 0.7)
    // Measured 263/159/126: the cries, sound waits and menus stay at 1x, and 3x drops some
    // frames to CPU load.
    expect(triple, frames).toBeLessThan(double!)
    expect(triple, frames).toBeLessThan(normal! * 0.55)
  })

  it("keeps the music at its normal tempo", () => {
    const normal = runs.get(1)!.musicClockDelta
    expect(normal).toBeGreaterThan(0)
    for (const speed of speeds) {
      const delta = runs.get(speed)!.musicClockDelta
      expect(
        Math.abs(delta - normal),
        `${speed}x music clock delta ${delta} vs ${normal}`,
      ).toBeLessThanOrEqual(1)
    }
  })

  it("skips battle pauses for a save that stored FAST BATTLES Off", async () => {
    // FAST BATTLES is hidden and always on: the retired Off bit changes nothing.
    const retiredOff = await playTackleTurn(game, 2, { retiredFastBattlesOff: true })
    const double = runs.get(2)!
    expect(retiredOff.turnFrames).toBe(double.turnFrames)
    expect(retiredOff.rngAfterTurn).toBe(double.rngAfterTurn)
    expect(retiredOff.enemyHp).toBe(double.enemyHp)
  })

  it("takes one press as one action at 3x", async () => {
    await arrangeBattle(game, 3)
    await game.battle.startWild({ species: "geodude", level: 30, moves: ["tackle"] })
    await waitForUi(game, "action-menu", { pressThroughText: true })
    await game.controls.press("a") // FIGHT, held two frames
    await waitForUi(game, "move-menu")
    await game.wait.frames(30)
    // The press opened the move menu and did not also choose a move.
    expect((await game.state.read()).battle.ui).toBe("move-menu")
    await leaveBattle(game)
  })

  it("keeps the chosen speed across a save", async () => {
    await arrangeBattle(game, 3)
    expect(await game.battle.savedSpeed()).toBe(3)
    await game.saveAndReload()
    expect(await game.battle.savedSpeed()).toBe(3)
  })
})
