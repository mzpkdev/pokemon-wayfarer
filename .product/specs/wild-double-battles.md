# Wild double battles

PRD: [Wild double battles](../prds/wild-double-battles.md)

Implemented: Yes

## Scope

When an ordinary land, Surf or Rock Smash encounter becomes a double battle,
how the chance follows the place's reach and dungeon intent
([reach assignments](reach-assignments.md)), and which encounters never do.

## Behavior

`include/config/battle.h` sets `B_DOUBLE_WILD_REQUIRE_2_MONS` to `TRUE`, and
`B_DOUBLE_WILD_CHANCE` to 10 as a guard value (below).

`GetWildDoubleBattleChance(headerId)` (`src/wild_encounter.c`) returns the
chance in percent from the header's `gWildEncounterPlaces` record:

| `reach` | Chance |
| --- | ---: |
| `WILD_REACH_ROAD` | 0 |
| `WILD_REACH_WILDS` | 10 |
| `WILD_REACH_OUTLANDS` | 20 |
| `WILD_REACH_DUNGEON` | by `intent`, below |

| `intent` | Chance |
| --- | ---: |
| `WILD_DUNGEON_MILD` | 10 |
| `WILD_DUNGEON_MILD_TO_MODERATE` | 12 |
| `WILD_DUNGEON_MODERATE` | 15 |
| `WILD_DUNGEON_MODERATE_TO_HARD` | 18 |
| `WILD_DUNGEON_HARD` | 20 |
| `WILD_DUNGEON_BRUTAL` | 25 |

A header outside `gWildMonHeaderCount`, or an unknown intent, uses
`B_DOUBLE_WILD_CHANCE`. Today no caller reaches that: every path returns on
`HEADER_NONE` before it asks. The floor within a dungeon does not change the chance.

`TryDoDoubleWildBattle` (`src/wild_encounter.c`) returns `FALSE` when any of
these hold, before it rolls:

- `TrainerOnlyCanEnterWildEncounter()`.
- `GetSafariZoneFlag()` or `GetBugContestFlag()`.
- `BattleSetup_IsUnidentifiedGhostEncounter()`: a Pokémon Tower floor without
  the Silph Scope in the Bag.
- `IsNuzlockeActive()` or `IsOneTypeChallengeActive()`.
- `GetMonsStateToDoubles()` is not `PLAYER_HAS_TWO_USABLE_MONS`.

Otherwise it reads the chance for the `headerId` its caller passes (the header
the first Pokémon came from) and returns
`TRUE` when the chance is not zero and `(Random() % 100) + 1 <= chance`. A
Road never consumes the roll.

`StandardWildEncounter` (land and water) and `RockSmashWildEncounter` start
every battle through `StartEligibleWildBattleOrDouble`. Headbutt trees use the
same rock table through `HeadbuttWildEncounter` (`callnative` from
`EventScript_HeadbuttTree` in `data/scripts/field_move_scripts_hns.inc`), which
always starts a single battle. After the first Pokémon
passes the area's checks, it asks `TryDoDoubleWildBattle`. On `TRUE` it rolls a
second Pokémon from the same header, time of day and area through
`TryGenerateWildMonFromProfile`, with the same Repel and Keen Eye checks as the
first. If that roll fails, the first Pokémon is restored to
`gEnemyParty[0]` and fought alone. If it succeeds, the first Pokémon moves to
`gEnemyParty[1]`, `SetNuzlockeChecks` refreshes the capture flags for the new
encounter, and `BattleSetup_StartDoubleWildBattle` starts the battle. Under
`TESTING`, the wild-start interception counts a double like a single.

Roamers, mass outbreaks, Sweet Scent, fishing, Headbutt and scripted battles
never call the helper, so they stay single.

`gBattleResults.shinyWildMon` (`src/battle_main.c`) is also set when a wild
double's `gEnemyParty[1]` is shiny, so either one can air the shiny news.

`GetBallThrowableState` (`src/item_use.c`) refuses a Ball while both opponents
are alive (`BALL_THROW_UNABLE_TWO_MONS`).

## Validation

- `test/wild_double_battles.c`:
  - The chance is 0 on Route 30 (Road), 10 on Route 9 (Wilds) and 20 on
    Route 28 (Outlands); 10 in Union Cave (Mild), 12 in Pokémon Mansion (Mild
    to moderate), 15 in Ice Path (Moderate), 18 in Tin Tower (Moderate to hard),
    20 in Seafloor Cavern (Hard) and 25 in Cerulean Cave (Brutal).
  - Over 1,000 seeds with a two-Pokémon party: no doubles on Route 30, 6–14%
    on Route 9, 15–25% on Route 28. A one-Pokémon party never gets one.
  - The Bug-Catching Contest and Pokémon Tower without the Silph Scope never
    get one.
  - A One-Type or Nuzlocke run never gets one.
- `test/trainer_only_encounter_sources.c` still covers every source with an
  empty party, which never rolls a double.

## References

- [Wild encounter runtime](../../game/src/wild_encounter.c)
- [Battle configuration](../../game/include/config/battle.h)
