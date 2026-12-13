import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeEach, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type GameMap } from "../harness/game-session/catalog"
import { type GameState } from "../harness/game-session/features/state"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Hoenn's Gym Leader rematches (gym-leader-rematches.md). Each journey wins the badge battle on the spot, as the
// player would, then talks again: the face-only leaders are at home whenever their Gym object stands. Roxanne's
// rematch is a single battle, as are all but one; Tate & Liza's is their double, offered only to a party of two
// able POKéMON.
const lines = {
  roxanneOffer: "Shall we battle again?",
  roxanneNo: "revisit it later",
  twinsOffer: "our combination again?",
  // The need-two line's opening page; its later pages say there is only one that can battle.
  twinsNeedTwo: "To give us a rematch.",
}

const evidenceDirectory = process.env.E2E_EVIDENCE_DIR
// struct Pokemon: the BoxPokemon (80 bytes), status, level and mail, then the current HP.
const partyMonBytes = 100
const partyHpOffset = 86
const battleTypeDouble = 1
// TRAINER_TATE_AND_LIZA_2: Emerald's 794 past WAYFARER_HOENN_TRAINER_OFFSET (638).
const tateAndLiza2 = 794 + 638
// gTrainerBattleParameter.params.opponentA, after the packed flag byte and objEventLocalIdA.
const opponentAOffset = 2

type BattleUi = GameState["battle"]["ui"]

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

const arrangeAt = async (
  game: GameSession,
  map: GameMap,
  x: number,
  y: number,
  partySize = 1,
): Promise<void> => {
  await game.arrange({
    // Mossdeep's Gym is arranged from a Hoenn save, as the villain-order journey does.
    checkpoint: map === "mossdeep-gym" ? "hoenn-before-rescue" : "new-bark-after-intro",
    player: { facing: "up", position: { map, x, y } },
    party: Array.from({ length: partySize }, () => ({
      species: "lapras" as const,
      level: 100,
      moves: ["teleport" as const],
    })),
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

  it("Tate & Liza ask for two able POKéMON, then play their double to the end: a win pays and ends the day's offer", async () => {
    // The twins stand at (23, 7) and (24, 7).
    await arrangeAt(game, "mossdeep-gym", 23, 8, 2)
    await game.player.interact()
    await pressUntil(game, "action-menu", "Tate & Liza's badge battle")
    await game.battle.win()
    await settle(game, "Tate & Liza's badge and TM")

    // One able POKéMON (the second has fainted): the twins ask for two, with nothing to answer, and no battle.
    const client = gameOf(game).client
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    const secondHp = symbols.address("gPlayerParty") + partyMonBytes + partyHpOffset
    const hp = await client.readBytes(secondHp, 2)
    await client.writeBytes(secondHp, new Uint8Array([0, 0]))
    const needTwo = await talkThrough(game, "the twins with one able POKéMON")
    expect(needTwo.join("\n")).toContain(lines.twinsNeedTwo)
    expect(needTwo.join("\n")).not.toContain(lines.twinsOffer)
    expect((await game.state.read()).battle.active).toBe(false)

    // Two able POKéMON again: the offer, and their rematch double.
    await client.writeBytes(secondHp, hp)
    const moneyBefore = (await game.state.read()).money
    await talkUntilChoice(game, "the twins' offer")
    await capture(game, "hoenn-rematch-3-twins-offer")
    expect((await game.state.read()).dialogue.fullText).toContain(lines.twinsOffer)
    await game.controls.press("a")

    // Turn 1: all four POKéMON are out and the first of the player's can choose.
    await chooseTeleport(game, "The first LAPRAS")
    expect(await battleIsDouble(game)).toBe(true)
    const opponent = await client.readBytes(
      symbols.address("gTrainerBattleParameter") + opponentAOffset,
      2,
    )
    expect(opponent[0]! | (opponent[1]! << 8)).toBe(tateAndLiza2)
    await capture(game, "hoenn-rematch-4-twins-battle")
    await chooseTeleport(game, "The second LAPRAS")
    // Turn 2: the turn played out and the battle asks again.
    await pressUntil(game, "action-menu", "the twins' rematch, next turn")

    await game.battle.win()
    await settle(game, "the twins' rematch win")
    expect((await game.state.read()).money).toBeGreaterThan(moneyBefore)

    // Won today: the ordinary own-Gym talk, with no offer and no call for two.
    const after = await talkThrough(game, "the twins after the rematch")
    expect(after.join("\n")).not.toContain(lines.twinsOffer)
    expect(after.join("\n")).not.toContain(lines.twinsNeedTwo)
  })
})
