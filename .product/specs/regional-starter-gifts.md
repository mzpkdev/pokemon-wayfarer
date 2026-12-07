# Regional starter gifts

PRD: [Regional starter gifts](../prds/regional-starter-gifts.md)
Implemented: Yes

## Scope

This specification defines the Wayfarer build: the
seven gifters, what earns each gift, who may receive it, the shared offer and
give flow, the gifters' mentions of each other, the saved state, and the two removals (Steven's Silph Co. gift and
Birch's Hoenn-list Johto starter). Birch's visitor flow assumes a visitor never
plays the Route 101 rescue and is thanked in the lab at their first talk.

It does not change the opening starters, rivals, wild starters, or any
gifter's existing quest steps and rewards.

## Behavior

### Terms

- **Origin** is the starting region: Pallet (Kanto), New Bark (Johto), or
  Littleroot (Hoenn), read by `WayfarerKanto_IsPalletOrigin`,
  `WayfarerIsJohtoOrigin`, and `WayfarerIsHoennOrigin`.
- A **gifter** offers one **trio**. A gift is **earned** once its deed is done,
  **offered** at each talk with the gifter while earned and not taken, and
  **taken** once the chosen Pokémon has been added to the party or PC.

### The gifters

| Gifter | Where they offer | Trio (slot 0, 1, 2) | Earned when | Not offered to |
| --- | --- | --- | --- | --- |
| Oak | Pallet lab, `PalletTown_Lab_hns`, once he has welcomed the visitor | Bulbasaur, Charmander, Squirtle | The player has a first win against Blue | Pallet origin |
| Elm | New Bark lab, `NewBarkTown_Lab_hns` | Chikorita, Cyndaquil, Totodile | The player shows Elm a hatched Pokémon (never saved) | New Bark origin |
| Birch | Wherever Birch rates the Pokédex: his lab, Route 101, or Route 103 | Treecko, Torchic, Mudkip | Norman is beaten (`FLAG_DEFEATED_PETALBURG_GYM`) and Birch's lab state has reached 5 | Littleroot origin |
| Cozmo | Fallarbor, `FallarborTown_CozmosHouse` | Snivy, Tepig, Oshawott | The Meteorite is returned (`FLAG_RECEIVED_TM_RETURN`) | No one |
| Baoba | Safari Zone Gate, `SafariZoneGate_SafariZoneEntrance_hns` | Chespin, Fennekin, Froakie | His challenge is finished (`VAR_BAOBA_QUEST_STATE >= 5`) | No one |
| Samson Oak | His villa, `Melemele_PlayerHouse_hns` | Rowlet, Litten, Popplio | Melemele Isle's survey is reported (`FLAG_CAUGHT_ALL_MELEMELE`) | No one |
| Celio | One Island Pokémon Center | Grookey, Scorbunny, Sobble | The Network Machine is repaired (`FLAG_WAYFARER_SEVII_CELIO_REPAIR_COMPLETE`) | No one |

The flags in Birch's and Cozmo's rows are the Hoenn bank's copies, read through
`HOENN_FLAG_ID` as Hoenn map scripts assemble them. Nothing here adds a badge, league, Hall of Fame, or
Trainer Rating condition.

A player who is not offered a gift never hears about it: the gifter's other
talk is unchanged, apart from the mention of a colleague (see Mentions). Each player can take at most one gift per gifter, so a
Pallet player ends with the opening trio plus six gifts, as does every origin.

### Earning conditions

**Oak: beat Blue.** Earned when the notable-trainer first-win bit for
`NOTABLE_TRAINER_BLUE` is set (`NotableFriendship_CountFirstWin`
in `game/src/notable_friendship.c`). Every Wayfarer battle against Blue
counts through it: the Pallet lab rival (`TRAINER_WAYFARER_KANTO_BLUE_*`),
Indigo and its league events (`TRAINER_WAYFARER_INDIGO_BLUE`), and the Saffron
Dojo rematch (`TRAINER_BLUE_DOJO_HNS`), all aliased to Blue in
`game/src/data/notable_trainers/catalog.h`. A loss never counts. A public
read, `NotableFriendship_HasFirstWin(characterId)`, exposes the bit to C. The
friendship score is not used: quest points also raise it. Oak offers the gift in
the Pallet lab only once he has welcomed the visitor (`VAR_PALLETTOWN_LABSTATE`
is not 0): at the welcome talk, after it, and at later talks.

**Elm: hatch an Egg and show him.** At a visitor talk, after his owed Master Ball
and S.S. Ticket handling, Elm asks to see a Pokémon that hatched from an Egg
(`NewBarkTown_Lab_EventScript_TryElmStarterGift`), until the gift is taken. The player picks one with `special ChoosePartyMon`. It is
earned, and offered at once, when the picked Pokémon is not an Egg and its met
level is 0, which `AddHatchedMonToParty` (`game/src/egg_hatch.c`) writes
for every hatch. The special `IsPartyMonHatched` reads party slot
`VAR_0x8004`. Any hatched Pokémon counts, including a Togepi from the Mystery
Egg. Picking another Pokémon gets "That one wasn't hatched from an EGG.", and cancelling ends the talk; both can be repeated. Showing is not saved: a player who declines
the choice is asked to show a hatched Pokémon again next time.

**Birch: beat Norman.** Earned by `FLAG_DEFEATED_PETALBURG_GYM`, and offered
only once Birch's own opening for this player is over (`VAR_BIRCH_LAB_STATE`
has reached 5, the Pokédex handover for a Hoenn-origin player and the lab
thanks for a visitor). The offer goes at the top of
`ProfBirch_EventScript_RatePokedexOrRegister` in `game/data/scripts/prof_birch.inc`,
Birch's Pokédex-rating talk in his lab and on Routes 101 and 103, so a player
can claim the gift wherever Birch is that day, before the rating. A visitor's
first lab thanks goes straight to the rating and does not offer; later talks
do.

**Cozmo: return the Meteorite.** Earned by `FLAG_RECEIVED_TM_RETURN`, which his
existing thanks sets after TM Return. The offer follows the TM handoff in the
same talk; on later talks, until taken, the offer replaces his usual "really
going to help my research" line.
His offer line explains the Unova Pokémon in his own words, as specimens from a
far-off region he corresponds with.

**Baoba: finish the Safari challenge.** Earned at `VAR_BAOBA_QUEST_STATE >= 5`.
The offer follows his stage-4 thanks in the same talk, then sits at the top of
his completed-challenge talk, so later talks offer it before the "thriving" line. His is the
only Baoba challenge; the Gold Teeth Baoba in Fuchsia
(`wayfarer_fuchsia_safari.inc`) is not a gifter.

**Samson Oak: survey Melemele.** Earned by `FLAG_CAUGHT_ALL_MELEMELE`, which
his villa dialogue sets when the player reports Melemele Isle's Alolan Rattata,
Raticate, Meowth and Persian as caught
(`Alola_Melemele_SamsonOakVilla_Dialogue` in `Melemele_PlayerHouse_hns/scripts.inc`). The offer follows the
Melemele report in the same talk, before his "keep exploring" or all-isles
lines. On later talks it goes first in his dialogue, before the Tapu and survey
branches. The Melemele totem appears only after all four isles are surveyed
(`Alola_Melemele_TotemBattle_Trigger`), so the deed is earlier.

**Celio: repair the Network Machine.** Earned by
`FLAG_WAYFARER_SEVII_CELIO_REPAIR_COMPLETE`
(`game/data/scripts/wayfarer_sevii/story/celio_network.inc`). Both completion
paths set the flag, show the repair-finished line, then go to the offer.
`WayfarerSevii_Celio_RepairComplete` offers it on later talks until taken,
before his "running smoothly" line. The
gift is a deliberate exception to that file's rule that Sevii story scripts
never touch the PC or Pokédex: a gift Pokémon may go to the PC and is
registered like any received Pokémon.

### The offer

Every gifter uses one shared script file, `game/data/scripts/starter_gifts.inc`,
with the gifter's id in `VAR_0x8004`. `StarterGift_EventScript_TryOffer` offers
only when the gift is earned and not taken, then returns so the gifter's normal
talk continues; `StarterGift_EventScript_Offer` runs the offer unconditionally
(Elm uses it after his own check). The offer:

1. The gifter's own offer line, naming the deed ("You beat my grandson!", "The
   SAFARI ZONE is thriving!").
2. A choice of the trio's three species names, plus "Not now"
   (`StarterGift_BufferTrio`, `StarterGift_BufferLine`).
3. For the picked species: its picture (`showmonpic`) and cry, and a yes/no
   confirmation. There is no return to the choice.
4. The give (below), then the gifter's short farewell line.

"Not now", B, or a "no" at the confirmation ends the offer with a short "come
back any time" line. Nothing is saved, and the next talk offers it again.

### The give

A special, `StarterGift_Give`, takes the gifter id in `VAR_0x8004` and the slot
in `VAR_0x8005`. It resolves the species and gives it at level 5 with no held
item. `StarterGift_GetStatus` returns none (never offered to this origin, or
taken), unearned, or offered; `StarterGift_GetSpecies` returns the picked
species.

- **Party, then PC.** It goes to the party when there is room, else to the PC,
  through `Common_EventScript_GiftMon`, with the fanfare, the nickname prompt,
  and the forced naming of the Nuzlocke option.
- **No room anywhere.** When the party and PC are both full (`MON_CANT_GIVE`),
  the gifter says so, nothing is saved, and the offer waits.
- **Receipt.** The gifter's taken flag is set only after the Pokémon has been
  added. A repeat talk never gives twice.
- **Pokédex.** The Pokémon is registered seen and caught like any received
  Pokémon.
- **Randomizer.** The species follows the "starter and gift Pokémon" option
  (`RANDOMIZE_STARTER_AND_GIFT_MON`, reason
  `RANDOMIZER_REASON_STARTER_AND_GIFT_MON`) at every point in the game. Plain
  `givemon` after the first Pokémon uses the fixed-encounter option instead
  (`ScriptGiveMon` in `game/src/script_pokemon_util.c`), so the special
  resolves the species itself and gives it without a second roll. Each of the
  three is rerolled once, seeded by the save's randomizer seed and the species,
  so the menu, the picture and the gift agree and a repeat talk shows the same
  Pokémon. The one-type challenge neither replaces nor refuses a gift: it
  belongs to the opening starter.

One shared table in `game/src/wayfarer_starter_gifts.c` holds each gifter's trio,
taken flag, offer line and farewell line, with the earned and not-offered
checks beside it (constants in `game/include/constants/starter_gifts.h`).

### Mentions

A gifter mentions one colleague, another gifter in another land, to point the
player at a gift they can still earn. It is one message and saves nothing.

**Who.** Each gifter has two colleagues, in order
(`sStarterGiftColleagues`):

| Speaker | First | Second |
| --- | --- | --- |
| Oak | Samson Oak | Elm |
| Elm | Oak | Birch |
| Birch | Oak | Elm |
| Cozmo | Celio | Baoba |
| Baoba | Samson Oak | Cozmo |
| Samson Oak | Oak | Celio |
| Celio | Cozmo | Samson Oak |

The speaker names the first colleague whose gift is still open to the player
(`StarterGift_GetStatusOf` is not none: earned or not, but neither taken nor
the origin's own trio). When neither is open, there is no mention. Each
speaker and colleague pair has its own line, naming the colleague, where they
live, what the colleague cares about (their deed, as a matter of character
rather than a task). A ship is named only where it belongs to the story (the
S.S. Anne for Oak, Samson Oak and Celio), never as directions. No line
promises a reward. The lines hold true in every state of either quest: no line
says whether the deed is done.

**When.** `StarterGift_EventScript_TryMention`, with the speaker in
`VAR_0x8004`, shows the mention or returns at once. It runs:

- after the farewell line of every given gift, in `StarterGift_EventScript_Offer`,
  so a gift's talk ends with a colleague (not after "Not now" or a full PC);
- in `StarterGift_EventScript_TryOffer` when the speaker's own status is none:
  their gift is taken, or never theirs to give this player. An unearned gift
  gets no mention, so a gifter with their own gift still open talks only about
  that. This covers Birch's rating talk for every origin, Oak's talk with a
  visitor, Baoba's completed-challenge talk, Samson Oak's villa talk, and
  Celio's repaired-machine talk;
- for Elm with a visitor, in `NewBarkTown_Lab_EventScript_TryElmStarterGift` once
  his gift is taken;
- for Cozmo, after his "really going to help my research" line once his gift
  is taken;
- for a Pallet player's Oak once the Pallet opening is complete
  (`PalletTown_Lab_EventScript_KantoComplete`, before his badge talk);
- for a New Bark player's Elm at his settled talks after the errand: the
  "studying the EGG" line at lab state 5 and above, and the "call me" line
  after the Togepi is shown.

The special `StarterGift_BufferMention` writes the speaker's line for the
chosen colleague to `gStringVar4` and returns whether there is one; the
choice is `StarterGift_GetMentionOf(speaker)`, which returns the colleague
or `STARTER_GIFT_COUNT` for none.

### Saved state

One taken bit per gifter, seven in all, and nothing else: showing Elm a hatched
Pokémon and declining an offer are not saved.

| Gifter | Bank for the taken bit |
| --- | --- |
| Oak, Elm, Baoba, Samson Oak | The shared Kanto–Johto coast bank (`WAYFARER_COAST_FLAG_ID`), slots 158 to 161 (`FLAG_WAYFARER_STARTER_GIFT_*_TAKEN`) |
| Birch, Cozmo | The Hoenn bank, at Emerald-unused source flags 0x23 and 0x24 (`WAYFARER_HOENN_BIRCH_STARTER_GIFT_SOURCE_FLAG`, `WAYFARER_HOENN_COZMO_STARTER_GIFT_SOURCE_FLAG`), as `FLAG_MET_HOENN_RIVAL_AS_VISITOR` is |
| Celio | The Sevii bank, slot 206 (`FLAG_WAYFARER_SEVII_STARTER_GIFT_TAKEN`) |

A source-boundary test reserves the Hoenn source flags. The checks for "not
offered to" read the origin, never a gift bit. Prerelease saves need no
migration.

### Removals

**Steven's Silph Co. gift.** `LOCALID_SILPHCO_STEVEN` is gone from
`SaffronCity_SilphCo_hns/map.json`, along with
`SaffronCity_SilphCo_EventScript_Steven`, its movements and text.
`FLAG_GOT_HOENN_STARTER` is left unused. Steven is still introduced elsewhere,
such as Vermilion and the Fuchsia Safari entrance, and the Lati choice in
Vermilion is unchanged. `tools/mapjson/tests/test_silph_liberation.py` asserts
that Steven and the gift are gone.

**Birch's Hoenn-list Johto starter.** In `LittlerootTown_ProfessorBirchsLab`,
the Johto-starter states of `VAR_DEX_UPGRADE_JOHTO_STARTER_STATE` (4, 5, and 6)
are removed: the table layout, the three balls, and the offer and rival lines
for those states. States 1 to 3, the National Dex upgrade, are unchanged. Completing the Hoenn list keeps Birch's Pokédex rating and earns nothing
else. The balls' hide flags are left unused.

### Interactions

- **Johto visitors.** Elm gives Pallet and Littleroot players only the gift: no
  errand, starter choice, Mystery Egg, or Silver.
- **Hoenn visitors.** Birch's lab thanks is unchanged and gives no
  starter; his gift comes after Norman.
- **Rivals.** Taking a gift never changes a rival's team, the player's origin,
  or any recorded opening starter (`VAR_STARTER_MON`,
  `VAR_HOENN_STARTER_CHOICE`, the Pallet opening's `starterSlot`).
- **Gifters' quests.** Each existing quest keeps its steps and other rewards.
  A gift offer never blocks or replaces them.

## Validation

- **Mechanics tests** (`make check`, `game/test/wayfarer_starter_gifts.c`):
  each trio resolves to its three species; with the randomizer option on, a
  gift is rerolled under the starter-and-gift reason and only once; the taken
  bit is set only after a successful give; `IsPartyMonHatched` is true for met
  level 0 and false for a wild catch and an Egg; `NotableFriendship_HasFirstWin`
  follows the bit; each speaker mentions their first open colleague, skips a
  taken gift and the origin's own trio, falls back to the second, never
  names themself or a colleague in their own land, and has a line for each.
- **Source boundary:** a test reserves the Hoenn source flags.
- **E2E** journeys cover the gifters, starting from state set by the harness:
  - Earned: the offer plays, the pick arrives at level 5, and a second talk
    offers nothing.
  - Not earned: the gifter's talk is unchanged.
  - Declined, then accepted on a later talk.
  - Full party: the gift goes to the PC.
  - Not offered: a Pallet player at Oak, a New Bark player at Elm, and a
    Littleroot player at Birch hear no offer.
  - Elm: showing a wild-caught Pokémon earns nothing.
  - Birch: the offer plays at his Route 103 placement.
  - Mentions: a given gift's talk ends with the first open colleague; a
    Littleroot player's Birch mentions Oak at his rating talk; a gifter whose
    gift is still unearned mentions no one.
- **Removals:** the Silph Co. lobby has no Steven; Birch with a complete Hoenn
  list rates the Pokédex and offers no Johto starter (the Silph Co. check is
  `tools/mapjson/tests/test_silph_liberation.py`); the existing Birch, Pallet,
  New Bark, and Silph journeys still pass.

## References

- [Regional starter gifts PRD](../prds/regional-starter-gifts.md)
- [Hoenn independent story beats](hoenn-independent-story-beats.md)
- [Johto independent story beats](johto-independent-story-beats.md)
- [Sevii independent story beats](sevii-independent-story-beats.md)
- [Notable trainers](notable-trainers.md), for the first-win bit
