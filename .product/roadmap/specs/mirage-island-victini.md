# Victini on Mirage Island

PRD: [Victini on Mirage Island](../prds/mirage-island-victini.md)
Implemented: No

## Scope

This specification defines when Mirage Island appears and the Victini encounter
on it. Wayfarer only. No `map.bin` changes.

It depends on three things:

- [Legendaries never faint](../../specs/legendaries-never-faint.md) defines the hold at 1 HP,
  the flee and the rest. It ships first.
- [Puzzle legendaries](puzzle-legendaries.md) defines the shared rating check and
  the "vanished" line. Whichever of the two ships first adds them.
- The layout fix below ships first, or with this.

### Current Wayfarer behavior

- `IsMirageIslandPresent` (`game/src/time_events.c`) is true when the low half of
  a party Pokémon's personality equals the day's number, which `UpdatePerDay`
  changes daily.
- The Route 130 transition script reads it. When true, the script picks
  `LAYOUT_ROUTE130_MIRAGE_ISLAND`. When false, it sets `FLAG_TEMP_11` to
  `FLAG_TEMP_1F` to hide anything on the island; only the first, the Berry
  tree's, is used.
- **The island's terrain does not load on arrival.** Both `LoadMapFromWarp` and
  `LoadMapFromCameraTransition` (`game/src/overworld.c`) call `InitMap` before the
  transition script runs, and nothing loads the map again after the script picks
  another layout. On an island day the player finds open sea with a Berry tree on
  it. The island shows only after saving on the route and reloading.
- The old man in `PacifidlogTown_House5` and Route 130's ambient cries also read
  it.

## Behavior

### Layout fix

When a transition script changes the layout, load the map again from the new one,
on both load paths, after the transition script and before `RunOnLoadMapScript`.
A failed load stops the same way the first one does.

This is a bug outside Mirage Island. Every map whose transition script calls
`setmaplayoutindex` has it, including Shoal Cave, Sky Pillar, Route 131, Route 111
and Lake of Rage. It should be its own pull request, with each of those maps
checked.

### The daily rule

In Wayfarer, `IsMirageIslandPresent` is true when either holds:

1. Today is the island's day in the current block of four; or
2. the existing party match succeeds.

For the first:

- `day` is `DailySlots_GetDay()` and `block` is `day / 4`.
- `pick` is `Hash32(DailySlots_GetSeed(), block, DAILY_ROLL_MIRAGE_ISLAND, 0, 0) % 4`.
- The island is out when `day % 4 == pick`.

`DAILY_ROLL_MIRAGE_ISLAND` is a new value at the end of `enum DailyRollKind`, so
existing draws do not change. `DailySlots_Roll` can't be used, because it draws
on the day and this draws on the block.

The new code sits inside `#if IS_WAYFARER`, where the daily draw functions exist.

This takes no save space. Reloading gives the same answer, and two players can
see the island on different days. It gives exactly one day in each block, so the gap
between two appearances is zero to six days.

The route, the old man and the cries all use the one function, so they agree on
the same day with the same party. Two small mismatches are accepted: changing the
party can undo a party match, and after midnight the cries may follow the new day
while the player is still on the island.

### Arriving and leaving

- The layout is chosen only when Route 130 loads: by Surfing in from Route 129
  or 131, or by any warp. Midnight does not remove the island from under the
  player, and does not add it while they are on the route.
- A save made on the island keeps the saved layout when loaded, as today.

### Victini

Append one `wayfarer_only` object to the end of Route 130's `object_events`.

| Property | Value |
| --- | --- |
| Graphics | `OBJ_EVENT_GFX_MON_BASE+SPECIES_VICTINI` (32x32) |
| Position | 38,3, elevation 3: open ground at the north end, beside the tall grass |
| Movement | Faces down, does not move |
| Hide flag | `FLAG_TEMP_12` |
| Level | 50, no held item |

`FLAG_TEMP_12` is already set whenever the island is absent. In the branch where
it is present, the transition script also sets it when Victini is caught or
resting.

State:

- `FLAG_WAYFARER_VICTINI_RESOLVED` in the Coast bank, a free slot from 166 to
  191. Only a catch sets it, and nothing clears it.
- One rest bit from [Legendaries never faint](../../specs/legendaries-never-faint.md#rest),
  with no saved hide flag.

Interaction:

1. Check `GetTrainerRating() >= WAYFARER_LEGENDARY_TR` through the special the
   other legendaries share. If it fails, show the usual text and stop:

   > VICTINI watches you warily.
   >
   > You need more experience before you can challenge it.

2. Otherwise play the cry and start the battle with
   `BattleSetup_StartLegendaryBattle`. Add Victini to its mythical cases, beside
   Mew (`B_TRANSITION_GRID_SQUARES`, `MUS_VS_MEW`).

| Result | What the script does |
| --- | --- |
| Caught | Set the resolved flag and remove the object |
| Driven off | Start the rest, remove the object and show the shared rest line |
| Ran or teleported | Remove the object and show "VICTINI vanished!" It is back on the next map entry while the island is out |
| Lost or drew | The normal blackout runs |

### The old man in Pacifidlog

`PacifidlogTown_House5_EventScript_MirageIslandWatcher` shows:

| Island | Victini | Text |
| --- | --- | --- |
| Absent | Any | "I can't see MIRAGE ISLAND today…", then "But it never stays away for long. Ask me again another day!" |
| Present | Caught or resting | The existing "I can see MIRAGE ISLAND today!" |
| Present | On the island | The same, then "And something small and bright is hopping about on it!" |

The gentleman beside him keeps his line.

### Pokédex

Victini is mythical and carries no `dexNotRequired` mark to remove. Run
`game/tools/wayfarer_pokedex/obtainability.py --write` and lower the count pinned
in `test_obtainability.py`. The script names the species in `setwildbattle` or
`seteventmon`, so that the audit finds it.

### Live documents to update when this ships

- [In-game clock](../../specs/in-game-clock.md): its list of daily changes
  mentions Mirage Island.
- [Reach assignments](../../specs/reach-assignments.md): its Route 130 row
  mentions the island.

## Validation

- **Days:** over many blocks and several trainer IDs, the island is out exactly
  once in each block, the longest absence is six days, and every position in the
  block comes up. The answer is the same after saving and reloading.
- **Party match:** it still brings the island on a day the block does not.
- **Arrival:** on an island day, Surf in from Route 129 and from Route 131
  without saving. The island's terrain and collision are there at once.
- **Agreement:** the old man and the route match on the same day.
- **Midnight:** pass it on the island, then battle a Wynaut, save and reload. The
  island stays until the player leaves the route.
- **Access:** from both neighboring routes, Surf to the island, walk to Victini,
  the tall grass and the Berry tree, and leave again.
- **Visibility:** Victini is absent with the island, when caught and when
  resting, and present otherwise. Nothing floats in the open sea when the island
  is absent.
- **Rating:** at `WAYFARER_LEGENDARY_TR - 1` only the text shows.
- **Outcomes:** catch, driven off, run, teleport and loss. Driven off, Victini is
  absent for the rest of the day, even after leaving and returning, and is there
  at the island's next appearance.
- **Regressions:** the Wynaut table, the Berry tree, Route 130's trainers, and
  its abnormal weather.

## References

- [Island check](../../../game/src/time_events.c)
- [Daily draws](../../../game/src/wayfarer_daily_slots.c)
- [Route 130](../../../game/data/maps/Route130/scripts.inc) and [Pacifidlog house](../../../game/data/maps/PacifidlogTown_House5/scripts.inc)
- [Map loading](../../../game/src/overworld.c)
