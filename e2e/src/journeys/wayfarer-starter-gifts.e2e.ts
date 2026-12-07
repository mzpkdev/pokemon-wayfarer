import { beforeEach, describe, expect, it } from "webanvil/test"

import {
  GameSession,
  type Checkpoint,
  type Direction,
  type GameMap,
  type Species,
  type StoryFlag,
  type StoryVar,
} from "../harness/game-session"
import { type RunningSkyEmu } from "../harness/skyemu/server"
import { readSkyEmuSymbols } from "../harness/skyemu/symbols"
import { requireSymbolsPath } from "../harness/skyemu/utils"

// Regional starter gifts (.product/specs/regional-starter-gifts.md). Each land's gifter offers a pick
// of three starters once per game, for a local deed: the gifter's line, a choice of the three names or
// "Not now", the picked one's picture, YES/NO, then the gift at level 5, to the party else the PC.
// Declining saves nothing; once taken, the gifter never offers again.

type Spot = { map: GameMap; x: number; y: number; facing: Direction }

const blueCharacterId = 9 // NOTABLE_TRAINER_BLUE

// Every message shown since the last clearTranscript(), for the mentions of colleagues
// (.product/specs/regional-starter-gifts.md#mentions).
let transcript: string[] = []
const clearTranscript = (): void => {
  transcript = []
}
const record = (text: string): void => {
  if (text && transcript.at(-1) !== text) transcript.push(text)
}
const heard = (phrase: string): boolean => transcript.some((text) => text.includes(phrase))

/** Talks and reads on with A until the gift's four-option menu opens, or the talk ends without it. */
const talkUntilOffer = async (game: GameSession): Promise<boolean> => {
  await game.player.interact()
  await game.wait.until((state) => state.dialogueOpen || state.scriptActive, "the gifter's talk")
  for (let attempt = 0; attempt < 240; attempt++) {
    const state = await game.state.read()
    record(state.dialogue.fullText)
    if (state.choice.kind === "multichoice" && state.choice.optionCount === 4) return true
    if (state.ready && !state.scriptActive && !state.dialogueOpen && !state.controlsLocked)
      return false
    // B answers any other question NO (the rating, a nickname) and never starts a new talk.
    await game.controls.press(state.choice.kind === "yes-no" ? "b" : "a")
    await game.wait.frames(20)
  }
  throw new Error(`The gifter's talk did not settle: ${JSON.stringify(await game.state.read())}`)
}

/** Reads the rest of the talk out, answering every YES/NO question with NO; says whether a party menu opened. */
const settle = async (game: GameSession): Promise<{ partyMenuOpened: boolean }> => {
  let partyMenuOpened = false
  for (let attempt = 0; attempt < 300; attempt++) {
    const state = await game.state.read()
    record(state.dialogue.fullText)
    if (state.ready && !state.scriptActive && !state.dialogueOpen && !state.controlsLocked)
      return { partyMenuOpened }
    if (state.partyMenu.open) partyMenuOpened = true
    await game.controls.press(state.choice.kind === "yes-no" ? "b" : "a")
    await game.wait.frames(20)
  }
  throw new Error(`The talk did not end: ${JSON.stringify(await game.state.read())}`)
}

const moveCursorTo = async (game: GameSession, slot: number): Promise<void> => {
  for (let step = 0; step < slot; step++) {
    await game.controls.press("down")
    await game.wait.frames(10)
  }
  await game.wait.until((state) => state.choice.cursor === slot, `cursor on option ${slot}`)
}

/** With the offer menu open, picks a slot, checks its picture, and answers YES; the talk then ends. */
const acceptSlot = async (game: GameSession, slot: number, expected: Species): Promise<void> => {
  await moveCursorTo(game, slot)
  await game.controls.press("a")
  await game.wait.until((state) => state.choice.kind === "yes-no", "the gift's confirmation")
  expect((await game.state.read()).presentation.displayedMonSpecies).toBe(expected)
  await game.wait.frames(30)
  await game.controls.press("a")
  await game.wait.frames(20)
  await settle(game)
}

/** With the offer menu open, chooses "Not now"; the gifter's talk carries on to its end. */
const declineOffer = async (game: GameSession): Promise<void> => {
  await moveCursorTo(game, 3)
  await game.controls.press("a")
  await game.wait.frames(20)
  await settle(game)
}

const partySpecies = async (game: GameSession): Promise<string[]> =>
  (await game.state.read()).party.map((mon) => mon.species)

const arrangeAt = async (
  game: GameSession,
  checkpoint: Checkpoint,
  spot: Spot,
  story: {
    flags?: Partial<Record<StoryFlag, boolean>>
    vars?: Partial<Record<StoryVar, number>>
  } = {},
  party: Parameters<GameSession["arrange"]>[0]["party"] = [{ species: "lapras", level: 50 }],
): Promise<void> => {
  await game.arrange({
    checkpoint,
    player: { facing: spot.facing, position: { map: spot.map, x: spot.x, y: spot.y } },
    story: {
      flags: { disableEncounters: true, disableTrainers: true, ...story.flags },
      vars: story.vars,
    },
    party,
    determinism: { rngSeed: 1, textSpeed: "instant" },
  })
  await game.wait.forReady()
}

/** Sets BLUE's first-win bit (notable-friendship firstWin), the deed for OAK's gift. */
const setBlueFirstWin = async (game: GameSession): Promise<void> => {
  const symbols = await readSkyEmuSymbols(requireSymbolsPath())
  const client = (game as unknown as { running: RunningSkyEmu }).running.client
  const saveBlock3 = new DataView(
    (await client.readBytes(symbols.address("gSaveBlock3Ptr"), 4)).buffer,
  ).getUint32(0, true)
  const offset = new DataView(
    (await client.readBytes(symbols.address("gE2ENotableFirstWinOffset"), 2)).buffer,
  ).getUint16(0, true)
  const bit = blueCharacterId - 1
  const address = saveBlock3 + offset + Math.floor(bit / 8)
  const byte = (await client.readBytes(address, 1))[0]!
  await client.writeBytes(address, new Uint8Array([byte | (1 << (bit % 8))]))
}

const birchLab: Spot = { map: "birch-lab", x: 6, y: 5, facing: "up" }
const elmLab: Spot = { map: "elm-lab", x: 6, y: 4, facing: "up" }

describe.sequential("Wayfarer regional starter gifts", () => {
  let game: GameSession
  beforeEach(async () => {
    game = await GameSession.launch()
    return () => game.close()
  })

  it(
    "Birch offers a Johto visitor his Hoenn starters for beating Norman, once",
    { timeout: 300_000 },
    async () => {
      // He is in his lab (his daily state 0), past a visitor's opening (the rescue) and thanks (lab state 5).
      await arrangeAt(game, "new-bark-after-intro", birchLab, {
        flags: { hoennRescuedBirch: true },
        vars: { hoennBirchLabState: 5, hoennBirchState: 0 },
      })

      // Not earned: the talk is his rating, with no offer and no mention of a colleague.
      clearTranscript()
      expect(await talkUntilOffer(game)).toBe(false)
      expect(await partySpecies(game)).toEqual(["lapras"])
      expect(heard("Have you met PROF. OAK")).toBe(false)

      await arrangeAt(game, "new-bark-after-intro", birchLab, {
        flags: { hoennRescuedBirch: true, defeatedPetalburgGym: true },
        vars: { hoennBirchLabState: 5, hoennBirchState: 0 },
      })
      // "Not now" saves nothing, and the talk goes on to the rating.
      expect(await talkUntilOffer(game)).toBe(true)
      await declineOffer(game)
      expect(await game.story.flag("starterGiftBirchTaken")).toBe(false)
      expect(await partySpecies(game)).toEqual(["lapras"])

      // Asked again, a pick and YES give it.
      expect(await talkUntilOffer(game)).toBe(true)
      await acceptSlot(game, 2, "mudkip")
      expect(await partySpecies(game)).toEqual(["lapras", "mudkip"])
      expect(await game.story.flag("starterGiftBirchTaken")).toBe(true)

      // Once taken, never again, even after a reload: he points to a colleague in another land.
      await game.saveAndReload()
      clearTranscript()
      expect(await talkUntilOffer(game)).toBe(false)
      expect(await partySpecies(game)).toEqual(["lapras", "mudkip"])
      expect(heard("Have you met PROF. OAK")).toBe(true)
    },
  )

  it(
    "Birch's gift waits while party and PC are full, then goes to the PC",
    { timeout: 300_000 },
    async () => {
      await arrangeAt(game, "new-bark-after-intro", birchLab, {
        flags: { hoennRescuedBirch: true, defeatedPetalburgGym: true },
        vars: { hoennBirchLabState: 5, hoennBirchState: 0 },
      })
      await game.storage.arrangeCapacity("full")
      expect(await talkUntilOffer(game)).toBe(true)
      await acceptSlot(game, 0, "treecko")
      expect(await game.story.flag("starterGiftBirchTaken")).toBe(false)

      await game.storage.arrangeCapacity("one-pc-slot-free")
      expect(await talkUntilOffer(game)).toBe(true)
      await acceptSlot(game, 0, "treecko")
      expect(await game.story.flag("starterGiftBirchTaken")).toBe(true)
      expect((await game.state.read()).party).toHaveLength(6)
      expect((await game.storage.slot(0, 0)).mon).toMatchObject({ species: "treecko", level: 5 })
    },
  )

  it(
    "Birch never offers his gift to a player who started in Hoenn",
    { timeout: 300_000 },
    async () => {
      await arrangeAt(game, "hoenn-before-rescue", birchLab, {
        flags: {
          hoennRescuedBirch: true,
          hoennReceivedPokedexFromBirch: true,
          defeatedPetalburgGym: true,
        },
        vars: { hoennBirchLabState: 5, hoennBirchState: 0 },
      })
      clearTranscript()
      expect(await talkUntilOffer(game)).toBe(false)
      expect(await game.story.flag("starterGiftBirchTaken")).toBe(false)
      // His own trio was the opening's, so he points to OAK instead.
      expect(heard("Have you met PROF. OAK")).toBe(true)
    },
  )

  it(
    "Elm offers a Hoenn visitor his Johto starters for a hatched Pokémon only",
    { timeout: 300_000 },
    async () => {
      // A caught Pokémon earns nothing: Elm says so, and asks again next time.
      await arrangeAt(game, "hoenn-before-rescue", elmLab, {}, [{ species: "rattata", level: 5 }])
      await showElmFirstPartyMon(game)
      expect(await talkUntilOfferFromHere(game)).toBe(false)
      expect(await game.story.flag("starterGiftElmTaken")).toBe(false)

      await arrangeAt(game, "hoenn-before-rescue", elmLab, {}, [
        { species: "togepi", level: 5, hatched: true },
      ])
      await showElmFirstPartyMon(game)
      expect(await talkUntilOfferFromHere(game)).toBe(true)
      await acceptSlot(game, 0, "chikorita")
      expect(await partySpecies(game)).toEqual(["togepi", "chikorita"])
      expect(await game.story.flag("starterGiftElmTaken")).toBe(true)

      // Taken: Elm no longer asks to see one, and points to his old teacher instead.
      clearTranscript()
      await game.player.interact()
      expect(await settle(game)).toEqual({ partyMenuOpened: false })
      expect(heard("I studied under")).toBe(true)
      expect(await partySpecies(game)).toEqual(["togepi", "chikorita"])
    },
  )

  it(
    "Oak offers a visitor his Kanto starters once Blue has been beaten",
    { timeout: 300_000 },
    async () => {
      const lab: Spot = { map: "oak-lab", x: 13, y: 12, facing: "up" }
      await arrangeAt(game, "new-bark-after-intro", lab, { vars: { palletLabState: 1 } })
      expect(await talkUntilOffer(game)).toBe(false)

      await setBlueFirstWin(game)
      expect(await talkUntilOffer(game)).toBe(true)
      clearTranscript()
      await acceptSlot(game, 1, "charmander")
      expect(await partySpecies(game)).toEqual(["lapras", "charmander"])
      expect(await game.story.flag("starterGiftOakTaken")).toBe(true)
      // The gift's talk ends with his cousin in ALOLA, and so does every later talk.
      expect(heard("my cousin SAMSON OAK")).toBe(true)
      clearTranscript()
      expect(await talkUntilOffer(game)).toBe(false)
      expect(heard("my cousin SAMSON OAK")).toBe(true)
    },
  )

  const lateGifters: {
    name: string
    spot: Spot
    deed: { flags?: Partial<Record<StoryFlag, boolean>>; vars?: Partial<Record<StoryVar, number>> }
    taken: StoryFlag
    species: Species
    /** A phrase from the mention of their first colleague, open to a New Bark player. */
    mention: string
  }[] = [
    {
      name: "Cozmo, for the Meteorite",
      spot: { map: "cozmos-house", x: 6, y: 5, facing: "up" },
      deed: { flags: { hoennTmReturnReceived: true } },
      taken: "starterGiftCozmoTaken",
      species: "tepig",
      mention: "My letters to UNOVA",
    },
    {
      name: "Baoba, for his Safari challenge",
      spot: { map: "baoba-safari-entrance", x: 5, y: 11, facing: "up" },
      deed: { vars: { baobaResearch: 5 } },
      taken: "starterGiftBaobaTaken",
      species: "fennekin",
      mention: "truly exotic",
    },
    {
      name: "Samson Oak, for the Melemele survey",
      spot: { map: "melemele-villa", x: 4, y: 6, facing: "up" },
      deed: { flags: { caughtAllMelemele: true } },
      taken: "starterGiftSamsonOakTaken",
      species: "litten",
      mention: "My cousin PROF. OAK",
    },
    {
      name: "Celio, for the Network Machine",
      spot: { map: "sevii-one-island-pokemon-center-1-f", x: 15, y: 7, facing: "up" },
      deed: { flags: { seviiCelioRepairComplete: true } },
      taken: "seviiStarterGiftTaken",
      species: "scorbunny",
      mention: "My network reaches HOENN",
    },
  ]

  for (const gifter of lateGifters) {
    it(`${gifter.name}: offered when earned, given once`, { timeout: 300_000 }, async () => {
      // Not earned: their own gift is still open, so no colleague is mentioned.
      await arrangeAt(game, "new-bark-after-intro", gifter.spot)
      clearTranscript()
      expect(await talkUntilOffer(game)).toBe(false)
      expect(heard(gifter.mention)).toBe(false)

      await arrangeAt(game, "new-bark-after-intro", gifter.spot, gifter.deed)
      expect(await talkUntilOffer(game)).toBe(true)
      clearTranscript()
      await acceptSlot(game, 1, gifter.species)
      expect(await partySpecies(game)).toEqual(["lapras", gifter.species])
      expect(await game.story.flag(gifter.taken)).toBe(true)
      // The gift's talk ends with a colleague in another land, and so do later talks.
      expect(heard(gifter.mention), JSON.stringify(transcript)).toBe(true)
      clearTranscript()
      expect(await talkUntilOffer(game)).toBe(false)
      expect(heard(gifter.mention), JSON.stringify(transcript)).toBe(true)
    })
  }
})

/** Talks to Elm, reads on to his party menu, and shows him the first Pokémon. */
const showElmFirstPartyMon = async (game: GameSession): Promise<void> => {
  await game.player.interact()
  for (let attempt = 0; attempt < 120; attempt++) {
    if ((await game.state.read()).partyMenu.open) break
    await game.controls.press("a")
    await game.wait.frames(20)
  }
  expect((await game.state.read()).partyMenu.open).toBe(true)
  await game.wait.frames(30)
  await game.controls.press("a")
  await game.wait.frames(30)
}

/** talkUntilOffer for a talk already under way (after Elm's party menu). */
const talkUntilOfferFromHere = async (game: GameSession): Promise<boolean> => {
  for (let attempt = 0; attempt < 240; attempt++) {
    const state = await game.state.read()
    record(state.dialogue.fullText)
    if (state.choice.kind === "multichoice" && state.choice.optionCount === 4) return true
    if (state.ready && !state.scriptActive && !state.dialogueOpen && !state.controlsLocked)
      return false
    await game.controls.press(state.choice.kind === "yes-no" ? "b" : "a")
    await game.wait.frames(20)
  }
  throw new Error(`Elm's talk did not settle: ${JSON.stringify(await game.state.read())}`)
}
