import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type RunningSkyEmu } from "../harness/skyemu/server"

// Handicap battle engine (.product/roadmap/specs/notable-haunts.md#handicap-engine). No haunt offers it yet, so the
// overworld debug menu's "Handicap battle" entry (Scripts…) runs one against Brock: the player's whole team against
// his lone ace, which opens with the totem aura. Brock gives one attempt, won or lost.
const evidenceDirectory = process.env.E2E_EVIDENCE_DIR
const scriptsRow = 5 // "Scripts…" in the debug menu's main list
const handicapRow = 7 // "Handicap battle" in its Scripts list

const gameOf = (game: GameSession): RunningSkyEmu =>
  (game as unknown as { running: RunningSkyEmu }).running

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

const press = (game: GameSession, button: "a" | "down") =>
  game.controls.press(button, { holdFrames: 2, releaseFrames: 8 })

// Holds R and presses START, opens Scripts… and runs "Handicap battle".
const runHandicap = async (game: GameSession): Promise<void> => {
  const client = gameOf(game).client
  await game.wait.forReady()
  await client.input({ R: 1 })
  await game.controls.press("start", { holdFrames: 2, releaseFrames: 2 })
  await client.input({ R: 0 })
  await game.wait.frames(30)
  for (let row = 0; row < scriptsRow; row++) await press(game, "down")
  await press(game, "a")
  await game.wait.frames(20)
  for (let row = 0; row < handicapRow; row++) await press(game, "down")
  await press(game, "a")
}

// Reads the battle's opening through to the action menu; returns the battle lines seen.
const toActionMenu = async (game: GameSession): Promise<string[]> => {
  const seen: string[] = []
  for (let attempt = 0; attempt < 600; attempt++) {
    const state = await game.state.read()
    if (state.battle.dialogue.text && seen.at(-1) !== state.battle.dialogue.text)
      seen.push(state.battle.dialogue.text)
    if (state.battle.ui === "action-menu") return seen
    if (state.battle.ui === "text")
      await game.controls.press("a", { holdFrames: 1, releaseFrames: 1 })
    else await game.wait.frames(4)
  }
  throw new Error(
    `the handicap battle never reached its action menu: ${JSON.stringify(await game.state.read())}`,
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
  await capture(game, "handicap-stuck")
  throw new Error(
    `the handicap battle did not release the field: ${JSON.stringify(await game.state.read())}`,
  )
}

describe.sequential("Wayfarer handicap battle engine", () => {
  let game: GameSession

  beforeAll(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  const arrange = () =>
    game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "down", position: { map: "pewter-gym", x: 6, y: 8 } },
      party: [
        { species: "lapras", level: 30, moves: ["surf"] },
        { species: "pidgey", level: 12, moves: ["tackle"] },
      ],
      story: { flags: { disableTrainers: true, hideDojoBrock: true } },
      determinism: { rngSeed: 1, textSpeed: "instant" },
    })

  it("pits the whole team against Brock's aura-boosted lone ace, once", async () => {
    await arrange()
    const before = (await game.state.read()).party

    // The player's own team; Brock's ace alone, flaring its aura before the first turn.
    await runHandicap(game)
    // Battle text wraps mid-sentence; read it as one line.
    const opening = (await toActionMenu(game)).join(" ").replace(/\s+/g, " ")
    expect(opening).toContain("ONIX’s aura flared to life!")
    for (const stat of ["ATTACK", "DEFENSE", "SPEED", "SP. ATK", "SP. DEF"])
      expect(opening).toContain(`ONIX’s ${stat} rose!`)
    expect(opening).not.toContain("ACCURACY")
    expect(opening).not.toContain("EVASIVENESS")
    const during = await game.state.read()
    expect(during.party).toEqual(before)
    expect(during.battle.enemy?.species).toBe("onix")
    await capture(game, "handicap-1-battle")
    await game.battle.win()
    expect((await settle(game)).join("\n")).toContain("Handicap battle won.")
    expect(await game.story.flag("defeatedPewterGym")).toBe(false)
    await capture(game, "handicap-2-after-win")

    // The attempt is spent: a second run is refused.
    await runHandicap(game)
    expect((await settle(game)).join("\n")).toContain("attempt is")
  })

  it("heals the party after a loss, with no whiteout", async () => {
    await arrange()
    await runHandicap(game)
    await toActionMenu(game)
    await game.battle.lose()
    expect((await settle(game)).join("\n")).toContain("Handicap battle lost.")
    const after = await game.state.read()
    expect(after.map.name).toBe("pewter-gym")
    expect(after.partyVitals.every((mon) => mon.hp > 0)).toBe(true)
    await capture(game, "handicap-3-after-loss")
  })
})
