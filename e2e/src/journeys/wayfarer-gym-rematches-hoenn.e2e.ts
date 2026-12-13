import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeEach, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type GameMap } from "../harness/game-session/catalog"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Hoenn's Gym Leader rematches (gym-leader-rematches.md). The journey wins the badge battle on the spot, as the
// player would, then talks again: the face-only leaders are at home whenever their Gym object stands. Roxanne's
// rematch is a single battle, as are all Hoenn's offered ones. Tate & Liza's double is held until it can be played
// (their double runs out of sprite slots at the player's send-out); its journey comes with it.
const lines = {
  roxanneOffer: "Shall we battle again?",
  roxanneNo: "revisit it later",
}

const evidenceDirectory = process.env.E2E_EVIDENCE_DIR
const battleTypeDouble = 1

const gameOf = (game: GameSession): RunningSkyEmu =>
  (game as unknown as { running: RunningSkyEmu }).running

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

// Presses through whatever the script shows until the field is free again; returns each distinct text seen.
const settle = async (game: GameSession, description: string): Promise<string[]> => {
  const seen: string[] = []
  for (let attempt = 0; attempt < 600; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.fullText && seen.at(-1) !== state.dialogue.fullText)
      seen.push(state.dialogue.fullText)
    if (state.ready && !state.dialogueOpen && !state.scriptActive && !state.battle.active)
      return seen
    if (state.choice.kind === "yes-no")
      throw new Error(`${description}: an unexpected YES/NO: ${JSON.stringify(seen)}`)
    // A in battle (the win shortcut ends it once the action menu takes an input); B outside it, so a press that
    // lands as the field frees up doesn't talk to the leader again.
    if (state.battle.active || state.dialogueOpen || state.scriptActive || state.controlsLocked) {
      await game.wait.frames(20)
      await game.controls.press(state.battle.active ? "a" : "b")
    } else await game.wait.frames(12)
  }
  throw new Error(
    `${description} did not release the field: ${JSON.stringify(await game.state.read())}`,
  )
}

// Presses through the talk until the battle's action menu.
const pressToBattle = async (game: GameSession, description: string): Promise<void> => {
  for (let attempt = 0; attempt < 1500; attempt++) {
    const state = await game.state.read()
    if (state.battle.ui === "action-menu") return
    if (state.battle.active || state.dialogueOpen || state.scriptActive)
      await game.controls.press("a", { holdFrames: 1, releaseFrames: 1 })
    else await game.wait.frames(4)
  }
  throw new Error(
    `${description} never reached a battle: ${JSON.stringify(await game.state.read())}`,
  )
}

// Talks to the leader and reads until the offer's YES/NO; returns each distinct text seen.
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

// Talks to the leader with no YES/NO expected; returns each distinct text seen until the field is free.
const talkThrough = async (game: GameSession, description: string): Promise<string[]> => {
  await game.player.interact()
  await game.wait.frames(60)
  return settle(game, description)
}

const battleIsDouble = async (game: GameSession): Promise<boolean> => {
  const address = (await readSkyEmuSymbols(requireSymbolsPath())).address("gBattleTypeFlags")
  const bytes = await gameOf(game).client.readBytes(address, 4)
  return (
    (new DataView(bytes.buffer, bytes.byteOffset, 4).getUint32(0, true) & battleTypeDouble) !== 0
  )
}

const hauntSlotsBytes = 16 * 3 // NOTABLE_HAUNT_OPEN_SLOTS of struct NotableHauntSlot

// Empties the haunt slots: a leader placed at a haunt is away from their Gym and offers nothing, and placement draws
// from the RNG.
const clearHaunts = async (game: GameSession): Promise<void> => {
  const symbols = await readSkyEmuSymbols(requireSymbolsPath())
  const client = gameOf(game).client
  const word = async (name: string, size: 2 | 4): Promise<number> => {
    const bytes = await client.readBytes(symbols.address(name), size)
    const view = new DataView(bytes.buffer, bytes.byteOffset, size)
    return size === 4 ? view.getUint32(0, true) : view.getUint16(0, true)
  }
  const haunts = (await word("gSaveBlock3Ptr", 4)) + (await word("gE2ENotableHauntsOffset", 2))
  await client.writeBytes(haunts, new Uint8Array(hauntSlotsBytes))
}

const arrangeAt = async (game: GameSession, map: GameMap, x: number, y: number): Promise<void> => {
  await game.arrange({
    checkpoint: "new-bark-after-intro",
    player: { facing: "up", position: { map, x, y } },
    party: [{ species: "lapras", level: 100 }],
    story: { flags: { disableEncounters: true, disableTrainers: true } },
    determinism: { rngSeed: 1, textSpeed: "instant" },
  })
  await clearHaunts(game)
}

describe.sequential("Wayfarer Hoenn Gym rematches", () => {
  let game: GameSession

  beforeEach(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("Roxanne offers a single-battle rematch after her badge: NO keeps it, a win pays and ends the day's offer", async () => {
    // Roxanne stands at (5, 2).
    await arrangeAt(game, "rustboro-gym", 5, 3)
    await game.player.interact()
    await pressToBattle(game, "Roxanne's badge battle")
    await game.battle.win()
    await settle(game, "Roxanne's badge and TM")

    const offer = await talkUntilChoice(game, "Roxanne's offer")
    await capture(game, "hoenn-rematch-1-roxanne-offer")
    expect(offer.join("\n")).toContain(lines.roxanneOffer)
    await game.controls.press("b")
    const declined = await settle(game, "Roxanne's declined offer")
    expect(declined.join("\n")).toContain(lines.roxanneNo)

    const moneyBefore = (await game.state.read()).money
    await talkUntilChoice(game, "Roxanne's second offer")
    await game.controls.press("a")
    await pressToBattle(game, "Roxanne's rematch")
    await capture(game, "hoenn-rematch-2-roxanne-battle")
    expect(await battleIsDouble(game)).toBe(false)
    await game.battle.win()
    await settle(game, "Roxanne's rematch win")
    expect((await game.state.read()).money).toBeGreaterThan(moneyBefore)

    // Won today: the ordinary own-Gym talk, with no offer.
    const after = await talkThrough(game, "Roxanne after the rematch")
    expect(after.join("\n")).not.toContain(lines.roxanneOffer)
  })
})
