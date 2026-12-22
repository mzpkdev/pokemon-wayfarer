# Sevii exploration map port

PRD: [Sevii exploration port](../prds/sevii-exploration-port.md)
Implemented: Yes

Vermilion's ferry menu is owned by [S.S. ferries](ss-ferries.md); this spec owns
the Sevii destinations behind its "Sevii Islands" row.

## Scope

This specification defines how the FRLG Sevii map catalog becomes selectable
in Wayfarer without changing the standalone FRLG maps. It covers map and layout
selection, event sanitization, ferry integration, retained services,
environmental scripts, and completeness validation.

The separate [Sevii encounters specification](sevii-encounters.md)
owns encounter source selection and time-of-day binding. Story, Trainers,
static encounters, rewards, and the Masters Challenge remain outside this
map-port baseline and are layered through the Sevii content overlay and
interregional circuit specifications.

Birth Island and Navel Rock are preexisting Wayfarer content. This port changes
only Birth Island's ferry connection and preserves everything inside both
features. Navel Rock is unreachable.

## Behavior

### Frozen source catalog

The port adds 135 registered FRLG maps backed by 102 unique layouts. The
current source layout and border files total 134,612 bytes before alignment,
code, tables, tilesets, compression, and linker garbage collection. That number
is a size figure, not the ROM increase.

The source catalog is selected by this exact rule:

1. The map appears in `game/data/maps/map_groups.json`.
2. Its map directory begins with `OneIsland_`, `TwoIsland_`, `ThreeIsland_`,
   `FourIsland_`, `FiveIsland_`, `SixIsland_`, `SevenIsland_`, `MtEmber_`, or
   `TrainerTower_`.
3. Its `game_version` is `frlg`.
4. It is not an FRLG Birth Island or Navel Rock variant, or
   `SevenIsland_UnusedHouse`.

The Masters Challenge is an event-layer extension on the already registered
`SevenIsland_House_Room1_Frlg` and `SevenIsland_House_Room2_Frlg` maps. It may
replace the reviewed caretaker interaction and connect the hidden challenge
route to the circuit-owned HNS room sequence without adding a map to this
catalog. It does not make `SevenIsland_UnusedHouse` eligible.

The implementation freezes the resolved list in
`game/src/data/wayfarer_sevii_maps.json`; it does not evaluate the prefix rule
at build time. Each record names the source map, layout, category, retained
event set, retained map-script table, encounter methods, and exclusion reason
when applicable. The manifest has a schema version and deterministic ordering.

| Source family | Maps | Included content |
| --- | ---: | --- |
| One Island | 9 | Hub, harbor, two houses, Pokemon Center, Kindle Road, Ember Spa, Treasure Beach |
| Two Island | 8 | Hub, harbor, house, Pokemon Center, Joyful Game Corner, Cape Brink and its house |
| Three Island | 14 | Hub, port, harbor, five houses, Mart, Pokemon Center, Bond Bridge, Berry Forest, Dunsparce area |
| Four Island | 13 | Hub, harbor, houses, Lorelei's house, Mart, Pokemon Center, Day Care, Icefall Cave |
| Five Island | 27 | Hub, harbor, houses, Pokemon Center, Meadow, Memorial Pillar, Water Labyrinth, Resort Gorgeous, Lost Cave, Rocket Warehouse |
| Six Island | 20 | Hub, harbor, house, Mart, Pokemon Center, Green Path, Water Path, Outcast Island, Ruin Valley, Pattern Bush, Altering Cave, Dotted Hole |
| Seven Island | 20 | Hub, harbor, house, Mart, Pokemon Center, Trainer Tower exterior, Sevault Canyon, Tanoby Key, Tanoby Ruins and chambers |
| Mt. Ember | 13 | Exterior, summit, summit paths, Ruby Path and stair maps |
| Trainer Tower interior | 11 | Lobby, elevator, floors 1 through 8, and roof |

The manifest generator fails when the resolved source set is not exactly
135 maps and 102 layouts, when a source map or layout disappears, or when an
unreviewed source map begins matching the rule.

### Map catalog adapter

`game/tools/mapjson/mapjson.cpp` and `game/map_data_rules.mk` take an
explicit Wayfarer Sevii manifest input. In `wayfarer` mode only, the adapter:

- treats the manifest's selected FRLG maps and layouts as available alongside
  the existing HNS and Emerald catalogs;
- keeps the original FRLG map IDs, layout IDs, layout symbols, map groups, and
  raw layout paths so existing ferry, region-map, heal-location, and encounter
  references do not need parallel identities;
- emits manifest-selected Wayfarer events and map-script labels instead of the
  source map's full FRLG event table;
- validates every selected warp and connection against the combined Wayfarer
  catalog; and
- leaves nonselected FRLG maps as null catalog entries, as they are now.

Do not copy or edit the 102 `map.bin` files. Any tile, elevation, or collision
change must be made in Porymap under the repository's FRLG layout-version
guidance. The port makes no such layout change.

The source adapter is allowlist based. It must not change the general meaning
of `game_version: "frlg"` or make all FRLG maps selectable in Wayfarer.
Standalone `firered`, `leafgreen`, `hns`, and `emerald` generation ignores the
Wayfarer manifest and produces byte-equivalent map catalogs.

The adapter rejects every Birth Island and Navel Rock record. Their HNS and
Emerald maps are already selected by Wayfarer and remain outside the manifest.
Their FRLG IDs, layouts, tilesets, events, and scripts must not be imported or
used as substitutes.

### Asset selection

A focused `HAS_SEVII_CONTENT` capability serves the Wayfarer build rather
than changing `HAS_FRLG_CONTENT`. It selects only the primary and
secondary tilesets, door animations, object graphics, music, map sections,
and other data reachable from the 135 imported maps. Audit and update the
selective guards in:

- `game/include/constants/global.h`;
- `game/include/tilesets.h`;
- `game/src/tilesets.c`;
- `game/src/data/tilesets/graphics.h`;
- `game/src/data/tilesets/metatiles.h`;
- `game/src/data/tilesets/headers.h`;
- `game/include/constants/event_objects.h`; and
- `game/src/data/object_events/`.

Do not enable a whole FRLG asset table to satisfy one reference. The generated
audit computes the dependency closure from retained maps and events, then
fails on an unlisted FRLG asset or a missing selected asset. Measure the linked
ROM because the 134,612-byte raw map total does not include tilesets or object
graphics.

### Event and script policy

The manifest uses explicit kept-event lists. No event is retained because its
script name or Trainer type happens to pass a heuristic. Generation records the
source event identity and rejects source drift until the manifest is reviewed.

Apply these output rules:

| Event class | Wayfarer output |
| --- | --- |
| Warps and outdoor connections | Retain, except for an explicit destination repair needed to return to Wayfarer's HNS Vermilion port. |
| Sight and talk Trainers | Omit from the baseline; add only through the regular trainer layer. |
| Story actors and cutscenes | Omit from the baseline; add only through the story layer. |
| Passive flavor NPCs | Omit unless selected by a content layer. |
| Signs and fixed labels | Retain only when the script has no story read, story write, item delivery, battle, or movement scene. |
| Pokemon Center and PC service | Retain the ordinary service path; content layers may add their owned actors without replacing the service path. |
| Mart service | Retain the ordinary clerk; its stock follows [Global TR Poké Marts](global-tr-pokemarts.md#sevii-island-profiles). |
| Four Island Day Care | Retain ordinary deposit and withdrawal only. Remove story dialogue and gifts. |
| Ferry sailors | Retain the shared all-island menu and a guaranteed HNS Vermilion return. |
| Environmental mechanics | Retain reviewed map-local mechanics needed for collision, currents, ice, holes, boulders, doors, and directional puzzles. |
| Items, gifts, trades, and static Pokemon | Omit from the baseline; add only through a selected content layer. |

All retained scripts use common or Wayfarer-owned state. They may not read or
write FRLG campaign scenes, Champion state, National Pokedex state, Lostelle,
the Meteorite, Ruby, Sapphire, Rocket passwords, or Trainer defeat state.

Every numbered-island Pokemon Center 2F has source warps to the FRLG Trade
Center and Union Room, which are outside this port. Disable those two upstairs
warps and their doors in the Wayfarer overlay. Do not pull the generic FRLG
multiplayer maps into the allowlist.

### Event script linkage

The source FRLG map scripts are included only inside `.if IS_FRLG` in
`game/data/event_scripts.s`, so selecting their maps does not make their labels
available to Wayfarer. Do not widen that guard, because it would link the full
FRLG story and Trainer script graph.

Keep sanitized, Wayfarer-owned map scripts under
`game/data/scripts/wayfarer_sevii/`. Generate
`game/data/wayfarer_sevii_event_scripts.inc` from the manifest and
include that one file under `#if IS_WAYFARER` in
`game/data/event_scripts.s`. The generated file lists only the map-specific
scripts and common ferry, healing, Mart, Day Care, sign, and environmental
helpers named by the manifest. It contains no copied or filtered source script
bodies.

The manifest, the script generator, and every named Wayfarer script file
are Make dependencies of the generated include and `event_scripts.o`. A clean
build must regenerate the include when any of them changes and must reject a
stale checked-in artifact.

Prefer small Wayfarer service wrappers over including a complete FRLG helper
file. If a retained helper is shared directly, the audit must close over every
label it calls and prove that none can battle, grant an item or Pokemon, or
read and write excluded story state. A link test compares every event and
map-script label emitted by mapjson with the symbols in the Wayfarer script
artifact. Standalone event script inclusion remains byte-equivalent.

### Environmental adaptations

Keep the source geometry and make these story-independent adaptations:

- Mt. Ember and Ruby Path open without story flags: the cave entrance is
  always open. The Rocket guards that the story overlay adds stand beside the
  entrance tile, never on it. Retain ordinary Rock Smash and Strength terrain.
- The Three Island route to Bond Bridge and Berry Forest is open without the
  biker scene. The gang is hidden until Lostelle's father starts the search.
- Keep Icefall Cave's cracked-ice, falling-hole, and Waterfall behavior without
  Lorelei or the Rocket confrontation.
- Rocket Warehouse opens without passwords. It keeps its floor arrows and lets
  the player leave, with no people, battles, items, or story state.
- Dunsparce Tunnel always loads its dug-out layout, without FRLG's National Dex
  gate. The prospector has already struck gold, and the closed layout would
  leave him, the hidden item, and the far exit inside solid rock.
- Keep Lost Cave's direction puzzle and provide a valid exit from every room.
- Dotted Hole is enterable whenever the player can perform its retained Cut
  interaction. Keep its floor route and empty Sapphire room without the gem,
  scientist, or theft state.
- Keep Tanoby Key's Strength puzzle and use one Wayfarer-local completion flag
  for boulder persistence. The chambers and their wild encounters do not depend
  on it. Solving it grants no item and starts no story.
- Use Altering Cave's default FRLG state. Do not expose Mystery Gift rotations
  or alter `VAR_ALTERING_CAVE_WILD_SET` from island scripts.
- Every Trainer Tower floor, roof, stair, and elevator destination is
  reachable without starting a timed challenge, with no opponents or prizes.

Every environmental script must be retryable after interruption. Save and
reload preserves completed local puzzle state where FRLG normally persists it,
without consuming or advancing unrelated campaign state.

### Ferry and recovery

Vermilion's gangway sailor (`VermilionCity_PortInside_hns`) opens the menu
described in [S.S. ferries](ss-ferries.md#at-a-dock-port). Its "Sevii Islands" row
opens a Wayfarer-owned dynamic Vermilion Sevii selector. Its first entry is
always `ONE ISLAND`, followed by Birth Island when eligible, then `CANCEL`. A
destination enum is stored beside each displayed entry so a hidden special entry
cannot shift hard-coded result indices. `ONE ISLAND` starts the ordinary Sevii
service and warps to One Island harbor. This branch is available whenever the
player can stand at the dock and never calls `WayfarerPrepareHoennEntry`.
`MULTI_B_PRESSED` has the same effect as `CANCEL`: close the message, release
the player, and leave the player on the walkable side of the sailor.

The Wayfarer Seagallop destination data has the HNS Vermilion port as its
Vermilion destination, rather than the absent FRLG Vermilion map:
`MAP_VERMILION_CITY_PORT_INSIDE_HNS` at `(8, 9)`, the safe arrival tile of the
HNS S.S. Aqua return paths. Each numbered-island sailor opens the complete menu
for One through Seven Island, Vermilion, and Cancel from the first visit. The
current island is omitted using the existing menu behavior.

Birth Island is an FRLG-style special route, not part of the always-available
numbered-island pages. The read-only helper `WayfarerCanSailToBirthIsland` is
true only when the Bag contains `ITEM_AURORA_TICKET`. The selector includes
Birth Island only when it is true. The helper performs no writes: no
`FLAG_ENABLE_SHIP_*`, `FLAG_SHOWN_*_TICKET`, `FLAG_RECEIVED_*_TICKET`, ticket
item, League, origin, Aqua, or story state changes.

Navel Rock is not offered. The Mystic Ticket only comes from Mystery Gift, and
the Seagallop does not read it. `FLAG_ENABLE_SHIP_NAVEL_ROCK` is the constant
zero in the selected HNS flag catalog and is never read, allocated, set, or
cleared.

Predicate tests cover the truth table: Birth Island is hidden without the Aurora
Ticket and visible with it; Navel Rock is hidden in every case, including with
the Mystic Ticket and a league win. Each case snapshots the relevant persistent
flags and Bag state before opening and canceling the selector and proves that
none changed.

The Wayfarer Seagallop destination table maps the special route to the
canonical target: `MAP_BIRTH_ISLAND_HARBOR_HNS` at its Seagallop landing
coordinate `(8, 5)`. Its harbor sailor returns only to
`MAP_VERMILION_CITY_PORT_INSIDE_HNS` at `(8, 9)`, matching the FRLG
event-island topology. It does not open the numbered island destination pages.
Every other event-island script, object, encounter, battle, puzzle, item,
reward, and state transition is untouched. Standalone HNS and Emerald keep
their Lilycove return behavior.

No pass, item, badge, league win, Pokedex milestone, or story flag authorizes
the numbered-island menu. Birth Island keeps its event-ticket requirement.
Cancel leaves the player on the walkable side of the sailor. A departure cannot
change S.S. ferry, Hoenn entry, or regional campaign state.

Blackout from an island uses its Pokemon Center heal location after that hub is
visited. Before a heal location is registered, blackout returns to the last
valid existing heal location. No failure path resolves to a null FRLG map
header.

### Region map and shared systems

The numbered-island Sevii map pages are enabled in Wayfarer when the player first
selects the destination. No Town Map, pass, or event ticket is given.
Visiting a numbered island sets only its map visibility and heal-location
state. This milestone is ferry-only and does not allocate numbered-island Fly
flags or add Fly destinations. Existing Birth Island map and
Fly behavior remains unchanged.

The seven numbered-island heal records in
`game/src/data/heal_locations.json` are emitted when general FRLG content is
enabled and also for `IS_WAYFARER && HAS_SEVII_CONTENT`. Their respawn maps and healer
object IDs must resolve to the sanitized Pokemon Center 1F maps. No other FRLG
heal record may become live in Wayfarer.

Wayfarer-specific Sevii rows and classifications are in `sMapHealLocations`
and the relevant region-map functions in `game/src/region_map.c`, outside the
`#if !IS_HNS` guards. Numbered-island map sections must
resolve to the imported generic FRLG map IDs. No
Birth Island or Navel Rock heal or region-map record.

Every map-ID and layout-ID consumer that special-cases FRLG is covered,
including Seagallop travel, region-map sections, map previews, heal locations,
Pokedex area data, DexNav, Nuzlocke areas, Escape Rope, Dig, Fly, field moves,
door animations, tileset animation callbacks, and Altering Cave selection.
A Wayfarer-only correction exists where a compile-time `IS_FRLG`
guard would otherwise suppress behavior needed by an included map.

The map adapter must also use the combined selected-map predicate for heal
location validation and source tracking. A selected FRLG Sevii map is valid in
Wayfarer even though general FRLG content remains disabled.

### Generated audit

`game/tools/wayfarer_sevii_port/` holds a deterministic audit and unit tests.
Its report includes:

- the 135 selected FRLG maps, 102 layouts, source paths, and categories;
- proof that every Birth Island and Navel Rock map is excluded from the import
  and event-overlay manifests;
- unique layout and tileset dependencies plus raw source byte totals;
- every warp, connection, and reciprocal exterior/interior path;
- retained and removed object, coordinate, and background events;
- every retained script label and the state, battle, item, and special commands
  reachable from it;
- numbered-island heal, ferry, escape, and blackout destinations, plus proof
  that the port adds no numbered-island Fly destination;
- the two special-island ferry destinations, their authoritative read-only
  eligibility predicates, their exact `(8, 5)` arrival tiles, and their exact
  HNS Vermilion `(8, 9)` return target;
- the encounter methods owned by each selected map; and
- intentional exclusions with reasons.

`game/tools/wayfarer_sevii_port/event_island_baseline.json` records the
SHA-256 and normalized map/event structure for every selected HNS Birth Island
and Emerald Navel Rock `map.json`, `scripts.inc`, encounter input, shared event
script, and referenced object or Trainer data file. Files with no approved
ferry edit retain their exact hash. For each approved script hook, the
protected-block hashes cover every label outside the permitted block.

The only permitted event-island integration diffs are:

- the Wayfarer-only Vermilion Sevii selector and its read-only eligibility helper;
- the Wayfarer destination rows in `game/src/seagallop.c`;
- a Wayfarer-only return target inside
  `BirthIsland_Harbor_hns_EventScript_Sailor`.

The allowlist names files, labels, preprocessor scope, and permitted command
changes. There is no whole-file exception. The audit compares the working
tree to the frozen baseline and fails if any protected hash or normalized
structure changes.

Generation fails on a missing target, null selected map header, event not named
by the manifest, Trainer event, story command, unapproved item or Pokemon grant,
unapproved battle, unavailable tileset, wrong layout version, or standalone
catalog change. It also fails if the port changes any Birth Island or Navel
Rock map, event, encounter, object, battle, puzzle, item, reward, or state
outside the two reviewed ferry connections.

### Validation

Automated validation:

- mapjson unit tests for selected and rejected FRLG maps, layouts, event
  overlays, missing targets, source drift, disabled Pokemon Center 2F
  link-room warps, and unchanged standalone catalogs;
- event-script generation and symbol-closure tests for every retained map
  label and helper dependency;
- `make -C game wayfarer-sevii-port-test` and
  `make -C game wayfarer-sevii-port-audit`;
- the companion encounter tests and audit;
- `make -C game check`;
- `make -C game wayfarer`;
- `make -C game wayfarer release`, with the generated size report checked
  against the active reserve; and
- a Wayfarer E2E ROM journey from Vermilion through all seven numbered islands
  and back, plus a ticket-authorized round trip to the existing Birth Island
  destination, and proof the Seagallop never offers Navel Rock.

The E2E journey covers all 135 imported maps, enter and exit every
registered interior, traverse every outdoor connection, exercise each retained
environmental mechanic, save and reload on each numbered island, black out once
per heal hub, and prove that no imported Trainer or story scene starts. The
special-island checks exercise every row of the Birth Island and Navel Rock
predicate truth tables, the positive Birth Island departure, its `(8, 5)`
harbor arrival, the cancel path, and its `(8, 9)` HNS Vermilion return. They
also exercise every existing Birth Island story, Trainer, wild encounter, static battle, puzzle,
item, reward, save, heal, blackout, region-map, and Fly behavior reachable in
the baseline fixtures. The baseline audit, rather than a representative smoke
test alone, proves that unrelated content is not sanitized.

Do not run different map-version builds concurrently because their generated
map files share the source tree.

## References

- [FRLG traversal specification](frlg-open-world-region-traversal.md)
- [S.S. ferries](ss-ferries.md)
- [Wayfarer Hoenn content port](wayfarer-hoenn-content-port.md)
- [Map groups](../../game/data/maps/map_groups.json)
- [Layouts](../../game/data/layouts/layouts.json)
- [Map generator](../../game/tools/mapjson/mapjson.cpp)
- [Seagallop destinations](../../game/src/seagallop.c)
