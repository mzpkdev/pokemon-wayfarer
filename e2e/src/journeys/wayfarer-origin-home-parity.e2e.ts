import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { describe, expect, it } from "webanvil/test"

import { GameSession, partyMenuActions } from "../harness/game-session"
import { decodeFieldMessageText, type GameState } from "../harness/game-session/features/state"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"
import { openFieldPartyMenuActions, selectFieldPartyAction } from "../playbooks/field-party-menu"
import {
  beginPalletOpening,
  receivePalletHomeEquipment,
  receivePalletStarter,
  resolvePalletBlueBattle,
} from "../playbooks/kanto-opening"
import { playThroughNewGameIntro } from "../playbooks/new-game-intro"

// Home and equipment parity across the three origins (#257, .product/specs/wayfarer-regional-start-choice.md
// "Shared equipment and local recovery"): every origin's Mom hands over the Pokégear and Running Shoes, offers
// the shared savings bank, and answers the phone with her own home's line; the home professor is a contact; a
// visitor who reaches New Bark can fly back there.
const momLocalId = 1
const homeEquipmentReceipt = 0x200 // PALLET_RECEIPT_HOME_EQUIPMENT
const dashFlag = 0x80 // PLAYER_AVATAR_FLAG_DASH
const menuActionPokenav = 3 // MENU_ACTION_POKENAV (src/start_menu.c)
const newBarkMapSection = 63
const canFlyMapSection = 2 // MAPSECTYPE_CITY_CANFLY

const bankMenuLine = "Is there anything else I can"
const bankGoodbye = "Take care, sweetie!"

const evidenceDirectory = process.env.E2E_EVIDENCE_DIR

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

const runningOf = (game: GameSession): RunningSkyEmu =>
  (game as unknown as { running: RunningSkyEmu }).running

const sceneFinished = (state: GameState): boolean =>
  state.ready && !state.scriptActive && !state.controlsLocked && !state.dialogueOpen

// Presses A through the current scene until the predicate holds; returns each distinct line seen.
const advanceUntil = async (
  game: GameSession,
  predicate: (state: GameState) => boolean,
  description: string,
): Promise<string[]> => {
  const seen: string[] = []
  for (let attempt = 0; attempt < 400; attempt++) {
    const state = await game.state.read()
    if (state.dialogue.fullText && seen.at(-1) !== state.dialogue.fullText)
      seen.push(state.dialogue.fullText)
    if (predicate(state)) return seen
    if (state.battle.active) throw new Error(`${description}: unexpected battle`)
    if (
      state.dialogueOpen ||
      state.dialogue.awaitingButton ||
      state.scriptActive ||
      state.controlsLocked
    )
      await game.controls.press("a")
    await game.wait.frames(12)
  }
  throw new Error(`${description}: ${JSON.stringify(await game.state.read())}`)
}

const expectNoArrivalScene = async (game: GameSession, description: string): Promise<void> => {
  await game.wait.frames(90)
  const state = await game.state.read()
  if (!sceneFinished(state))
    throw new Error(`${description}: an arrival scene played: ${JSON.stringify(state.dialogue)}`)
}

// Stands below Mom, facing her, and talks to her.
const talkToMom = async (game: GameSession): Promise<void> => {
  const state = await game.state.read()
  const mom = state.objects.find((object) => object.localId === momLocalId && object.visible)
  if (!mom || state.map.name === "unknown")
    throw new Error(`Mom is not here: ${JSON.stringify(state.objects)}`)
  await game.player.warp(state.map.name, mom.x, mom.y + 1, "up")
  await game.wait.frames(30)
  await game.player.interact()
}

const pickChoice = async (game: GameSession, index: number): Promise<void> => {
  for (let attempt = 0; attempt < 20; attempt++) {
    const cursor = (await game.state.read()).choice.cursor
    if (cursor === index) break
    await game.controls.press(cursor !== null && cursor > index ? "up" : "down")
    await game.wait.frames(8)
  }
  expect((await game.state.read()).choice.cursor).toBe(index)
  await game.controls.press("a")
}

// After Mom heals the party, her savings menu opens. Deposits ¥1 (the input starts at 1), checks
// the balance, and leaves.
const useMomBank = async (game: GameSession, description: string): Promise<void> => {
  const isMenu = (state: GameState) => state.choice.kind === "multichoice"
  const greeting = await advanceUntil(game, isMenu, `${description}: savings menu`)
  expect(greeting.join("\n")).toContain(bankMenuLine)
  const before = (await game.state.read()).money

  await pickChoice(game, 1) // DEPOSIT
  await game.wait.frames(60)
  await game.controls.press("a") // confirm the ¥1 the input starts at
  await advanceUntil(game, isMenu, `${description}: deposit`)
  expect((await game.state.read()).money).toBe(before - 1)

  await pickChoice(game, 0) // CHECK SAVINGS
  const balance = await advanceUntil(game, isMenu, `${description}: balance`)
  expect(balance.join("\n")).toMatch(/holding ¥1\b/)

  await game.controls.press("b")
  const goodbye = await advanceUntil(game, sceneFinished, `${description}: goodbye`)
  expect(goodbye.join("\n")).toContain(bankGoodbye)
}

// Start menu -> POKéGEAR -> MATCH CALL; calls the contact at `index` and returns what the call said.
const callContact = async (game: GameSession, index: number): Promise<string> => {
  const running = runningOf(game)
  const symbols = await readSkyEmuSymbols(requireSymbolsPath())
  await game.wait.forReady()
  await game.controls.press("start")
  await game.wait.frames(60)
  const actions = Array.from(
    await running.client.readBytes(symbols.address("sCurrentStartMenuActions"), 9),
  )
  const cursor = (await running.client.readBytes(symbols.address("sStartMenuCursorPos"), 1))[0]!
  const pokegear = actions.indexOf(menuActionPokenav)
  expect(pokegear).toBeGreaterThanOrEqual(0)
  for (let step = cursor; step < pokegear; step++) await game.controls.press("down")
  for (let step = cursor; step > pokegear; step--) await game.controls.press("up")
  await game.controls.press("a")
  await game.wait.frames(240)
  await capture(game, `call-${index}-1-pokegear`)
  await game.controls.press("down") // MAP, then MATCH CALL
  await game.wait.frames(20)
  await game.controls.press("a")
  await game.wait.frames(240)
  await capture(game, `call-${index}-2-contacts`)
  for (let step = 0; step < index; step++) {
    await game.controls.press("down")
    await game.wait.frames(20)
  }
  await game.controls.press("a") // CALL / CANCEL
  await game.wait.frames(30)
  await capture(game, `call-${index}-3-options`)
  await game.controls.press("a")
  let call = ""
  const pages = new Set<string>()
  for (let attempt = 0; attempt < 40; attempt++) {
    await game.wait.frames(30)
    call = decodeFieldMessageText(
      Array.from(await running.client.readBytes(symbols.address("gStringVar4"), 320)),
    )
    pages.add(call)
    await game.controls.press("a")
  }
  // Leave the Pokégear for the field.
  for (let press = 0; press < 30 && !(await game.state.read()).ready; press++) {
    await game.controls.press("b")
    await game.wait.frames(60)
  }
  await capture(game, `call-${index}-4-field`)
  await game.wait.forReady()
  return [...pages].join("\n")
}

describe.sequential("Wayfarer origin home parity", () => {
  it("a Kanto start gets the Pokégear and Running Shoes downstairs and can run", async () => {
    const game = await GameSession.launch()
    try {
      await playThroughNewGameIntro(game, "kanto", 1)
      const bedroom = await game.state.read()
      expect(bedroom.origin.runningShoes).toBe(false)
      expect(await game.story.flag("sharedPokegear")).toBe(false)

      // The real stairs: Mom's scene starts on arrival, before the player can move.
      await game.player.warp("reds-house-2f", 9, 3, "up")
      await game.player.move("up")
      const lines = (await receivePalletHomeEquipment(game)).join("\n")
      expect(lines).toContain("obtained the POKéGEAR")
      expect(lines).toContain("RUNNING SHOES")
      const after = await game.state.read()
      expect(after.origin.runningShoes).toBe(true)
      expect(after.origin.pallet.receipts & homeEquipmentReceipt).toBe(homeEquipmentReceipt)
      expect(after.origin.pallet.phase).toBe(0)
      expect(await game.story.flag("sharedPokegear")).toBe(true)
      expect(await game.story.flag("hasMatchCall")).toBe(true)
      expect(await game.story.flag("runningShoes")).toBe(true)

      // B held while walking runs.
      await game.player.warp("reds-house-1f", 9, 5, "left")
      await runningOf(game).client.input({ B: 1, Left: 1 })
      await game.wait.frames(10)
      const running = await game.state.read()
      await runningOf(game).client.input({ B: 0, Left: 0 })
      await game.wait.frames(30)
      expect(running.player.avatarFlags & dashFlag).toBe(dashFlag)

      // The scene never plays again, after a reload either.
      await game.saveAndReload()
      await game.player.warp("reds-house-1f", 9, 5, "down")
      await expectNoArrivalScene(game, "Red's house after the handoff")
      expect((await game.state.read()).origin.runningShoes).toBe(true)
    } finally {
      await game.close()
    }
  }, 600_000)

  it("a Kanto save from before Mom's handoff gets the gear in Pallet Town", async () => {
    const game = await GameSession.launch()
    try {
      await playThroughNewGameIntro(game, "kanto", 2)
      await game.player.warp("reds-house-2f", 9, 3, "up")
      await game.player.move("up")
      await receivePalletHomeEquipment(game)

      // Stand in the doorway, then make this a save from before the scene existed: no receipt, no
      // Pokégear, no shoes.
      await game.player.warp("reds-house-1f", 9, 7, "down")
      await game.wait.frames(30)
      const running = runningOf(game)
      const symbols = await readSkyEmuSymbols(requireSymbolsPath())
      const saveBlock3 = new DataView(
        (await running.client.readBytes(symbols.address("gSaveBlock3Ptr"), 4)).buffer,
      ).getUint32(0, true)
      const offset = new DataView(
        (await running.client.readBytes(symbols.address("gE2EPalletOpeningReceiptsOffset"), 2))
          .buffer,
      ).getUint16(0, true)
      const receipts = new DataView(
        (await running.client.readBytes(saveBlock3 + offset, 2)).buffer,
      ).getUint16(0, true)
      const cleared = receipts & ~homeEquipmentReceipt
      await running.client.writeBytes(
        saveBlock3 + offset,
        new Uint8Array([cleared & 0xff, cleared >> 8]),
      )
      for (const flag of [
        "sharedPokegear",
        "hasMatchCall",
        "pokegearMatchCall",
        "runningShoes",
        "receivedRunningShoes",
      ] as const)
        await game.story.setFlag(flag, false)
      await game.wait.frames(5)
      expect((await game.state.read()).origin.pallet.receipts & homeEquipmentReceipt).toBe(0)

      // Out the door: Mom catches up in Pallet Town.
      await game.player.move("down")
      const lines = (
        await advanceUntil(
          game,
          (state) =>
            state.map.name === "pallet-town" && state.origin.runningShoes && sceneFinished(state),
          "Pallet Town catch-up",
        )
      ).join("\n")
      expect(lines).toContain("You left without your POKéGEAR")
      expect(lines).toContain("RUNNING SHOES")
      const after = await game.state.read()
      expect(after.origin.pallet.receipts & homeEquipmentReceipt).toBe(homeEquipmentReceipt)
      expect(await game.story.flag("sharedPokegear")).toBe(true)
      expect(await game.story.flag("runningShoes")).toBe(true)

      // Home is quiet afterwards.
      await game.player.warp("reds-house-1f", 9, 5, "down")
      await expectNoArrivalScene(game, "Red's house after the catch-up")
    } finally {
      await game.close()
    }
  }, 600_000)

  it("the Kanto Mom heals and opens the savings bank after the first battle, and answers the phone", async () => {
    const game = await GameSession.launch()
    try {
      await beginPalletOpening(game, 1)
      await receivePalletStarter(game)
      await resolvePalletBlueBattle(game, "win")
      await game.player.warp("reds-house-1f", 9, 5, "down")
      await game.wait.frames(60)
      await talkToMom(game)
      await useMomBank(game, "Kanto Mom")

      // Mom is in the phone, with Pallet's line. From her own town she'd answer as nearby, so the
      // call goes out from Route 1, open now the first battle is over.
      await game.story.setFlag("disableEncounters", true)
      await game.player.warp("route-1", 20, 29, "up")
      await capture(game, "kanto-route-1-arrival")
      await advanceUntil(game, sceneFinished, "Route 1 arrival")
      const call = await callContact(game, 0)
      expect(call).toContain("PALLET TOWN")
    } finally {
      await game.close()
    }
  }, 900_000)

  it("the Johto Mom's bank works and a whiteout home lands beside her", async () => {
    const game = await GameSession.launch()
    try {
      await game.arrange({
        checkpoint: "new-bark-after-intro",
        player: { facing: "up", position: { map: "players-house-1f", x: 2, y: 3 } },
        party: [{ species: "cyndaquil", level: 5 }],
        // Past Mom's send-off (NewBarkTown_PlayersHouse_1F_MomEventScript_GoodLuck): she is back by the door.
        story: { flags: { momVisited: true }, vars: { newBarkTownState: 5 } },
        determinism: { rngSeed: 1, textSpeed: "instant" },
      })
      const home = await game.state.read()
      expect(home.origin.recovery.map).toBe("players-bedroom")
      await talkToMom(game)
      await useMomBank(game, "Johto Mom")

      // A whiteout before the first Center: the 2F recovery point respawns beside Mom, who heals.
      await game.player.warp("new-bark-town", 10, 12, "down")
      await game.battle.startWild({ species: "rattata", level: 2, moves: ["tackle"] })
      await game.battle.lose()
      for (let press = 0; press < 200 && (await game.state.read()).battle.active; press++) {
        await game.controls.press("a")
        await game.wait.frames(20)
      }
      const lines = (
        await advanceUntil(
          game,
          (state) => state.map.name === "players-house-1f" && sceneFinished(state),
          "Johto home whiteout",
        )
      ).join("\n")
      expect(lines).toContain("PROF. ELM")
      const respawned = await game.state.read()
      expect(respawned.player).toMatchObject({ x: 2, y: 3 })
      expect(respawned.partyVitals.every((mon) => mon.hp > 0)).toBe(true)
    } finally {
      await game.close()
    }
  }, 600_000)

  it("the Hoenn Mom's bank works, and Birch and Mom answer the phone with Hoenn lines", async () => {
    const game = await GameSession.launch()
    try {
      await game.arrange({
        checkpoint: "hoenn-before-rescue",
        party: [{ species: "mudkip", level: 5 }],
        story: { flags: { hoennRescuedBirch: true } },
        determinism: { rngSeed: 1, textSpeed: "instant" },
      })
      const home =
        (await game.state.read()).origin.gender === 1 ? "mays-house-1f" : "brendans-house-1f"
      await game.player.warp(home, 8, 8, "up")
      await game.wait.frames(60)
      await advanceUntil(game, sceneFinished, "Hoenn house arrival")
      await talkToMom(game)
      await useMomBank(game, "Hoenn Mom")

      // The phone as Birch's starter acknowledgement leaves it.
      for (const flag of [
        "hasMatchCall",
        "pokegearMatchCall",
        "sharedPokegear",
        "homeProfessorMatchCall",
      ] as const)
        await game.story.setFlag(flag, true)
      // The home professor comes before Mom in the list. Both live in Littleroot, where they'd answer
      // as nearby, so the calls go out from Route 101.
      await game.player.warp("route-101", 9, 19, "right")
      const birch = await callContact(game, 0)
      expect(birch).toContain("PROF. BIRCH: Ah")
      const mom = await callContact(game, 1)
      expect(mom).toContain("captivated by POKéMON")
    } finally {
      await game.close()
    }
  }, 600_000)

  it("a Hoenn visitor who reaches New Bark can fly back there", async () => {
    const game = await GameSession.launch()
    try {
      await game.arrange({
        checkpoint: "hoenn-before-rescue",
        player: { facing: "down", position: { map: "new-bark-town", x: 10, y: 12 } },
        party: [{ species: "pidgey", moves: ["fly"] }],
        story: { flags: { visitedNewBarkTown: false } },
      })
      expect(await game.story.flag("visitedNewBarkTown")).toBe(true)
      await openFieldPartyMenuActions(game)
      await selectFieldPartyAction(game, partyMenuActions.fly)
      let section = { mapSection: -1, mapSectionType: -1 }
      for (
        let elapsed = 0;
        elapsed < 600 && section.mapSection !== newBarkMapSection;
        elapsed += 4
      ) {
        await game.wait.frames(4)
        section = await game.regionMap.active().catch(() => section)
      }
      expect(section).toMatchObject({
        mapSection: newBarkMapSection,
        mapSectionType: canFlyMapSection,
      })
    } finally {
      await game.close()
    }
  }, 300_000)
})
