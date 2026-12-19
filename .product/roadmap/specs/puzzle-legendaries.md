# Puzzle legendaries

PRD: [Puzzle legendaries](../prds/puzzle-legendaries.md)
Implemented: No

## Scope

This specification defines eight static encounters at four existing puzzle
sites: when each one appears, how it resolves, and the script, event and state
changes it needs. Each site is independent and can ship in its own pull request.

Everything applies to Wayfarer only. New objects are `wayfarer_only`, and
standalone builds keep their present events and scripts. No `map.bin` changes.

### Current Wayfarer behavior

- **Ruins of Alph:** the Kabuto, Omanyte and Aerodactyl sliding puzzles each set
  a `FLAG_COMPLETED_*_PUZZLE` and drop the player to a fossil on B1F. (Ho-Oh's
  reveals the GS Ball.) Each ancient sensor checks the party for
  one species, sets its `FLAG_*_BROUGHT`, and opens the item room. The sensor
  does not check the puzzle. The words rooms behind the item rooms have no
  objects and no scripts.
- **Trick House:** `VAR_TRICK_HOUSE_LEVEL` reaches 8 when the Trick Master
  leaves the end room. The entrance then shows only his note. The end room can
  no longer be entered.
- **Tanoby Key:** the seventh switch sets
  `FLAG_WAYFARER_SEVII_TANOBY_COMPLETE`. Only the Key's own transition script
  reads it, to place the boulders. The chambers' wild encounters, Unown
  included, do not depend on it.
- **Dotted Hole:** the Sapphire scene runs after Celio asks for the gems and
  sets `FLAG_WAYFARER_SEVII_SAPPHIRE_STOLEN`. The room is empty afterwards.

## Behavior

### Encounter table

Positions are the proposed object tiles. Each is walkable, can be reached from
the arrival warp, and leaves the room's exits reachable.

| Species | Level | Map | Tile | Appears when |
| --- | ---: | --- | --- | --- |
| `SPECIES_XERNEAS` | 70 | `RuinsOfAlph_WordsRoom4_hns` | 12,6 | `FLAG_COMPLETED_KABUTO_PUZZLE` |
| `SPECIES_ZYGARDE_50` | 70 | `RuinsOfAlph_WordsRoom3_hns` | 4,6 | `FLAG_COMPLETED_OMANYTE_PUZZLE` |
| `SPECIES_YVELTAL` | 70 | `RuinsOfAlph_WordsRoom2_hns` | 4,6 | `FLAG_COMPLETED_AERODACTYL_PUZZLE` |
| `SPECIES_HOOPA_CONFINED` | 50 | `Route110_TrickHouseEnd` | 8,4 | Trick House finished (below) |
| `SPECIES_GLASTRIER` | 50 | `SevenIsland_TanobyRuins_MoneanChamber_Frlg` | 11,8 | `FLAG_WAYFARER_SEVII_TANOBY_COMPLETE` |
| `SPECIES_SPECTRIER` | 50 | `SevenIsland_TanobyRuins_DilfordChamber_Frlg` | 11,8 | `FLAG_WAYFARER_SEVII_TANOBY_COMPLETE` |
| `SPECIES_CALYREX` | 50 | `SevenIsland_TanobyRuins_ViapoisChamber_Frlg` | 11,8 | `FLAG_WAYFARER_SEVII_TANOBY_COMPLETE` |
| `SPECIES_VOLCANION` | 50 | `SixIsland_DottedHole_SapphireRoom_Frlg` | 7,5 | `FLAG_WAYFARER_SEVII_SAPPHIRE_STOLEN` |

Objects use `OBJ_EVENT_GFX_SPECIES` graphics, face down and do not move. The
three in the Ruins of Alph have 64x64 sprites and cover part of the words
written on the floor until they are gone. The other five are 32x32.

### State

Each encounter has a saved resolved flag:

- Xerneas, Yveltal, Zygarde and Hoopa use `FLAG_WAYFARER_<SPECIES>_RESOLVED` in
  the Coast bank, which has free slots from 166 to 191.
- Glastrier, Spectrier, Calyrex and Volcanion use
  `FLAG_WAYFARER_SEVII_<SPECIES>_RESOLVED` in the Sevii bank, which has free
  slots from 207 to 255.

Slot numbers are the implementer's choice. Real Wayfarer flags are required,
because imported FRLG aliases can be zero in Wayfarer's flag table.

Each object also has a hide flag. The map's transition script recomputes it on
every entry: the object is hidden unless its "appears when" condition holds, its
resolved flag is clear and it is not resting.

- In Johto and Hoenn the hide flag is a temporary one (`FLAG_TEMP_*`), so it
  takes no save space.
- In the Sevii Islands it is `FLAG_WAYFARER_SEVII_HIDE_<SPECIES>`. The Sevii
  content checks reject temporary flags on these objects.

Each encounter also takes one rest bit from
[Legendaries never faint](legendaries-never-faint.md#rest), which ships first.

No Hall of Fame, blackout or new-day script may clear a resolved flag.

### Interaction

Interacting with a visible legendary:

1. Check `GetTrainerRating() >= WAYFARER_LEGENDARY_TR` through one shared
   special. No badge, League or story condition is added.
2. If it fails, show the readiness text and stop. Change no state.
3. Otherwise play the cry, start the battle at the table's fixed level with
   `BattleSetup_StartLegendaryBattle`, and read the outcome.

Readiness text, with the species name filled in:

> XERNEAS watches you warily.
>
> You need more experience before you can challenge it.

| Outcome | Result |
| --- | --- |
| Caught | Set the resolved flag and remove the object. It never returns. |
| Driven off | Start its rest, remove the object and show the shared rest line. It is back the next in-game day. |
| Ran or teleported | Remove the object and show "The {species} vanished!" It is back on the next map entry. |
| Lost or drew | The normal blackout runs. It is there on the next visit. |

The shared `Common_EventScript_LegendaryFlewAway` is not used, because most of
these species do not fly. One new shared script shows the "vanished" line.

Battle presentation: Hoopa and Volcanion use the mythical transition and music,
`B_TRANSITION_GRID_SQUARES` and `MUS_VS_MEW`. Add cases for both to
`BattleSetup_StartLegendaryBattle`, beside Mew, Celebi and Jirachi, and to
`GetBattleBGM`, which has no mythical case today. The other six use the default
legendary presentation.

### Ruins of Alph

- Add a transition script and one object to words rooms 2, 3 and 4. Words
  room 1, behind the Ho-Oh chamber, stays empty.
- The puzzle and the sensor can be completed in either order. The sensor, item
  rooms, fossils and B1F do not change.
- Scientist 1 in `RuinsOfAlph_Lab_hns` gains a closing page, always shown:

  > Each chamber's picture was left in pieces.
  >
  > I think whatever it hides stays asleep until the picture is whole.

### Trick House

Hoopa is available when `VAR_TRICK_HOUSE_LEVEL` is 8 and
`VAR_TRICK_HOUSE_PRIZE_PICKUP` is 0. The second condition matters when the PC
had no room for the tent: the level is already 8, but the Mechadoll still owes
the player the tent.

**Entrance.** Both scripts that show the note (entrance states 4 and 5) go on
to a prompt while Hoopa is available, unresolved and not resting:

> A golden ring is hanging in the air behind the scroll.
>
> Step through it?

Yes warps to the end room at 10,2. No closes the prompt. Once Hoopa is resolved,
and while it rests, only the note shows.

**End room.** On transition, while Hoopa is available:

- Set `VAR_TEMP_2` to 1. The script that adds the Trick Master and the trigger
  that stops the player leaving both run only when it is 0, so neither runs.
- Skip `SetTrickHouseNuggetFlag`, so a Nugget the player left behind stays
  available.
- Show Hoopa if it is unresolved and not resting.

The first visit, at level 7, is unchanged. Level 8 is set in the middle of that
visit, so Hoopa first appears after the player leaves and comes back through
the ring.

**Leaving.** The player leaves through the corridor as after any room. The
entrance returns to state 5, which shows the same note and prompt, so a player
who ran can try again.

### Tanoby Ruins

- The completion flag gains its first reader outside the Key. The three
  chambers check it on transition.
- The other four chambers, the Key puzzle and all wild encounters stay as they
  are.
- Benjamin's existing lines are the clue and do not change.

### Dotted Hole

- In the Sapphire scene, after the scientist leaves and Warehouse readiness is
  updated, shake the screen and show:

  > The floor is trembling…
  >
  > It's growing warm underfoot.

- Volcanion does not appear during that visit. It appears on the next entry,
  including through the 1F ladder the room leads to.
- Volcanion depends only on the theft flag. Later Warehouse, Sapphire and Celio
  state never hides it.
- It must not block the Braille sign at 7,2 or either warp.

### Sevii content manifest

The Sevii maps show only events listed in
`game/src/data/wayfarer_sevii_maps.json`, matched by index to the source
`map.json`. Glastrier, Spectrier and Calyrex are `exploration` content, since
the Key that wakes them is. Volcanion is `story` content, like the Sapphire
scene.

For each of the four encounters:

1. Append a `wayfarer_only` object to the end of the source map's
   `object_events`, so existing indices do not move.
2. Add a matching `retained_events` row and a `retained_map_scripts` row for the
   transition script. The three chambers have a source transition handler, so
   their rows cite it. The Sapphire room has none, so its row uses
   `"kind": "baseline"` provenance. Do not carry over the chambers' source
   darkening call, which depends on an FRLG flag that is zero in Wayfarer.
3. Add the content IDs to the owning domain's inventory, and regenerate the
   recorded projection hashes.

Volcanion also needs its state declared, which the checks require of story
content:

- a `contracts.states` entry for each of its two flags, with slot, readers,
  writers and transitions;
- `state_reads` and `state_writes` on its rows; and
- its content IDs added to the `readers` of `SEVII_SAPPHIRE_STOLEN`.

### Pokédex

With each site, in the same pull request:

- Remove `dexNotRequired` from the species that become obtainable: Xerneas,
  Yveltal, Zygarde, Glastrier, Spectrier and Calyrex. Hoopa and Volcanion have
  no such mark; they are excused as mythicals.
- Run `game/tools/wayfarer_pokedex/obtainability.py --write`, which rewrites
  `obtainability.json` and the table in `game/test/pokedex_obtainability.c`.
  Then lower the unobtainable count pinned in
  `game/tools/wayfarer_pokedex/test_obtainability.py`.
- Encounter scripts name the species in `setwildbattle` or `seteventmon`, which
  the audit looks for.

The audit cannot see Sevii scripts today. It reads only files that
`event_scripts.s` includes directly, and the Sevii modules are included one
level deeper. It also ignores script labels named only in the Sevii manifest.
The first Sevii pull request must make it follow nested includes and count
manifest `wayfarer_script` labels as references, with a test on an encounter
found only in the Sevii Islands. Without this, Glastrier, Spectrier and Calyrex
fail the audit as soon as `dexNotRequired` is removed, and Volcanion stays
recorded as unobtainable.

## Validation

- **Visibility:** for each encounter, test condition unmet, met, and resolved.
  At the Ruins, cover both orders of puzzle and sensor.
- **Rating:** at `WAYFARER_LEGENDARY_TR - 1` the readiness text shows and no
  state changes. At the threshold the battle starts at the table's level.
- **Outcomes:** catch, driven off, run, teleport and blackout for each script,
  then re-enter, save and reload. Only a catch is permanent, and it stays
  permanent after a Hall of Fame in each region.
- **Trick House:** finish room 8 with a full PC, collect the tent from the
  Mechadoll, and only then see the ring. Check No at the prompt, running from
  Hoopa and returning, leaving by the corridor, the leftover Nugget, and that
  the Trick Master never reappears.
- **Dotted Hole:** Volcanion is absent before Celio's request, before the theft
  and during the theft visit. It is present after, through Warehouse clear and
  Celio's repair. The theft scene still advances the Warehouse.
- **Access:** reach each Ruins of Alph chamber door in play and note which field
  moves it takes, then correct the PRD's Balance table if needed.
- **Regressions:** existing Ruins, Trick House, Tanoby Key and Sapphire rewards
  still work once each.
- `make wayfarer-pokedex-audit`, the Sevii content checks and `make check` pass.

## References

- [Ruins of Alph chambers](../../../game/data/maps/RuinsOfAlph_PuzzleAndRewardChambers_hns/scripts.inc)
- [Trick House entrance](../../../game/data/maps/Route110_TrickHouseEntrance/scripts.inc) and [end room](../../../game/data/maps/Route110_TrickHouseEnd/scripts.inc)
- [Tanoby Key scripts](../../../game/data/scripts/wayfarer_sevii/environment.inc) and [Sapphire scene](../../../game/data/scripts/wayfarer_sevii/story/celio_network.inc)
- [Zapdos encounter, the script to follow](../../../game/data/scripts/wayfarer_power_plant.inc)
- [Sevii independent story beats](../../specs/sevii-independent-story-beats.md)
- [Obtainability](../../specs/home-pokedex-lists.md#obtainability)
