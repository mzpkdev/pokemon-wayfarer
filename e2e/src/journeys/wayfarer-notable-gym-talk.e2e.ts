import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"

// A Gym Leader's own Gym (notable-world-simulation.md#interactions, "Own Gym"): while the Gym still owes the
// player something the script runs unchanged (here, the badge battle); once nothing is owed the talk is the
// friendship greeting, the Gym's existing post-battle line and the farewell. After the badge the leader offers one
// rematch a day (gym-leader-rematches.md): NO plays their decline line, a lost rematch blacks out and leaves the
// offer standing, a won one pays prize money and ends the day's offer, and the next day brings it back. Brock's Gym in Pewter.
const brockIntro = "PEWTER GYM LEADER"
const brockAgain = "Oh, hi again!"
const brockPostBattle = "The world is huge"
const brockBye = "keep your"
const brockRematch = "training hard"
const brockNo = "My rock-solid team"

const evidenceDirectory = process.env.E2E_EVIDENCE_DIR

// Presses through whatever the script shows until the field is free again; returns each distinct text seen.
const settle = async (game: GameSession, description: string): Promise<string[]> => {
  const seen: string[] = []
  for (let attempt = 0; attempt < 600; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.fullText && seen.at(-1) !== state.dialogue.fullText)
      seen.push(state.dialogue.fullText)
    if (state.ready && !state.dialogueOpen && !state.scriptActive && !state.battle.active)
      return seen
    if (state.battle.active || state.dialogueOpen || state.scriptActive || state.controlsLocked) {
      await game.wait.frames(20)
      await game.controls.press("a")
    } else await game.wait.frames(12)
  }
  throw new Error(
    `${description} did not release the field: ${JSON.stringify(await game.state.read())}`,
  )
}

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

// Talks to the leader and reads through until the YES/NO of an offer; returns each distinct text seen.
const talkUntilChoice = async (game: GameSession, description: string): Promise<string[]> => {
  const seen: string[] = []
  await game.player.interact()
  for (let attempt = 0; attempt < 400; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.fullText && seen.at(-1) !== state.dialogue.fullText)
      seen.push(state.dialogue.fullText)
    if (state.choice.kind === "yes-no") return seen
    if (state.ready && !state.dialogueOpen && !state.scriptActive && seen.length > 0)
      throw new Error(`${description} ended without a YES/NO: ${JSON.stringify(seen)}`)
    if (state.dialogueOpen || state.scriptActive)
      await game.controls.press("a", { holdFrames: 1, releaseFrames: 1 })
    await game.wait.frames(20)
  }
  throw new Error(`${description} never reached a YES/NO: ${JSON.stringify(seen)}`)
}

// Answers YES to the offer on screen and presses through to the battle's action menu.
const acceptRematch = async (game: GameSession): Promise<void> => {
  await game.controls.press("a")
  for (
    let attempt = 0;
    attempt < 600 && (await game.state.read()).battle.ui !== "action-menu";
    attempt++
  ) {
    const state = await game.state.read()
    if (
      state.battle.ui === "text" ||
      (!state.battle.active && (state.dialogueOpen || state.scriptActive))
    )
      await game.controls.press("a", { holdFrames: 1, releaseFrames: 1 })
    else await game.wait.frames(4)
  }
  expect((await game.state.read()).battle.ui).toBe("action-menu")
}

// Presses through a lost battle's blackout until the player stands outside the Gym, recovered.
const finishBlackout = async (game: GameSession): Promise<void> => {
  for (let attempt = 0; attempt < 4_000; attempt++) {
    const state = await game.state.read()
    if (state.ready && !state.battle.active && state.map.name !== "pewter-gym") return
    if (state.battle.active || state.dialogueOpen || state.scriptActive) {
      await game.wait.frames(20)
      await game.controls.press("a")
    } else await game.wait.frames(12)
  }
  throw new Error(`the lost rematch did not black out: ${JSON.stringify(await game.state.read())}`)
}

// Talks to the leader with no offer expected; returns each distinct text seen until the field is free.
const talkThrough = async (game: GameSession): Promise<string[]> => {
  await game.player.interact()
  await game.wait.frames(120)
  const texts: string[] = []
  for (let attempt = 0; attempt < 400; attempt++) {
    const state = await game.state.read()
    if (state.choice.kind === "yes-no")
      throw new Error(`an unexpected offer: ${JSON.stringify(texts)}`)
    if (state.dialogue.fullText && texts.at(-1) !== state.dialogue.fullText)
      texts.push(state.dialogue.fullText)
    if (state.ready && !state.dialogueOpen && !state.scriptActive && texts.length > 0) break
    if (state.dialogueOpen || state.scriptActive)
      await game.controls.press("a", { holdFrames: 1, releaseFrames: 1 })
    await game.wait.frames(20)
  }
  return texts
}

describe.sequential("Wayfarer own-Gym talk", () => {
  let game: GameSession

  beforeAll(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("keeps the badge battle while owed, then offers one rematch a day, then greets and says goodbye", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      // Brock stands at (6, 5). His trade is already done, so after the badge he talks as every leader does.
      player: { facing: "up", position: { map: "pewter-gym", x: 6, y: 6 } },
      party: [{ species: "lapras", level: 100 }],
      story: { flags: { disableTrainers: true, pewterGymTradeCompleted: true } },
      determinism: { rngSeed: 1, textSpeed: "instant" },
    })

    // Unbeaten: the Gym script still owns the talk and starts the badge battle, with no greeting before it.
    await game.player.interact()
    const said: string[] = []
    for (let attempt = 0; attempt < 600; attempt++) {
      const state = await game.state.read()
      if (state.dialogue.fullText && said.at(-1) !== state.dialogue.fullText)
        said.push(state.dialogue.fullText)
      if (state.battle.ui === "action-menu") break
      if (
        state.battle.ui === "text" ||
        (!state.battle.active && (state.dialogueOpen || state.scriptActive))
      )
        await game.controls.press("a", { holdFrames: 1, releaseFrames: 1 })
      else await game.wait.frames(4)
    }
    expect((await game.state.read()).battle.ui).toBe("action-menu")
    expect(said.join("\n")).toContain(brockIntro)
    expect(said.join("\n")).not.toContain(brockAgain)
    await capture(game, "gym-talk-1-unbeaten-battle")

    await game.battle.win()
    await settle(game, "Brock's win")
    expect(await game.story.flag("defeatedPewterGym")).toBe(true)

    // Beaten, with today's rematch on offer: the greeting, Brock's rematch line and YES/NO. NO plays his NO line
    // and the farewell, and starts nothing.
    const moneyBefore = (await game.state.read()).money
    const offer = await talkUntilChoice(game, "Brock's first rematch offer")
    await capture(game, "gym-talk-2-rematch-offer")
    expect(offer[0]).toContain(brockAgain)
    expect(offer.join("\n")).toContain(brockRematch)
    await game.controls.press("b")
    const declined = await settle(game, "the declined rematch")
    expect(declined.join("\n")).toContain(brockNo)
    expect(declined.at(-1)).toContain(brockBye)
    expect((await game.state.read()).money).toBe(moneyBefore)

    // YES, then a loss: the usual blackout, and the day's offer still stands.
    await talkUntilChoice(game, "Brock's rematch offer before the loss")
    await acceptRematch(game)
    await game.battle.lose()
    await finishBlackout(game)
    expect((await game.state.read()).party.every((mon) => !mon.fainted)).toBe(true)
    await game.player.warp("pewter-gym", 6, 6, "up")
    const afterLoss = await talkUntilChoice(game, "Brock's rematch offer after the loss")
    expect(afterLoss.join("\n")).toContain(brockRematch)

    // YES: a battle at his rematch encounter, which pays prize money and ends with the farewell.
    const moneyBeforeWin = (await game.state.read()).money
    await acceptRematch(game)
    await capture(game, "gym-talk-3-rematch-battle")
    await game.battle.win()
    const afterWin = await settle(game, "Brock's rematch win")
    expect(afterWin.at(-1)).toContain(brockBye)
    expect((await game.state.read()).money).toBeGreaterThan(moneyBeforeWin)

    // Won today, nothing owed: greeting by friendship, the existing line, the farewell.
    const texts = await talkThrough(game)
    await capture(game, "gym-talk-4-after-rematch")
    expect(texts).toHaveLength(3)
    expect(texts[0]).toContain(brockAgain)
    expect(texts[1]).toContain(brockPostBattle)
    expect(texts[2]).toContain(brockBye)

    // The next day brings the offer back.
    await game.clock.advanceDays(1)
    await game.wait.frames(600)
    const nextDay = await talkUntilChoice(game, "Brock's next-day rematch offer")
    expect(nextDay.join("\n")).toContain(brockRematch)
    await game.controls.press("b")
    await settle(game, "the next day's declined rematch")
  })
})
