import { type GameSession } from "../harness/game-session"

/** Use the first move until a legendary flees, then finish its field script. */
export const driveOffLegendary = async (game: GameSession): Promise<void> => {
  // battle.win() injects a debug victory and skips the HP write under test.
  let sawCling = false
  let sawFlee = false
  let sawRest = false
  for (let attempt = 0; attempt < 900; attempt++) {
    const state = await game.state.read()
    const text = state.battle.dialogue.text
    if (text.includes("clung on")) {
      if ((await game.battle.battlerHp(1)) !== 1)
        throw new Error("The legendary did not hold at 1 HP")
      sawCling = true
    }
    if (text.includes("fled!")) {
      if (!sawCling) throw new Error("The legendary fled before the cling-on message")
      sawFlee = true
    }
    if (state.dialogue.text.includes("gone for now")) sawRest = true
    if (!state.battle.active && state.ready && !state.dialogueOpen && !state.scriptActive) {
      if (!sawCling || !sawFlee || !sawRest)
        throw new Error(
          `Missing legendary messages: ${JSON.stringify({ sawCling, sawFlee, sawRest })}`,
        )
      return
    }
    if (state.battle.ui === "action-menu" || state.battle.ui === "move-menu")
      await game.controls.press("a")
    else if (state.battle.ui === "text" || state.dialogueOpen) await game.controls.press("a")
    else await game.wait.frames(12)
  }
  throw new Error(`The legendary did not flee: ${JSON.stringify(await game.state.read())}`)
}
