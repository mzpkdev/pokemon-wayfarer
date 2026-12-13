#include "global.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "overworld.h"
#include "test/test.h"
#include "constants/map_groups.h"
#include "constants/metatile_behaviors.h"
#include "constants/metatile_behaviors_frlg.h"

TEST("FRLG behavior attributes normalize values whose engine meanings differ")
{
    EXPECT_EQ(ExtractMetatileAttribute(MB_FRLG_FAST_WATER, METATILE_ATTRIBUTE_BEHAVIOR, LAYOUT_VERSION_FRLG), MB_FAST_WATER);
    EXPECT_EQ(ExtractMetatileAttribute(MB_FRLG_REGULAR_WARP, METATILE_ATTRIBUTE_BEHAVIOR, LAYOUT_VERSION_FRLG), MB_NON_ANIMATED_DOOR);
    EXPECT_EQ(ExtractMetatileAttribute(MB_FRLG_FALL_WARP, METATILE_ATTRIBUTE_BEHAVIOR, LAYOUT_VERSION_FRLG), MB_MT_PYRE_HOLE);
    EXPECT_EQ(ExtractMetatileAttribute(MB_FRLG_UP_RIGHT_STAIR_WARP, METATILE_ATTRIBUTE_BEHAVIOR, LAYOUT_VERSION_FRLG), MB_UP_RIGHT_STAIR_WARP);
    EXPECT_EQ(ExtractMetatileAttribute(MB_FRLG_CABINET, METATILE_ATTRIBUTE_BEHAVIOR, LAYOUT_VERSION_FRLG), MB_CABINET);
}

TEST("FRLG normalization leaves non-behavior attributes and HNS behavior IDs unchanged")
{
    u32 attributes = MB_FRLG_FAST_WATER | (METATILE_LAYER_TYPE_SPLIT << METATILE_ATTR_LAYER_SHIFT_FRLG);

    EXPECT_EQ(ExtractMetatileAttribute(attributes, METATILE_ATTRIBUTE_LAYER_TYPE, LAYOUT_VERSION_FRLG), METATILE_LAYER_TYPE_SPLIT);
    EXPECT_EQ(ExtractMetatileAttribute(MB_SEAWEED, METATILE_ATTRIBUTE_BEHAVIOR, LAYOUT_VERSION_HNS), MB_SEAWEED);
}

#if IS_WAYFARER
TEST("Mt. Ember patrols turn before a ledge would take them outside their movement range")
{
    struct MapHeader previousHeader = gMapHeader;
    struct ObjectEvent patrol = {
        .initialCoords = {22 + MAP_OFFSET, 35 + MAP_OFFSET},
        .currentCoords = {27 + MAP_OFFSET, 38 + MAP_OFFSET},
        .range = {.rangeX = 5, .rangeY = 3},
    };

    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_MT_EMBER_EXTERIOR), MAP_NUM(MAP_MT_EMBER_EXTERIOR));
    EXPECT_EQ(Test_InitMapLayoutData(&gMapHeader), MAP_LAYOUT_LOAD_OK);

    // Jocelyn's eastern limit is x=27. The ledge is at 28 and lands at 29.
    EXPECT_EQ(Test_GetCollisionInDirection(&patrol, DIR_EAST), COLLISION_OUTSIDE_RANGE);
    patrol.range.rangeX = 6;
    EXPECT_EQ(Test_GetCollisionInDirection(&patrol, DIR_EAST), COLLISION_OUTSIDE_RANGE);
    patrol.range.rangeX = 7;
    EXPECT_EQ(Test_GetCollisionInDirection(&patrol, DIR_EAST), COLLISION_LEDGE_JUMP);
    patrol.range.rangeX = 0;
    EXPECT_EQ(Test_GetCollisionInDirection(&patrol, DIR_EAST), COLLISION_LEDGE_JUMP);
    gMapHeader = previousHeader;
}
#endif
