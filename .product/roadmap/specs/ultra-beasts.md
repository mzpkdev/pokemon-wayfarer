# Ultra Beasts

PRD: [Ultra Beasts](../prds/ultra-beasts.md)
Implemented: No

## Scope

This specification defines the daily wormhole, the ten encounters, Samson Oak's
calls and Beast Balls, and the Master Ball fix. Wayfarer only. No `map.bin`
changes.

[Legendaries never faint](../../specs/legendaries-never-faint.md) defines the
hold at 1 HP and the flee. The rest is not used here, because the day's wormhole
does that job.

### Current Wayfarer behavior

- `VAR_ALOLA_STATE` becomes 4 when Samson Oak gives a Beast Ball, once. Nothing
  else gives one, outside the item randomizer.
- `ComputeBallData` multiplies by 5 for a Beast Ball on an Ultra Beast, and by
  about 0.1 for every other Ball. It returns before the Master Ball case, so a
  Master Ball is not a sure catch.
- `DailySlots_OnMapLoad` (`game/src/wayfarer_daily_slots.c`) stamps the day on
  map load, and knows when the day has changed. `DailySlots_Roll` gives the same
  result for the same save, day and arguments.
- `LeaguePhone_TryStartCall` is polled when the field has control, and starts the
  league's calls.
- All eleven species are excused from the Pokédex with `dexNotRequired`.

## Behavior

### State

Two Coast bank variables, from the free slots 12 to 15:

| Variable | Holds |
| --- | --- |
| `VAR_WAYFARER_ULTRA_BEASTS_CAUGHT` | One bit per Ultra Beast, in the order of the Encounters table |
| `VAR_WAYFARER_WORMHOLE` | Today's wormhole, below |

| Bits of `VAR_WAYFARER_WORMHOLE` | Meaning |
| --- | --- |
| 0 to 3 | The Ultra Beast, 1 to 10. 0 means no wormhole today |
| 4 to 7 | The spot, 0 to 9 |
| 8 | Samson Oak has told the player |
| 9 | Closed: caught or driven off |
| 10 | Beast Balls refilled today |

The draw is stored, not worked out again each time. Catching one or visiting a
new region would otherwise change it in the middle of the day.

### The daily draw

When `DailySlots_OnMapLoad` stamps a new day, set `VAR_WAYFARER_WORMHOLE` to 0.
Then, if all of these hold, draw a wormhole:

- `VAR_ALOLA_STATE` is 4 or more;
- `GetTrainerRating() >= WAYFARER_LEGENDARY_TR`;
- at least one Ultra Beast is uncaught; and
- `DailySlots_Roll(DAILY_ROLL_WORMHOLE, 0, 0) % 2` is 0.

| Pick | Roll | From |
| --- | --- | --- |
| Ultra Beast | `DailySlots_Roll(DAILY_ROLL_WORMHOLE, 1, 0)` | The uncaught ones, in table order |
| Spot | `DailySlots_Roll(DAILY_ROLL_WORMHOLE, 2, 0)` | The spots in regions already visited, in table order |

Add `DAILY_ROLL_WORMHOLE` at the end of `enum DailyRollKind`, so that existing
draws do not change. Kanto, Johto and Hoenn count as visited by
`GetRegionVisitedState`. Alola always does, since its story is done.

The stamp does not move aboard a ferry, so the wormhole and its news don't
either.

### Spots

| # | Map | Ultra Beast | Wormhole |
| ---: | --- | --- | --- |
| 0 | `Route9_hns` | 3,35 | 3,34 |
| 1 | `Route15_hns` | 92,17 | 92,16 |
| 2 | `Route25_hns` | 9,25 | 9,24 |
| 3 | `Route44_hns` | 57,23 | 57,22 |
| 4 | `Route45_hns` | 4,87 | 4,86 |
| 5 | `LakeOfRage_hns` | 28,43 | 28,42 |
| 6 | `Route119` | 18,114 | 18,113 |
| 7 | `Route120` | 8,7 | 8,6 |
| 8 | `Route123` | 78,15 | 78,14 |
| 9 | `UlaulaIsle_hns` | 25,38 | 25,37 |

Route 123's spot is reached from the Route 122 side, so it needs Surf.

All are at elevation 3. By the collision data, every spot is walkable and two
objects there close off no tile.

Each map gains two `wayfarer_only` objects at the end of its `object_events`, so
that existing local IDs, which the daily item and trainer slots use, do not move.

- The Ultra Beast takes its graphics from `VAR_OBJ_GFX_ID_2`. Hoenn's storms use
  variable 1, and Route 118 touches two of these routes.
- The wormhole uses one new 32x32 sprite. Its script does nothing.
- Both share one hide flag, a `FLAG_TEMP_*` that is unused on that map.

On transition, the map script sets the hide flag. If today's wormhole is at this
map's spot and is not closed, it then sets the graphics variable and clears the
flag. `Route45_hns` and `UlaulaIsle_hns` have no transition script today and gain
one. The others add this to theirs. In `LakeOfRage_hns` it must come before the
branches that end the script.

A hide flag does not remove an object that is already on screen, and walking into
a connected map keeps those objects. Several spots are close to such an edge. So
when a crossing starts a new day, `DailySlots_OnCameraTransition` must also remove
the Ultra Beast and the wormhole, as it already does for daily trainers and
items.

### Encounters

| Bit | Species | Level |
| ---: | --- | ---: |
| 0 | `SPECIES_NIHILEGO` | 70 |
| 1 | `SPECIES_BUZZWOLE` | 70 |
| 2 | `SPECIES_PHEROMOSA` | 70 |
| 3 | `SPECIES_XURKITREE` | 70 |
| 4 | `SPECIES_CELESTEELA` | 70 |
| 5 | `SPECIES_KARTANA` | 70 |
| 6 | `SPECIES_GUZZLORD` | 70 |
| 7 | `SPECIES_POIPOLE` | 70 |
| 8 | `SPECIES_STAKATAKA` | 70 |
| 9 | `SPECIES_BLACEPHALON` | 70 |

Interacting plays the cry and starts the battle with
`BattleSetup_StartLegendaryBattle`, with its default transition and music. There
is no rating check here, because the draw has already made it and Trainer Rating
never falls.

| Outcome | What the script does |
| --- | --- |
| Caught | Set the species' caught bit and the closed bit, remove both objects, show the "closed" line |
| Driven off | Set the closed bit, remove both objects, show the "closed" line. The shared rest line is not shown |
| Ran or teleported | Remove both objects and show the shared "vanished" line. Both are back on the next map entry of the same day |
| Lost or drew | The normal blackout runs. The wormhole stays for the day |

All spots share one script. It first checks that today's wormhole is open at
this map's spot, and otherwise removes both objects and ends. It then branches
on the species, and each branch names its species in `setwildbattle` so that the
Pokédex audit finds it.

`legendaryresult` needs a rest flag today. Give it a way to report the result
without starting a rest, and make the content check that looks for it accept
that form.

A new day stamped while the player is on the spot's map, by a menu or a battle,
changes nothing until the next map load. The caught bit comes from the
species that was fought, not from the variable.

### Samson Oak

**By phone.** When the field has control and no league call is due, start his
call if:

- today has a wormhole that is neither told nor closed;
- `FLAG_HAS_MATCH_CALL` is set;
- the league calls' own place and state guards pass; and
- the player is not on the wormhole's map, or in `Melemele_PlayerHouse_hns` with
  Samson Oak.

Use `pokenavcall`, as `league_phone.inc` does, with his name set by the
`setspeaker` macro. Samson Oak
is not added to the contact list. The call sets the told bit. The place is the
map's region map name, and the lines are in the PRD.

**In the villa.** These are row 4 of
[his table](cosmog-necrozma.md#samson-oak), checked in this order. Both can
happen in one talk.

1. If any Ultra Beast is uncaught, today's refill is unused and the Bag holds
   fewer than five Beast Balls, give enough to reach five and set the refill bit.
   With no room, show the usual full-Bag line and leave the bit clear.
2. If there is a wormhole today that is not closed and not told, tell the news
   and set the told bit.

To hear the place again after that, the player asks once more. If neither step
applies and an open wormhole has been told, his line names the place again,
before rows 5 and 6.

The refill needs the same conditions as the draw's first two, so nothing is
offered before Trainer Rating 120.

If this ships before Cosmog, the two steps go directly before his existing
thanks.

### Master Ball

In `ComputeBallData`, a Master Ball thrown at an Ultra Beast sets
`guaranteedCapture`, before the Ultra Beast multiplier is applied. Other Balls
do not change. Standalone builds get the same fix.

### Pokédex

- Keep `dexNotRequired` on all eleven species.
- Run `game/tools/wayfarer_pokedex/obtainability.py --write`. The eleven move to
  `excusedButObtainable`. Update the counts pinned in `test_obtainability.py`.

### Live documents to update when this ships

- [Alola encounters](../../specs/alola-encounters.md): its Scope leaves Ultra
  Beasts to a later spec. Link this one.
- [Legendaries never faint](../../specs/legendaries-never-faint.md): encounters
  that use a daily bit and not a rest bit.

## Validation

- **Draw:** no wormhole before the Beast Ball or at `WAYFARER_LEGENDARY_TR - 1`.
  Over 1,000 simulated days, about half have one, and all ten species and every
  eligible spot come up.
- **Regions:** with only one region visited, only its spots and Ula'ula Isle
  come up. Visiting a new region mid-day does not move today's wormhole.
- **Stability:** the same wormhole stays through saving, reloading and changing
  maps all day.
- **Spots:** at all ten, both sprites appear, the Ultra Beast can be talked to,
  and everything beyond it can still be reached. Daily items, daily trainers and
  Berry trees on those maps are unchanged.
- **Arrival:** by connected route, by Fly and from a building. Cross between
  Routes 118 and 119 with a storm on Route 118.
- **Outcomes:** catch, driven off, run, teleport and loss. Caught and driven off
  close it for the day. The others leave it.
- **Midnight:** let the day end on the spot's map, and during the battle.
  Nothing disappears in view, and a catch is kept. On Routes 9, 15 and 45, let
  the day end beside the Ultra Beast, then step into the next map and back: the
  old pair is gone, and the new day's wormhole is untouched.
- **Calls:** he calls once per wormhole, never during a league call, in a
  Safari, contest or challenge, or after it has closed, nor in his own villa.
  Without a phone, the villa works.
- **Beast Balls:** refill from 0, 4 and 5, with a full Ball pocket, twice in one
  day, and after all ten are caught.
- **Balls:** Beast, Ultra and Master Ball on an Ultra Beast, and Beast and
  Master Ball on an ordinary Pokémon.
- **Completion:** with all ten caught, no day draws a wormhole.
- `make wayfarer-pokedex-audit` and `make check` pass.

## References

- [Daily draws](../../../game/src/wayfarer_daily_slots.c)
- [Ball formula](../../../game/src/battle_script_commands.c)
- [League calls, the pattern to follow](../../../game/src/league_phone.c) and [their scripts](../../../game/data/scripts/league_phone.inc)
- [Samson Oak](../../../game/data/maps/Melemele_PlayerHouse_hns/scripts.inc)
- [Wayfarer variables](../../../game/include/constants/vars.h)
