#include "global.h"
#include "event_object_movement.h"
#include "notable_haunt_talk.h"
#include "wayfarer_world_data.h"
#include "notable_trainers.h"
#include "constants/notable_trainers.h"
#include "constants/event_objects.h"
#include "constants/map_groups.h"
#include "test/test.h"

#if IS_WAYFARER

#include "../src/data/map_group_count.h"

extern const struct MapHeader *const *const gMapGroups[];
extern const struct ObjectEventGraphicsInfo *const gObjectEventGraphicsInfoPointers[NUM_OBJ_EVENT_GFX];

// An object whose graphics kind has no graphics info never spawns: its sprite template comes from address 0 and the
// engine frees it. Wayfarer builds without IS_FRLG, so each FRLG kind its maps place needs its own row in the
// pointer table's IS_WAYFARER block. Blaine stood missing from the Cinnabar Gym that way, with his badge out of reach.
//
// Known gaps stay unspawned on purpose until their map is ready for them; each has its reason.
struct KnownGraphicsGap
{
    u16 map;
    u16 graphicsId;
};

static const struct KnownGraphicsGap sKnownGaps[] =
{
    // Mt Ember's Strength boulders gate the Summit Path, Moltres's summit and the Ruby Path's descent, which are
    // open today with no boulder there; they wait until each push route is checked in the game.
    {MAP_MT_EMBER_EXTERIOR, OBJ_EVENT_GFX_PUSHABLE_BOULDER_FRLG},
    {MAP_MT_EMBER_RUBY_PATH_B2F, OBJ_EVENT_GFX_PUSHABLE_BOULDER_FRLG},
    {MAP_MT_EMBER_RUBY_PATH_B3F, OBJ_EVENT_GFX_PUSHABLE_BOULDER_FRLG},
    {MAP_MT_EMBER_SUMMIT, OBJ_EVENT_GFX_PUSHABLE_BOULDER_FRLG},
};

static bool32 IsKnownGap(u16 map, u16 graphicsId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sKnownGaps); i++)
    {
        if (sKnownGaps[i].map == map && sKnownGaps[i].graphicsId == graphicsId)
            return TRUE;
    }
    return FALSE;
}

// Whether the map places an object of that graphics kind.
static bool32 MapPlaces(u16 map, u16 graphicsId)
{
    const struct MapHeader *header = gMapGroups[map >> 8][map & 0xFF];
    u32 i;

    if (header == NULL || header->events == NULL)
        return FALSE;
    for (i = 0; i < header->events->objectEventCount; i++)
    {
        if (header->events->objectEvents[i].graphicsId == graphicsId)
            return TRUE;
    }
    return FALSE;
}

TEST("Every object a Wayfarer map places has graphics info, but for the known gaps")
{
    u32 group, num, i, missing = 0;

    for (group = 0; group < MAP_GROUPS_COUNT; group++)
    {
        for (num = 0; num < MAP_GROUP_COUNT[group]; num++)
        {
            const struct MapHeader *header = gMapGroups[group][num];
            u16 map = num | (group << 8);

            // Wayfarer's map groups keep empty slots for maps it leaves out.
            if (header == NULL || header->events == NULL)
                continue;
            for (i = 0; i < header->events->objectEventCount; i++)
            {
                u16 graphicsId = header->events->objectEvents[i].graphicsId;

                // Graphics vars and Pokémon resolve at runtime.
                if (graphicsId >= NUM_OBJ_EVENT_GFX)
                    continue;
                if (gObjectEventGraphicsInfoPointers[graphicsId] == NULL && !IsKnownGap(map, graphicsId))
                {
                    DebugPrintf("Map %d.%d object %d: graphics %d has no info", group, num, i + 1, graphicsId);
                    missing++;
                }
            }
        }
    }
    EXPECT_EQ(missing, 0);
}

TEST("A known graphics gap is still a gap on a map that places it")
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sKnownGaps); i++)
    {
        EXPECT(MapPlaces(sKnownGaps[i].map, sKnownGaps[i].graphicsId));
        EXPECT(gObjectEventGraphicsInfoPointers[sKnownGaps[i].graphicsId] == NULL);
    }
}

// Graphics Wayfarer code picks at runtime, outside any map's objects: the ship each berth shows
// (wayfarer_ferry.c) and every Trainer Tower trainer (trainer_tower.c's singles and doubles tables).
static const u16 sRuntimeGraphics[] =
{
    OBJ_EVENT_GFX_SS_AQUA_HNS,
    OBJ_EVENT_GFX_SS_ANNE,
    OBJ_EVENT_GFX_SS_TIDAL,
    OBJ_EVENT_GFX_BALDING_MAN,
    OBJ_EVENT_GFX_BATTLE_GIRL,
    OBJ_EVENT_GFX_BEAUTY_FRLG,
    OBJ_EVENT_GFX_BIKER,
    OBJ_EVENT_GFX_BLACKBELT,
    OBJ_EVENT_GFX_BOY,
    OBJ_EVENT_GFX_BUG_CATCHER_FRLG,
    OBJ_EVENT_GFX_CAMPER_FRLG,
    OBJ_EVENT_GFX_COOLTRAINER_F,
    OBJ_EVENT_GFX_COOLTRAINER_M,
    OBJ_EVENT_GFX_FAT_MAN_FRLG,
    OBJ_EVENT_GFX_FISHER,
    OBJ_EVENT_GFX_GENTLEMAN,
    OBJ_EVENT_GFX_HIKER_FRLG,
    OBJ_EVENT_GFX_LASS_FRLG,
    OBJ_EVENT_GFX_LITTLE_BOY_FRLG,
    OBJ_EVENT_GFX_LITTLE_GIRL_FRLG,
    OBJ_EVENT_GFX_MAN,
    OBJ_EVENT_GFX_OLD_MAN_1,
    OBJ_EVENT_GFX_OLD_WOMAN_FRLG,
    OBJ_EVENT_GFX_PICNICKER_FRLG,
    OBJ_EVENT_GFX_ROCKER,
    OBJ_EVENT_GFX_SAILOR_FRLG,
    OBJ_EVENT_GFX_SCIENTIST,
    OBJ_EVENT_GFX_SUPER_NERD,
    OBJ_EVENT_GFX_SWIMMER_F_LAND,
    OBJ_EVENT_GFX_SWIMMER_M_LAND,
    OBJ_EVENT_GFX_TUBER_F_FRLG,
    OBJ_EVENT_GFX_TUBER_M_LAND,
    OBJ_EVENT_GFX_WOMAN_1_FRLG,
    OBJ_EVENT_GFX_WOMAN_2_FRLG,
    OBJ_EVENT_GFX_WOMAN_3_FRLG,
    OBJ_EVENT_GFX_YOUNGSTER_FRLG,
};

TEST("Every graphics kind Wayfarer code picks at runtime has graphics info")
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sRuntimeGraphics); i++)
        EXPECT(gObjectEventGraphicsInfoPointers[sRuntimeGraphics[i]] != NULL);
    // Walkers, and the trainers haunts place (a walker's sprite, or a face-only trainer's league object).
    for (i = 0; i < WORLD_SIM_TRAINER_COUNT; i++)
        EXPECT(gObjectEventGraphicsInfoPointers[gWayfarerWorldTrainers[i].graphicsId] != NULL);
    for (i = NOTABLE_TRAINER_BROCK; i <= NOTABLE_TRAINER_COUNT; i++)
        EXPECT(gObjectEventGraphicsInfoPointers[NotableHaunt_TrainerGraphics(i)] != NULL);
}

TEST("Blaine has graphics info, so he stands in the Cinnabar Gym")
{
    EXPECT(gObjectEventGraphicsInfoPointers[OBJ_EVENT_GFX_BLAINE] != NULL);
    EXPECT(MapPlaces(MAP_CINNABAR_ISLAND_GYM, OBJ_EVENT_GFX_BLAINE));
}

#endif // IS_WAYFARER
