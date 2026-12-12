import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { decodeFieldMessageText } from "../harness/game-session/features/state"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Trade engine (the Notable haunts roadmap spec: Trade, Trade-back, and Engine notes "Trade engine"). No haunt offers
// a trade yet, so the overworld debug menu's "Trade with Brock" entry (Scripts…) runs one: Brock's offered filler for
// a party POKéMON of his type, through the in-game trade scene, then the trade-back.
const evidenceDirectory = process.env.E2E_EVIDENCE_DIR
const scriptsRow = 5 // "Scripts…" in the debug menu's main list
const tradeRow = 8 // "Trade with Brock" in its Scripts list

const gameOf = (game: GameSession): RunningSkyEmu =>
  (game as unknown as { running: RunningSkyEmu }).running

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

const press = (game: GameSession, button: "a" | "down") =>
  game.controls.press(button, { holdFrames: 2, releaseFrames: 8 })

// Holds R and presses START, opens Scripts… and runs "Trade with Brock".
const runTrade = async (game: GameSession): Promise<void> => {
  const client = gameOf(game).client
  await game.wait.forReady()
  await client.input({ R: 1 })
  await game.controls.press("start", { holdFrames: 2, releaseFrames: 2 })
  await client.input({ R: 0 })
  await game.wait.frames(30)
  for (let row = 0; row < scriptsRow; row++) await press(game, "down")
  await press(game, "a")
  await game.wait.frames(20)
  for (let row = 0; row < tradeRow; row++) await press(game, "down")
  await press(game, "a")
}

// Reads the proposal and answers YES (the default) until the storage screen opens; returns the proposal.
const acceptProposal = async (game: GameSession): Promise<string> => {
  let proposal = ""
  for (let attempt = 0; attempt < 300; attempt++) {
    const state = await game.state.read()
    if (state.storage.open) return proposal
    if (state.dialogue.fullText.includes("trade")) proposal = state.dialogue.fullText
    await game.wait.frames(20)
    await game.controls.press("a")
  }
  await capture(game, "trade-stuck-proposal")
  throw new Error(`the storage screen never opened: ${JSON.stringify(await game.state.read())}`)
}

// Reads the proposal and answers NO with B, which also reads the text through; returns the proposal.
const declineProposal = async (game: GameSession): Promise<string> => {
  let proposal = ""
  for (let attempt = 0; attempt < 300; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.fullText.includes("trade")) proposal = state.dialogue.fullText
    if (proposal && state.ready && !state.dialogueOpen && !state.scriptActive) return proposal
    if (state.storage.open) throw new Error("the storage screen opened on a declined trade")
    await game.wait.frames(20)
    await game.controls.press("b")
  }
  await capture(game, "trade-stuck-decline")
  throw new Error(
    `the declined trade did not release the field: ${JSON.stringify(await game.state.read())}`,
  )
}

// Picks the first party POKéMON on the selection screen: the party button, the slot, then SELECT.
const pickFirstPartyMon = async (game: GameSession, evidence: string): Promise<void> => {
  await game.storage.waitForReady()
  for (let row = 0; row < 5; row++) {
    await game.controls.press("down")
    await game.wait.frames(30)
  }
  await game.controls.press("a")
  await game.wait.until(
    (state) => state.storage.ready && state.storage.cursor.area === 1,
    "the party on the selection screen",
  )
  await game.wait.frames(30)
  await capture(game, evidence)
  await game.controls.press("a")
  await game.wait.until((state) => state.storage.ui === "mon-menu", "the picked POKéMON's menu")
  await game.wait.frames(60)
  await game.controls.press("a")
  await game.storage.waitForClosed()
}

// Presses A through the trade scene, any trade evolution, and the script's last line until the field is free;
// returns the lines seen. B is never pressed, so an evolution is never cancelled.
const settle = async (game: GameSession): Promise<string[]> => {
  const seen: string[] = []
  for (let attempt = 0; attempt < 1500; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.fullText && seen.at(-1) !== state.dialogue.fullText)
      seen.push(state.dialogue.fullText)
    if (state.ready && !state.dialogueOpen && !state.scriptActive) return seen
    await game.wait.frames(20)
    await game.controls.press("a")
  }
  await capture(game, "trade-stuck")
  throw new Error(`the trade did not release the field: ${JSON.stringify(await game.state.read())}`)
}

// A party POKéMON's unencrypted head (struct BoxPokemon): personality and OT ID, the nickname, and the OT name.
const monSize = 100 // sizeof(struct Pokemon)
const nicknameOffset = 8
const nicknameLength = 10
const otNameOffset = 20
const otNameLength = 7

type MonIdentity = { personality: number; otId: number; nickname: string; otName: string }

const readIdentity = async (
  game: GameSession,
  party: string,
  index: number,
): Promise<MonIdentity> => {
  const symbols = await readSkyEmuSymbols(requireSymbolsPath())
  const bytes = await gameOf(game).client.readBytes(
    symbols.address(party) + index * monSize,
    otNameOffset + otNameLength,
  )
  const word = (at: number) =>
    (bytes[at]! | (bytes[at + 1]! << 8) | (bytes[at + 2]! << 16) | (bytes[at + 3]! << 24)) >>> 0
  const text = (at: number, length: number) =>
    decodeFieldMessageText([...bytes.slice(at, at + length), 0xff])
  return {
    personality: word(0),
    otId: word(4),
    nickname: text(nicknameOffset, nicknameLength),
    otName: text(otNameOffset, otNameLength),
  }
}

// Talks to Brock and reads the badge battle's opening through to the action menu.
const startBrocksBattle = async (game: GameSession): Promise<void> => {
  await game.player.interact()
  for (let attempt = 0; attempt < 600; attempt++) {
    const state = await game.state.read()
    if (state.battle.ui === "action-menu") return
    if (
      state.battle.ui === "text" ||
      (!state.battle.active && (state.dialogueOpen || state.scriptActive))
    )
      await game.controls.press("a", { holdFrames: 1, releaseFrames: 1 })
    else await game.wait.frames(4)
  }
  await capture(game, "trade-stuck-battle")
  throw new Error(
    `Brock's battle never reached its action menu: ${JSON.stringify(await game.state.read())}`,
  )
}

describe.sequential("Wayfarer notable trade engine", () => {
  let game: GameSession

  beforeAll(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("trades a Graveler to Brock for his filler, then trades it back, and it evolves on arrival", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: { facing: "down", position: { map: "pewter-gym", x: 6, y: 8 } },
      party: [
        { species: "graveler", level: 30, moves: ["tackle"] },
        { species: "pikachu", level: 20, moves: ["tackle"] },
      ],
      story: { flags: { disableTrainers: true } },
      determinism: { rngSeed: 1, textSpeed: "instant" },
    })

    // The trade: Brock offers his Omanyte; the Graveler (Rock/Ground, Golem's 495) is his type and a fair trade.
    await runTrade(game)
    expect(await acceptProposal(game)).toContain("OMANYTE")
    await pickFirstPartyMon(game, "trade-1-selection")
    expect((await settle(game)).join("\n")).toContain("A fair trade.")
    let party = (await game.state.read()).party
    expect(party.map((mon) => mon.species)).toEqual(["omanyte", "pikachu"])
    await capture(game, "trade-2-after-trade")

    // The trade-back: only the received Omanyte can go, and the Graveler comes back by the trade scene, so it
    // evolves into Golem as any traded Graveler does.
    await runTrade(game)
    expect(await acceptProposal(game)).toContain("GRAVELER back")
    await pickFirstPartyMon(game, "trade-3-trade-back-selection")
    expect((await settle(game)).join("\n")).toContain("A fair trade.")
    party = (await game.state.read()).party
    expect(party.map((mon) => mon.species)).toEqual(["golem", "pikachu"])
    await capture(game, "trade-4-after-trade-back")

    // Brock no longer holds the player's POKéMON: he proposes a new trade, which B declines.
    await runTrade(game)
    expect(await declineProposal(game)).toContain("OMANYTE for one of yours")
    expect((await game.state.read()).party.map((mon) => mon.species)).toEqual(["golem", "pikachu"])
  })

  it("puts the traded POKéMON on Brock's team, read from the save after a reload", async () => {
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      // Brock stands at (6, 5); the dojo copy is hidden. At this TR his team reaches slot 5, the traded slot.
      player: { facing: "up", position: { map: "pewter-gym", x: 6, y: 6 } },
      party: [
        { species: "rhyperior", level: 40, moves: ["tackle"] },
        { species: "lapras", level: 100, moves: ["surf"] },
      ],
      story: {
        flags: { disableTrainers: true, hideDojoBrock: true },
        vars: { trainerRating: 250 },
      },
      determinism: { rngSeed: 1, textSpeed: "instant" },
    })
    const given = await readIdentity(game, "gPlayerParty", 0)
    expect(given.nickname).toBe("RHYPERIOR")

    // Rhyperior (Rock/Ground, 535) for Brock's Omastar: Rhyperior isn't on his team, so only the trade puts one
    // there.
    await runTrade(game)
    await acceptProposal(game)
    await pickFirstPartyMon(game, "trade-5-rhyperior-selection")
    expect((await settle(game)).join("\n")).toContain("A fair trade.")
    // Omastar isn't in the harness's species table; the Rhyperior is gone and the Lapras stays.
    expect((await game.state.read()).party.map((mon) => mon.species)).toEqual(["unknown", "lapras"])

    // Nothing of the trade survives in RAM but the save: the battle reads the record the reload brought back.
    await game.saveAndReload()
    await startBrocksBattle(game)
    await capture(game, "trade-6-brocks-battle")
    const team: MonIdentity[] = []
    for (let index = 0; index < 6; index++)
      team.push(await readIdentity(game, "gEnemyParty", index))
    const traded = team.filter(
      (mon) => mon.personality === given.personality && mon.otId === given.otId,
    )
    expect(traded).toHaveLength(1)
    expect(traded[0]!.nickname).toBe("RHYPERIOR")
    expect(traded[0]!.otName).toBe(given.otName)
    await game.battle.win()
  })
})
