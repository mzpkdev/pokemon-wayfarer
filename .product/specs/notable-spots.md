# Notable spots

PRD: [Notable spots](../prds/notable-spots.md)
Implemented: Yes

The everyday layer of the **routine and travel** design. Spots are found
automatically from map data, plus a short authored list of
[named spots](#named-spots), in one pool for every region, and carry no
quests. Talking at a spot greets by friendship but adds none. Capacity
values, the search radius, and the activity lines are placeholders.

Not built yet: see [roadmap](../roadmap/specs/notable-spots.md).

## Scope

Own, in `IS_WAYFARER`: the spot kinds and how each is detected from map
data, the build-time spot extraction and its authored overrides, the named
spots and their validation, spot capacity, the activity-to-kind mapping
and the two new activities (**fish** and **visit**), choosing a spot, home
bases and favourites as trainer values, the talk flow at spots and its
activity lines, the behaviour templates each kind uses, the Gym exit-spawn
rule, and the saved-state stance.

- The [world simulation](notable-world-simulation.md) owns activity cycles: when a trainer
  does which activity, travel between maps, the world record,
  and the heartbeat. This spec owns only what happens once an activity is
  chosen. Spots are the destinations of the
  [world simulation](notable-world-simulation.md), which specifies all of that.
- [Notable trainers](notable-trainers.md) owns friendship and its events,
  and holds home bases and favourites in the catalog. Favourites are
  authored with each trainer's activity cycle in
  `game/tools/wayfarer_world/routines.json`.
- [Gym Leader scaling](gym-leader-scaling.md) owns badge-encounter
  coverage, which names each Gym's leader.

## Behavior

### Spots

A **spot** is one standing tile (or, for tall grass, a patch of tiles) on
one map, with a facing and a **kind**. The eight detected kinds are never
authored one by one: the [spot extraction](#spot-extraction) finds them in
map data at build time, across every playable map of Kanto, Johto, Hoenn,
and Sevii, as one pool. The ninth kind, [named spots](#named-spots), is a
short authored list of one-off places that the extraction adds to the same
pool. A spot names no trainer and offers no quest. It holds one trainer at
a time, except a named spot with a capacity of 2.

A detected spot on a named spot's tile is dropped. Trainers spend their
time at spots.

### Spot kinds

Each kind lists its detection source and what the trainer does there. A
trainer only does what the walker can do: walk to a tile, face a
direction, and pass through a door. The emotes a trainer shows at a spot are
the [ambience](notable-ambience.md) beats.

| # | Kind | Detection | What the trainer does |
| ---: | --- | --- | --- |
| 1 | Pokémon Center | A door whose destination has a nurse and a counter. | Stands facing the counter, or stands still at the side of the room ("sitting"). |
| 2 | Poké Mart and department store | A door into a store: its interior plus the floors reached from it, with shelves somewhere and a vendor somewhere. | Faces a shelf; now and then takes the stairs or escalator to another floor. |
| 3 | Game Corner | A door whose destination is a Game Corner. | Stands at a slot machine, facing it. |
| 4 | Other Gyms | A door whose destination is a Gym. | "Just leaving" ([below](#just-leaving)). |
| 5 | Tall grass | Tall-grass metatile behaviour. | Roams the patch; its "!" is the `grass_rustle` beat. |
| 6 | Water's edge | Land tiles beside fishable water. | Faces the water in a "fishing" pose; its "!" is the `water_bite` beat. |
| 7 | Town squares and benches | Open areas of town and city maps, plus an authored list of bench and lookout tiles. | Idles and looks around. |
| 8 | Chatting with an NPC | An existing NPC object on the map. | Stands adjacent, facing them; its "…" is the `chat_talk` beat. |
| 9 | Named spot | An authored row ([named spots](#named-spots)). | Stands on the authored tile, facing what's beside it. |

The "fishing" pose is facing the water and standing still; there is no rod
sprite. "Sitting" at a Center is the same: no sitting frame exists, so the
trainer stands still facing into the room.

### Detection sources

Line numbers are for
orientation and may drift.

**Doors.** Every `warp_events` entry in a map's `map.json` names its
`dest_map`: Cerulean City's warps at
[CeruleanCity_hns/map.json](../../game/data/maps/CeruleanCity_hns/map.json)
(line 431) lead to `MAP_CERULEAN_CITY_POKEMON_CENTER_HNS` (line 464),
`MAP_CERULEAN_CITY_GYM_HNS` (line 471), and `MAP_CERULEAN_CITY_MART_HNS`
(line 485). Door tiles carry `MB_ANIMATED_DOOR` or `MB_NON_ANIMATED_DOOR`
([metatile_behaviors.h](../../game/include/constants/metatile_behaviors.h),
lines 101 and 110), read by `MetatileBehavior_IsDoor`
([metatile_behavior.c](../../game/src/metatile_behavior.c), line 246).
A door is a spot source only when it leads from an outdoor map into an
interior:

- the source's `map_type` is `MAP_TYPE_TOWN`, `MAP_TYPE_CITY`,
  `MAP_TYPE_ROUTE`, or `MAP_TYPE_OCEAN_ROUTE`, and the source isn't a
  **rooftop**: an outdoor-typed map with no map connections whose every
  warp leads to an interior that has no warp to an outdoor-typed map
  (`CeladonCity_Apartments_RoofDay_hns`,
  `CeladonCity_DepartmentStore_RoofDay_hns`, and
  `GoldenrodCity_DepartmentStore_7F_hns`);
- the destination's `map_type` is `MAP_TYPE_INDOOR` or `MAP_TYPE_NONE`.
  HNS types some interiors `MAP_TYPE_NONE`, among them
  `ViridianCity_PokemonCenter_hns`.

The warp's destination is the signal, not the door tile: most door tiles
carry the collision bit, and many outdoor-to-interior warps sit on arrow
or plain tiles rather than a door behaviour.

**Classifying the interior.** Map names are not reliable:
`MAP_CIANWOOD_POKECENTER_HNS` breaks the usual `_POKEMON_CENTER` pattern,
`MAP_CIANWOOD_SHOP_HNS` is not a Mart at all but the Cianwood pharmacy
(shelves, no vendor, and a script that gives the Secret Potion), and HNS,
FRLG, and Emerald copies of the same building coexist
(`CeladonCity_GameCorner_hns` and `CeladonCity_GameCorner_Frlg`). The
extraction classifies a destination by its content, whatever its map type,
first match wins:

| Kind | Signal in the destination's `map.json` and layout |
| --- | --- |
| Pokémon Center | An object whose `graphics_id` is a nurse (`OBJ_EVENT_GFX_NURSE`, `_FRLG`, `_HNS`, or `_CHANSEY_HNS`), as at [CeruleanCity_PokemonCenter_hns/map.json](../../game/data/maps/CeruleanCity_PokemonCenter_hns/map.json) line 19, **and** at least one `MB_COUNTER` tile, on a map without Gym music. 52 maps in Wayfarer's scope carry a nurse; the Fighting Dojo's rematch nurse stands in a room with Gym music and no counter, so it isn't a Center. |
| Game Corner | `bg_events` signs whose script ends in `_EventScript_SlotMachineN`, as at [CeladonCity_GameCorner_hns/map.json](../../game/data/maps/CeladonCity_GameCorner_hns/map.json) lines 186-193 (16 machines). The music (`MUS_GAME_CORNER`, `MUS_HG_GAME_CORNER`, or `MUS_RG_GAME_CORNER`) confirms. |
| Poké Mart or store | The [store rule](#stores) below: shelves somewhere in the store and a vendor somewhere. `CeruleanCity_Mart_hns` has 12 `MB_SHOP_SHELF` tiles and a clerk. |
| Gym | Gym music (`MUS_GYM`, `MUS_HG_GYM`, or `MUS_RG_GYM`) on the map the town door leads into. |

The Game Corner check comes before the store check, since the HNS Game
Corner also uses department-shelf tiles, and the store check skips any map
that is a Center, a Game Corner, or a Gym. The
[authored drop list](#authored-overrides) removes two detected places:
`GoldenrodCity_BikeShop_hns` (shelves and a clerk, but not somewhere to
stock up; it's a named spot) and `SaffronCity_FightingDojo_hns` (Gym music
but no Gym Leader; it's a haunt and a named spot).

#### Stores

A **store** is the door's interior plus every interior reached from it by
interior warps (stairs, escalators), followed map to map, never through an
outdoor map or a Center, Game Corner, or Gym, into maps that have shelves
or a vendor. It is a store when:

- **Shelves anywhere:** at least one of its maps has shelf tiles. A shelf
  is a tile for which `MetatileBehavior_IsShopShelf`
  ([metatile_behavior.c](../../game/src/metatile_behavior.c) line 1386:
  `MB_SHOP_SHELF`, `MB_SHOP_SHELF_DEPARTMENT`,
  `MB_SHOP_SHELF_DEPARTMENT_FORWARD`) is true, or, on an FRLG layout in a
  map with a vendor, `MB_POKEMON_CENTER_BOOKSHELF`: the engine's FRLG
  normalisation
  ([fieldmap.c](../../game/src/fieldmap.c), `NormalizeFrlgMetatileBehavior`)
  turns FRLG Mart shelves into that behaviour, so without this no FRLG Mart
  is found (`CinnabarIsland_Mart_Frlg` and the Sevii Marts have 12 each).
- **A vendor somewhere:** one of its maps has a clerk object
  (`OBJ_EVENT_GFX_MART_EMPLOYEE`, `_HNS`, or `OBJ_EVENT_GFX_CLERK`) or an
  object whose script opens a shop (a `pokemart` command), as Lilycove's
  sales staff (`WOMAN_3`, `COOK`) and the Lavaridge Herb Shop do.

The store's **floors** are its maps with shelves; only they hold spots.
The ground floors of the Celadon, Goldenrod, and Lilycove department
stores have no shelves, so they are part of the store but not floors.
Elevator cars have neither shelves nor a vendor, so they aren't part of
the store; every floor in scope is also reached by stairs or escalators. A
store is keyed by its set of floors, not its door, so a second door into
the same floors finds the same store. `MB_SLOT_MACHINE` exists
([metatile_behaviors.h](../../game/include/constants/metatile_behaviors.h),
line 142) but the Celadon HNS Game Corner's tiles don't use it, so slot
machines are found through their sign events.

**Standing tiles inside.** Each indoor kind finds its tiles as follows. A
tile must be walkable, free of objects and warps, and reachable from the
entrance with the walker's collision rules.

- **Center counter:** a tile facing an `MB_COUNTER` tile
  (`MetatileBehavior_IsCounter`, line 499), other than the tile in front
  of the nurse, which stays free for the player.
  `CeruleanCity_PokemonCenter_hns` has six counter tiles. Emerald Centers
  mark only the tile in front of the nurse as `MB_COUNTER` and the rest of
  the counter as plain collision, so where a map has exactly one
  `MB_COUNTER` tile, the **counter row** is that tile plus the unbroken run
  of tiles with the collision bit set on either side of it in the same
  row, and the standing tiles are the free tiles directly beyond that row
  on the side away from the nurse (minus the tile in front of the nurse).
  `RustboroCity_PokemonCenter_1F` has its counter tile at (7, 3) and a row
  from (4, 3) to (9, 3), which gives five tiles on row 4.
- **Center side:** a tile next to a side wall, facing into the room. No
  seat or bench behaviour exists in
  [metatile_behaviors.h](../../game/include/constants/metatile_behaviors.h),
  so these come from the [authored list](#authored-overrides) where a
  Center has visible seats, and from the wall rule otherwise.
- **Mart and store:** a tile on a store floor facing a shelf tile, as the
  [store rule](#stores) counts shelves. Each floor is its own interior for
  [capacity](#capacity).
- **Game Corner:** for each slot-machine sign, the tile the player stands
  on to use it: one step back from the sign along its `player_facing_dir`,
  facing the sign. The sign at (5, 6) with `BG_EVENT_PLAYER_FACING_EAST`
  gives the standing tile (4, 6), facing east.
- **Gym:** no standing tile; a Gym spot is the Gym's exit warp, used by the
  [exit-spawn rule](#just-leaving).

**Tall grass.** `MetatileBehavior_IsTallGrass`
([metatile_behavior.c](../../game/src/metatile_behavior.c), line 763) is
true for `MB_TALL_GRASS`
([metatile_behaviors.h](../../game/include/constants/metatile_behaviors.h),
line 7), `MB_CYCLING_ROAD_PULL_DOWN_GRASS`, and
`MB_TALL_GRASS_IMPASSABLE_NORTH`. A spot is one **patch**: a 4-connected
group of tall-grass tiles, at least a placeholder 6 tiles, that a walker
can reach. `Route1_hns` has 206 tall-grass tiles, and `Route25_hns` 41.
Long grass (`MB_LONG_GRASS`, line 8) is left out.

**Water's edge.** A walkable land tile with a 4-neighbour for which
`MetatileBehavior_IsSurfableFishableWater`
([metatile_behavior.c](../../game/src/metatile_behavior.c), line 1198) is
true: `MB_POND_WATER`, `MB_OCEAN_WATER`, `MB_DEEP_WATER`,
`MB_INTERIOR_DEEP_WATER`, `MB_SOOTOPOLIS_DEEP_WATER`, and the four
currents (the water behaviours start at line 21 of
[metatile_behaviors.h](../../game/include/constants/metatile_behaviors.h)).
It is the same check the rods use
([fishing.c](../../game/src/fishing.c), line 583), so a trainer stands
where the player could cast a line. The trainer faces that water tile.
`Route25_hns` has 244 ocean and 42 pond tiles, and `CeladonCity_hns` 18
pond tiles. Ledges and warp tiles never qualify. The map must also:

- not be an interior (`MAP_TYPE_INDOOR` or `MAP_TYPE_NONE`), which drops
  pools such as the Cerulean Gym's and the Battle Palace's; and
- not have Gym music.

The map doesn't need fishing encounters. Standing by a pond is a fine
place to relax or fish even where no rod gets a bite, so decorative ponds
such as those on `Route38_hns` and `MtMoon_Outside_hns` count. There the
"fishing" pose is flavour: the trainer only faces the water and stands
still, so nothing claims a bite is possible. Caves keep their edges too.

**Town squares and benches.** Maps whose `map_type` is `MAP_TYPE_TOWN` or
`MAP_TYPE_CITY` (as at
[CeruleanCity_hns/map.json](../../game/data/maps/CeruleanCity_hns/map.json)
line 9), other than [rooftops](#detection-sources): 49 maps in Wayfarer's
scope, 47 without the two rooftops HNS types `MAP_TYPE_CITY`. A **centre**
is a walkable tile at the middle of a 3×3 block of walkable, non-grass,
non-water tiles, at least a placeholder 3 tiles (Chebyshev distance) from
any warp, sign, or object. A **square** is an 8-connected group of
centres. Each map keeps at most a placeholder **3 squares**: the largest by
centre count, ties broken by the group's top-left tile (smallest y, then
x). A square's standing tile is its centre nearest the group's mean
position, ties to the smaller y, then x. Without the cap, the rule finds
every wide path (Cerulean alone has 22 squares). This is still the most
ambiguous kind: the rule can pick an alley or a path that only looks open,
and benches and lookouts have no metatile behaviour of their own. Benches
and lookouts are therefore an [authored list](#authored-overrides), and
the same list can drop a bad square.

**Chatting with an NPC.** An `object_events` entry in the map's
`map.json` that is a person standing still:

- it is a plain object, not a clone;
- `trainer_type` is `TRAINER_TYPE_NONE`;
- `flag` is `"0"`, so they are always present; flagged objects come and go
  with story state and are left out;
- they are not a nurse or clerk;
- they are not a **notable cameo**, a sprite named after a catalog trainer
  (such as `OBJ_EVENT_GFX_MISTY_HNS`);
- they are not a **villain team** member (Rocket, Aqua, and Magma grunts
  and admins), who stand as story blockers even with no flag;
- they are not a **Pokémon**: a `MON_BASE+SPECIES_*` graphic, or a sprite
  named after a species;
- they are not an **item or prop**: item and Poké Balls, berry trees, cut
  trees, rocks, boulders, lights, `VAR_` sprites, vehicles, and dolls;
- `movement_type` keeps them in place: `MOVEMENT_TYPE_FACE_*` or
  `MOVEMENT_TYPE_LOOK_AROUND`, as the gentleman at
  [CeruleanCity_PokemonCenter_hns/map.json](../../game/data/maps/CeruleanCity_PokemonCenter_hns/map.json)
  lines 32-36. `MOVEMENT_TYPE_NONE` is left out too: HNS uses it mostly
  for lights and items, and the people among them (such as kimono girls)
  can go in the authored list if a review wants them;
- they are not a **scripted actor**: their `local_id` isn't the target of
  `applymovement`, `removeobject`, `addobject`, `setobjectxy`, and the
  like in the map's scripts; and
- a free walkable tile is 4-adjacent to them.

The spot is that adjacent tile, facing the NPC. The NPC itself is never
moved or changed.

**Tile attributes.** Behaviour bytes come from each layout's blockdata and
its tilesets' `metatile_attributes.bin`. The formats differ between
tileset families: HNS layouts use 640 primary metatiles
([fieldmap.h](../../game/include/fieldmap.h), lines 24-25), and FRLG
attributes are masked differently
([fieldmap.c](../../game/src/fieldmap.c), line 144). The extraction reads
each family as the engine does;
[e2e_collision/export.py](../../game/tools/e2e_collision/export.py) is a
working reader for HNS layouts.

### Authored overrides

One small authored file per region adds what detection can't see and
removes what it gets wrong:

- **Add:** bench and lookout tiles (map, tile, facing), and Center side
  seats, all as kind 7 or kind 1;
- **Drop:** any detected spot by map and tile, for a bad square, a tile
  that blocks a scripted scene, or a duplicate; or a whole detected place
  by map and kind, which drops every spot that place would give.

The drop list starts with two places: `GoldenrodCity_BikeShop_hns` as a
store and `SaffronCity_FightingDojo_hns` as a Gym (see
[classifying the interior](#detection-sources)). Otherwise the list starts
empty apart from benches and lookouts, and grows only when a playtest or a
review finds a bad spot. [Named spots](#named-spots) are a separate list.

### Named spots

A **named spot** (kind 9) is a one-off place with character that no
detection rule can see: a lab, a tower, a café, a Day Care, a harbour. They
are authored as one small list next to the eight detected kinds, and join
the same pool. The starting list, 59 rows across the four regions, is
`game/tools/wayfarer_world/named_spots.json`: 58 rows. The Cerulean Bike
Shop's only door can never fire, so no walker can reach it (it is recorded
under `dropped`), and the Berry Forest row stands at (19, 28) on the west
pond's shore, a pocket walkers can enter.

Each row authors:

| Field | Values | Meaning |
| --- | --- | --- |
| Spot | a short label | Names the row for review, such as "Oak's Lab"; never shown in game. |
| Map | a map name | The variant Wayfarer plays: HNS for Kanto and Johto, FireRed and LeafGreen for Sevii and the Kanto ports, Emerald for Hoenn. |
| Tile | `(x, y)` | Where the trainer stands. |
| Activities | one or two from the [activity list](#activities-and-kinds) | What a trainer does there: train, care, study, home, relax, shop, gamble, sightsee, fish, visit, or lie low. |
| Capacity | 1, or 2 outdoors | How many trainers it holds at once. |
| Template | optional: Stand and face, or Sit or idle | How the trainer behaves there; without one, the default for the activity ([behaviour templates](#behaviour-templates)). |
| Note | a short phrase | Why the place is there; for review only, never shown in game. |

The row has no facing of its own: the trainer faces the first 4-neighbour
of the tile (up, left, right, down) that holds an object, a sign, a
counter, a shelf, or fishable water, and faces down otherwise. A second
trainer at a capacity-2 spot stands on the first free 4-neighbour of the
tile, in the same order.

**Validation.** The extraction checks every row at build time and fails
the build on any of these:

- the map doesn't exist, isn't in Wayfarer's scope (the
  scoping rule: selected by mapjson for Wayfarer, in one of the four
  regions, and reachable), or is in a different region from the row's list;
- the tile is outside the map, not walkable land, not reachable from the
  map's warps and edges with the walker's collision rules, or holds an
  object or a warp;
- the tile is another named spot's tile;
- there are no activities, more than two, or one not on the list;
- the capacity is above 1 on an interior (`MAP_TYPE_INDOOR` or
  `MAP_TYPE_NONE`) or above 2 elsewhere, or a capacity-2 spot has no free
  4-neighbour for its second trainer.

Likewise no two spots share a tile (each seats its own trainer): where two
detected spots land on one tile (an NPC chat on a Mart clerk's tile, a
water's edge inside a tall grass patch), the more specific kind keeps it,
in kind order (Center, store, Game Corner, Gym, tall grass, water's edge,
square, bench, NPC chat). A named spot's second tile counts as taken.

### Capacity

Capacity caps notable trainers per **map**, the per-place cap from the
routine design:

| Map | Notables at once |
| --- | ---: |
| Interior (`map_type` `MAP_TYPE_INDOOR` or `MAP_TYPE_NONE`) | 1 |
| Outdoor (every other map type) | 3 (placeholder; 2 if the object or search budget needs it) |

The cap counts every notable whose current destination is on that map,
whether at a spot or a named spot. Each spot also holds at most one
trainer, except a named spot with capacity 2. A department store floor and a
Gym are interiors, so each holds one. The cap is enforced when choosing a
spot: a full spot or full map is never chosen.

### Activities and kinds

There are eleven activities: **train**, **care**, **study**, **home**,
**relax**, **gamble**, **shop**, **lie low**, **sightsee**, and the two
that spots add, **fish** and **visit**. Each activity picks the spot kinds
it can use:

| Activity | Kinds |
| --- | --- |
| care | Pokémon Center |
| shop | Poké Mart and department store |
| gamble | Game Corner |
| train | tall grass (plus haunts tagged train) |
| relax | town squares and benches, water's edge (plus waterside haunts tagged relax) |
| fish | water's edge |
| visit | other Gyms, chatting with an NPC |

Every activity also takes the [named spots](#named-spots) that list it.
Study, home, lie low, and sightsee have no detected kind, so named spots
are their only spots; a step with no candidate is skipped (step 5 of
[choosing a spot](#choosing-a-spot)).

### Choosing a spot

When a routine step gives a trainer an activity, the spot is a pure
function of:

- the trainer and their activity;
- their [home base](#home-base) and the search radius;
- the current occupancy: every other notable's destination, from the
  travel records;
- world progress (`GetTrainerRating()`); and
- content (the spot table, the authored overrides, and favourites).

Steps:

1. **Kinds.** Take the activity's kinds from the table above, and the
   named spots that list the activity.
2. **Favourites.** If the trainer has a [favourite](#favourites) of one of
   those kinds with room, take the first in authored order and stop.
3. **Candidates.** Every spot of those kinds within the radius of the home
   base, counted in walker-graph map hops: a placeholder 3 hops, or 8 for
   a traveller. Drop any spot that is taken, or on a map at its
   [capacity](#capacity). For visit, drop the Gym whose leader is this
   trainer (their badge encounter's Gym), and an NPC chat on a map where
   another notable is already chatting.
4. **Pick.** The nearest candidate wins. Ties go in spot-table order,
   starting at entry `(c + wp) mod n` and wrapping, where `c` is the
   trainer's position in the trainer catalog order, `wp` is world
   progress, and `n` the number of tied spots. So two trainers with the
   same home base spread out, and the choice shifts as the journey goes on.
5. **None.** With no candidate, the routine moves on to its next step.

Nothing is random and nothing new is saved: the same inputs give the same
spot.

### Home base

A trainer's **home base** is the one map that spot choice measures from. It
is a trainer value in the notable-trainer catalog, alongside buddy and
reward pool
([haunt and routine values](notable-trainers.md#haunt-and-routine-values)),
and this spec owns what it means.

- **Gym Leaders:** their Gym city, the town or city map whose door leads
  into their Gym ([Gym Leader scaling](gym-leader-scaling.md) names each
  Gym's leader). Giovanni is a Gym Leader in the catalog, so his is
  Viridian City. Spot choice still measures his radius from it once he has
  left the Gym, but he is a drifter then, with no home to go back to, and
  never stops anywhere in Viridian City
  ([departure](notable-world-simulation.md#departure)). Tate & Liza's is
  Mossdeep City, though they are never placed.
- **Everyone else:** one authored home map, grounded in canon:

| Trainer | Home map | Why |
| --- | --- | --- |
| Blue | `PalletTown_hns` | His hometown. It stays his home base after he succeeds Giovanni; only his [home place](notable-world-simulation.md#home-places) moves to the Viridian Gym. |
| Lorelei | `FourIsland_Frlg` | Her home in FireRed and LeafGreen. |
| Bruno | `OneIsland_Frlg` | Where he appears in FireRed and LeafGreen. |
| Agatha | `LavenderTown_hns` | The ghost town, home of the Pokémon Tower. |
| Koga | `FuchsiaCity_hns` | His old Gym city, now his daughter Janine's. |
| Lance | `BlackthornCity_hns` | His dragon-clan home. |
| Will | `IndigoPlateau_hns` | His post at the League. |
| Karen | `IndigoPlateau_hns` | Her post at the League. |
| Sidney | `EverGrandeCity` | His post at the Hoenn League. |
| Glacia | `EverGrandeCity` | Her post at the Hoenn League. |
| Phoebe | `MtPyre_Summit` | Where her grandmother keeps the orbs. |
| Drake | `LilycoveCity` | A sailor by the sea. |
| Wallace | `SootopolisCity` | His home city and former Gym. |
| Steven | `MossdeepCity` | His house (`MossdeepCity_StevensHouse`). |

Each map is the variant Wayfarer plays: HNS for Kanto and Johto, FireRed
and LeafGreen for Sevii, Emerald for Hoenn. Steven's home map is the city
that holds his house. The 3-hop and 8-hop radii in
[step 3](#choosing-a-spot) stay placeholders.

### Favourites

A trainer value, alongside buddy and reward pool: up to **3 favourite spot
references**, each a map and a kind, and for a tile-precise habit, a tile
(or a band of rows, which keeps the favourite to the part of a map the
walker graph reaches, as for Meteor Falls).
A favourite can name a named spot by its map and tile.
A favourite is an optional override for a signature habit, and ignores the
radius, so it reaches signature places outside the home radius:

- Lt. Surge: the Celadon Game Corner (`CeladonCity_GameCorner_hns`,
  gamble) and the Vermilion harbour named spot (visit);
- Erika: the Celadon department store's 4F gift floor
  (`CeladonCity_DepartmentStore_4F_hns`, shop), since the store has no
  perfume floor;
- Giovanni: the Celadon Game Corner (gamble) and the Burned Tower named
  spot (lie low). Once he has
  [departed](notable-world-simulation.md#departure), they are all he moves
  between.

A favourite is used whenever it fits the activity and has room; otherwise
the derived pick runs. Each serves one step of the trainer's activity
cycle, and both are authored together in
`game/tools/wayfarer_world/routines.json`, and the build resolves every
favourite to a spot that offers its activity. Aloof
trainers' favourites are remote spots, and a non-traveller's stay in their
home region.

### Just leaving

A Gym visit plays as an exit, never as a trainer standing in the Gym:

1. When the player enters a Gym whose spot holds a visitor, the visitor
   spawns on a free tile within a placeholder 3 tiles of the Gym's exit
   warp (for Cerulean, the warp at (7, 18),
   [CeruleanCity_Gym_hns/map.json](../../game/data/maps/CeruleanCity_Gym_hns/map.json)
   lines 150-155), off the player's arrival tile.
2. Once the exit tile is free, the visitor walks onto it and leaves
   through the door, and the travel record moves them on.
3. Talking to them on the way runs the [talk flow](#talk-flow); afterwards
   they carry on out.

Rules:

- A Gym's own leader is never a visitor there
  ([choosing a spot](#choosing-a-spot), step 3).
- Visiting a Gym whose leader the player hasn't beaten is allowed. The
  visitor never stands between the player and the leader or a Gym
  trainer, never blocks the badge battle, and never triggers a battle.
- A visitor appears at most once per entry: leaving and re-entering finds
  the Gym empty until the routine sends someone again.

### Behaviour templates

The extraction outputs **where** each spot is, plus the few tiles its
behaviour needs. Behaviour itself is authored **once per kind**, as a
small library of templates in code. Nothing is authored per detected spot.

[Notable ambience](notable-ambience.md) owns everything expressive a
walker does on screen. The templates below keep their movement rules, and
their emotes become the first beats of its shared pool: the tall-grass
"!", the water's-edge "!", and the chat "…" become `grass_rustle`,
`water_bite`, and `chat_talk`.

**Per-kind data.** For each kind, the [spot table](#spot-extraction)
holds the tiles its template needs, as the
[detection sources](#detection-sources) define them:

| Kind | Data per spot |
| --- | --- |
| Center counter | A standing tile beyond the counter row, facing the counter, toward the nurse. |
| Center side | A tile next to a side wall, facing into the room. |
| Mart and store | A shelf's front tile (the standing tile) and its facing toward the shelf; the store's floor list, and the interior warp tiles between floors. |
| Game Corner | A slot machine's standing tile, facing its sign. |
| Gym visitor | The exit warp tile, plus the path to it: each free tile within a placeholder 3 tiles of the exit, nearest first, with its steps to the exit. |
| Tall grass | The patch area: its tall-grass tiles. |
| Water's edge | An edge tile, facing the water tile beside it. |
| Square | Its standing tile (the centre nearest the group's mean), plus its area: the square's centres. |
| Bench or lookout | The authored tile and facing. |
| NPC chat | The NPC's object and tile, an adjacent free standing tile, and the facing toward the NPC. |
| Named spot | The authored tile, its derived facing, the second trainer's tile at capacity 2, and its template. |

**Capabilities.** The templates use only what the walker can already do.
The walker walks to a tile with the engine's collision and re-plans
when blocked, dwells, and passes through a door (south-facing doors
only). Facing is an ordinary movement
action, and the emotes are the ones in
[walker behaviours](#walker-behaviours): "!" with
`MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK`
([event_object_movement.h](../../game/include/constants/event_object_movement.h),
line 177), and "…" through `FLDEFF_EMOTE`
([field_effects.h](../../game/include/constants/field_effects.h),
line 38), with "?" as the fallback.

**The five templates:**

1. **Stand and face.** Walk to the anchor tile, face the target, and
   idle.
2. **Wander in area.** Pick a tile in the area, walk to it, pause, and
   repeat. During a pause, the trainer may turn to look around. The
   anchor is the area tile nearest the trainer's arrival.
3. **Browse.** Stand and face, then after a while move to another shelf's
   front tile on the same floor, or now and then to another floor of the
   same store.
4. **Just leaving.** Spawn near the exit and walk out, as
   [just leaving](#just-leaving) describes.
5. **Sit or idle.** Stand on a fixed tile, facing a fixed direction, with
   no beat. No sitting frame exists, so "sitting" is standing still.

**Kinds and templates:**

| Kind | Template | Ambience beat |
| --- | --- | --- |
| Center counter | Stand and face | none |
| Center side | Sit or idle | none |
| Mart and store | Browse | none |
| Game Corner | Stand and face | none |
| Other Gyms | Just leaving | none |
| Tall grass | Wander in area | `grass_rustle` |
| Water's edge | Stand and face (the "fishing" pose) | `water_bite` |
| Town square | Wander in area | none |
| Bench or lookout | Sit or idle | none |
| Chatting with an NPC | Stand and face | `chat_talk` |
| Named spot | The row's template; by default, from the activity | see below |

A named spot is one tile, so it takes Stand and face or Sit or idle; the
other three need an area, floors, or an exit. A row may name its template
in an optional Template field. Without one, the template follows the
activity the trainer is doing there, as the
[activity line](#talk-flow) does:

| Activity | Default template | Ambience beat |
| --- | --- | --- |
| study | Stand and face | none |
| care | Stand and face | none |
| shop | Stand and face | none |
| gamble | Stand and face | none |
| train | Stand and face | none |
| fish | Stand and face | none |
| visit | Stand and face | none |
| relax | Sit or idle | none |
| sightsee | Sit or idle | none |
| home | Sit or idle | none |
| lie low | Sit or idle | none |

A second trainer at a capacity-2 named spot runs the same template on
their own tile, with the facing derived the same way.

**Choices.** Wander's next tile, Browse's next shelf, and "now and then"
are deterministic, never drawn from the engine's random number
generator: a cosmetic walker must not shift the encounter and battle
rolls. Each walker keeps a step counter `k` in RAM, starting at 0. The
next tile or shelf is entry `(c + 7k) mod n` of the area or floor list,
skipping the current and taken ones, where `c` is the trainer's position
in catalog order and `n` the number of entries (if 7 divides `n`, the
stride is the next prime that doesn't). Browse takes another
floor on every third move, when the store has one and that floor is
under its [capacity](#capacity); the move is an exit through an interior
warp, and hands off to the travel record as a door does.

**Timing.** All timings are shared constants, the same for every kind and
trainer (placeholders):

| Constant | Placeholder |
| --- | ---: |
| Dwell tick | 60 frames |
| Wander pause | 3 dwell ticks |
| Browse interval | 8 dwell ticks |
| Browse floor change | every 3rd move |

**No saved state.** Templates add nothing to the save. The step and tick
counters live in the local actor's RAM, and are rebuilt on load or when the
engine heap resets on menus and warps: the actor walks back to the spot's
anchor and starts the template over. So a reload can change where a
wandering trainer stands, but never which spot they are at.

**What gets authored.**

- About five templates, in code, once.
- The kind → template table above.
- One template choice per named spot, mostly left to the default.

Nothing is authored per detected spot.

### Talk flow

Talking to a trainer at a spot, or to a walker on the road, runs three
steps, with no menu:

1. **Greeting**, picked by the trainer's [friendship
   stage](notable-trainers.md#friendship) (Stranger, Met, Friend, or Close),
   read when the talk starts, never the score or the events behind it:

   | Stage | Greeting |
   | --- | --- |
   | Stranger | `MEET`, or `HEARD` when the player's **fame** reaches them. An [introduced](notable-story-continuity.md#1-acquaintance) Stranger greets with `AGAIN`. |
   | Met | `AGAIN`. |
   | Friend | `HELLO`. |
   | Close | `CLOSE`. |

   Talking adds no [friendship](notable-trainers.md#friendship): a trainer the
   player has only talked to stays a Stranger. After the first greeting they
   are [introduced](notable-story-continuity.md#1-acquaintance), so a
   Stranger greets with `MEET` or `HEARD` once and `AGAIN` after that.
   Friendship lives on the trainer, so a win or a story beat anywhere
   changes the greeting everywhere.
2. **Activity line**, the spot kind's (below).
3. **Farewell:** `BYE`.

There are no quests at spots. After the activity line the trainer may make
one offer (a heal, a walk, a gift or a spar), and the talk may open with
their ace's greeting beat; [notable interactions](notable-interactions.md)
owns both.

**Fame.** The player's fame reaches a trainer when the player's TR is at
least `min(80, their TR - 10)`, or the player reigns as champion at any
[league](leagues.md) or is a [Master](sevii-masters.md#master). TR 80 is
where every league knows the player ([qualifying](leagues.md#qualification)),
so from there every stranger has heard of them; below it, a trainer notices
the player once the player's TR comes within 10 of their own, read at the
moment of the meeting. Titles count because league wins give no TR. Fame
needs no saved data and only changes a Stranger's greeting.

**Voice bits.** The greeting and farewell are a notable trainer's voice
bits: `MEET` (introducing themselves, with their name), `HEARD` (a first
meeting where fame has reached them; always contains `{PLAYER}`), `AGAIN`,
`HELLO`, `CLOSE`, and `BYE`. They carry the trainer's personality and never
mention a place. `{PLAYER}` is the player's name and `{STR_VAR_1}` the buddy
slot's current species. The catalog (`game/tools/notable_trainers/catalog.json`)
holds the text, and `generate.py` checks that each fits the message box. The
phone's `HELLO`, `CLOSE`, and `BYE` are separate bits
([phone contacts](notable-trainers.md#phone-contacts)).

**Activity lines.** One shared line per kind, neutral, describing only the
activity, never a trainer's personality or a favour, so every trainer can
say it; personality stays in the greeting's voice bit. Placeholders for
review:

| Kind | Activity line |
| --- | --- |
| Pokémon Center | "Just letting my team rest up." |
| Poké Mart and department store | "Just stocking up on supplies." |
| Game Corner | "Trying my luck for a while." |
| Other Gyms | "Just dropped by to see the GYM." |
| Tall grass | "Seeing what turns up in this grass." |
| Water's edge | "Waiting for a bite." |
| Town squares and benches | "Taking a breather." |
| Chatting with an NPC | "Just catching up with someone here." |

A named spot says the line of the activity the trainer is doing there:
the matching kind's line above for care, shop, gamble, train, relax, fish,
and visit, and for the rest:

| Activity | Activity line |
| --- | --- |
| study | "Just reading up on a few things." |
| sightsee | "Just taking in the view." |
| lie low | "Keeping my head down for a while." |
| home | "Just spending some time at home." |

### Saved state

Spots add no saved data beyond what routines and travel save. The spot
table, overrides, and favourites are ROM content. Spot choice is derived from
the inputs above, so a trainer's spot follows from their travel record and is
never stored on its own.

## Engine notes

What spots need, on top of the routine and travel work of the
[world simulation](notable-world-simulation.md).

### Spot extraction

A build-time tool reads every playable map's `map.json` (`warp_events`,
`object_events`, `bg_events`, `map_type`, `music`), `layouts.json`,
blockdata, and metatile attributes, applies the detection rules, the
authored overrides, and the named spots (after
[validating](#named-spots) them), and writes one spot table **per map**:
for each spot its kind, tile (or patch), facing, and kind details (store,
Gym exit warp, NPC object, or a named spot's activities and capacity): the
[per-kind data](#behaviour-templates) its template needs.
The output order is fixed (kind, then y, then x), so spot tables are
stable between builds. It runs beside the existing per-map
generation
([map_data_rules.mk](../../game/map_data_rules.mk), lines 93-94).

Only maps the player can reach in Wayfarer are scanned, starting from the
regions' playable maps and following connections and warps, so unused
donor copies of a building never yield spots. The tool reports per-kind
counts per map, so detection gaps show up in review.

### Walker behaviours

The walker walks to a tile and re-plans when blocked. The
[behaviour templates](#behaviour-templates) build on that, and use:

- **Face and dwell:** stand on a tile facing a direction, counting dwell
  ticks.
- **Wander:** walk to another tile of an area (a tall-grass patch or a
  square) after a pause, chosen by the templates' deterministic rotation.
- **Emotes:** "!" with `MOVEMENT_ACTION_EMOTE_EXCLAMATION_MARK`
  ([event_object_movement.h](../../game/include/constants/event_object_movement.h),
  line 177). "…" is a follower emote through `FLDEFF_EMOTE`
  ([field_effects.h](../../game/include/constants/field_effects.h),
  line 38), with "?" as the fallback.
- **Floors:** take an interior warp (stairs, escalator) between store
  floors. Doors are south-facing only, so these warps have their own
  collision exception and approach facing.

### Interiors

A trainer at an indoor spot is **inside** in their travel record: the
record holds how they arrived (by door), and the local actor spawns them
when the player enters that interior. Heartbeat time only moves on map
changes, so a trainer inside can't come out while the player waits at the
door.

### Risks

- **Object slots.** The pool is 16 (`OBJECT_EVENTS_COUNT`,
  [global.h](../../game/include/constants/global.h), line 139). Centers
  and Marts already spend slots on the nurse, clerks, and visitors, and a
  walker keeps its slot while hidden. The interior cap of 1 is there for
  this.
- **Following Pokémon.** `OW_FOLLOWERS_ENABLED` is `TRUE`
  ([overworld.h](../../game/include/config/overworld.h), line 61), so the
  following Pokémon takes an object slot too. The walkers' follower rule
  hides it while slots are tight
  ([local actor budget](notable-world-simulation.md#local-actor-budget)).
- **Detection gaps.** Benches and lookouts need the authored list; open
  squares can misfire; multi-room Gyms and unusual names need the content
  signals, not names; the Two Island Joyful Game Corner has Game Corner
  music but no slot machines, so it yields no spot; and tileset attribute
  formats differ by family.

## References

- [Notable spots PRD](../prds/notable-spots.md)
- [Notable trainers](notable-trainers.md)
- [Gym Leader scaling](gym-leader-scaling.md)
