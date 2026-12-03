# Home Pokédex lists

PRD: [Home Pokédex lists and the National upgrade](../prds/home-pokedex-lists.md)

Implemented: Yes

## Scope

This specification defines the two home Pokédex lists, what National mode
shows, the Pokédex counts and completion rules, and the professors'
first-meeting National upgrade. It builds on
[Regional Pokédex catalogs](regional-pokedex-catalogs.md) for the registry and
facade, and on the canonical National foundation, global seen and caught
records, trade independence, and the Pokédex screens. There is one
`sKantoJohtoToNationalOrder` table in `game/src/pokemon.c` for the Kanto–Johto
list.

## Behavior

### The two home lists

| Home list | Home generations | Selected by |
| --- | --- | --- |
| Kanto–Johto | Gen I and Gen II | `ORIGIN_PALLET`, `ORIGIN_NEW_BARK` |
| Hoenn | Gen III and Gen V | `ORIGIN_LITTLEROOT` |

**Membership.** A species is on a home list when its evolutionary family has a
member of one of that list's home generations. That is the rule
[Wild encounters v2](../prds/wild-encounters-v2.md#natives) uses to place
families in the world, so a home list holds exactly the families that roam the
home land: later evolutions (Kingambit with Pawniard, Magnezone with Magnemite),
babies (Budew with Roselia, Munchlax with Snorlax), and the odd family that
spans both lands (Azurill with Marill, Wynaut with Wobbuffet) appear on every
list whose generations they touch. A family is traced through the `.evolutions`
of each species' standard form (`game/src/data/pokemon/species_info/gen_*_families.h`).
An evolution reached only from a regional form (Obstagoon, Perrserker,
Sirfetch'd, Mr. Rime, Cursola, Runerigus, Kleavor, Wyrdeer, Ursaluna,
Basculegion, Sneasler, Overqwil) is not part of the family and is National-only,
because those forms live in Sevii and Sinjoh and a home list must be
completable at home. An evolution whose method exists only in Sinjoh is
excluded too: Kleavor, Wyrdeer, and Ursaluna evolve from standard Scyther,
Stantler, and Ursaring, but their item or move is Sinjoh's. Only enabled
species are listed; a family member whose species is disabled in this build is
left out. Built from this build's species data, the Kanto–Johto list holds 279
species (251 of Gen I and II, then 28 from other generations) and the Hoenn
list 302 (291 of Gen III and V, then 11).

**Order.** The home generations' species first, in National order, then the
family members from other generations, in National order. The Kanto–Johto list
therefore opens with Bulbasaur and the Hoenn list with Treecko, with Victini
following Deoxys.

**Forms.** The lists hold base species only. Regional-form entry keys above
`NATIONAL_DEX_PECHARUNT` (`game/include/constants/pokedex.h`) are
National-only.

**Tables and registry.**

- The lists are hand-written tables in `game/src/pokemon.c`
  (`sKantoJohtoToNationalOrder` and the Hoenn table). One table and one
  local-number enum serve the Kanto–Johto list. Each list is derived from the
  species data's evolution families and checked against the rule above by a
  test that pins the two counts. The tables keep the
  `P_NEW_EVOS_IN_REGIONAL_DEX` guards.
- Every helper that converts between a species and a Kanto or Johto local
  number reads the Kanto–Johto list: `SpeciesToKantoPokedexNum` and
  `SpeciesToJohtoPokedexNum`, the `KantoToNationalOrder`,
  `JohtoToNationalOrder`, `NationalToKantoOrder`, and `NationalToJohtoOrder`
  helpers (`game/src/pokemon.c`), and so the ferry passenger's home-region
  request (`game/src/wayfarer_ferry_cabins.c`).
- Each list holds each National ID at most once; a test asserts it.
- The registry (`sDexCatalogs`, `game/src/pokedex.c`) has a row per
  `DEX_REGION_*` value, each with its own `.region`. The `DEX_REGION_KANTO` and
  `DEX_REGION_JOHTO` rows describe the Kanto–Johto list and share its table,
  name, and title; the `DEX_REGION_HOENN` row describes the Hoenn list.
  `Dex_RegionEntryToNational` (`game/src/pokemon.c`) maps Kanto and Johto to
  the same table. `Dex_GetActiveRegionName` and `Dex_GetActiveRegionTitle`
  return the list's name and title.
- The origin initializers in `game/src/wayfarer_origin.c` set each origin's
  region. `ResetPokedex` sets `DEX_REGION_JOHTO` as the pre-origin default.

### Persistent state

- `struct Pokedex` (`game/include/global.h`) holds `activeRegion`,
  `nationalExtensionMask`, `nationalMagic`, `mode`, and `order`, and
  `SAVE_VERSION` (`game/include/save.h`) covers them. A Wayfarer build rejects
  any other save version (`game/src/save.c`), so the layout is fixed.
- `activeRegion` values `DEX_REGION_KANTO` and `DEX_REGION_JOHTO` both mean
  the Kanto–Johto home list; `DEX_REGION_HOENN` means the Hoenn list. Any
  other value means no list.
- `nationalExtensionMask` is not read for visibility and not written; saves
  keep whatever bits they hold. `Dex_GrantNationalExtension`,
  `Dex_HasNationalExtension`, and the `DexScript_*Extension` specials
  (`game/src/event_data.c`, `game/data/specials.inc`) stay callable: a grant of
  a valid region returns true and changes nothing, and a query of a valid
  region returns whether the National upgrade is held.
- The National upgrade is the triple that `EnableNationalPokedex`
  (`game/src/event_data.c`) writes: `nationalMagic`, `VAR_NATIONAL_DEX`,
  and `FLAG_SYS_NATIONAL_DEX`. `IsNationalPokedexEnabled` and
  `Dex_HasNationalUpgrade` keep requiring all three.
- `FLAG_SYS_ACK_COMPLETE_JOHTO_DEX` alone does not mean the home list is
  complete: the phone's switch to the National rating keys on the home list
  being complete (see [Counts and completion](#counts-and-completion)), and an
  upgrade scene skips an upgrade already held (see
  [Who gives the upgrade](#who-gives-the-upgrade)).

### Visibility

- **Regional mode** shows the home list: `Dex_IsRegionalEntryVisible`,
  `Dex_GetRegionalVisibleProgress`, and the regional list builder work on the
  active catalog, which is the home list.
- **National mode** shows every enabled species: `Dex_IsNationalEntryVisible`
  (`game/src/pokedex.c`) returns true for a valid National ID whose species is
  enabled (`IsSpeciesEnabled(NationalPokedexNumToSpecies(id))`), and
  `Dex_GetNationalVisibleEntryCount`, `Dex_GetFirstVisibleNationalEntry`,
  `Dex_GetNextVisibleNationalEntry`, and `Dex_GetNationalVisibleProgress`
  iterate `1..NATIONAL_DEX_COUNT` with that predicate. Gen IX is switched off
  in this build (`game/include/config/species_enabled.h`) while
  `NATIONAL_DEX_COUNT` still spans its numbers, so the enabled check is what
  keeps those ~110 numbers out of the list and out of completion. Enabled
  regional-form entry keys are included, as the canonical foundation defines
  them.
- National mode is available only with the upgrade: before it, the Pokédex
  forces regional mode and every National-else-regional consumer
  (`game/src/trainer_card.c`, `main_menu.c`, `menu.c`, `tv.c`, `easy_chat.c`,
  `start_menu.c`) sees the home list.
- Catch registration (`Cmd_trysetcaughtmondexflags`,
  `game/src/battle_script_commands.c`) always records the caught flag; the registration page shows only for a visible species.
  With the upgrade held every enabled species is visible, so the page always
  shows.

### Counts and completion

Every count and completion helper reads one of these sets:

| Helper | Counts |
| --- | --- |
| `GetRegionalPokedexCount`, `HasAllRegionalMons`, `Dex_HasCompletedRegionalVisibleEntries` | Home list |
| `HasAllMons`, `Dex_HasCompletedNationalVisibleEntries` | Every enabled species |
| `GetHoennPokedexCount`, `HasAllHoennMons` | The Hoenn home list |
| `GetKantoPokedexCount`, `HasAllKantoMons`, `GetJohtoPokedexCount`, `HasAllJohotoMons` | The Kanto–Johto home list |
| `ScriptGetPokedexInfo`, `GetFrlgPokedexCount` (`game/src/birch_pc.c`) | Home list, then every enabled species |

- Completion skips a species marked `dexNotRequired`, and needs a mythical only
  when `dexForceRequired`; see [Obtainability](#obtainability).
- Consumers whose meaning follows from the table: the Lilycove game designers
  (`game/data/maps/LilycoveCity_CoveLilyMotel_2F/scripts.inc`; the
  diploma and Oval Charm need the home list, the Shiny Charm needs every
  enabled species), the diploma text (`game/src/diploma.c`), Birch's Johto
  starter (`game/data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc`,
  the Hoenn home list complete), the Trainer Card star
  (`game/src/trainer_card.c`), and the ferry passenger who asks for a
  Pokémon from the player's home region (see
  [The two home lists](#the-two-home-lists)).
- Ratings go through the helpers above. In person
  (`game/data/scripts/prof_birch.inc`) the professor rates the home list
  and, once the upgrade is held, reports the National seen and caught counts.
  By phone (`BufferPokedexRatingForMatchCall`, `game/src/match_call.c`) the
  home list is rated until it is complete (`Dex_HasCompletedRegionalVisibleEntries`
  and `FLAG_SYS_ACK_COMPLETE_JOHTO_DEX`, the one-time marker that the
  completion line was heard), then the National count is. The National
  rating's wording bands (`game/src/birch_pc.c`, `NATIONAL_DEX_RATING_BASE`
  493) are stretched in proportion to the National list's required count (the
  species it needs once `dexNotRequired` and mythical species are left out),
  with "complete" at the required count. The home-list bands, which name counts
  ("You've reached 200!"), stretch the same way against
  `HOME_DEX_RATING_BASE` (280) when a home list needs more than 280 species,
  and never shrink. Oak's in-person rating for a Pallet origin
  (`GetProfOaksRatingMessageByCount`) keeps its fixed bands, which name counts
  and match his aides' gifts, and says "complete" at the home list's required
  count.

### Obtainability

Every enabled species is obtainable in Wayfarer or marked `dexNotRequired`, so
neither a home-list reward nor a National one (the Shiny Charm, the National
diploma) is out of reach. `game/tools/wayfarer_pokedex/obtainability.py`
decides what a player can obtain, reading the wild encounters v2 tables, the
compiled script gifts, statics, fossils and starters, roamers, in-game trades,
and evolution and breeding closure. Link trades with a second cartridge, the
randomizer, and debug scripts do not count. The entries it cannot place are
recorded in `game/tools/wayfarer_pokedex/obtainability.json`, and each is
`dexNotRequired`. `make wayfarer-pokedex-audit` fails when the audited result
or the `dexNotRequired` flags drift from that record, naming the stranded
species, and `game/test/pokedex_obtainability.c` pins the same entries in the
test ROM.

### Who gives the upgrade

| Site | Upgrade |
| --- | --- |
| Birch's lab, traveller's thanks (a visitor never plays the Route 101 rescue; the thanks is their first lab talk) | For `ORIGIN_PALLET` and `ORIGIN_NEW_BARK`: after the thanks and the Pokédex handover if the traveller had none, and before the rating, Birch upgrades the Pokédex with the lab's `..._Text_PokedexUpgradedToNational` line, unless it is already held. The rating that follows reports the National counts. A traveller whose save is already past the rescue gets the same upgrade and line at the start of their next lab talk with Birch. |
| New Bark lab, `VisitorElm` (`game/data/maps/NewBarkTown_Lab_hns/scripts.inc`) | For `ORIGIN_LITTLEROOT`: at the end of the first talk, after Elm's own lines on whichever branch ran (the Master Ball, the S.S. ticket, or the plain greeting), a shared subroutine upgrades the Pokédex with a short line of Elm's, unless it is already held or the player has no Pokédex. The upgrade flag is the record of the first talk. |
| Pallet lab, `OakWelcomeKanto` branch (`game/data/maps/PalletTown_Lab_hns/scripts.inc`) | For `ORIGIN_LITTLEROOT`: the welcome ends with the upgrade and a short line of Oak's, before the eight-badge jump, unless already held or the player has no Pokédex. Oak in the Johto Champion's room is not a lab talk and does not upgrade. |
| Pallet lab, `OakDex` at eight Kanto badges | Upgrade only, guarded by `FLAG_SYS_NATIONAL_DEX`, with no extension grant. Reached by New Bark and Littleroot origins; a Pallet origin's lab talk is the opening script, which never comes here. |
| Olivine port Oak (`game/data/maps/OlivineCity_PortInside_hns/scripts.inc`) | The upgrade, with a short acknowledgement in place of the upgrade lines when it is already held; the exit is unchanged. This is the stay-at-home upgrade for a Pallet origin. |
| Birch's lab after the Hoenn Hall of Fame (`game/data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc`, armed by `game/data/scripts/hall_of_fame.inc`) | The upgrade scene, then the Johto-starter chain through `VAR_DEX_UPGRADE_JOHTO_STARTER_STATE`. The scene also arms Scott's Battle Frontier call. When the upgrade is already held, `goto_if_set FLAG_SYS_NATIONAL_DEX` skips the upgrade block (lines, Birch's walk to the machine, flag and special) for a short acknowledgement that leads into "But listen."; Birch's walk is skipped whole, so he stays in place. Littleroot's "I have something to show you" line (`game/data/maps/LittlerootTown/scripts.inc`) has a guarded variant that fits. |
| Mr. Pokémon's house, randomizer path (`game/data/maps/Route30_MrPokemonsHouse_hns/scripts.inc`) | Upgrade, guarded by `FLAG_SYS_NATIONAL_DEX` like the others. |

- A home professor never upgrades a traveller: Birch's first-meeting upgrade
  is for Pallet and New Bark origins only; Elm's and Oak's are for Littleroot
  only. Kanto and Johto are one land, so a New Bark player meeting Oak is at
  home, and Oak upgrades them at eight Kanto badges.
- The upgrade needs a Pokédex (`FLAG_SYS_POKEDEX_GET`). Elm's and Oak's
  first-meeting upgrade waits for it (a Littleroot origin receives the Pokédex
  only after Route 103, `LittlerootTown_ProfessorBirchsLab/scripts.inc`)
  and happens on the next lab talk instead; Birch's thanks gives one to a
  traveller who has none before upgrading it.
- Every upgrade site is idempotent through `FLAG_SYS_NATIONAL_DEX`, and none
  of them reads or writes the extension mask. Hoenn map scripts read the
  upgrade through `DexScript_HasNationalUpgrade` and the Pokédex through
  `WayfarerHasSharedPokedex`; the system flags are Hoenn-bank copies there.
- Oak's welcome notes a held upgrade with a short line when Elm came first;
  Elm, who keeps no record of the first talk, says nothing when it is held.
- Text: Elm's and Oak's first-meeting upgrade lines, and a short
  acknowledgement for each site that may find the upgrade held.

### Critical captures

`Dex_GetCriticalCaptureProgress` (`game/src/pokedex.c`) returns the home list's
caught count over the home list's visible entry count, whether or not the
upgrade is held. The bands in `game/src/battle_script_commands.c` and the Catching Charm
multiplier follow the [catalogs spec](regional-pokedex-catalogs.md#critical-capture-progress-and-real-roll).

### Presentation

- The regional name and title (`gText_Dex*Title`, `gText_Dex*Description`,
  `gText_<Region>`; `Dex_GetActiveRegionName` and `Dex_GetActiveRegionTitle`
  in `game/src/pokedex.c`) read "KANTO-JOHTO" for both Kanto and Johto
  region values and "HOENN" for Hoenn. The in-game text uses a hyphen, since
  the character map has no en dash; the documents write "Kanto–Johto". Check
  the longer name fits the rating and diploma messages that print it.
- The search screen's mode option takes its title from
  `Dex_GetActiveRegionTitle`, so it follows.
- Regional numbers run from 1 in list order; National mode shows National
  numbers. `SpeciesToPokedexNum` (`game/src/pokemon.c`) returns the
  National ID for any enabled species once the upgrade is held.

## Validation

`game/test/pokedex_catalog.c`, `game/test/wayfarer_origin.c`, and the E2E
journeys cover:

- **Lists:** each home list holds each National ID once; every member's
  family has a member of a home generation, and every enabled species whose
  family does is a member; the Kanto–Johto list starts at 1 and the Hoenn list
  at 252, with 494 after 386; every member is a valid, enabled National ID;
  no regional-form key is listed; the recorded counts match.
- **Resolution:** `DEX_REGION_KANTO` and `DEX_REGION_JOHTO` resolve to the
  same table, name, and title; `DEX_REGION_HOENN` to the Hoenn list; each
  origin's initializer selects its land's list.
- **Visibility:** before the upgrade, a Gen V species is visible to a
  Littleroot origin and invisible to a New Bark origin, and a Kalos species is
  invisible to both; after the upgrade every enabled species is visible, no
  disabled number is, the National count equals the enabled species count, and
  a species caught while invisible shows as caught.
- **Grants:** `Dex_GrantNationalExtension` changes nothing and returns true;
  a save's mask bits change no count.
- **Counts:** `GetHoennPokedexCount` counts the Hoenn home list;
  `GetKantoPokedexCount` and `GetJohtoPokedexCount` count the Kanto–Johto
  list; `HasAllRegionalMons` with every required home-list species caught is
  true and with one missing is false; `HasAllMons` is reachable with every
  required enabled species caught.
- **Critical capture:** the progress does not change when the upgrade is
  granted.
- **Upgrades (E2E):** a New Bark origin catches a Hoenn species, talks
  to Birch in his lab, and sees it in National mode after his thanks; a Littleroot origin
  talks to Elm first and Oak second, and only Elm upgrades; a Littleroot origin
  who never leaves Hoenn gets the upgrade after the Hall of Fame, and one who
  already holds it hears the acknowledgement, still arms Scott's call, and
  still reaches the Johto-starter chain; a New Bark origin at eight Kanto
  badges gets Oak's upgrade with no grant; a Pallet origin gets it at the
  Olivine port; each professor's second visit does not upgrade again.
- **Saves:** a save keeps its origin's home list and its progress, and its mask
  bits are ignored.
- **Obtainability:** `make wayfarer-pokedex-audit` passes, so every species the
  audit cannot place is `dexNotRequired`.

## References

- `game/src/pokemon.c`: the home-list tables, `Dex_RegionEntryToNational`, `SpeciesToPokedexNum`
- `game/src/pokedex.c`: `ResetPokedex`, `sDexCatalogs`, `GetDexCatalog`, `Dex_GetActiveRegion`, visibility, progress, completion and count helpers, `Dex_GetActiveRegionName`, `Dex_GetActiveRegionTitle`
- `game/src/event_data.c`: `EnableNationalPokedex`, the Pokédex specials
- `game/include/global.h`, `game/include/save.h`, `game/src/save.c`, `game/include/config/species_enabled.h`
- `game/test/pokedex_catalog.c`, `game/test/wayfarer_origin.c`
- Upgrade sites listed in [Who gives the upgrade](#who-gives-the-upgrade)
