# Hoenn berry trees

PRD: [Hoenn berry trees](../prds/hoenn-berry-trees.md)
Implemented: Yes

## Scope

Which picture set a berry tree object draws. Berry growth, yields, scripts and
maps are out of scope.

## Behavior

`SetBerryTreeGraphicsById` (`src/event_object_movement.c`) picks a picture set
per tree when it draws it:

- On a tile whose behavior is `MB_BERRY_TREE_SOIL`
  (`MetatileBehavior_IsBerryTreeSoil`), it draws Emerald's plant pictures:
  `gBerryTreeSoilPicTablePointers` and `gBerryTreeSoilPaletteSlotTablePointers`
  (`src/data/object_events/berry_tree_graphics_tables.h`). Their frames come from
  `graphics/object_events/pics/berry_trees/*.png` as `gObjectEventPic_*Soil`
  (`src/data/object_events/object_event_graphics.h`), and their palettes are
  Emerald's NPC palettes (`OBJ_EVENT_PAL_TAG_NPC_1`–`4`).
- On any other tile, it draws HnS's fruit pictures
  (`gBerryTreePicTablePointers`, `*_hns.png`) with HnS's NPC palettes, as before.

Every Hoenn berry tree stands on soft soil; no Kanto tree does. Berries that
Emerald has no plant for use the same stand-in plant in both sets.

## References

- `e2e/src/journeys/wayfarer-hoenn-berry-trees.e2e.ts`
