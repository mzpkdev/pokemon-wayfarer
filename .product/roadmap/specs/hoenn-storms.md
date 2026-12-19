# Storms over Hoenn

PRD: [Storms over Hoenn](../prds/hoenn-storms.md)
Implemented: No

## Scope

This specification defines the storms that follow Groudon and Kyogre, and the
Tornadus, Thundurus and Landorus encounters in them. Wayfarer only. No `map.bin`
changes.

[Legendaries never faint](../../specs/legendaries-never-faint.md) defines the
hold at 1 HP, the flee and the rest.

### Current Wayfarer behavior

- The scientist in `Route119_WeatherInstitute_2F` is the only thing that starts a
  storm. He does so once `WayfarerHoenn_IsLateLegendaryReady` is true: crisis
  resolved and `WAYFARER_LEGENDARY_TR` reached. Trainer Rating never falls.
- `CreateAbnormalWeatherEvent` (`game/src/field_specials.c`) picks one of 16
  spots and resets the step counter. Values 1 to 8 of
  `VAR_ABNORMAL_WEATHER_LOCATION` are Groudon's, on Routes 114, 115, 116 and 118.
  Values 9 to 16 are Kyogre's, on Routes 105, 125, 127 and 129.
- `FLAG_TEMP_2` stops him from starting another storm on the same visit to the
  floor. Leaving the floor and asking again replaces the storm.
- A storm does not move. `AbnormalWeatherHasExpired` ends it on the 1,000th step.
  On the storm's own route, a message and a fade play first.
- Each route's scripts compare the variable with exact values, to set the weather
  and place the cave.
- When both are caught or resting, the scientist says there is no abnormal
  weather.

## Behavior

### State

The storm reuses `VAR_ABNORMAL_WEATHER_LOCATION` and its step counter, with 24
new values:

| Values | Pokémon |
| --- | --- |
| 17 to 24 | Tornadus |
| 25 to 32 | Thundurus |
| 33 to 40 | Landorus |

Inside each block, the spots keep the order of values 1 to 8. The new values
match none of the existing comparisons, so no cave opens.

| Flag | Where | Set | Cleared |
| --- | --- | --- | --- |
| `FLAG_WAYFARER_<SPECIES>_RESOLVED`, three | Coast bank, free slots from 166 to 191 | On capture | Never |
| `FLAG_REST_<SPECIES>`, three | After the last used rest bit | When driven off | By the daily update |
| The objects' hide flags | `FLAG_TEMP_16` and `FLAG_TEMP_17` | See below | On every map load |

No existing constant changes value. `ABNORMAL_WEATHER_LOCATIONS` stays 16,
because the region map sizes its cave tables with it. That code already ignores
larger values.

### Choosing a storm

The new storms are considered only when `FLAG_DEFEATED_GROUDON` and
`FLAG_DEFEATED_KYOGRE` are both set. In Wayfarer, only a capture sets them. A
resting Groudon or Kyogre is not enough.

Those names work in Hoenn's map scripts. In C they are 0, so use
`HOENN_DEFEATED_GROUDON_FLAG`, `HOENN_DEFEATED_KYOGRE_FLAG` and
`HOENN_VAR_ID(...)`, as `CreateAbnormalWeatherEvent` does.

The candidates are, in order:

1. Tornadus and Thundurus, each if unresolved and not resting.
2. Landorus, if both of them are resolved, and it is unresolved and not resting.

With at least one candidate, pick one at random, then one of its eight spots at
random, and reset the step counter.

Start a storm when `FLAG_TEMP_2` is clear, as today, or when the location is
`ABNORMAL_WEATHER_NONE`. The second case is new. A storm can run out while the
player walks around the same floor, and today the scientist then reads a map
name from before the start of the list. Fix it for Groudon and Kyogre's storms
too.

| Case | The scientist says |
| --- | --- |
| Not ready, or Groudon or Kyogre not yet caught | What he says today |
| A candidate exists | The report for that Pokémon, with the route's name |
| No candidate, and at least one is unresolved | The calm line |
| All three resolved | The existing "no longer being reported" text |

The lines are in the PRD. Each report opens with the existing "I track weather
patterns over the HOENN region."

`GetAbnormalWeatherMapNameAndType` returns `FALSE` for Groudon and `TRUE` for
everything higher. Both it and the expiry check index a 16-entry map list, so
both must map the new values to their route first.

In `Route119_WeatherInstitute_1F`, worker 1 shows a new line while Groudon and
Kyogre are both caught and any of the three is unresolved:

> We've been noticing wild winds and lightning over the western routes lately…

It replaces the last page of his existing hint. The Slateport Harbor sailor
talks about diving, so he does not change.

### On the route

Each of the four routes gains two `wayfarer_only` objects at the end of its
`object_events`, one for each spot. They face down and do not move. All
eight take their graphics from `VAR_OBJ_GFX_ID_1`. The neighboring maps use only
variables 0 and 3, and there is never more than one storm.

One object moved with `setobjectxyperm` would not do. The spots on Routes 114 and
116 have different elevations, and that command changes only the position.

On transition, the route script:

1. Sets both hide flags.
2. If the storm is one of the new ones and is on this route, sets the weather and
   the graphics variable, and clears the hide flag of the storm's spot.

| Pokémon | Weather | In battle |
| --- | --- | --- |
| Tornadus | `WEATHER_LEAVES` | No weather |
| Thundurus | `WEATHER_RAIN_THUNDERSTORM` | Rain. `B_THUNDERSTORM_TERRAIN` is off, so no Electric Terrain |
| Landorus | `WEATHER_SANDSTORM` | Sandstorm |

Each spot is the open tile below the old cave mouth, except Route 118 east. There,
that tile is in a narrow passage to three Berry trees, so the spot is on the open
ground just south of it.

| Spot | Tile | Elevation |
| --- | --- | ---: |
| Route 114 north | 7,5 | 3 |
| Route 114 south | 6,47 | 4 |
| Route 115 west | 21,7 | 3 |
| Route 115 east | 36,11 | 3 |
| Route 116 north | 59,14 | 4 |
| Route 116 south | 79,7 | 3 |
| Route 118 east | 42,10 | 3 |
| Route 118 west | 9,7 | 3 |

All eight are walkable and reached the same way as Groudon's cave. By the
collision data, an object there closes no path. Only an empty corner, 7,47 on
Route 114, is cut off.

The leaves need an engine fix. `WEATHER_LEAVES` loads its graphics only in
`Leaves_InitAll`, which runs after a warp. Walking in from a connected route
calls only `Leaves_InitVars`, so the leaves would draw as garbage. Load the sheet
and palettes on that path too, as `Rain_Main` does for rain.

### Encounter

There is no rating check on the Pokémon. The scientist is the only way to start a
storm, and he has already checked.

Interacting plays the cry and starts a level 70 battle with
`BattleSetup_StartLegendaryBattle`, with its default transition and music.

| Result | What the script does |
| --- | --- |
| Caught | Set the resolved flag, remove the object and set `VAR_SHOULD_END_ABNORMAL_WEATHER` to 1 |
| Driven off | Start the rest, remove the object, show the shared rest line and set the same variable |
| Ran or teleported | `Common_EventScript_LegendaryFlewAway`. The storm goes on, and the Pokémon is back on the next map entry while it lasts |
| Lost or drew | The normal blackout runs. The storm keeps its remaining steps |

Each Pokémon has its own battle branch that names its species in `setwildbattle`,
so that the Pokédex audit finds it. Put them in
`game/data/scripts/abnormal_weather.inc`, which the audit reads.

### The end of a storm

The route's frame script already runs the ending when
`VAR_SHOULD_END_ABNORMAL_WEATHER` is 1, and the step counter runs the same
script. For the new values, that script:

- shows a new message, before the check that treats every value from 9 up as rain;
- sets both hide flags, then removes both objects, during the fade;
- clears any leaves while the screen is black; and
- leaves the map tiles alone.

| Storm | Message |
| --- | --- |
| Gale | "The howling winds appear to have died down…" |
| Thunderstorm | "The lightning appears to have moved on…" |
| Sandstorm | "The sandstorm appears to have settled…" |

The hide flags must be set directly. `removeobject` sets one only if the object
is loaded, and the player may be at the far end of the route. Otherwise the
Pokémon would still be standing there after the storm.

The leaves need the extra step because `Leaves_Finish` drops one at a time, over
about seven seconds. They would fall long after the message says the wind is gone.

Away from the route, the storm ends silently, as today.

### Pokédex

- Remove `dexNotRequired` from the Incarnate forms of all three.
- Run `game/tools/wayfarer_pokedex/obtainability.py --write`.
- In `test_obtainability.py`, lower the pinned count and take the three names out
  of `test_prd_gen_v_species_are_unobtainable`.

### Live documents to update when this ships

- [Hoenn independent story beats](../../specs/hoenn-independent-story-beats.md):
  what the scientist reports.
- [Legendaries never faint](../../specs/legendaries-never-faint.md): its Groudon
  and Kyogre row.

## Validation

- **Choice:** with every mix of caught and resting for the five Pokémon, the
  scientist reports only a valid candidate, or the right line. Groudon or Kyogre
  resting never starts a new storm.
- **Spots:** for all 24 values, the report names the right route. The right
  weather, Pokémon and tile appear there, no cave opens, and the other three
  routes are normal.
- **Access:** reach and talk to the Pokémon at all eight spots. Walk past each
  one to everything beyond it, including the HP Up on Route 116 and the
  Berry trees on Route 118, without Cut.
- **Arrival:** enter by walking in from a connected route, by Fly, and from a
  building or cave on the route. Check the leaves each way, walking in above all.
- **Time:** the storm ends on the 1,000th step, both on the route, with its
  message, and away from it. Let it end on the route with the spot off-screen, then
  walk there: the Pokémon is gone.
- **Outcomes:** catch, driven off, run, teleport and loss for all three. After a
  catch or a flee, the weather clears at once. After running, the Pokémon is back
  on re-entry only while the storm lasts.
- **Asking again:** let a storm run out on the Institute's second floor without
  leaving, then ask. A new storm starts, with a real route name.
- **Rest:** driven off, it is never reported that day and can be the next.
- **Order:** Landorus is never reported before both others are caught.
- **Saving:** save and reload in each storm, before and after running from the
  battle.
- **Effects:** on all four routes, the leaves and the sandstorm draw correctly,
  with other characters on screen.
- **Regressions:** Groudon and Kyogre's storms, caves, dive spots and ending
  messages, and the region map inside their caves.
- `make wayfarer-pokedex-audit` and `make check` pass.

## References

- [Choosing and ending storms](../../../game/src/field_specials.c)
- [Shared storm scripts](../../../game/data/scripts/abnormal_weather.inc) and [messages](../../../game/data/text/abnormal_weather.inc)
- [The scientist](../../../game/data/maps/Route119_WeatherInstitute_2F/scripts.inc) and [the 1F worker](../../../game/data/maps/Route119_WeatherInstitute_1F/scripts.inc)
- [Groudon, the script to follow](../../../game/data/maps/TerraCave_End/scripts.inc)
