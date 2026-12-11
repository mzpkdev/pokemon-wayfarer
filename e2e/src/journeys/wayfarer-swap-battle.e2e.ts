import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type RunningSkyEmu } from "../harness/skyemu/server"

// Swap battle engine (.product/roadmap/specs/notable-haunts.md#swap-battle-engine). No haunt offers it yet, so the
// overworld debug menu's "Swap battle" entry (Scripts…) runs one against Brock with the party's first Pokémon: the
// player fights with Brock's ace (an Onix this early), Brock with a copy of the Lapras, and the party comes back.
const evidenceDirectory = process.env.E2E_EVIDENCE_DIR
const scriptsRow = 5 // "Scripts…" in the debug menu's main list
const swapRow = 6 // "Swap battle" in its Scripts list

const gameOf = (game: GameSession): RunningSkyEmu =>
  (game as unknown as { running: RunningSkyEmu }).running

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

const press = (game: GameSession, button: "a" | "down") =>
  game.controls.press(button, { holdFrames: 2, releaseFrames: 8 })

// Holds R and presses START, opens Scripts… and runs "Swap battle"; resolves at the battle's action menu.
const startSwap = async (game: GameSession): Promise<void> => {
  const client = gameOf(game).client
  await game.wait.forReady()
  await client.input({ R: 1 })
  await game.controls.press("start", { holdFrames: 2, releaseFrames: 2 })
  await client.input({ R: 0 })
  await game.wait.frames(30)
  for (let row = 0; row < scriptsRow; row++) await press(game, "down")
  await press(game, "a")
  await game.wait.frames(20)
  for (let row = 0; row < swapRow; row++) await press(game, "down")
  await press(game, "a")
  for (let attempt = 0; attempt < 600; attempt++) {
    const state = await game.state.read()
    if (state.battle.ui === "action-menu") return
    if (state.battle.ui === "text")
      await game.controls.press("a", { holdFrames: 1, releaseFrames: 1 })
    else await game.wait.frames(4)
  }
  throw new Error(
    `the swap battle never reached its action menu: ${JSON.stringify(await game.state.read())}`,
  )
}

// Presses through the battle's end and the script's last line until the field is free; returns the lines seen.
const settle = async (game: GameSession): Promise<string[]> => {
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
  await capture(game, "swap-stuck")
  throw new Error(
    `the swap battle did not release the field: ${JSON.stringify(await game.state.read())}`,
  )
}

describe.sequential("Wayfarer swap battle engine", () => {
  let game: GameSession

  beforeAll(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("lends the player Brock's ace, gives Brock the Lapras, and gives the party back won or lost", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "down", position: { map: "pewter-gym", x: 6, y: 8 } },
      // Fixture Pokémon know only the moves listed; Brock's copy of the Lapras needs one to fight with.
      party: [
        { species: "lapras", level: 30, moves: ["surf"] },
        { species: "pidgey", level: 12, moves: ["tackle"] },
      ],
      story: { flags: { disableTrainers: true, hideDojoBrock: true } },
      determinism: { rngSeed: 1, textSpeed: "instant" },
    })
    const before = (await game.state.read()).party

    // Won: during the battle the party is Brock's ace alone.
    await startSwap(game)
    const during = (await game.state.read()).party
    expect(during).toHaveLength(1)
    expect(during[0]!.species).toBe("onix")
    // Brock fights with a copy of the Lapras.
    expect((await game.state.read()).battle.enemy).toMatchObject({ species: "lapras", level: 30 })
    await capture(game, "swap-1-battle")
    await game.battle.win()
    expect((await settle(game)).join("\n")).toContain("Swap battle won.")
    expect((await game.state.read()).party).toEqual(before)
    expect(await game.story.flag("defeatedPewterGym")).toBe(false)
    await capture(game, "swap-2-after-win")

    // Lost: no whiteout, the player stays in the Gym, and the party comes back as it was.
    await startSwap(game)
    await game.battle.lose()
    expect((await settle(game)).join("\n")).toContain("Swap battle lost.")
    const after = await game.state.read()
    expect(after.party).toEqual(before)
    expect(after.map.name).toBe("pewter-gym")
    await capture(game, "swap-3-after-loss")
  })
})
