# Berry and Apricorn tree looks

PRD: [Berry and Apricorn tree looks](../prds/regional-tree-looks.md)
Implemented: No

## Scope

How berry tree and Apricorn tree objects are drawn in every region, the ground
under Kanto's berry trees, and the berry planting switch. Berry growth timing,
yields, the picking scripts and Kurt's shop are out of scope.

All coordinates below are `map.json` coordinates. Map-grid calls add
`MAP_OFFSET` (7) to both.

## Behavior

### Berry trees draw Emerald's plants everywhere

`SetBerryTreeGraphicsById` (`src/event_object_movement.c`) always draws the
Emerald set (`gBerryTreeSoilPicTablePointers`,
`gBerryTreeSoilPaletteSlotTablePointers`, palettes by tag
`OBJ_EVENT_PAL_TAG_NPC_1`–`4`), whatever tile the tree stands on.
`BerryTreeIsOnSoil` is kept only for the planting switch (below), referenced
through a C `if (OW_BERRY_PLANTING)`, not `#if`, so it is always compiled.
`SetBerryTreeGraphicsById` remains the only function that picks berry tree
pictures; its callers are
`SetBerryTreeGraphics`, reached from `MovementType_BerryTreeGrowth`, `_Normal`
and `_Sparkle`.

HnS's berry fruit tables (`sPicTable_*BerryTree`, `gBerryTreePicTablePointers`,
`*_hns.png`) stay in the source unchanged and are no longer drawn for berry
trees. The cartographer devtool still parses them, so its map previews keep
showing HnS fruit over map trees; updating the previews is out of scope. An LTO
build may drop the unused table; the default build keeps it.

Growth is unchanged (`BerryTreeGrow` under `IS_HNS`): picking removes the tree
and replants the same berry (`sLastPickedBerryType`) at
`BERRY_STAGE_SPROUTED`, which draws Emerald's sprout. The next growth step jumps
straight to `BERRY_STAGE_BERRIES`, after `GetStageDurationByBerryType` minutes of
game time (6, or 24 for Lum and Sitrus), also while the player stays on the map;
the sprite follows the stage every frame.

### Ground under Kanto's berry trees

The 15 Kanto berry trees stand on Heart & Soul fruit-tree metatiles of
`gTileset_Kanto_General_Hns`: 479 (tree inside a light ground patch, whose
centre is 198) or 46 (tree on ordinary ground). Both are layer type covered,
with the crown on the middle layer; tree objects (elevation 3, priority 2) draw
above it. Map files are not edited; the swap happens at run
time from one table:

| Map | Tile | Tree metatile | Ground metatile |
| --- | --- | --- | --- |
| Route1_hns | 15,3 | 479 | 198 |
| PewterCity_hns | 37,5 | 479 | 198 |
| Route6_hns | 32,6 | 479 | 198 |
| Route7_hns | 16,17 | 479 | 198 |
| Route8_hns | 56,13 | 479 | 198 |
| Route11_hns | 57,12 | 479 | 198 |
| Route13_hns | 9,21 | 479 | 198 |
| Route16_hns | 35,26 | 479 | 198 |
| Route24_hns | 8,12 | 479 | 198 |
| Route25_hns | 61,12 | 479 | 198 |
| FuchsiaCity_hns | 6,14 | 479 | 198 |
| FuchsiaCity_hns | 18,20 | 479 | 198 |
| CeladonCity_hns | 55,30 | 46 | 8 |
| Route3_hns | 75,14 | 46 | 13 (tall grass, as all around it; collision set) |
| Route4_hns | 48,3 | 46 | 17 (continues the row 17 16 _ 16 17) |

The metatile above a 479 tree (190) is the patch's top edge, not part of the
tree, and is left alone.

Each swap calls `MapGridSetMetatileIdAt` with the ground metatile and the
tile's existing collision bits (`MAPGRID_COLLISION_MASK`), so collision and
elevation do not change. The one exception is Route 3: its tile has collision 0
and metatile 13 is `MB_TALL_GRASS`, so the swap sets the collision bits there,
which keeps DexNav from hiding a Pokémon under the plant (`dexnav.c` picks grass
tiles without collision). The grass blades that ground effects draw over the
plant's base on spawn are accepted and checked by screenshot. A swap only
happens when the tile still holds the tree metatile.

The swap runs after the map's tiles are loaded, at the three call sites of
`Ferry_OnMapLoad` in `src/overworld.c` (camera transition, warp, and continuing
a saved game after `InitMapFromSavedGame`). It covers the current map and every
connected map whose border area is in the map-grid buffer, translating each
connected map's coordinates into the buffer. Six trees lie inside a
neighbour's buffer: Route 1 15,3 (from Viridian City), Route 4 48,3 (from Mt.
Moon's outside, whose Johto General tileset uses the same metatile ids), Route 6
32,6 and Route 7 16,17 (from Saffron City), Celadon City 55,30 (from Route 7) and
Fuchsia City 6,14 (from Route 18). Seen from the neighbour they show ground:
like every object, a tree is only spawned once the player is on its map, so its
plant appears when the player crosses the border. Returning from a battle or
menu does not reload tiles, so the swap stays.

### Every berry tree has its own id

Three Kanto trees reuse another tree's id, so they share its state. Each gets
an id that no map uses, one that already grows the same berry:

| Map | Tile | Id today (shared with) | New id |
| --- | --- | --- | --- |
| Route1_hns | 15,3 | `BERRY_TREE_ROUTE_118_SITRUS_2` (Route118) | `BERRY_TREE_SITRUS_1` |
| FuchsiaCity_hns | 18,20 | `BERRY_TREE_ROUTE_118_SITRUS_1` (Route118) | `BERRY_TREE_SITRUS_2` |
| Route8_hns | 56,13 | `BERRY_TREE_TAMATO_2` (Route4_hns) | `BERRY_TREE_TAMATO_3` |

These ids were Johto trees before Johto's Apricorns, and
`EventScript_ResetAllBerries` (`data/scripts/new_game.inc`) still sets each to
ripe Sitrus or Tamato, so existing saves already hold a tree of the right berry
there and need no change. The edit is the `trainer_sight_or_berry_tree_id` of
these three objects in their `map.json`; no layout or tile changes.

### Planting switch

`OW_BERRY_PLANTING` in `include/config/overworld.h`, next to the `OW_BERRY_*`
settings, default `FALSE`.

With it `TRUE`:

- `BerryTreeScript` (HnS branch, `data/scripts/berry_tree.inc`) sends a tree at
  `BERRY_STAGE_NO_BERRY` to a planting path: "It's soft, loamy soil. Want to
  plant a BERRY?" (YES/NO), `Bag_ChooseBerry`, the chosen berry leaves the BAG,
  and a new special plants `ItemIdToBerryType(gSpecialVar_ItemId)` at
  `BERRY_STAGE_PLANTED` with growth allowed (the HnS branch of
  `ObjectEventInteractionPlantBerryTree` is not used: it only replants the last
  picked berry). The path counts `GAME_STAT_PLANTED_BERRIES` and calls
  `IncrementDailyPlantedBerries`, like the existing planting paths. Without berries
  in the BAG the tree says "It's soft, loamy soil."
- Using a berry from the BAG while facing such a tree
  (`ItemUseOutOfBattle_Berry` → `ItemUseOnFieldCB_Berry`) runs
  `BerryTree_EventScript_ItemUsePlantBerry`, which plants that berry the same
  way.
- A tree at `BERRY_STAGE_NO_BERRY` is visible and draws Emerald's dirt pile,
  unless `BerryTreeIsOnSoil` (the map already shows soil). It is drawn as
  `SetBerryTreeGraphicsById(objectEvent, 0, 0)` (the Emerald Cheri set's
  picture 0, the dirt pile, with the early-stages 16x16 graphics and its
  palette) and anim 0, handled before the `berryStage--` in
  `SetBerryTreeGraphics`, which would underflow at `BERRY_STAGE_NO_BERRY`. Both
  `SetBerryTreeGraphics` and `MovementType_BerryTreeGrowth_Normal` make it
  visible; today both force it invisible.

With it `FALSE`, nothing changes from today except one fix:
`IsPlayerFacingEmptyBerryTreePatch` (`src/berry.c`) returns `FALSE`, so using a
berry from the BAG while facing a tree at `BERRY_STAGE_NO_BERRY` falls through to
the berry's own field use (the "can't use" message, or the party menu for a
Medicine berry such as Oran) and keeps the berry. Today `ItemUseOnFieldCB_Berry`
removes it and runs an empty script. Empty trees stay invisible and say "It's a BERRY tree! These BERRIES
aren't ripe yet."

The Wailmer Pail is unchanged in both cases: `TryToWaterBerryTree` still sets
the tree's `watered` bits, which `CalcBerryYield` counts, and
`BerryTree_EventScript_ItemUseWailmerPail` stays an empty script.

The scripts' `.if OW_BERRY_PLANTING` blocks are not assembled in the default
build, so the change is also built once with `OW_BERRY_PLANTING TRUE` before it
lands.

### Apricorn trees draw their Apricorn over the map tree

The 20 Johto Apricorn trees stand on HnS fruit-tree metatiles: 46 or 479 in
their primary tileset, 194 in Johto_NorthEast_Hns (Routes 44, 45, 46), and 655
in Azalea Town's secondary tileset. The ids only mean a tree in those tilesets.
All four carry the same crown tiles, so fruit drawn at one offset sits right on
all of them. The Apricorn trees' `map.json` entries do not change: they keep
`MOVEMENT_TYPE_NONE`.

`gObjectEventGraphicsInfo_ApricornTree` (`object_event_graphics_info.h`)
becomes a 16x32 object: `.size = 256`, `.width = 16`, `.height = 32`,
`gObjectEventBaseOam_16x32`, `sOamTables_16x32`, still `inanimate`, with
`.paletteTag = OBJ_EVENT_PAL_TAG_NPC_1_HNS`. Its picture table has seven 16x32
frames, one round Apricorn per colour, with the fruit inside x 4–12, y 13–19,
where HnS berry fruit sits on the crown; its anim table has seven one-frame
anims, one per colour. `apricorn_tree.png` is no longer drawn.

The behaviour is keyed on the graphics id, not on a movement type, so saves made
before this change need nothing: `MovementType_None` (today an empty callback
made by `movement_type_empty_callback`) becomes a function that calls
`UpdateApricornTreeSprite` for an object whose `graphicsId` is
`OBJ_EVENT_GFX_APRICORN_TREE`, and does nothing for any other object. It reads the tree's colour
(`gApricornTrees[id].apricornType`, `src/data/apricorns.h`, id from
`GetObjectEventApricornTreeId`) and, only when the colour differs from the
sprite's current anim, starts that colour's anim (`StartSpriteAnim`) and loads
its palette by tag through `UpdateSpritePalette`, as `SetBerryTreeGraphicsById`
does:

| Apricorn | Palette tag | Ramp |
| --- | --- | --- |
| `APRICORN_RED` | `OBJ_EVENT_PAL_TAG_NPC_1_HNS` (`npc_white_hns`) | indices 8–10, red |
| `APRICORN_PINK` | `OBJ_EVENT_PAL_TAG_NPC_2_HNS` (`npc_pink_hns`) | indices 5–7, pink |
| `APRICORN_BLUE` | `OBJ_EVENT_PAL_TAG_NPC_2_HNS` (`npc_pink_hns`) | indices 8–10, blue |
| `APRICORN_YELLOW` | `OBJ_EVENT_PAL_TAG_NPC_3_HNS` (`npc_blue_hns`) | indices 5–7, yellow |
| `APRICORN_GREEN` | `OBJ_EVENT_PAL_TAG_NPC_4_HNS` (`npc_green_hns`) | indices 8–10, green |
| `APRICORN_WHITE` | `OBJ_EVENT_PAL_TAG_NPC_1_HNS` (`npc_white_hns`) | indices 11–13 and 14, light grey to white |
| `APRICORN_BLACK` | `OBJ_EVENT_PAL_TAG_NPC_1_HNS` (`npc_white_hns`) | indices 13 and 15, dark grey to black |

It also makes the object and its sprite invisible while
`IsApricornTreePicked(id)`, visible otherwise, every frame, so a new Apricorn
appears as soon as `DailyResetApricornTrees` runs, on or off the map. A frozen
object skips its movement callback, so `ObjectEventInteractionPickApricornTree`
also hides the tree when it picks: the fruit is gone while the "picked"
messages show. An invisible object still blocks and can be talked to, so a
picked tree still says "There are no APRICORNS…".

## Tests and pins

- `e2e/src/journeys/wayfarer-hoenn-berry-trees.e2e.ts`: the Route 1 case
  expects the Emerald set (`onSoil > 0`, `onTile == 0`). Both symbols it reads
  stay global.
- A script test (`tools/johto_story/test_scripts.py`, next to
  `JohtoApricorns`): no berry tree id is used by more than one object across
  all `map.json` files.
- `tools/wayfarer_hoenn_content/classification.json`
  `expectedMapContentSha256`: repinned for the `data/scripts/berry_tree.inc`
  edit (the HnS `BerryTreeScript` is hashed as a script the Hoenn berry maps
  reach). The three `_hns` `map.json` id edits are not part of that hash
  (it covers Emerald maps only).
- New e2e checks: a Kanto tree tile holds its ground metatile after a warp, a
  camera transition and a save reload; the Route 1 and Route 6 spots show
  ground seen from Viridian City and Saffron City; an Apricorn tree draws its
  colour, hides once picked, and shows again after the daily reset while the
  player stays; a save made on an Apricorn route before this change shows the
  right fruit after Continue; with `OW_BERRY_PLANTING` off, using a berry on an
  empty Hoenn patch keeps the berry.
- Screenshots: every kind of Kanto spot after the swap (479, Celadon, Route 3,
  Route 4) and every kind of Apricorn tree (46, 479, 194, 655).

## Docs on landing

`.product/specs/hoenn-berry-trees.md` (which says other tiles draw HnS fruit)
and `.product/specs/johto-apricorns.md` (which describes the old Apricorn
object) are updated, and this PRD and spec move out of the roadmap.

## References

- [Hoenn berry trees](../../specs/hoenn-berry-trees.md)
- [Johto Apricorns](../../specs/johto-apricorns.md)
