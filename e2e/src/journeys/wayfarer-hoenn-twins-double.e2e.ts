import { describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type GameState } from "../harness/game-session/features/state"

// Tate & Liza's Gym battle is the only Gym Leader double. Its four send-outs open four balls in
// quick succession, and their particles once filled every sprite slot, so the game halted with
// "Out of sprite slots" as the player's POKéMON came out. This journey plays the battle past the
// send-out and through a full turn. Instant text is the tightest timing measured: the player's
// balls open while the twins' particles are still on screen.

type BattleUi = GameState["battle"]["ui"]

// Presses A through the talk and the battle's messages until the battle shows `ui`.
const pressUntil = async (game: GameSession, ui: BattleUi, description: string): Promise<void> => {
  for (let attempt = 0; attempt < 1_500; attempt++) {
    const state = await game.state.read()
    if (state.battle.active && state.battle.ui === ui) return
    if (state.battle.active ? state.battle.ui === "text" : state.dialogueOpen || state.scriptActive)
      await game.controls.press("a", { holdFrames: 1, releaseFrames: 1 })
    else await game.wait.frames(4)
  }
  throw new Error(`${description}: never reached ${ui}: ${JSON.stringify(await game.state.read())}`)
}

// FIGHT, then the only move. Teleport targets its user, so a double asks for no target.
const chooseTeleport = async (game: GameSession, battler: string): Promise<void> => {
  await pressUntil(game, "action-menu", `${battler}'s action menu`)
  await game.controls.press("a")
  await pressUntil(game, "move-menu", `${battler}'s move menu`)
  await game.controls.press("a")
}

describe("Wayfarer Hoenn: Tate & Liza's double", () => {
  it("sends out both sides' POKéMON and plays a full turn", { timeout: 300_000 }, async () => {
    const game = await GameSession.launch()
    try {
      await game.arrange({
        // Mossdeep's Gym is arranged from a Hoenn save, as the villain-order journey does.
        checkpoint: "hoenn-before-rescue",
        player: { facing: "up", position: { map: "mossdeep-gym", x: 23, y: 8 } },
        party: [
          { species: "salamence", level: 100, moves: ["teleport"] },
          { species: "salamence", level: 100, moves: ["teleport"] },
        ],
        story: { flags: { disableEncounters: true, disableTrainers: true } },
        determinism: { rngSeed: 1, textSpeed: "instant" },
      })
      await game.player.interact()

      // Turn 1: both POKéMON are out and the first can choose.
      await chooseTeleport(game, "The first SALAMENCE")
      await chooseTeleport(game, "The second SALAMENCE")
      // Turn 2: the turn played out and the battle asks again.
      await pressUntil(game, "action-menu", "The next turn")
      expect((await game.state.read()).battle.active).toBe(true)

      await game.battle.win()
      await game.controls.press("a")
      for (let attempt = 0; attempt < 600; attempt++) {
        const state = await game.state.read()
        if (!state.battle.active && state.ready && !state.dialogueOpen && !state.scriptActive) break
        if (state.battle.active || state.dialogueOpen || state.scriptActive)
          await game.controls.press(state.battle.active ? "a" : "b", {
            holdFrames: 1,
            releaseFrames: 1,
          })
        else await game.wait.frames(4)
      }
      expect((await game.state.read()).battle.active).toBe(false)
    } finally {
      await game.close()
    }
  })
})
