import { type GameSession } from "../harness/game-session"

/** Use the first move until a legendary flees, then finish its field script. */
export const driveOffLegendary = async (game: GameSession): Promise<void> => {
  // battle.win() injects a debug victory and skips the HP write under test.
  let sawCling = false
  let sawFlee = false
  let sawRest = false
  for (let attempt = 0; attempt < 2400; attempt++) {
    const state = await game.state.read()
    const text = state.battle.dialogue.text.replace(/\s+/g, " ")
    if (text.includes("clung on")) {
      if ((await game.battle.battlerHp(1)) !== 1)
        throw new Error("The legendary did not hold at 1 HP")
      sawCling = true
    }
    if (text.includes("fled!")) {
      if (!sawCling) throw new Error("The legendary fled before the cling-on message")
      sawFlee = true
    }
    if (state.dialogue.text.replace(/\s+/g, " ").includes("gone for now")) sawRest = true
    if (!state.battle.active && state.ready && !state.dialogueOpen && !state.scriptActive) {
      if (!sawCling || !sawFlee || !sawRest)
        throw new Error(
          `Missing legendary messages: ${JSON.stringify({ sawCling, sawFlee, sawRest })}`,
        )
      return
    }
    if (state.battle.ui === "action-menu" || state.battle.ui === "move-menu")
      await game.controls.press("a")
    else if (!state.battle.active) await game.controls.press("a")
    // Fast battles skip message pauses. Sample each frame until both lines appear.
    else await game.wait.frames(sawFlee ? 12 : 1)
  }
  throw new Error(`The legendary did not flee: ${JSON.stringify(await game.state.read())}`)
}
