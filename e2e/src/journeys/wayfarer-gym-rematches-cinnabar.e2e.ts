import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeEach, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type GameMap } from "../harness/game-session/catalog"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Blaine's Gym Leader rematch at the FRLG Cinnabar Gym (gym-leader-rematches.md). The journey wins the badge battle
// on the spot, as the player would, then talks again: a walker leader stays at home in his Gym right after his badge.
// The offer is a single battle; NO plays his NO voice bit.
const lines = {
  again: "Hah! You again! I know that spark!",
  opening: "A battle only",
  offer: "Want to have a rematch with me?",
  no: "Cold feet?",
  postBattle: "TM38 contains FIRE BLAST.",
  // HNS's offer, which hails the Kanto Champion; Blaine's own replaces it.
  hnsChampion: "KANTO CHAMPION",
}

// TRAINER_BLAINE_DOJO_HNS, the rematch's encounter.
const blaineDojo = 637
// gTrainerBattleParameter.params.opponentA, after the packed flag byte and objEventLocalIdA.
const opponentAOffset = 2
// The prize (GetTrainerMoneyToGive): 4 × the authored party's last level × the class's rate. TRAINER_BLAINE_DOJO_HNS's
// last POKéMON is Camerupt at 67 in trainers_hns.party, and a Kanto LEADER's rate is 25.
const rematchPrize = 4 * 67 * 25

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

describe.sequential("Wayfarer Cinnabar Gym rematch", () => {
  let game: GameSession

  beforeEach(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("Blaine offers a single-battle rematch after his badge: NO keeps it, a win pays and ends the day's offer", async () => {
    // Blaine stands at (5, 4).
    await arrangeAt(game, "cinnabar-gym-frlg", 5, 5)
    await game.player.interact()
    await pressToBattle(game, "Blaine's badge battle")
    await game.battle.win()
    await settle(game, "Blaine's badge and TM38")

    const offer = await talkUntilChoice(game, "Blaine's offer")
    await capture(game, "cinnabar-rematch-1-blaine-offer")
    expect(offer.join("\n")).toContain(lines.again)
    expect(offer.join("\n")).toContain(lines.opening)
    expect(offer.join("\n")).toContain(lines.offer)
    expect(offer.join("\n")).not.toContain(lines.hnsChampion)
    await game.controls.press("b")
    const declined = await settle(game, "Blaine's declined offer")
    expect(declined.join("\n")).toContain(lines.no)

    const moneyBefore = (await game.state.read()).money
    await talkUntilChoice(game, "Blaine's second offer")
    await game.controls.press("a")
    await pressToBattle(game, "Blaine's rematch")
    await capture(game, "cinnabar-rematch-2-blaine-battle")
    expect(await battleIsDouble(game)).toBe(false)
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    const opponent = await gameOf(game).client.readBytes(
      symbols.address("gTrainerBattleParameter") + opponentAOffset,
      2,
    )
    expect(opponent[0]! | (opponent[1]! << 8)).toBe(blaineDojo)
    await game.battle.win()
    await settle(game, "Blaine's rematch win")
    expect((await game.state.read()).money).toBe(moneyBefore + rematchPrize)

    // Won today: the ordinary own-Gym talk, his post-battle line, with no offer.
    const after = await talkThrough(game, "Blaine after the rematch")
    expect(after.join("\n")).toContain(lines.postBattle)
    expect(after.join("\n")).not.toContain(lines.offer)
  })
})
