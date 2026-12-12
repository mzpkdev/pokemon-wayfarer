import { mkdir, writeFile } from "node:fs/promises"
import * as path from "node:path"

import { beforeAll, describe, expect, it } from "webanvil/test"

import { GameSession } from "../harness/game-session"
import { type ArrangeGame } from "../harness/game-session/features/arrange"
import { type Direction, type GameMap } from "../harness/game-session/catalog"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Notable haunt quests through to their reward (the notable haunts spec: "Quests", "Catch me one", "Quiz", "One on
// one", "Bring me", "Swap battle", "Handicap", "Egg sitting", "Courier", "Trade", "Wanted", "Rewards and claims"). Each
// journey pins a day and world progress (0 unless the haunt says otherwise) that places a trainer at the haunt
// (game/tools/notable_haunts/placement.py gives the same days), stands the player in front of them, and plays the
// quest. Each trainer's first reward-pool entry, an item, is open.
const trainerLocalId = 0xfb // LOCALID_NOTABLE_HAUNT_TRAINER
const openSlots = 16 // NOTABLE_HAUNT_OPEN_SLOTS
const hauntSlotBytes = 3 // struct NotableHauntSlot
const hauntMask = 0x7f // NotableHauntSlot.haunt
const claimedBit = 0x80 // NotableHauntSlot.claimed
const askedBit = 0x01 // NotableHauntSlot.asked, the third byte's lowest bit
const owedBit = 0x02 // NotableHauntSlot.owed, the third byte's next bit
const followUpBit = 0x04 // NotableHauntSlot.followUp, after it
const questHandicap = 12 // HAUNT_QUEST_HANDICAP
const questWanted = 9 // HAUNT_QUEST_WANTED
// The traded-slot records in PC storage: 16 of struct NotableTradedSlot, 40 bytes each, the species at byte 8 and,
// in the word at byte 36, the characterId (6 bits) and then the roster slot, counted from 1 (3 bits, 0 for a free
// record).
const tradeRecordCount = 16 // NOTABLE_TRADE_RECORD_COUNT
const tradeRecordBytes = 40
const speciesHorsea = 116 // SPECIES_HORSEA
const rewardCountersOffset = openSlots * hauntSlotBytes // NotableHauntState.rewardCounters, after the slots
const trainerBytes = 5 // (NOTABLE_HAUNT_TRAINER_COUNT + 7) / 8
// The slots and the per-trainer state after them: reward counters and eggs given (19 bytes each), then the
// outstanding egg, handicap attempted and handicap beaten bits (5 bytes each), then the Courier parcel (2 bytes).
const eggOutstandingOffset = openSlots * hauntSlotBytes + 19 + 19 // NotableHauntState.eggOutstanding
const courierOffset = eggOutstandingOffset + 3 * trainerBytes // NotableHauntState.courier
const hauntStateBytes = courierOffset + 2
const courierActive = 0x40 // NotableHauntCourier.active, after the 6-bit sender
const courierTrail = 0x80 // NotableHauntCourier.trail
const questPoints = 10 // NOTABLE_FRIENDSHIP_QUEST_POINTS
// struct Pokemon in the party: the 80-byte BoxPokemon (a 32-byte header, then four 12-byte substructs encrypted with
// the personality and the OT ID), then the party fields.
const partyMonBytes = 100
const boxMonBytes = 80
const secureOffset = 32
const substructBytes = 12
const checksumOffset = 28 // BoxPokemon.checksum
const headerFlagsOffset = 19 // BoxPokemon.isBadEgg, hasSpecies, isEgg, ...
const headerEggBit = 0x04 // BoxPokemon.isEgg
const substructEggBit = 0x40000000 // PokemonSubstruct3.isEgg, after the six 5-bit IVs in its second word
// Where substruct 3 sits, by personality % 24 (sSubstructOffsets[SUBSTRUCT_TYPE_3]).
const substruct3Order = [3, 2, 3, 2, 1, 1, 3, 2, 3, 2, 1, 1, 3, 2, 3, 2, 1, 1, 0, 0, 0, 0, 0, 0]

const brock = 1
const misty = 2
const giovanni = 8
const bugsy = 16
const erika = 4
const roxanne = 25
const brawly = 26
const norman = 29
const koga = 13
const lance = 14
const steven = 38
const janine = 5
const blue = 9

type Haunt = {
  haunt: number
  map: GameMap
  stand: { x: number; y: number }
  day: number
  trainer: number
  worldProgress?: number
  // Where the player talks from: below the stand facing up, unless that tile is water.
  from?: { x: number; y: number; facing: Direction }
}
const pewterMuseum: Haunt = {
  haunt: 4,
  map: "pewter-museum",
  stand: { x: 7, y: 4 },
  day: 4,
  trainer: giovanni,
}
const route1: Haunt = { haunt: 1, map: "route-1", stand: { x: 26, y: 34 }, day: 4, trainer: bugsy }
const viridianForest: Haunt = {
  haunt: 3,
  map: "viridian-forest",
  stand: { x: 39, y: 53 },
  day: 2,
  trainer: brock,
}
const fightingDojo: Haunt = {
  haunt: 13,
  map: "saffron-fighting-dojo",
  stand: { x: 12, y: 10 },
  day: 9,
  trainer: brawly,
}
// The Fighting Dojo as a Handicap haunt, through the quest test hook, with Koga placed there by hand: at world
// progress 0 his haunt TR is far enough ahead to pass the gate, and placement puts nobody who is there.
const dojoHandicap: Haunt = { ...fightingDojo, trainer: koga }
// The League plaza, Kanto's Handicap haunt, from the catalog: on day 5 placement seats Steven there at 8 badges
// (world progress 80) and Lance at 18 (130), each far enough ahead to pass the gate (placement.py's plaza scenes).
const leaguePlaza: Haunt = {
  haunt: 22,
  map: "route-23",
  stand: { x: 6, y: 10 },
  day: 5,
  trainer: steven,
  worldProgress: 80,
}
const leaguePlazaLance: Haunt = { ...leaguePlaza, trainer: lance, worldProgress: 130 }
// The Cinnabar shore's worked scenes: Blue there on day 9 at 5 badges (world progress 50), offering SCYTHER.
const cinnabarShore: Haunt = {
  haunt: 18,
  map: "cinnabar-island-frlg",
  stand: { x: 16, y: 14 },
  day: 9,
  trainer: blue,
  worldProgress: 50,
  // Below the stand is the sea, and the buddy stands to its right: the player comes from the sand on its left.
  from: { x: 15, y: 14, facing: "right" },
}
const soulHouse: Haunt = {
  haunt: 9,
  map: "lavender-soul-house",
  stand: { x: 14, y: 9 },
  day: 7,
  trainer: janine,
}
const viridianCity: Haunt = {
  haunt: 2,
  map: "viridian-city",
  stand: { x: 22, y: 28 },
  day: 6,
  trainer: misty,
}
// Johto's Ilex Forest: Misty there on day 8 at no badges (placement.py).
const ilexForest: Haunt = {
  haunt: 28,
  map: "ilex-forest",
  stand: { x: 20, y: 61 },
  day: 8,
  trainer: misty,
}
// Hoenn's Petalburg Woods: Bugsy there on day 12 at no badges (placement.py).
const petalburgWoods: Haunt = {
  haunt: 43,
  map: "petalburg-woods",
  stand: { x: 17, y: 35 },
  day: 12,
  trainer: bugsy,
}
// Sevii's Cape Brink: Erika there on day 7 at no badges (placement.py). The tile south of the standing tile is
// water, so the player talks from the north.
const capeBrink: Haunt = {
  haunt: 62,
  map: "sevii-two-island-cape-brink",
  stand: { x: 11, y: 18 },
  from: { x: 11, y: 17, facing: "down" },
  day: 7,
  trainer: erika,
}
const seafoam: Haunt = {
  haunt: 17,
  map: "seafoam-islands-1f-frlg",
  stand: { x: 8, y: 18 },
  day: 5,
  trainer: misty,
}

// The game prints an apostrophe as ’.
const lines = {
  quizDone: "All correct. You really know your stuff.",
  quizLoss: "Not quite. Brush up and try again.",
  catchDone: "That’s a fine one. Thanks for showing me.",
  // Route 1 has its own done line, which takes the place of Bring me's.
  bringDone: "Thanks. Training out here is hard on my team.",
  quizProposal: "Three questions on type matchups.",
  catchProposal: "A wild PIKACHU lives around here.",
  pichuProposal: "A wild PICHU lives around here.",
  wurmpleProposal: "A wild WURMPLE lives around here.",
  morpekoProposal: "A wild MORPEKO lives around here.",
  bringProposal: "Got a healing item on you? Bring me one.",
  oneOnOneProposal: "Your best POKéMON against",
  swapProposal: "One POKéMON each. Pick your best?",
  swapReveal: "Here’s the twist: you take",
  swapDone: "You made it listen. Not bad at all.",
  swapLoss: "It had a mind of its own. Try again?",
  handicapProposal: "Your whole team against my",
  handicapWon: "…Six against one, and you actually did it.",
  handicapLost: "Not bad for being outnumbered. Take this anyway.",
  handicapCallbackLost: "Come back when you can take me one-on-one.",
  kogaPraise: "Fwahahaha! You have the makings of a ninja!",
  handicapCallbackWon: "Still thinking about our six-on-one?",
  // From world progress 80 a stranger has heard of the player.
  stevenHeard: "I’ve heard of you! Like a rare gem!",
  stevenAsk: "Oh, pardon me. Something just occurred to me.",
  stevenYes: "Splendid. I’m glad you’re in.",
  stevenPraise: "Impressive. You and your POKéMON really shine.",
  stevenGift: "Take this HARD STONE. Think of it as a token of friendship.",
  stevenBye: "I’ll see you around. Take care.",
  lanceHeard: "Your name has reached even me.",
  lanceAsk: "You. Child. Pay attention.",
  lanceYes: "A fine answer.",
  lancePraise: "Remarkable. You have the heart of a dragon master.",
  lanceGift: "Take this DRAGON FANG. Use it well, as I know you will.",
  lanceBye: "Until next time. DRAGONITE, let’s go!",
  tradeProposal: "I’d trade SCYTHER for one of yours. Interested?",
  tradeBackProposal: "I’d trade HOUNDOUR back for the one you got from me.",
  tradeUnfair: "That’s not a fair trade.",
  tradeDone: "A fair trade. Look after that one.",
  blueYes: "Heh, knew you’d say yes!",
  blueNo: "Pfft. Whatever. Your loss!",
  bluePraise: "Not bad! ...For someone who isn’t me, anyway.",
  blueBye: "Smell ya later!",
  blueNotReady: "What, that’s it? You’re not ready. Come back later!",
  wantedProposal: "I’m looking for HORSEA. Got one to trade?",
  wantedTradeBack: "I’d trade HORSEA back for the one you got from me.",
  wantedOffer: "My NIDORINO for your HORSEA, then.",
  eggProposal: "Could you hold on to this egg for a while?",
  eggReceived: "received an EGG.",
  eggToPc: "There’s no room in the party. The EGG was sent to the PC.",
  eggAsk: "Still holding on to my egg?",
  eggStill: "Thanks for keeping it safe. Could you hold on to it a little longer?",
  eggTakenBack: "Of course. Thanks for looking after it.",
  eggExplained: "explained what happened…",
  eggWhat: "…You WHAT?!",
  eggGoodHands: "…Well. I hope it’s in good hands, wherever it is.",
  eggHatched: "It hatched?!",
  janinePraise: "Amazing! Father would be impressed. I am, too!",
  janineQuirk: "Sorry to disappoint you",
  janineBye: "Farewell! (Poof!)",
  courierTrail: "Still got my parcel?",
  courierReceived: "received the PARCEL.",
  courierDelivery: "A parcel from BROCK? For me? Thank you!",
  courierDeliveryNorman: "A parcel from NORMAN? For me? Thank you!",
  mistyNotReady: "Not yet! Come back when you’ve got some backbone!",
}

const evidenceDirectory = process.env.E2E_EVIDENCE_DIR

const gameOf = (game: GameSession): RunningSkyEmu =>
  (game as unknown as { running: RunningSkyEmu }).running

const capture = async (game: GameSession, name: string): Promise<void> => {
  if (!evidenceDirectory) return
  await mkdir(evidenceDirectory, { recursive: true })
  await writeFile(path.join(evidenceDirectory, `${name}.png`), await game.screenshot())
}

type Drive = {
  answer?: "yes" | "no"
  // The option to take at each multichoice prompt, by the prompt's index in the talk.
  choose?: (prompt: number) => number
  battle?: "win" | "lose"
  // A party-only pick (Trade): on each storage screen, the party's first POKéMON, then the trade scene. The
  // refused party slots must be dimmed: A on one opens no menu.
  partyPick?: boolean | { refused: number[] }
}
type Talk = { text: string; prompts: number; screens: string[] }

// Talks to the object in front of the player and drives the talk to its end: answers YES / NO, takes a
// multichoice option, picks the first entry on a pick screen (the Bag, the storage screen, the choose-party
// screen) with A, and ends a battle as asked. Returns each distinct text seen (line breaks as spaces), how many
// multichoice prompts were answered, and the screens that opened; captures each box and screen.
// Picks the first party POKéMON on the storage screen, as a party-only pick needs: down to the party button, the
// slot, then SELECT. Each refused slot is tried first: a dimmed POKéMON opens no menu.
const pickFirstPartyMon = async (
  game: GameSession,
  name: string,
  refused: number[] = [],
): Promise<void> => {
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
  await capture(game, `${name}-pick`)
  for (const slot of refused) {
    for (let i = 0; i < slot; i++) {
      await game.controls.press("down")
      await game.wait.frames(12)
    }
    await game.wait.until(
      (state) => state.storage.cursor.position === slot,
      `party slot ${slot} on the selection screen`,
    )
    await game.controls.press("a")
    await game.wait.frames(40)
    const state = await game.state.read()
    if (state.storage.ui === "mon-menu")
      throw new Error(`${name}: party slot ${slot} opened a menu; it should be dimmed`)
    await capture(game, `${name}-refused-${slot}`)
    for (let i = 0; i < slot; i++) {
      await game.controls.press("up")
      await game.wait.frames(12)
    }
    await game.wait.until(
      (state) => state.storage.cursor.position === 0,
      "party slot 0 on the selection screen",
    )
  }
  await game.controls.press("a")
  await game.wait.until((state) => state.storage.ui === "mon-menu", "the picked POKéMON's menu")
  await game.wait.frames(60)
  await game.controls.press("a")
  await game.storage.waitForClosed()
}

// The button waits inside one message: \l (0xfa) and \p (0xfb).
const pageBreaks = (raw: number[]): number =>
  raw.filter((byte) => byte === 0xfa || byte === 0xfb).length

const talk = async (game: GameSession, name: string, drive: Drive = {}): Promise<Talk> => {
  const seen: string[] = []
  const screens: string[] = []
  let prompts = 0
  let battled = false
  let picked = false
  // After a party pick: the dialogue sequence it left, so a field box that opens after it is told from the scene.
  let pickSequence: number | undefined
  let scene = false
  let offField = 0
  // A page break inside one message (\l scrolls, \p clears) waits in the text printer, which awaitingButton doesn't
  // report: a box that stays the same with no prompt turns a page while its message has page breaks left. Past them
  // the box waits on something else, such as a fanfare, and takes no press; only a box held far longer gets one, with
  // a warning, as no player would see a reason to press. A script that waits for a button twice on one message (a
  // msgbox's own wait, then another waitbuttonpress) fails the journey: the player would press for a box they had
  // already read.
  let printed = ""
  let still = 0
  let sequence = -1
  let pagesTurned = 0
  let held = 0
  let buttonSequence = -1
  await game.player.interact()
  await game.wait.frames(10)
  for (let attempt = 0; attempt < 1200; attempt++) {
    const state = await game.state.read()
    const mode = state.ui.mode
    offField = state.phase === "boot" ? offField + 1 : 0
    if (mode !== "overworld" && mode !== "dialogue" && screens.at(-1) !== mode) {
      screens.push(mode)
      await game.wait.frames(30)
      await capture(game, `${name}-screen-${screens.length}-${mode}`)
    }
    if (mode === "battle") {
      if (!battled && drive.battle) {
        battled = true
        await game.wait.frames(60)
        await capture(game, `${name}-battle`)
        await (drive.battle === "win" ? game.battle.win() : game.battle.lose())
      }
      // Finish the battle's own messages after the forced outcome.
      await game.controls.press("a")
      await game.wait.frames(20)
      continue
    }
    if (state.dialogue.text !== printed) {
      printed = state.dialogue.text
      still = 0
    }
    if (state.dialogue.sequence !== sequence) {
      sequence = state.dialogue.sequence
      pagesTurned = 0
      held = 0
    }
    const text = state.dialogue.fullText?.replace(/\s+/g, " ")
    if (text && seen.at(-1) !== text) {
      seen.push(text)
      picked = false
      await game.wait.frames(8)
      await capture(game, `${name}-${seen.length}`)
    }
    if (state.ready && !state.dialogueOpen && !state.scriptActive && !state.controlsLocked)
      return { text: seen.join("\n"), prompts, screens }
    if (state.choice.kind === "yes-no") {
      await game.wait.frames(8)
      await capture(game, `${name}-${seen.length}-yes-no`)
      await game.controls.press((drive.answer ?? "yes") === "yes" ? "a" : "b")
      await game.wait.frames(20)
    } else if (state.choice.kind === "multichoice") {
      const option = drive.choose?.(prompts) ?? 0
      await game.wait.frames(8)
      await capture(game, `${name}-${seen.length}-choice-${prompts}`)
      for (let i = state.choice.cursor ?? 0; i < option; i++) {
        await game.controls.press("down")
        await game.wait.frames(6)
      }
      prompts++
      await game.controls.press("a")
      await game.wait.frames(20)
    } else if (state.dialogue.awaitingButton) {
      // Only a message that waits for a button takes A, so no press runs on into the next line.
      if (state.dialogue.sequence === buttonSequence)
        throw new Error(`${name}: a second button wait on the same message: ${text}`)
      buttonSequence = state.dialogue.sequence
      await game.controls.press("a")
      await game.wait.frames(12)
    } else if (mode === "dialogue" && state.dialogueOpen && ++still >= 10) {
      still = 0
      if (pagesTurned < pageBreaks(state.dialogue.fullRawText)) {
        pagesTurned++
        await game.controls.press("a")
      } else if (++held >= 6) {
        held = 0
        console.warn(`${name}: pressed A on a box held with no wait to answer: ${text}`)
        await game.controls.press("a")
      }
      await game.wait.frames(12)
    } else if (mode === "storage" && drive.partyPick) {
      // Each pick screen in the talk gets its own pick; the screen has closed when this returns.
      await pickFirstPartyMon(game, name, drive.partyPick === true ? [] : drive.partyPick.refused)
      pickSequence = (await game.state.read()).dialogue.sequence
    } else if (state.phase === "boot" && pickSequence !== undefined) {
      // The trade scene, off the field: its own messages take A, as the player reads them through. Coming back
      // from the pick, the phase reads off the field for a few frames after the field's next box opens, so only a
      // screen that stays off the field, with no field box since the pick, gets a press; a field box waits for the
      // branches above, and their guard against a second wait on one message.
      if (offField >= 8 && state.dialogue.sequence === pickSequence) {
        if (!scene) {
          scene = true
          await capture(game, `${name}-scene`)
        }
        await game.controls.press("a")
        await game.wait.frames(20)
      } else await game.wait.frames(12)
    } else if (mode === "storage" || mode === "party-menu") {
      // A pick screen's menus take several presses: the first entry, then its first action.
      await game.controls.press("a")
      await game.wait.frames(20)
    } else if (state.phase === "boot") {
      // Off the field with no mode of its own: the Bag, which takes its pick with one A once it has faded in.
      if (!picked) {
        picked = true
        await game.wait.frames(40)
        await game.controls.press("a")
      }
      await game.wait.frames(20)
    } else await game.wait.frames(12)
  }
  throw new Error(`${name} did not release the field: ${JSON.stringify(await game.state.read())}`)
}

describe.sequential("Wayfarer notable haunt quests", () => {
  let game: GameSession
  let client: RunningSkyEmu["client"]
  let hauntsAddress: number
  let scoreAddress: number
  let numberShownAddress: number
  let introducedAddress: number
  let rewardCountersAddress: number

  // The test hook gives the Fighting Dojo the quest (gNotableHauntsDebugQuest), so a journey can place any trainer
  // there by hand; the League plaza plays it from the catalog.
  const forceHandicap = async (on: boolean): Promise<void> => {
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    await client.writeBytes(
      symbols.address("gNotableHauntsDebugHaunt"),
      new Uint8Array([on ? fightingDojo.haunt : 0]),
    )
    await client.writeBytes(
      symbols.address("gNotableHauntsDebugQuest"),
      new Uint8Array([on ? questHandicap : 0]),
    )
  }
  // The test hook makes the haunt a Wanted haunt after placement, which keeps its trainer.
  // A new arrange clears it.
  const forceWanted = async (haunt: Haunt): Promise<void> => {
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    await client.writeBytes(symbols.address("gNotableHauntsDebugHaunt"), new Uint8Array([haunt.haunt]))
    await client.writeBytes(symbols.address("gNotableHauntsDebugQuest"), new Uint8Array([questWanted]))
  }
  // The traded-slot records in use.
  const tradedSlots = async (): Promise<{ characterId: number; slot: number; species: number }[]> => {
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    const storage = new DataView(
      (await client.readBytes(symbols.address("gPokemonStoragePtr"), 4)).buffer,
    ).getUint32(0, true)
    const offset = new DataView(
      (await client.readBytes(symbols.address("gE2ENotableTradedSlotsOffset"), 4)).buffer,
    ).getUint32(0, true)
    const bytes = await client.readBytes(storage + offset, tradeRecordCount * tradeRecordBytes)
    const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength)
    const records = []
    for (let i = 0; i < tradeRecordCount; i++) {
      const word = view.getUint32(i * tradeRecordBytes + 36, true)
      const slot = (word >> 6) & 7
      if (slot !== 0)
        records.push({ characterId: word & 0x3f, slot, species: view.getUint16(i * tradeRecordBytes + 8, true) })
    }
    return records
  }
  // keepHaunts: the haunt state is put back as it was before the new game, as when the player comes back later.
  const arrange = async (
    haunt: Haunt,
    overrides: Partial<ArrangeGame> = {},
    { keepHaunts = false }: { keepHaunts?: boolean } = {},
  ): Promise<void> => {
    const from = haunt.from ?? { x: haunt.stand.x, y: haunt.stand.y + 1, facing: "up" as const }
    const kept = keepHaunts ? await client.readBytes(hauntsAddress, hauntStateBytes) : undefined
    await game.arrange({
      checkpoint: "new-bark-after-intro",
      player: {
        facing: from.facing,
        position: { map: haunt.map, x: from.x, y: from.y },
      },
      party: [{ species: "lapras", level: 100 }],
      story: { flags: { disableTrainers: true } },
      determinism: { rngSeed: 1, textSpeed: "instant" },
      ...overrides,
    })
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    client = gameOf(game).client
    const saveBlock3 = new DataView(
      (await client.readBytes(symbols.address("gSaveBlock3Ptr"), 4)).buffer,
    ).getUint32(0, true)
    const offset = async (name: string): Promise<number> =>
      new DataView((await client.readBytes(symbols.address(name), 2)).buffer).getUint16(0, true)
    hauntsAddress = saveBlock3 + (await offset("gE2ENotableHauntsOffset"))
    scoreAddress = saveBlock3 + (await offset("gE2ENotableFriendshipScoreOffset"))
    numberShownAddress = saveBlock3 + (await offset("gE2ENotableNumberShownOffset"))
    introducedAddress = saveBlock3 + (await offset("gE2ENotableIntroducedOffset"))
    rewardCountersAddress = hauntsAddress + rewardCountersOffset
    // The number handover counts as shown, so a +10 that reaches Friend plays no extra line.
    await client.writeBytes(numberShownAddress, new Uint8Array(trainerBytes).fill(0xff))
    // Each journey starts from fresh haunts: an earlier journey's claim or spent attempt doesn't carry over, and
    // placement draws from the catalog.
    await client.writeBytes(hauntsAddress, kept ?? new Uint8Array(hauntStateBytes))
    await forceHandicap(false)
    await game.dailySlots.pin({ day: haunt.day, worldProgress: haunt.worldProgress ?? 0 })
    await game.player.warp(haunt.map, from.x, from.y, from.facing)
    await game.wait.frames(30)
    const state = await game.state.read()
    expect(state.map.name).toBe(haunt.map)
    expect(state.objects.find((object) => object.localId === trainerLocalId)?.visible).toBe(true)
    expect((await slotOf(haunt.haunt))?.characterId).toBe(haunt.trainer)
  }

  const score = async (characterId: number): Promise<number> =>
    (await client.readBytes(scoreAddress + characterId - 1, 1))[0]!
  // A trainer's reward counter: 4 bits each, two to a byte, by characterId.
  const rewardCounter = async (characterId: number): Promise<number> => {
    const byte = (await client.readBytes(rewardCountersAddress + ((characterId - 1) >> 1), 1))[0]!
    return (characterId - 1) & 1 ? byte >> 4 : byte & 0x0f
  }
  const slotOf = async (
    haunt: number,
  ): Promise<
    { claimed: boolean; asked: boolean; owed: boolean; characterId: number } | undefined
  > => {
    const slots = await client.readBytes(hauntsAddress, openSlots * hauntSlotBytes)
    for (let i = 0; i < openSlots; i++) {
      const first = slots[i * hauntSlotBytes]!
      const second = slots[i * hauntSlotBytes + 1]!
      const third = slots[i * hauntSlotBytes + 2]!
      if ((first & hauntMask) === haunt)
        return {
          claimed: (first & claimedBit) !== 0,
          asked: (third & askedBit) !== 0,
          owed: (third & owedBit) !== 0,
          characterId: second & 0x3f,
        }
    }
    return undefined
  }
  const expectPaid = async (haunt: Haunt, scoreBefore: number): Promise<void> => {
    expect((await slotOf(haunt.haunt))?.claimed).toBe(true)
    expect(await rewardCounter(haunt.trainer)).toBe(1)
    expect(await score(haunt.trainer)).toBe(scoreBefore + questPoints)
  }

  // Makes the Fighting Dojo a Handicap haunt with Koga placed there, and reloads the map so he stands at it.
  const arrangeHandicap = async (overrides: Partial<ArrangeGame>): Promise<void> => {
    await arrange(fightingDojo, overrides)
    const slots = await client.readBytes(hauntsAddress, openSlots * hauntSlotBytes)
    for (let i = 0; i < openSlots; i++) {
      if ((slots[i * hauntSlotBytes]! & hauntMask) !== fightingDojo.haunt) continue
      const second = slots[i * hauntSlotBytes + 1]!
      await client.writeBytes(
        hauntsAddress + i * hauntSlotBytes + 1,
        new Uint8Array([(second & 0xc0) | koga]),
      )
    }
    await forceHandicap(true)
    const { map, stand } = fightingDojo
    await game.player.warp(map, stand.x, stand.y + 1, "up")
    await game.wait.frames(30)
    const state = await game.state.read()
    expect(state.objects.find((object) => object.localId === trainerLocalId)?.visible).toBe(true)
    expect((await slotOf(fightingDojo.haunt))?.characterId).toBe(koga)
  }

  // A party POKéMON's level (struct Pokemon.level, after the BoxPokemon and the status word).
  const partyLevel = async (position: number): Promise<number> => {
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    return (await client.readBytes(symbols.address("gPlayerParty") + position * 100 + 84, 1))[0]!
  }

  // A trainer's outstanding egg bit, by characterId.
  const eggOutstanding = async (characterId: number): Promise<boolean> => {
    const byte = (
      await client.readBytes(hauntsAddress + eggOutstandingOffset + ((characterId - 1) >> 3), 1)
    )[0]!
    return (byte & (1 << ((characterId - 1) & 7))) !== 0
  }
  // A later meeting with the same trainer at the haunt: a new placement, so the claim and every per-placement bit
  // clear (the follow-up, asked and owed bits), as NotableHaunts placement starts one.
  const nextMeeting = async (haunt: number): Promise<void> => {
    const slots = await client.readBytes(hauntsAddress, openSlots * hauntSlotBytes)
    for (let i = 0; i < openSlots; i++) {
      if ((slots[i * hauntSlotBytes]! & hauntMask) !== haunt) continue
      await client.writeBytes(hauntsAddress + i * hauntSlotBytes, new Uint8Array([haunt]))
      await client.writeBytes(
        hauntsAddress + i * hauntSlotBytes + 2,
        new Uint8Array([slots[i * hauntSlotBytes + 2]! & ~(followUpBit | askedBit | owedBit)]),
      )
    }
    const slot = await slotOf(haunt)
    expect(slot?.claimed).toBe(false)
  }

  // The egg in the party slot hatches in place, as hatching leaves it: the egg flag clears in the header and in
  // substruct 3 (met level stays 0, which marks a hatchling), and the checksum is taken again over the decrypted data.
  const hatchInParty = async (position: number): Promise<void> => {
    const symbols = await readSkyEmuSymbols(requireSymbolsPath())
    const address = symbols.address("gPlayerParty") + position * partyMonBytes
    const mon = await client.readBytes(address, boxMonBytes)
    const view = new DataView(mon.buffer, mon.byteOffset, mon.byteLength)
    const personality = view.getUint32(0, true)
    const key = (view.getUint32(4, true) ^ personality) >>> 0
    const words = Array.from(
      { length: (boxMonBytes - secureOffset) / 4 },
      (_, i) => (view.getUint32(secureOffset + 4 * i, true) ^ key) >>> 0,
    )
    const substruct3 = (substruct3Order[personality % 24]! * substructBytes) / 4
    expect((words[substruct3]! >>> 16) & 0x7f).toBe(0) // metLevel
    expect(words[substruct3 + 1]! & substructEggBit).not.toBe(0)
    words[substruct3 + 1] = (words[substruct3 + 1]! & ~substructEggBit) >>> 0
    const checksum = words.reduce((sum, word) => sum + (word & 0xffff) + (word >>> 16), 0) & 0xffff
    view.setUint16(checksumOffset, checksum, true)
    mon[headerFlagsOffset] = mon[headerFlagsOffset]! & ~headerEggBit
    words.forEach((word, i) => view.setUint32(secureOffset + 4 * i, (word ^ key) >>> 0, true))
    await client.writeBytes(address, mon)
    // A checksum the game rejects would make it a bad egg (bit 0 of the header flags).
    await game.wait.frames(4)
    expect((await client.readBytes(address + headerFlagsOffset, 1))[0]! & 0x01).toBe(0)
  }

  // A new placement for the same trainer: the claim and the owed bit clear, as placement clears them.
  const clearClaim = async (haunt: number): Promise<void> => {
    const slots = await client.readBytes(hauntsAddress, openSlots * hauntSlotBytes)
    for (let i = 0; i < openSlots; i++) {
      if ((slots[i * hauntSlotBytes]! & hauntMask) !== haunt) continue
      await client.writeBytes(hauntsAddress + i * hauntSlotBytes, new Uint8Array([haunt]))
      const third = slots[i * hauntSlotBytes + 2]!
      await client.writeBytes(
        hauntsAddress + i * hauntSlotBytes + 2,
        new Uint8Array([third & ~owedBit]),
      )
    }
  }

  beforeAll(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it("asks Giovanni's three type-matchup questions at the Pewter Museum and pays a NUGGET for all three", async () => {
    await arrange(pewterMuseum)
    const before = await score(giovanni)
    // The quiz asks the same questions while the aces don't change, so a wrong answer is tried again with the
    // next option; a wrong answer ends the attempt with the loss line and leaves the quest open.
    const answers: number[] = []
    let losses = 0
    let result: Talk | undefined
    for (let attempt = 0; attempt < 13; attempt++) {
      result = await talk(game, `quiz-${attempt + 1}`, { choose: (prompt) => answers[prompt] ?? 0 })
      expect(result.text).toContain(lines.quizProposal)
      if (result.text.includes(lines.quizDone)) break
      expect(result.text).toContain(lines.quizLoss)
      expect((await slotOf(pewterMuseum.haunt))?.claimed).toBe(false)
      expect(await score(giovanni)).toBe(before)
      losses++
      const failed = result.prompts - 1
      answers[failed] = (answers[failed] ?? 0) + 1
    }
    expect(result?.prompts).toBe(3)
    expect(result?.text).toContain(lines.quizDone)
    expect(result?.text).toMatch(/received (a |the )?NUGGET|obtained (a |the )?NUGGET|NUGGET/)
    expect(await game.inventory.count("nugget")).toBe(1)
    await expectPaid(pewterMuseum, before)
    // Paid this placement: the next talk is the greeting, QUIRK and BYE.
    const after = await talk(game, "quiz-after")
    expect(after.text).not.toContain(lines.quizProposal)
    expect(losses).toBeLessThanOrEqual(9)
  })

  it("keeps Bugsy's Bring me open on Route 1 while the Bag has no room for his reward", async () => {
    await arrange(route1, { bag: { items: { potion: 2 }, fullPockets: ["items"] } })
    const before = await score(bugsy)
    const full = await talk(game, "bring-full")
    expect(full.text).toContain(lines.bringProposal)
    expect(full.text).toContain(lines.bringDone)
    // SILVER POWDER waits: nothing is claimed, the POTION stays, and the next talk proposes again.
    expect(await game.inventory.count("silverPowder")).toBe(0)
    expect(await game.inventory.count("potion")).toBe(2)
    expect((await slotOf(route1.haunt))?.claimed).toBe(false)
    expect(await rewardCounter(bugsy)).toBe(0)
    expect(await score(bugsy)).toBe(before)
  })

  it("takes a POTION for Bugsy's Bring me on Route 1 and pays SILVER POWDER", async () => {
    await arrange(route1, { bag: { items: { potion: 2 } } })
    const before = await score(bugsy)
    const result = await talk(game, "bring")
    expect(result.text).toContain(lines.bringProposal)
    expect(result.text).toContain(lines.bringDone)
    expect(await game.inventory.count("silverPowder")).toBe(1)
    expect(await game.inventory.count("potion")).toBe(1)
    await expectPaid(route1, before)
  })

  it("answers NOT_READY for Bring me with no healing item, and opens no Bag", async () => {
    await arrange(route1, { bag: { items: {} } })
    const result = await talk(game, "bring-none")
    expect(result.text).toContain(lines.bringProposal)
    expect(result.text).not.toContain(lines.bringDone)
    expect((await slotOf(route1.haunt))?.claimed).toBe(false)
  })

  it("asks for a PIKACHU in Viridian Forest, then pays Brock for showing one", async () => {
    await arrange(viridianForest, {
      pc: {
        currentBox: 0,
        observedSlots: [{ box: 0, slot: 0, mon: { species: "pikachu", level: 12 } }],
      },
    })
    const before = await score(brock)
    const ask = await talk(game, "catch-ask")
    expect(ask.text).toContain(lines.catchProposal)
    expect((await slotOf(viridianForest.haunt))?.asked).toBe(true)
    expect(ask.screens).toEqual([])
    // The showing: the storage screen opens in place of the proposal, and the PIKACHU stays in its box.
    const show = await talk(game, "catch-show")
    expect(show.text).not.toContain(lines.catchProposal)
    expect(show.screens).toContain("storage")
    expect(show.text).toContain(lines.catchDone)
    expect(await game.inventory.count("pewterCrunchies")).toBe(1)
    expect((await game.storage.slot(0, 0)).mon).toMatchObject({ species: "pikachu" })
    await expectPaid(viridianForest, before)
    expect((await slotOf(viridianForest.haunt))?.asked).toBe(false)
  })

  it("asks for a PICHU in Ilex Forest, Johto's, then pays Misty for showing one", async () => {
    await arrange(ilexForest, {
      pc: {
        currentBox: 0,
        observedSlots: [{ box: 0, slot: 0, mon: { species: "pichu", level: 5 } }],
      },
    })
    const before = await score(misty)
    const ask = await talk(game, "ilex-ask")
    expect(ask.text).toContain(lines.pichuProposal)
    expect((await slotOf(ilexForest.haunt))?.asked).toBe(true)
    const show = await talk(game, "ilex-show")
    expect(show.screens).toContain("storage")
    expect(show.text).toContain(lines.catchDone)
    expect(await game.inventory.count("mysticWater")).toBe(1)
    expect((await game.storage.slot(0, 0)).mon).toMatchObject({ species: "pichu" })
    await expectPaid(ilexForest, before)
  })

  it("asks for a WURMPLE in Petalburg Woods, Hoenn's, then pays Bugsy for showing one", async () => {
    await arrange(petalburgWoods, {
      pc: {
        currentBox: 0,
        observedSlots: [{ box: 0, slot: 0, mon: { species: "wurmple", level: 5 } }],
      },
    })
    const before = await score(bugsy)
    const ask = await talk(game, "petalburg-ask")
    expect(ask.text).toContain(lines.wurmpleProposal)
    expect((await slotOf(petalburgWoods.haunt))?.asked).toBe(true)
    const show = await talk(game, "petalburg-show")
    expect(show.screens).toContain("storage")
    expect(show.text).toContain(lines.catchDone)
    // Bugsy's first reward-pool entry.
    expect(await game.inventory.count("silverPowder")).toBe(1)
    expect((await game.storage.slot(0, 0)).mon).toMatchObject({ species: "wurmple" })
    await expectPaid(petalburgWoods, before)
  })

  it("asks for a MORPEKO at Cape Brink, Sevii's, then pays Erika for showing one", async () => {
    await arrange(capeBrink, {
      pc: {
        currentBox: 0,
        observedSlots: [{ box: 0, slot: 0, mon: { species: "morpeko", level: 20 } }],
      },
    })
    const before = await score(erika)
    const ask = await talk(game, "cape-brink-ask")
    expect(ask.text).toContain(lines.morpekoProposal)
    expect((await slotOf(capeBrink.haunt))?.asked).toBe(true)
    const show = await talk(game, "cape-brink-show")
    expect(show.screens).toContain("storage")
    expect(show.text).toContain(lines.catchDone)
    // Erika's first reward-pool entry.
    expect(await game.inventory.count("roseIncense")).toBe(1)
    expect((await game.storage.slot(0, 0)).mon).toMatchObject({ species: "morpeko" })
    await expectPaid(capeBrink, before)
  })

  it("fights Misty's lead ace one on one at the Seafoam Islands and pays MYSTIC WATER for the win", async () => {
    await arrange(seafoam, {
      party: [
        { species: "lapras", level: 100 },
        { species: "pikachu", level: 30 },
      ],
    })
    const before = await score(misty)
    // A loss leaves the quest open and costs nothing.
    const lost = await talk(game, "one-on-one-loss", { battle: "lose" })
    expect(lost.text).toContain(lines.oneOnOneProposal)
    expect(lost.screens).toContain("party-menu")
    expect(lost.screens).toContain("battle")
    expect((await slotOf(seafoam.haunt))?.claimed).toBe(false)
    expect(await score(misty)).toBe(before)
    // A win completes it.
    const won = await talk(game, "one-on-one-win", { battle: "win" })
    expect(won.screens).toContain("battle")
    expect(await game.inventory.count("mysticWater")).toBe(1)
    await expectPaid(seafoam, before)
    // The party is whole again.
    const state = await game.state.read()
    expect(state.party.length).toBe(2)
  })

  it("swaps sides with Brawly at the Fighting Dojo, gives the party back untouched, and pays a BLACK BELT for the win", async () => {
    await arrange(fightingDojo, {
      party: [
        { species: "pikachu", level: 30 },
        { species: "lapras", level: 100 },
      ],
    })
    const before = await score(brawly)
    const partyOf = async () => {
      const state = await game.state.read()
      return { party: state.party, vitals: state.partyVitals }
    }
    const partyBefore = await partyOf()
    // A loss: the reveal, the battle with the sides swapped, then the loss line. The quest stays open.
    const lost = await talk(game, "swap-loss", { battle: "lose" })
    expect(lost.text).toContain(lines.swapProposal)
    expect(lost.text).toContain(lines.swapReveal)
    expect(lost.text).toContain(lines.swapLoss)
    expect(lost.screens).toContain("party-menu")
    expect(lost.screens).toContain("battle")
    expect((await slotOf(fightingDojo.haunt))?.claimed).toBe(false)
    expect(await score(brawly)).toBe(before)
    expect(await partyOf()).toEqual(partyBefore)
    // A win completes it, and the party comes back as it was parked.
    const won = await talk(game, "swap-win", { battle: "win" })
    expect(won.text).toContain(lines.swapDone)
    expect(await game.inventory.count("blackBelt")).toBe(1)
    await expectPaid(fightingDojo, before)
    expect(await partyOf()).toEqual(partyBefore)
  })

  it("plays Koga's Handicap at the Fighting Dojo: a loss still pays, heals the party, and spends the one attempt", async () => {
    await arrangeHandicap({
      party: [
        { species: "pikachu", level: 30 },
        { species: "lapras", level: 100 },
      ],
    })
    try {
      const before = await score(koga)
      const lost = await talk(game, "handicap-loss", { battle: "lose" })
      expect(lost.text).toContain(lines.handicapProposal)
      expect(lost.screens).toEqual(["battle"])
      expect(lost.text).toContain(lines.handicapLost)
      // No PRAISE after a loss, and the reward all the same.
      expect(lost.text).not.toContain(lines.kogaPraise)
      expect(await game.inventory.count("poisonBarb")).toBe(1)
      await expectPaid(dojoHandicap, before)
      expect((await slotOf(fightingDojo.haunt))?.owed).toBe(false)
      // No whiteout heals a lost Handicap: the party is healed before the loss line.
      expect((await game.state.read()).party.every((mon) => !mon.fainted)).toBe(true)
      // At his next placement the callback takes the proposal's place, once.
      await clearClaim(fightingDojo.haunt)
      const callback = await talk(game, "handicap-callback")
      expect(callback.text).toContain(lines.handicapCallbackLost)
      expect(callback.text).not.toContain(lines.handicapProposal)
      expect(callback.screens).toEqual([])
      expect((await slotOf(fightingDojo.haunt))?.claimed).toBe(true)
      expect(await score(koga)).toBe(before + questPoints)
      expect(await game.inventory.count("poisonBarb")).toBe(1)
    } finally {
      await forceHandicap(false)
    }
  })

  it("owes Koga's Handicap reward after a win while the Bag is full, and plays the outcome again", async () => {
    await arrangeHandicap({
      party: [
        { species: "pikachu", level: 30 },
        { species: "lapras", level: 100 },
      ],
      bag: { items: { potion: 2 }, fullPockets: ["items"] },
    })
    try {
      const before = await score(koga)
      const won = await talk(game, "handicap-win", { battle: "win" })
      expect(won.text).toContain(lines.handicapProposal)
      expect(won.text).toContain(lines.handicapWon)
      expect(won.text).toContain(lines.kogaPraise)
      // BLACK BELT waits: the reward is owed, nothing is claimed.
      expect(await game.inventory.count("poisonBarb")).toBe(0)
      expect((await slotOf(fightingDojo.haunt))?.owed).toBe(true)
      expect((await slotOf(fightingDojo.haunt))?.claimed).toBe(false)
      expect(await score(koga)).toBe(before)
      // The next talk is the outcome again, with no proposal and no battle.
      const owed = await talk(game, "handicap-owed")
      expect(owed.text).not.toContain(lines.handicapProposal)
      expect(owed.text).toContain(lines.handicapWon)
      expect(owed.text).toContain(lines.kogaPraise)
      expect(owed.screens).toEqual([])
      expect((await slotOf(fightingDojo.haunt))?.owed).toBe(true)
    } finally {
      await forceHandicap(false)
    }
  })

  it("plays Steven's Handicap at the League plaza, its host at 8 badges: HEARD, and a loss that still pays a HARD STONE", async () => {
    await arrange(leaguePlaza, {
      party: [
        { species: "pikachu", level: 30 },
        { species: "lapras", level: 100 },
      ],
      // The player's own TR at these badges, which the greeting's fame reads.
      story: { flags: { disableTrainers: true }, vars: { trainerRating: 80 } },
    })
    const before = await score(steven)
    const lost = await talk(game, "plaza-steven", { battle: "lose" })
    for (const line of [
      lines.stevenHeard,
      lines.stevenAsk,
      `${lines.handicapProposal} METAGROSS.`,
      lines.stevenYes,
      lines.handicapLost,
      lines.stevenGift,
      lines.stevenBye,
    ])
      expect(lost.text).toContain(line)
    expect(lost.text).not.toContain(lines.stevenPraise)
    expect(lost.screens).toEqual(["battle"])
    expect(await game.inventory.count("hardStone")).toBe(1)
    await expectPaid(leaguePlaza, before)
    expect((await game.state.read()).party.every((mon) => !mon.fainted)).toBe(true)
  })

  it("beats Lance's Handicap at the League plaza at 18 badges: PRAISE and a DRAGON FANG, then the callback once", async () => {
    await arrange(leaguePlazaLance, {
      party: [
        { species: "pikachu", level: 30 },
        { species: "lapras", level: 100 },
      ],
      // The player's own TR at these badges, which the greeting's fame reads.
      story: { flags: { disableTrainers: true }, vars: { trainerRating: 130 } },
    })
    const before = await score(lance)
    const won = await talk(game, "plaza-lance", { battle: "win" })
    for (const line of [
      lines.lanceHeard,
      lines.lanceAsk,
      `${lines.handicapProposal} DRAGONITE.`,
      lines.lanceYes,
      lines.handicapWon,
      lines.lancePraise,
      lines.lanceGift,
      lines.lanceBye,
    ])
      expect(won.text).toContain(line)
    expect(won.screens).toEqual(["battle"])
    expect(await game.inventory.count("dragonFang")).toBe(1)
    await expectPaid(leaguePlazaLance, before)
    // At his next placement there, the beaten callback takes the proposal's place and pays nothing.
    await clearClaim(leaguePlaza.haunt)
    const callback = await talk(game, "plaza-lance-callback")
    expect(callback.text).toContain(lines.handicapCallbackWon)
    expect(callback.text).not.toContain(lines.handicapProposal)
    expect(callback.screens).toEqual([])
    expect((await slotOf(leaguePlaza.haunt))?.claimed).toBe(true)
    expect(await game.inventory.count("dragonFang")).toBe(1)
    expect(await score(lance)).toBe(before + questPoints)
  })

  it("trades with Blue at the Cinnabar shore: a SLUGMA refused, a HOUNDOUR for his SCYTHER, then the claim", async () => {
    // SLUGMA first: the pick takes it, and its line (Magcargo's 430) is under SCYTHER's 500.
    await arrange(cinnabarShore, {
      party: [
        { species: "slugma", level: 20 },
        { species: "pikachu", level: 20 },
      ],
    })
    const before = await score(blue)
    const refused = await talk(game, "trade-unfair", { answer: "yes", partyPick: true })
    for (const line of [
      lines.tradeProposal,
      lines.blueYes,
      lines.tradeUnfair,
      lines.blueNo,
      lines.blueBye,
    ])
      expect(refused.text).toContain(line)
    expect(refused.screens).toContain("storage")
    expect((await game.state.read()).party.map((mon) => mon.species)).toEqual(["slugma", "pikachu"])
    expect((await slotOf(cinnabarShore.haunt))?.claimed).toBe(false)
    expect(await score(blue)).toBe(before)

    // A Lv 23 HOUNDOUR: Houndoom's 500 meets SCYTHER's. The scene, the done line, PRAISE and his reward.
    await arrange(cinnabarShore, {
      party: [
        { species: "houndour", level: 23 },
        { species: "pikachu", level: 20 },
      ],
    })
    const traded = await talk(game, "trade-fair", { answer: "yes", partyPick: true })
    for (const line of [
      lines.tradeProposal,
      lines.blueYes,
      lines.tradeDone,
      lines.bluePraise,
      lines.blueBye,
    ])
      expect(traded.text).toContain(line)
    expect(traded.text).not.toContain(lines.tradeUnfair)
    const party = (await game.state.read()).party
    expect(party.map((mon) => mon.species)).toEqual(["scyther", "pikachu"])
    expect(await partyLevel(0)).toBe(23)
    expect(await rewardCounter(blue)).toBe(1)
    expect(await score(blue)).toBe(before + questPoints)
    const slot = await slotOf(cinnabarShore.haunt)
    expect(slot?.claimed).toBe(true)
    expect(slot?.owed).toBe(false)
    // One trade per placement: the next talk is QUIRK.
    const again = await talk(game, "trade-again")
    expect(again.text).not.toContain(lines.tradeProposal)
    expect(again.prompts).toBe(0)

    // His next placement there: the trade-back, only his SCYTHER lit, and HOUNDOUR comes home.
    await clearClaim(cinnabarShore.haunt)
    const back = await talk(game, "trade-back", {
      answer: "yes",
      // Only his SCYTHER is lit: the PIKACHU behind it is dimmed.
      partyPick: { refused: [1] },
    })
    for (const line of [
      lines.tradeBackProposal,
      lines.blueYes,
      lines.tradeDone,
      lines.bluePraise,
      lines.blueBye,
    ])
      expect(back.text).toContain(line)
    expect((await game.state.read()).party.map((mon) => mon.species)).toEqual([
      "houndour",
      "pikachu",
    ])
    expect(await rewardCounter(blue)).toBe(2)
    expect(await score(blue)).toBe(before + 2 * questPoints)
    // The record is free: his next placement offers SCYTHER again.
    await clearClaim(cinnabarShore.haunt)
    expect((await talk(game, "trade-after", { answer: "no" })).text).toContain(lines.tradeProposal)
  })

  it("trades a HORSEA to Blue for his NIDORINO when the Cinnabar shore plays Wanted: none to give, then the trade and the claim", async () => {
    // Blue at 5 badges wants HORSEA, the shore's strongest local species of his aces' types, and offers his slot 3,
    // NIDORINO. With no HORSEA in the party, YES is NOT_READY and the screen never opens.
    await arrange(cinnabarShore, { party: [{ species: "pikachu", level: 20 }] })
    await forceWanted(cinnabarShore)
    const none = await talk(game, "wanted-none", { answer: "yes" })
    for (const line of [lines.wantedProposal, lines.blueYes, lines.blueNotReady, lines.blueBye])
      expect(none.text).toContain(line)
    expect(none.text).not.toContain(lines.wantedOffer)
    expect(none.screens).toEqual([])
    expect((await slotOf(cinnabarShore.haunt))?.claimed).toBe(false)
    expect(await tradedSlots()).toEqual([])

    // A HORSEA: the offer, the screen with only the HORSEA lit, the scene, the done line, PRAISE and his reward.
    await arrange(cinnabarShore, {
      party: [
        { species: "horsea", level: 20 },
        { species: "pikachu", level: 20 },
      ],
    })
    await forceWanted(cinnabarShore)
    const before = await score(blue)
    const traded = await talk(game, "wanted-fair", { answer: "yes", partyPick: { refused: [1] } })
    for (const line of [
      lines.wantedProposal,
      lines.blueYes,
      lines.wantedOffer,
      lines.tradeDone,
      lines.bluePraise,
      lines.blueBye,
    ])
      expect(traded.text).toContain(line)
    expect(traded.screens).toContain("storage")
    expect((await game.state.read()).party.map((mon) => mon.species)).toEqual(["nidorino", "pikachu"])
    expect(await partyLevel(0)).toBe(20)
    expect(await rewardCounter(blue)).toBe(1)
    expect(await score(blue)).toBe(before + questPoints)
    const slot = await slotOf(cinnabarShore.haunt)
    expect(slot?.claimed).toBe(true)
    expect(slot?.owed).toBe(false)
    // Blue holds the HORSEA in the slot NIDORINO came from: his fourth roster slot (slot 3 counted from 0).
    expect(await tradedSlots()).toEqual([{ characterId: blue, slot: 4, species: speciesHorsea }])
    // One trade per placement: the next talk is QUIRK.
    const again = await talk(game, "wanted-again")
    expect(again.text).not.toContain(lines.wantedProposal)
    expect(again.prompts).toBe(0)

    // His next placement there: the trade-back through Wanted's script, with no offer line, only his NIDORINO lit,
    // and HORSEA comes home; the record is free.
    await clearClaim(cinnabarShore.haunt)
    const back = await talk(game, "wanted-back", { answer: "yes", partyPick: { refused: [1] } })
    for (const line of [lines.wantedTradeBack, lines.blueYes, lines.tradeDone, lines.bluePraise, lines.blueBye])
      expect(back.text).toContain(line)
    expect(back.text).not.toContain(lines.wantedProposal)
    expect(back.text).not.toContain(lines.wantedOffer)
    expect((await game.state.read()).party.map((mon) => mon.species)).toEqual(["horsea", "pikachu"])
    expect(await tradedSlots()).toEqual([])
    expect(await rewardCounter(blue)).toBe(2)
    expect(await score(blue)).toBe(before + 2 * questPoints)
  })

  it("owes Blue's SILK SCARF after a trade while the Bag is full, and plays the done flow again until it is given", async () => {
    await arrange(cinnabarShore, {
      party: [
        { species: "houndour", level: 23 },
        { species: "pikachu", level: 20 },
      ],
      bag: { items: { potion: 2 }, fullPockets: ["items"] },
    })
    const before = await score(blue)
    const traded = await talk(game, "trade-owed", { answer: "yes", partyPick: true })
    for (const line of [lines.tradeProposal, lines.tradeDone, lines.bluePraise])
      expect(traded.text).toContain(line)
    // The trade stands; SILK SCARF waits: owed, nothing claimed.
    expect((await game.state.read()).party.map((mon) => mon.species)).toEqual([
      "scyther",
      "pikachu",
    ])
    expect(await game.inventory.count("silkScarf")).toBe(0)
    expect((await slotOf(cinnabarShore.haunt))?.owed).toBe(true)
    expect((await slotOf(cinnabarShore.haunt))?.claimed).toBe(false)
    expect(await score(blue)).toBe(before)
    // The next talk is the done flow again, with no proposal and no pick.
    const owed = await talk(game, "trade-owed-again")
    expect(owed.text).not.toContain(lines.tradeProposal)
    expect(owed.text).toContain(lines.tradeDone)
    expect(owed.text).toContain(lines.bluePraise)
    expect(owed.screens).toEqual([])
    expect((await slotOf(cinnabarShore.haunt))?.owed).toBe(true)
    // With a slot free, it pays and claims.
    await game.inventory.freeSlot("items")
    const paid = await talk(game, "trade-owed-paid")
    expect(paid.text).toContain(lines.tradeDone)
    expect(await game.inventory.count("silkScarf")).toBe(1)
    expect((await slotOf(cinnabarShore.haunt))?.owed).toBe(false)
    expect((await slotOf(cinnabarShore.haunt))?.claimed).toBe(true)
    expect(await score(blue)).toBe(before + questPoints)
  })

  it("gives Janine's egg at the Lavender Soul House, asks after it at the next meeting, and takes it back on NO", async () => {
    await arrange(soulHouse)
    const before = await score(janine)
    const given = await talk(game, "egg-give", { answer: "yes" })
    expect(given.text).toContain(lines.eggProposal)
    expect(given.text).toContain(lines.eggReceived)
    expect(given.text).not.toContain(lines.eggToPc)
    let state = await game.state.read()
    expect(state.party.map((mon) => mon.egg)).toEqual([false, true])
    // Giving claims the haunt with no reward: the reward waits for the hatchling.
    expect((await slotOf(soulHouse.haunt))?.claimed).toBe(true)
    expect(await eggOutstanding(janine)).toBe(true)
    expect(await rewardCounter(janine)).toBe(0)
    expect(await score(janine)).toBe(before)
    // The same meeting never asks after it.
    expect((await talk(game, "egg-same-meeting")).text).not.toContain(lines.eggAsk)

    // The next meeting: still an egg, and YES keeps it.
    await nextMeeting(soulHouse.haunt)
    const kept = await talk(game, "egg-keep", { answer: "yes" })
    expect(kept.text).toContain(lines.eggAsk)
    expect(kept.text).toContain(lines.eggStill)
    expect(kept.text).not.toContain(lines.eggTakenBack)
    expect((await game.state.read()).party.length).toBe(2)
    expect(await eggOutstanding(janine)).toBe(true)
    // Once per meeting.
    expect((await talk(game, "egg-keep-again")).text).not.toContain(lines.eggAsk)

    // The meeting after: NO gives it back.
    await nextMeeting(soulHouse.haunt)
    const back = await talk(game, "egg-back", { answer: "no" })
    expect(back.text).toContain(lines.eggStill)
    expect(back.text).toContain(lines.eggTakenBack)
    state = await game.state.read()
    expect(state.party.map((mon) => mon.egg)).toEqual([false])
    expect(await eggOutstanding(janine)).toBe(false)
    expect(await rewardCounter(janine)).toBe(0)
    expect(await score(janine)).toBe(before)
  })

  it("sends Janine's egg to the PC with a full party, and settles it with no reward once it is gone", async () => {
    const fullParty = Array.from({ length: 6 }, () => ({ species: "lapras" as const, level: 100 }))
    await arrange(soulHouse, { party: fullParty })
    const before = await score(janine)
    const given = await talk(game, "egg-pc", { answer: "yes" })
    expect(given.text).toContain(lines.eggReceived)
    expect(given.text).toContain(lines.eggToPc)
    expect((await game.state.read()).party.length).toBe(6)
    expect(await eggOutstanding(janine)).toBe(true)

    // Back later with a new game's boxes: the egg is gone, and the haunt state is as it was.
    await arrange(soulHouse, {}, { keepHaunts: true })
    await nextMeeting(soulHouse.haunt)
    const gone = await talk(game, "egg-gone")
    expect(gone.text).toContain(lines.eggAsk)
    expect(gone.text).toContain(lines.eggExplained)
    expect(gone.text).toContain(lines.eggWhat)
    expect(gone.text).toContain(lines.eggGoodHands)
    expect(await eggOutstanding(janine)).toBe(false)
    expect(await rewardCounter(janine)).toBe(0)
    expect(await score(janine)).toBe(before)
    // Settled: the next meeting has nothing to ask after.
    await nextMeeting(soulHouse.haunt)
    expect((await talk(game, "egg-settled")).text).not.toContain(lines.eggAsk)
  })

  it("pays Janine's reward once her egg has hatched, only while it can be given now, and settles it with no claim", async () => {
    // Her reward is a POISON BARB, and the Items pocket is full.
    await arrange(soulHouse, { bag: { items: { potion: 2 }, fullPockets: ["items"] } })
    const before = await score(janine)
    await talk(game, "egg-hatch-give", { answer: "yes" })
    expect(await eggOutstanding(janine)).toBe(true)
    await hatchInParty(1)
    expect((await game.state.read()).party.map((mon) => mon.egg)).toEqual([false, false])

    // A new meeting, but the reward would wait: the hatched follow-up waits too, and her own talk plays (QUIRK, as
    // her egg is still outstanding).
    await nextMeeting(soulHouse.haunt)
    const waits = await talk(game, "egg-hatched-waits")
    expect(waits.text).not.toContain(lines.eggAsk)
    expect(waits.text).toContain(lines.janineQuirk)
    expect(await eggOutstanding(janine)).toBe(true)
    expect(await rewardCounter(janine)).toBe(0)

    // Room for it: the very next talk asks after the egg, pays her, settles it, and says goodbye as Janine.
    await game.inventory.freeSlot("items")
    const hatched = await talk(game, "egg-hatched")
    expect(hatched.text).toContain(lines.eggAsk)
    expect(hatched.text).toContain(lines.eggHatched)
    expect(hatched.text).toContain(lines.janinePraise)
    expect(hatched.text).toContain(lines.janineBye)
    expect(hatched.prompts).toBe(0)
    expect(await game.inventory.count("poisonBarb")).toBe(1)
    expect(await eggOutstanding(janine)).toBe(false)
    expect(await rewardCounter(janine)).toBe(1)
    expect(await score(janine)).toBe(before + questPoints)
    // The reward claimed no haunt: her Egg sitting is open again.
    expect((await slotOf(soulHouse.haunt))?.claimed).toBe(false)
    const after = await talk(game, "egg-hatched-after", { answer: "no" })
    expect(after.text).not.toContain(lines.eggAsk)
    expect(after.text).toContain(lines.eggProposal)
  })

  it("has Janine tell her parcel's trail once, then return to her Egg sitting proposal", async () => {
    await arrange(soulHouse)
    // Janine sent the player to Misty, and a recompute has cleared the trail bit since.
    await client.writeBytes(
      hauntsAddress + courierOffset,
      new Uint8Array([janine | courierActive, misty]),
    )
    const trail = await talk(game, "courier-trail")
    expect(trail.text).toContain(lines.courierTrail)
    expect(trail.text).toContain("MISTY")
    expect(trail.text).not.toContain(lines.eggProposal)
    expect(trail.prompts).toBe(0)
    const courier = await client.readBytes(hauntsAddress + courierOffset, 2)
    expect(courier[0]! & courierTrail).not.toBe(0)
    // Told: the next talk is the haunt's own quest.
    const next = await talk(game, "courier-trail-after", { answer: "no" })
    expect(next.text).not.toContain(lines.courierTrail)
    expect(next.text).toContain(lines.eggProposal)
    expect((await slotOf(soulHouse.haunt))?.claimed).toBe(false)
  })

  it("gives Misty's PARCEL at Viridian City: the courier state and the claim, with no reward", async () => {
    await arrange(viridianCity)
    const before = await score(misty)
    const given = await talk(game, "courier-give", { answer: "yes" })
    expect(given.text).toContain(lines.courierReceived)
    expect(await game.inventory.count("courierParcel")).toBe(1)
    const courier = await client.readBytes(hauntsAddress + courierOffset, 2)
    // Misty sent it, it is active, and its trail is told; the recipient is someone else.
    expect(courier[0]! & 0x3f).toBe(misty)
    expect(courier[0]! & courierActive).not.toBe(0)
    expect(courier[0]! & courierTrail).not.toBe(0)
    expect(courier[1]! & 0x3f).not.toBe(0)
    expect(courier[1]! & 0x3f).not.toBe(misty)
    expect((await slotOf(viridianCity.haunt))?.claimed).toBe(true)
    expect(await rewardCounter(misty)).toBe(0)
    expect(await score(misty)).toBe(before)
    // Claimed and told: the next talk is QUIRK, with no second parcel.
    const again = await talk(game, "courier-give-again")
    expect(again.text).not.toContain(lines.courierReceived)
    expect(again.prompts).toBe(0)
    expect(await game.inventory.count("courierParcel")).toBe(1)
  })

  it("has no room for Misty's PARCEL with Key Items full: YES is NOT_READY, and her Courier stays open", async () => {
    await arrange(viridianCity, { bag: { fullPockets: ["keyItems"] } })
    const before = await score(misty)
    const refused = await talk(game, "courier-give-full", { answer: "yes" })
    expect(refused.text).toContain(lines.mistyNotReady)
    expect(refused.text).not.toContain(lines.courierReceived)
    expect(await game.inventory.count("courierParcel")).toBe(0)
    expect(Array.from(await client.readBytes(hauntsAddress + courierOffset, 2))).toEqual([0, 0])
    expect((await slotOf(viridianCity.haunt))?.claimed).toBe(false)
    expect(await score(misty)).toBe(before)
  })

  it("delivers Brock's PARCEL to Janine only while her reward can be given, and pays both with no claim", async () => {
    // Her reward is a POISON BARB, and the Items pocket is full: the parcel waits, and her own proposal plays.
    await arrange(soulHouse, { bag: { items: { potion: 2, courierParcel: 1 }, fullPockets: ["items"] } })
    await client.writeBytes(
      hauntsAddress + courierOffset,
      new Uint8Array([brock | courierActive | courierTrail, janine]),
    )
    const waits = await talk(game, "courier-delivery-waits", { answer: "no" })
    expect(waits.text).not.toContain(lines.courierDelivery)
    expect(waits.text).toContain(lines.eggProposal)
    expect((await client.readBytes(hauntsAddress + courierOffset, 1))[0]! & courierActive).not.toBe(
      0,
    )
    expect(await game.inventory.count("courierParcel")).toBe(1)

    // Room again: the delivery, PRAISE and her reward, then the parcel settles and leaves the Bag.
    await arrange(soulHouse, { bag: { items: { courierParcel: 1 } } })
    await client.writeBytes(
      hauntsAddress + courierOffset,
      new Uint8Array([brock | courierActive | courierTrail, janine]),
    )
    const janineBefore = await score(janine)
    const brockBefore = await score(brock)
    const delivered = await talk(game, "courier-delivery")
    expect(delivered.text).toContain(lines.courierDelivery)
    expect(delivered.text).not.toContain(lines.eggProposal)
    expect(await game.inventory.count("poisonBarb")).toBe(1)
    expect(Array.from(await client.readBytes(hauntsAddress + courierOffset, 2))).toEqual([0, 0])
    expect(await game.inventory.count("courierParcel")).toBe(0)
    expect(await rewardCounter(janine)).toBe(1)
    expect(await score(janine)).toBe(janineBefore + questPoints)
    expect(await score(brock)).toBe(brockBefore + questPoints)
    // No haunt is claimed: her Egg sitting is still open.
    expect((await slotOf(soulHouse.haunt))?.claimed).toBe(false)
    expect((await talk(game, "courier-delivery-after", { answer: "no" })).text).toContain(
      lines.eggProposal,
    )
  })

  it("delivers Norman's PARCEL home to Roxanne, face-only, at her own Gym object", async () => {
    await arrange(petalburgWoods, { bag: { items: { courierParcel: 1 } } })
    await client.writeBytes(
      hauntsAddress + courierOffset,
      new Uint8Array([norman | courierActive | courierTrail, roxanne]),
    )
    // The Gym delivers only to a leader already introduced: Roxanne's bit in the introduced bitset.
    const byte = introducedAddress + ((roxanne - 1) >> 3)
    const bits = (await client.readBytes(byte, 1))[0]!
    await client.writeBytes(byte, new Uint8Array([bits | (1 << ((roxanne - 1) & 7))]))
    await game.player.warp("rustboro-gym", 5, 3, "up")
    await game.wait.frames(30)
    const roxanneBefore = await score(roxanne)
    const normanBefore = await score(norman)
    const delivered = await talk(game, "courier-gym-delivery")
    expect(delivered.text).toContain(lines.courierDeliveryNorman)
    // Roxanne's first reward-pool entry, and the parcel settles.
    expect(await game.inventory.count("hardStone")).toBe(1)
    expect(Array.from(await client.readBytes(hauntsAddress + courierOffset, 2))).toEqual([0, 0])
    expect(await game.inventory.count("courierParcel")).toBe(0)
    expect(await score(roxanne)).toBe(roxanneBefore + questPoints)
    expect(await score(norman)).toBe(normanBefore + questPoints)
  })
})
