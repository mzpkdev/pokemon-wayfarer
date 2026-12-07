# Native HM catch windows

PRD: [Native HM catch windows](../prds/native-hm-catch-windows.md)
Implemented: Yes

## Scope

Built for `IS_WAYFARER`. The combined Wayfarer build uses HNS and Hoenn content, with Kanto supplied by HNS. Standalone Emerald, FireRed, LeafGreen and HNS builds keep their own learnsets and schedules.

The roster is 130 species and 166 roles, authored in `game/src/data/pokemon/level_up_learnsets/gen_7.h` and exported in `game/tools/wild_encounters/v2/hm_data/wild-encounters-v2/roster_v2.json`. Whirl Islands are out of scope.

Levels of wild Pokemon come from [wild level scaling](wild-level-scaling.md): the place's level plus or minus 2, prowler minimums, young levels and the stage mix. Fishing uses the place's level with every rod. Trainer Rating runs from 0 to 160 on the [v0 scale](player-trainer-rating.md#formula-v0).

## Behavior

### Learnset rules

For each roster species:

1. Every native entry keeps its level and relative position.
2. If the assigned utility already occurs natively, its native occurrences stay and none is added. Otherwise exactly one entry is added at the assigned level, 1-100.
3. Additions follow all native entries at the same level. Several additions at one level use the order Cut, Flash, Strength, Rock Smash, Surf, Waterfall, Whirlpool, Dive.
4. Entries stay in ascending level order with the source's terminator, within `MAX_LEVEL_UP_MOVES` and `MAX_RELEARNER_MOVES`.

No added utility duplicates another occurrence of that utility. Unrelated native duplicates stay. Wayfarer has no repeated anchor entries and no successor reminder additions; Chinchou's modern Charge at level 50 is native. Assignments are species-level learnset changes, not wild-only overrides, so trainer, egg and gift creation paths that consume the same learnsets see them too. Explicit custom movesets are unchanged.

### Utility cap and compatibility

The counted utilities are Cut, Flash, Surf, Strength, Rock Smash, Waterfall, Whirlpool and Dive. For each roster species, the union of native utility types has at most two members, and so does the union along any evolution path touching the roster, including unselected ancestors and successors. The cap does not limit manually taught, egg or copied moves, and no owned Pokemon's moveset is rewritten.

Every assigned utility is supported by the species compatibility inventory or by an original native occurrence; compatibility is not broadened to fit an assignment. Chinchou has Surf and Whirlpool, not Flash. Wailmer keeps native Whirlpool and Dive and has no Surf. Psyduck and Golduck have Surf and Dive; Barboach and Whiscash have Waterfall and Dive. Unlisted descendants have no blanket reminder entries.

The v2 roster adds Surf to Luvdisc, Frillish, Jellicent, Arrokuda, Barraskewda, Drednaw, Mareanie, Wishiwashi and Toxapex; Waterfall to Chewtle; Dive to Carvanha; Rock Smash to Graveler; and moves Quagsire's Surf and Weepinbell's Cut earlier.

### Initial moves, evolution and reminders

The initial-moveset algorithm is the production one: iterate ordered entries up to the caught level, skip level-zero entries, ignore a move already in the current four slots, and append each new distinct move, discarding the oldest when full. A repeated native occurrence is reconsidered only if its move has left the current moveset.

A catch window is the inclusive set of levels 1-100 at which that algorithm yields a moveset containing the utility. It is not a TR range.

Leveling an owned Pokemon follows normal move-learning choices, and its utility stays after it passes the window's upper bound. Evolution keeps known moves. Relearning follows the current species' ordinary learnset and reminder eligibility; there is no level-one copy or reminder exception.

Fresh-catch fixtures:

| Species | Entry | Expected fresh-catch window |
| --- | --- | --- |
| Geodude | Rock Smash 5; Strength 12 | Rock Smash 5-11; Strength 12-23 |
| Miltank | Strength 25; Rock Smash 45 | Strength 25-44; Rock Smash 45-100 |
| Psyduck | Surf 10; Dive 22 | Surf 10-21; Dive 22-33 |
| Tentacool | Surf 16; Whirlpool 45 | Surf 16-27; Whirlpool 45-100 |
| Staryu | Surf 42 | Surf 42-100 |

### Encounter coverage

Wild encounter tables, rod weights and projection are those of [Wild encounters v2](../prds/wild-encounters-v2.md). The effective species at the projected caught level counts, not only the authored slot species: an underlevel evolved slot may provide a predecessor, and a high-level base slot does not automatically evolve.

Regional coverage holds at every integer TR 0-160 for the field moves each region's maps need: all eight in Johto, Kanto and Hoenn; Surf, Cut, Rock Smash, Strength and Waterfall in the Sevii Islands; Surf in Alola; Rock Smash in Sinjoh. The Safari Zones and the Bug-Catching Contest are outside the guarantee.

Each practical acquisition claim names its accessible map, traversal prerequisites, method, applicable times, rod and TR interval. A source that needs the utility cannot certify it, and a viable return path exists. Neighboring routes and towns are acceptable detours. Headbutt use of a shared Rock Smash table is a separate interaction.

### Directional scenarios

The reviewed scenarios are in `game/tools/wild_encounters/v2/hm_data/wild-encounters-v2/scenarios_regions.json` and `audit_scenarios.json`. Eleven are crossings:

| Crossing | Required source areas |
| --- | --- |
| Johto mainland / Cianwood | Reachable mainland and Olivine sources, and Cianwood |
| Kanto mainland / Cinnabar | Reachable mainland sources, including Vermilion city and port, and Cinnabar (`MAP_CINNABAR_ISLAND`) |
| Route 118 | Independently reachable west-bank and east-bank sources |
| Lilycove / Mossdeep / Pacifidlog | Reachable shores in each settlement |
| Blackthorn / Dragon's Den entrance | Blackthorn shore and the documented nearby detour, without Surf |
| Dragon's Den entrance / shrine | Local Whirlpool acquisition before its obstacle, with Surf already available |

Seventeen arrival scenarios add one per Sevii island and per Alola island, Dewford Town for Surf, Sootopolis City for Surf and Dive (it is left only by Dive), Ever Grande City for Surf, and Rock Smash on each side of Snowswept Cavern's rocks, Sinjoh's only way in and out. Their sources are the land tables and shore fishing a player reaches on foot from the ferry, boat, Tapu sign or Pokemon Center, with no field move.

Each scenario, time of day and mode has a reachable source where at least 8% of catches know the required move. A source is one map, encounter method and runtime time profile: an ordinary land encounter or a successful Old Rod fishing encounter. Eligible carrier species and level outcomes sum within the source; probabilities never add across locations, methods or times. Land probability is conditional on an encounter, not each step. An 8% Old Rod result means at least 2% per unmodified cast at the 25% bite rate. No lure, lead modifier or waiting for a different clock case is needed. The floor applies to Surf and to the Den's local Whirlpool handover.

Water encounters cannot certify acquisition before Surf. The floor holds from TR 27 (just before three badges) to TR 160; before that, crossings rely on the Surf HM, since no Kanto or Johto species knows Surf below level 7 and roads are level 5 before the first badge. Hoenn's static encounter profile is evaluated in both clock cases.

Blackthorn's Surf and the Den's Whirlpool each have a qualifying local source across all tested TRs and clock cases, and neither depends on Ice Path. The optional westward Blackthorn detour requires the cleared Ice Path boulder puzzle that permits the return journey. Route 44 is not directly walk-connected to Blackthorn despite its nominal map connection, and Route 45's lower encounters are not credited merely because a southbound ledge route reaches them. The Den's Whirlpool handover happens before the shrine obstacle with Surf allowed as a prerequisite; Whirlpool, badge 8 and the Rocket Hideout HM are not. Invisible objects whose script is `EventScript_Whirlpool` are part of the obstacle footprint.

### Field use and saved Pokemon

Known-move eligibility, the HM-in-Bag compatibility fallback, fainted-user eligibility, Egg exclusion, party selection order and field checks are unchanged. Dive remains subject to Steven's Hoenn grant and the HNS authorization (see [HM field use](hm-field-use.md)). A native move does not activate an unsupported field action or bypass terrain, destination or story checks.

Stored moves on existing Pokemon are not changed. New creation, level-up offers and reminder queries use the learnsets normally. No persistent state is added.

## Checks

- `make -C game BUILD=wayfarer native-hm-windows-test` runs `game/tools/learnset_helpers/test_native_hm_windows.py`: native entries and order, exact added-entry counts, per-species and evolution-path caps, compatibility, both table limits, and standalone-table preservation.
- `game/test/native_hm_catch_windows.c` compares all four initial move slots at levels 1-100 for each roster species, and covers owned-move retention, evolution and listed-descendant reminders.
- `game/test/native_hm_catch_coverage.c` replays regional coverage and directional acquisition through production slot eligibility, projection, effective species and initial moveset creation, aggregating exact fractions within each source.
- `game/tools/wild_encounters/v2/hm_audit.py` produces the regional and scenario audits from the roster and the committed v2 tables.
- Fixture freshness is checked by `game/test/data/generate_native_hm_catch_windows.py --check` and `game/test/extract_native_hm_coverage_fixtures.py --check`.
