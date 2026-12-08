# Wild double battles

PRD: [Wild double battles](../prds/wild-double-battles.md)

Implemented: Yes

## Scope

When an ordinary land, Surf or Rock Smash encounter becomes a double battle,
and which encounters never do.

## Behavior

`include/config/battle.h` sets `B_DOUBLE_WILD_CHANCE` to 10 and
`B_DOUBLE_WILD_REQUIRE_2_MONS` to `TRUE`.

`TryDoDoubleWildBattle` (`src/wild_encounter.c`) returns `FALSE` when any of
these hold, before it rolls:

- `TrainerOnlyCanEnterWildEncounter()`.
- `GetSafariZoneFlag()` or `GetBugContestFlag()`.
- `BattleSetup_IsUnidentifiedGhostEncounter()`: a Pokémon Tower floor without
  the Silph Scope in the Bag.
- `IsNuzlockeActive()` or `IsOneTypeChallengeActive()`.
- `GetMonsStateToDoubles()` is not `PLAYER_HAS_TWO_USABLE_MONS`.

Otherwise it returns `TRUE` when `(Random() % 100) + 1 <= 10`.

`StandardWildEncounter` (land and water) and `RockSmashWildEncounter` start
every battle through `StartEligibleWildBattleOrDouble`. After the first Pokémon
passes the area's checks, it asks `TryDoDoubleWildBattle`. On `TRUE` it rolls a
second Pokémon from the same header, time of day and area through
`TryGenerateWildMonFromProfile`, with Keen Eye (land and Surf) or Repel and Keen
Eye (Rock Smash). If that roll fails, the first Pokémon is restored to
`gEnemyParty[0]` and fought alone. If it succeeds, the first Pokémon moves to
`gEnemyParty[1]`, `SetNuzlockeChecks` refreshes the capture flags for the new
encounter, and `BattleSetup_StartDoubleWildBattle` starts the battle. Under
`TESTING`, the wild-start interception counts a double like a single.

Roamers, mass outbreaks, Sweet Scent, fishing, and scripted
battles never call the helper, so they stay single.

`GetBallThrowableState` (`src/item_use.c`) refuses a Ball while both opponents
are alive (`BALL_THROW_UNABLE_TWO_MONS`).

## Validation

- `test/wild_double_battles.c`: over 1,000 seeds, a two-Pokémon party gets a
  double between 6% and 14% of the time on Route 30, a one-Pokémon party never;
  the Bug-Catching Contest and Pokémon Tower without the Silph Scope never.
- `test/trainer_only_encounter_sources.c` still covers every source with an
  empty party, which never rolls a double.

## References

- [Wild encounter runtime](../../game/src/wild_encounter.c)
- [Battle configuration](../../game/include/config/battle.h)
