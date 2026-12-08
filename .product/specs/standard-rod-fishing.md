# Standard Rod fishing progression

PRD: [Standard Rod fishing progression](../prds/standard-rod-fishing.md)

Implemented: Yes

Every rod rolls the place's level as
[wild level scaling](wild-level-scaling.md#encounter-level) defines, and the
v2 encounter tables hold each map's fishing entries. Traversal accessibility
follows the [Native HM catch windows](../prds/native-hm-catch-windows.md): a
reachable land source or successful Old Rod fishing source must offer at least
8% per successful encounter, without summing across places, so a fishing source
provides at least 2% per unmodified cast. A production test replays these
scenarios (`game/test/native_hm_catch_coverage.c`).

## Scope

This specification defines the three global Standard Rod weight profiles, the
runtime selection order, order-independent upgrades from six rod givers across
Johto, Kanto, and Hoenn, and validation for the HNS/Wayfarer build. It also
defines ordinary fishing population readers and development tools.

It does not cover the fishing entries or levels themselves (the v2 encounter
tables own them), giver locations and access gates, the fishing animation or
reeling minigame, the special Route 119 Feebas encounter, or save conversion.

## Behavior

### Canonical quality profiles

Every fishing quality uses all ten entries in the active map and time-of-day
fishing table. Entries 0 and 1 remain the common band, entries 2 through 4 the
less-common band, and entries 5 through 9 the rare band. These bands are
metadata and do not limit selection.

The exact weights are:

| Quality | Entry 0 | Entry 1 | Entry 2 | Entry 3 | Entry 4 | Entry 5 | Entry 6 | Entry 7 | Entry 8 | Entry 9 | Total |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Old Rod | 38 | 22 | 10 | 8 | 8 | 4 | 3 | 3 | 2 | 2 | 100 |
| Good Rod | 25 | 18 | 12 | 10 | 9 | 7 | 6 | 5 | 4 | 4 | 100 |
| Super Rod | 12 | 10 | 11 | 10 | 10 | 10 | 10 | 9 | 9 | 9 | 100 |

`game/src/data/standard_rod_fishing.json` is the single authored source for
these profiles. Its top-level shape includes:

- `schemaVersion`, which must equal 1.
- `qualityWeights`, with exactly the keys `OLD_ROD`, `GOOD_ROD`, and
  `SUPER_ROD` and the corresponding vectors above.

The `fishing_mons.groups` object in `wild_encounters.json` is rarity-band
metadata only; its `encounter_rates` vector drives neither fishing selection
nor display. The encounter generator validates that each quality vector has
exactly ten positive integer values that fit in `u8` and totals 100.

The generator emits the validated profiles for the ROM and uses the same parsed
values for its balance report and Cartographer projection. The profiles must
not also be maintained as handwritten C or Python constants.

### Runtime population selection

Resolving a fishing profile requires a valid Old, Good, or Super Rod quality.
For every valid quality, the profile view covers authored entries 0 through 9
and points to that quality's generated weights. The rod identity remains part
of the profile context for quality selection and any existing fishing level
offsets.

For a successful normal fishing encounter, runtime selection proceeds in this
order:

1. Resolve the active map, time-of-day fishing table, and the current rod's
   ten-entry profile.
2. Mark entries eligible. An entry with `SPECIES_NONE` is ineligible in both
   normal and randomized modes.
3. Sum the current quality's weights for eligible entries only. If the total is
   zero, report that the current spot has no fishing encounter and do not enter
   the hooked sequence.
4. Roll once directly over that eligible total. There is no preliminary roll
   for a former rod partition.
5. If a Lure is active, retain the existing 20 percent reversal check. Mirror
   the selected position across the ordered sequence of eligible entries, not
   across fixed raw indices. An ineligible entry can never be restored by the
   mirror.
6. Resolve the encounter's level and stage through the place's level and the
   slot's stage rules, and create it through the ordinary fishing path.

Removing ineligible entries therefore renormalizes the remaining profile
weights. A selected empty entry never consumes a successful bite.

Randomized mode bypasses predecessor and species-floor filtering, apart from
always excluding `SPECIES_NONE`. It receives the selected species and the raw
entry index from 0 through 9. The index is never converted
to a rod-relative value.

The existing Route 119 Feebas check remains before normal profile selection.
When it succeeds, every rod quality creates the existing authored Feebas
encounter without consulting or changing the unified selector.

### Bite chance and fishing modes

The base bite chances remain 25 percent for Old Rod, 50 percent for Good Rod,
and 75 percent for Super Rod. Existing follower, proximity, time, Sticky Hold,
Suction Cups, and configured fishing modifiers retain their current order and
100 percent cap.

`include/config/fishing.h` turns on the X/Y extras in `src/fishing.c`:

- `I_FISHING_PROXIMITY`: `CalculateFishingProximityBoost` adds 20 for each of
  the bobber's three sides away from the player whose tile is not surfable
  fishable water, has collision, or lies outside the map and its connections
  (at most 60).
- `I_FISHING_TIME_OF_DAY_BOOST`: `CalculateFishingTimeOfDayBoost` adds 20 when
  `GetTimeOfDay()` is `TIME_MORNING` or `TIME_EVENING` (4:00–8:00 and
  20:00–24:00 on the [in-game clock](in-game-clock.md)).
- `I_FISHING_CHAIN`: every normal fishing encounter calls
  `UpdateChainFishingStreak`, which counts `gChainFishingDexNavStreak` up to
  255. `CalculateChainFishingShinyRolls` adds `2 * min(streak, 20)` shiny rerolls
  to a fishing encounter only. "Not even a nibble", "It got away", a shiny
  fishing encounter, and `LoadMapFromWarp` reset the streak to zero. It is in
  EWRAM, so a save and reload also ends it.

These modifiers never enter species selection, and the traversal and catch-window
audits keep using the unmodified base chance.

Easier Fishing continues to skip the reactive reeling sequence. Manual fishing
retains the timing and repeat-round behavior associated with the displayed rod
quality. Item use continues to derive that quality from the existing Old Rod,
Good Rod, or Super Rod item.

The fishing-data availability check must use the current rod profile. It
returns false when the table is absent, its encounter rate is zero, or its
eligible weight total is zero. The player must not reach the hooked message at
such a spot.

### Givers and contribution flags

Wayfarer has one global progression with these six contributors:

| Region | Contributor | Permanent contribution flag |
| --- | --- | --- |
| Johto | Route 32 Pokémon Center Fishing Guru | `FLAG_STANDARD_ROD_ROUTE32_CONTRIBUTED` |
| Johto | Olivine City House 3 fisherman | `FLAG_STANDARD_ROD_OLIVINE_CONTRIBUTED` |
| Kanto | Route 12 house fisherman | `FLAG_STANDARD_ROD_ROUTE12_CONTRIBUTED` |
| Hoenn | Dewford Town fisherman | `FLAG_STANDARD_ROD_DEWFORD_CONTRIBUTED` |
| Hoenn | Route 118 fisherman | `FLAG_STANDARD_ROD_ROUTE118_CONTRIBUTED` |
| Hoenn | Mossdeep City House 3 fisherman | `FLAG_STANDARD_ROD_MOSSDEEP_CONTRIBUTED` |

The six flags occupy `0x304` through `0x309` in the table's order. Both script
flag checks and helper arguments use these dedicated flags: the HNS
`FLAG_RECEIVED_OLD_ROD`, `FLAG_RECEIVED_GOOD_ROD`, and `FLAG_RECEIVED_SUPER_ROD`
aliases resolve to zero and cannot record contributions. Do not use rod
possession or `FLAG_GOT_SUPER_ROD` as contribution state. The S.S. Aqua
transition clears `FLAG_GOT_SUPER_ROD`; no regional transition clears any of
the six dedicated contribution flags.

Each flag records a successful award by that NPC, not an interaction. A giver
whose flag is set uses repeat dialogue or its existing follow-up. For an unset
flag, check the global cap before offering an award: after three successful
contributions, use capped dialogue or the existing follow-up without changing
items, registrations, or flags. Otherwise offer a contribution; declining
changes nothing.

Count successful contribution flags across all six givers:

| Flags already set | Required current rod | Award |
| ---: | --- | --- |
| 0 | None | Add Old Rod |
| 1 | Old Rod | Replace it with Good Rod |
| 2 | Good Rod | Replace it with Super Rod |
| 3 | Super Rod | Already fully upgraded; no award or flag change |

The giver's original tier and region never affect the award. All 120 ordered
triples of distinct givers produce Old, then Good, then Super quality. Regional
travel preserves the item and all six contribution flags, with no regional
reset or separate sequence.

### Atomic rod transaction

One C helper owns the complete award transaction. A giver supplies its
dedicated contribution flag, and the helper returns one of these outcomes
plus the awarded item ID on success:

- Success.
- Giver already contributed.
- Rod already fully upgraded.
- No Key Items space for the first award.
- Invalid rod state.

Before changing state, validate the supplied flag against the six contributors
and return the repeat outcome for an already-used giver. For an unused giver,
check the three-contribution cap before award-index or next-tier validation.
A consistent capped save returns the fully-upgraded outcome, never an invalid
award result. Validate that this state contains exactly one Super Rod and no
other rod; inconsistent saves still return the invalid-state outcome.

Below the cap, validate the contributor count, required current rod, and absence
of either other rod item. The helper does not repair or migrate an inconsistent
save.

For the first contribution, the helper adds one Old Rod through the ordinary
Bag API. If no Key Items slot is available, it returns the no-space result and
changes no state.

For the second or third contribution, the helper locates the current lower rod
in the Key Items pocket and validates that its decoded quantity is exactly one.
It replaces that slot through `BagPocket_SetSlotItemIdAndCount`, or an equivalent
helper that preserves the Bag's quantity encryption, with the next rod and
quantity one. It does not write the encrypted slot fields directly, compact the
pocket, remove and then add through separate commands, or require an empty Key
Items slot.

If either `registeredItem` or `registeredItemHold` equals the replaced rod, the
helper changes that field to the awarded rod. If both fields match, it changes
both. It then sets the contributor flag last. All validation happens before the
Bag, registration, and flag writes, so an error leaves all three unchanged.

Scripts use the returned item ID for the normal item-received presentation and
quality-specific success text. A no-space result uses the ordinary Bag-full
message and remains retryable. An invalid state uses a neutral failure message,
sets no flag, and remains retryable after the state is corrected. The capped
outcome uses normal completion or follow-up dialogue, with no award fanfare and
no contribution flag change.

### Content and follow-up behavior

Update the three rod item descriptions so they describe one shared population:

- Old Rod can catch any Pokémon in the local fishing population.
- Good Rod improves bite reliability and the chance of uncommon catches.
- Super Rod provides the best bite reliability and chance of rare catches.

Every giver keeps their regional introduction and personality, but their offer
and success branches must work for all three possible awards. Dialogue must not
name the location as a fixed tier, claim that Old Rod catches only Magikarp, or
claim that different rods unlock exclusive species.

Keep Dewford's fishing tutorial and make its mechanical explanation correct at
any awarded quality. The tutorial must also remain available when an unused
Dewford giver meets a player who already has Super Rod; it must not depend only
on Dewford's successful-contribution flag. Keep Olivine's seaside setting and
the fisherman's 30 years of experience.

The player-facing item names, icons, fanfares, fishing animations, and item-use
flow remain Old Rod, Good Rod, and Super Rod. The term Standard Rod is not added
to the interface.

### Population readers and tools

Pokédex area checks treat all ten eligible fishing entries as one location
population. They may resolve that population through one rod quality rather
than repeating identical roster checks for all three qualities. They do not
show exact probabilities.

Cartographer keeps separate Old, Good, and Super views because their odds differ. Each view contains all ten entries, applies its quality's generated
weights, shows eligibility and renormalized probability, and labels the former
groups as rarity bands rather than exclusive rod partitions.

The generated Cartographer projection
(`game/tools/wild_encounters/v2/cartographer_projection.py`, schema version 3)
carries the fishing weights per quality in its top-level `weights`. Every
fishing profile row includes a `weights` array copied from its quality profile
and has `runtimeSlotCount` equal to 10. Non-fishing profile rows keep their
existing shape. The catalog validates the ten weights and the slot count, then
the UI calculates eligible totals and displayed probabilities from that profile
row. It does not derive fishing slots or odds from `fishing_mons.groups` or the
legacy shared `encounter_rates` vector.

Traversal accessibility uses the nearby-source, actual-known-move validation
in the Native HM catch-window specification, including Surf and the Den's
required Whirlpool acquisition.

`make wild-encounters-v2-check`, `make wild-encounters-v2-hm-audit` and the
Cartographer projection (`game/tools/wild_encounters/v2/`) cover every Wayfarer
map profile and time-of-day variant at every integer TR from 0 through 160
(0 to 24 badges, the [TR scale](../prds/player-trainer-rating.md#how-you-earn-it)).
For every quality they report:

- Raw entry weights and eligible entries.
- Renormalized entry and aggregate species probabilities.
- Lure-off and Lure-on probabilities using the production eligible-sequence
  mirror rule.
- Probability per successful encounter and per unmodified cast using the 25,
  50, and 75 percent base bite rates.
- Expected unmodified casts for qualifying fishing catches in the catch-window
  scenarios.

Generation fails if profile shape or totals drift, an eligible entry has zero
weight, any Old Rod entry falls below the PRD's minimum, or a required scenario
lacks a qualifying reachable source under the catch-window contract. A
qualifying fishing source provides at least 8 percent per successful Old Rod
encounter and 2 percent per unmodified cast.

### Validation

Automated validation must cover:

- Exact profile values, totals, ten-entry views, and every weighted-roll
  boundary for all three qualities.
- Empty-entry exclusion, renormalization, and Lure
  mirroring for both full and filtered profiles.
- Raw slot handoff to the randomizer, zero-data spots, rod-independent Feebas,
  and the unchanged bite probabilities and modifier cap.
- Chain fishing's shiny rolls: two per hooked Pokémon, capped at 40, and none
  outside a fishing encounter (`test/fishing.c`).
- Pokédex and Cartographer inclusion of species from each former rarity band
  for every quality.
- All 120 ordered triples of distinct givers from the six, including
  Hoenn-first and mixed-region orders, refusal, repeat interaction, and
  quality-specific presentation.
- Every unused giver after the three-award cap: normal capped or follow-up
  dialogue, no invalid-state message, no additional item, no registration
  change, and no contribution flag consumption. Include Dewford's tutorial.
- A full-pocket first award failure, full-pocket Good and Super upgrades, Bag
  slot reuse, both registered-item shortcuts, invalid-state rollback, and
  contributor flag ordering.
- Six distinct nonzero contribution flags, matching each script check and
  helper argument, with flags set only after successful awards.
- Persistence of the current rod and all six contributor states through travel
  among Johto, Kanto, and Hoenn, including the S.S. Aqua transition and travel
  between awards. Revisit contributors after travel.
- Deterministic generator output and all accessibility thresholds in the
  parent PRD.

Run generator and mechanics tests for HNS/Wayfarer. Compile the affected
encounter, fishing, Bag, item-use, Pokédex, and map-script objects, then build a
complete HNS release ROM. Playtest each quality, Hoenn-first and mixed-region
giver orders, an unused giver after Super Rod, Dewford's capped tutorial, both
registered-item shortcuts, regional travel and repeat visits, a filtered
fishing table, and Route 119 Feebas.

## References

- [Wild level scaling](wild-level-scaling.md)
- [Wild encounter data](../../game/src/data/wild_encounters.json)
- [Wild encounter runtime](../../game/src/wild_encounter.c)
- [Fishing runtime](../../game/src/fishing.c)
- [Bag implementation](../../game/src/item.c)
