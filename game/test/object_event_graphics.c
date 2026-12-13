#include "global.h"
#include "event_object_movement.h"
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
    // The Center's upper-floor attendants: their "unavailable" stubs (wayfarer_cinnabar_full_scripts.inc) end
    // without releasing the player, so talking to one would lock the field.
    {MAP_CINNABAR_ISLAND_POKEMON_CENTER_2F, OBJ_EVENT_GFX_CABLE_CLUB_RECEPTIONIST},
    {MAP_CINNABAR_ISLAND_POKEMON_CENTER_2F, OBJ_EVENT_GFX_MG_DELIVERYMAN},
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

    if (header->events == NULL)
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

            if (header->events == NULL)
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

TEST("Blaine has graphics info, so he stands in the Cinnabar Gym")
{
    EXPECT(gObjectEventGraphicsInfoPointers[OBJ_EVENT_GFX_BLAINE] != NULL);
    EXPECT(MapPlaces(MAP_CINNABAR_ISLAND_GYM, OBJ_EVENT_GFX_BLAINE));
}

#endif // IS_WAYFARER
