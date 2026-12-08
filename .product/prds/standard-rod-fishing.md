# Standard Rod fishing progression

Implemented: Yes

Specification: [Standard Rod fishing](../specs/standard-rod-fishing.md)

Every rod rolls the place's level as [wild level scaling](../specs/wild-level-scaling.md#encounter-level)
defines, and the [Wild encounters v2](wild-encounters-v2.md) tables hold each
map's fishing entries.

Traversal recovery follows the [Native HM catch windows](native-hm-catch-windows.md):
an eligible catch must actually know the required utility. A reachable land
source or successful Old Rod fishing source must offer at least 8% per
successful encounter, without summing across places. A qualifying fishing
source therefore provides at least 2% per unmodified cast. A production test
replays these scenarios (`game/test/native_hm_catch_coverage.c`).

## Intent

Let the first fishing rod reach every species in a location's authored fishing
population. Better rods improve bite reliability and the odds of uncommon
catches instead of unlocking separate species pools.

The player carries only their best Standard Rod. This keeps rod progression
without filling the Key Items pocket with obsolete equipment, and it makes the
existing fishing content available without per-map edits.

This PRD covers only the HNS/Wayfarer build, including its connected Johto,
Kanto, and Hoenn regions.

## Design

Standard Rod is the product term for one fishing tool with three quality
states. The Bag presents the current state through the traditional item names:
Old Rod, Good Rod, and Super Rod.

Every quality state can select every eligible entry in the current map's
fishing table. Each table has ten entries, in rarity order:

| Entries | Rarity band |
| --- | --- |
| 0 and 1 | Common catches |
| 2 through 4 | Less common catches |
| 5 through 9 | Rare catches |

The bands describe rarity only. They do not determine which species a rod can
encounter.

Each quality state has one global ten-entry weight profile shared by every map
and time-of-day variant in Wayfarer. The game selects directly from the ten
entries using that profile, with one roll and no per-band pre-roll.

The profiles below total 100. When all entries are filled, each value is the
entry's percentage among successful fishing encounters. An empty entry is
removed and the remaining values are renormalized.

| Quality | Entry 0 | Entry 1 | Entry 2 | Entry 3 | Entry 4 | Entry 5 | Entry 6 | Entry 7 | Entry 8 | Entry 9 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Old Rod | 38 | 22 | 10 | 8 | 8 | 4 | 3 | 3 | 2 | 2 |
| Good Rod | 25 | 18 | 12 | 10 | 9 | 7 | 6 | 5 | 4 | 4 |
| Super Rod | 12 | 10 | 11 | 10 | 10 | 10 | 10 | 9 | 9 | 9 |

The resulting rarity-band shares make each upgrade visible without removing
the common population:

| Quality | Common entries 0 and 1 | Less common entries 2 through 4 | Rare entries 5 through 9 |
| --- | ---: | ---: | ---: |
| Old Rod | 60% | 26% | 14% |
| Good Rod | 43% | 31% | 26% |
| Super Rod | 22% | 31% | 47% |

All eligible entries have a nonzero chance at every quality. Good Rod shifts
weight toward the middle and rare entries. Super Rod shifts it further toward
the rare entries. An upgrade never removes a species from the local fishing
population.

The base chance that a fish bites remains tied to rod quality:

| Quality | Base bite chance |
| --- | ---: |
| Old Rod | 25% |
| Good Rod | 50% |
| Super Rod | 75% |

Existing bite modifiers apply after the quality's base chance and keep their
existing cap.

### Where and when you fish

Two bonuses from X and Y reward picking a spot rather than casting anywhere:

- **Near land.** Each side of the bobber that is not open water (a shore,
  rock, pier or the map's edge) adds 20 points of bite chance. A cast into a
  narrow channel or a corner bites far more often than one into open water.
- **Dawn and dusk.** Fish bite 20 points more often in the morning
  (4:00–8:00) and the evening (20:00–24:00).

### Chain fishing

Hooking Pokémon one after another, as in X and Y, raises the shiny odds. Each
Pokémon hooked in a row adds two shiny rolls, up to 40 extra rolls at 20 in a
row: from about 1 in 8,192 to about 1 in 200. A cast with no bite, a Pokémon
that gets away, a shiny encounter, or leaving through a warp ends the chain.
Any species counts, so the chain rewards a good spot, not one target.

All six rod givers in Wayfarer's connected world share one global
progression. They retain their locations and access conditions:

| Region | Contributor |
| --- | --- |
| Johto | Route 32 Pokémon Center Fishing Guru |
| Johto | Olivine City House 3 fisherman |
| Kanto | Route 12 house fisherman |
| Hoenn | Dewford Town fisherman |
| Hoenn | Route 118 fisherman |
| Hoenn | Mossdeep City House 3 fisherman |

No giver owns a fixed quality. Any first three distinct contributors, including
Hoenn-first and mixed-region routes, award the same progression:

| Prior successful contributors | Award from an unused giver |
| ---: | --- |
| 0 | Old Rod |
| 1 | Good Rod, replacing the Old Rod |
| 2 | Super Rod, replacing the Good Rod |
| 3 | No further upgrade; use capped dialogue or the existing follow-up |

The same giver cannot advance the rod twice. After contributing, that NPC uses
repeat dialogue or their existing follow-up activity. Declining an offer or a
failed transaction does not consume the contribution. After the third award,
unused givers acknowledge the completed rod or offer their follow-up; they do
not award another item, report an invalid state, or set a contribution flag.

Permanent per-giver flags record successful awards only. All six flags and the
current rod persist across regional travel. Traveling to Hoenn, Johto, or Kanto
never resets progression or starts a separate regional sequence.

The player owns at most one of the three rod items after an award or upgrade.
If the replaced rod appears in either registered-item shortcut slot, the
replacement remains registered in that slot.

The first Old Rod award requires a free Key Items slot. If that award fails,
the giver remains unused and the player can try again after making Bag space.
Good and Super upgrades reuse the lower rod's occupied slot and must not require
spare Key Item capacity. Replacement is atomic: any failure leaves the current
rod, registration, and giver state unchanged.

## Boundaries

Each map's ten fishing entries come from the v2 encounter tables. Rod quality
does not move species between entries or change land, Surf, Rock Smash, hidden,
fixed, scripted, or facility encounters.

Rod giver locations and their story or geography gates are unchanged. Givers
keep their personal dialogue, relationships, tutorials, and side activities;
their item handling supports order-independent upgrades.

This feature does not redesign the fishing animation or reeling minigame. The
Easier Fishing option and the existing manual behavior for each displayed rod
quality remain available.

Standard Rod defines no save conversion or compatibility behavior.

## Balance

The Old Rod should make the full local fishing population real rather than
merely theoretical. When all ten entries are eligible, the least likely entry
must have at least a 0.5% chance among successful fishing encounters. Any
species used as a required traversal recovery must receive a separate
accessibility check and cannot rely on a trophy-level probability.

The least likely Old Rod entries have a 2% chance among successful encounters.
Required traversal recovery follows the Native HM catch-window contract: an
eligible catch must actually know the required utility at the relevant Trainer
Rating (TR) and time. One reachable source must provide at least 8% per
successful Old Rod encounter, or the qualifying land-source chance, without
adding probabilities across locations. A fishing source therefore provides at
least 2% per unmodified cast at the Old Rod's 25% bite rate, averaging no more
than 50 casts. Lure use is not required. The qualifying catches include Surf
and the Den's required Whirlpool acquisition, and hold at every TR from 0
through 160 (0 to 24 badges, the
[TR scale](player-trainer-rating.md#how-you-earn-it)).

An upgrade is noticeable during ordinary play. Good Rod makes the less common
and rare entries collectively more common than Old Rod does, and Super Rod
further increases the rare entries. Common entries remain available at every
quality, so upgrading creates no reverse collection gate.

The profiles are global rather than map-specific.

## Content

Standard Rod reuses each map's fishing table without map-specific edits. Rod
content is limited to rod items, rod giver scripts, and dialogue.

Item descriptions should communicate the progression:

- Old Rod can catch any Pokémon living in the local fishing population.
- Good Rod improves the chance of uncommon catches and the chance of a bite.
- Super Rod provides the best chance of rare catches and the chance of a bite.

Rod giver dialogue must work whether that NPC is the first, second, or third
specialist the player visits. Each conversation keeps the NPC's personal and
regional flavor, then uses progression-aware text for the award:

- A first contributor introduces fishing and gives the Old Rod.
- A second contributor recognizes the player's experience and improves the rod
  to Good Rod quality.
- A third contributor completes the rod's improvement to Super Rod quality.
- A used contributor switches to repeat dialogue or their follow-up activity.
- An unused contributor met after Super Rod acknowledges the completed rod
  without an award or a failure message.

Dewford keeps its fishing tutorial. It must remain useful whether he gives the
first rod, either upgrade, or meets a player whose rod is already complete.
Olivine keeps the seaside setting and the fisherman's 30 years of experience
as the basis for his help.

Dialogue must not identify a location with a fixed rod tier or claim that
different rods reveal exclusive groups of Pokémon. Lines that discuss quality
should instead explain better bite rates and improved odds for uncommon catches.

## Presentation

The Key Items pocket shows only the player's current rod quality. Upgrading
uses the ordinary item-received presentation, then replaces the previous rod
without requiring the player to discard or unregister it. The award text and
fanfare use the quality granted in the current playthrough, not the giver's
original tier.

The traditional Old Rod, Good Rod, and Super Rod names, icons, fishing
animations, and item-use flow remain. Standard Rod does not need to appear as a
player-facing term.

Pokédex and other ordinary population displays should treat all ten authored
entries as part of the location's fishing population regardless of the current
rod quality. They do not need to display exact slot probabilities.

## Interactions

- Empty entries are ineligible. The game renormalizes the current quality's
  weights across the eligible entries, so a selected empty entry never turns a
  successful bite into a silent failure.
- After selection, the place's level and the slot's stage rules set the
  encounter, as for other ordinary encounters.
- Time-of-day variants retain their own ten authored entries and use the same
  quality profile.
- Randomizer mode receives the selected entry and raw entry index as it does
  for other ordinary encounters.
- The special Route 119 Feebas check remains separate from normal table
  selection and works with every rod quality.
- Sticky Hold, Suction Cups, follower friendship, the near-land and
  dawn-and-dusk bonuses continue to modify bite chance without changing the
  local species pool. Traversal accessibility counts only the unmodified cast.
- Chain fishing changes only the shiny odds, never which species bites.
- An active Lure retains its existing 20% slot-reversal behavior across the
  unified eligible sequence. This intentionally favors the rare end of the
  ten-entry pool and must be balanced alongside the three quality profiles.
- Easier Fishing continues to skip the reactive reeling sequence. Manual
  Fishing keeps the existing timing and repeat-round behavior associated with
  the displayed rod quality.
- Ordinary encounter readers use the same unified eligible population as an
  actual fishing encounter.

## Constraints

The feature must preserve the existing ten-entry fishing data shape. It may add
global quality profiles and change runtime selection, but it must not require
new per-map fishing data.

Rod quality uses the existing mutually exclusive rod items rather than a new
quality save field. Wayfarer needs six distinct permanent contribution flags,
one for each giver. The number of set flags determines the next award, and
the physical rod item determines the quality available for use.

The award or replacement, transfer of either registered-item shortcut, and the
giver's contribution flag form one atomic transaction. The giver flag is set
only after the item and registration changes succeed. A failed transaction
leaves all three unchanged and remains retryable.

Contribution state must use dedicated nonzero flags, not current rod possession
or regional item-received aliases. Regional transitions, including the S.S.
Aqua transition, must never clear any of the six contribution flags.

Acceptance covers all 120 ordered selections of three distinct givers from the
six, plus refusal, repeat visits, Hoenn-first routes, mixed-region routes,
travel between awards, and unused givers after Super Rod. Capped Dewford visits
must retain access to the tutorial without consuming his contribution.

## References

- [Standard Rod fishing specification](../specs/standard-rod-fishing.md)
- [Wild level scaling](../specs/wild-level-scaling.md)
- [Wild encounter data](../../game/src/data/wild_encounters.json)
- [Fishing configuration](../../game/include/config/fishing.h)
