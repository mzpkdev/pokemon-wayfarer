#include "global.h"
#include "fieldmap.h"
#include "overworld.h"
#include "wayfarer_berry_ground.h"
#include "constants/map_groups.h"

// Kanto's berry trees stood on Heart & Soul fruit trees drawn into the map. Berry trees now draw
// Emerald's whole plants, so each of those map trees becomes the ground around it when the map's
// tiles load. Map files are not edited. See .product/specs/regional-tree-looks.md.

#if IS_WAYFARER

#define METATILE_KANTO_FRUIT_TREE_PATCH 479 // In a light ground patch
#define METATILE_KANTO_FRUIT_TREE       46  // On ordinary ground
#define METATILE_KANTO_PATCH_GROUND     198

struct BerryGroundSpot
{
    u16 map; // MAP_GROUP << 8 | MAP_NUM
    u8 x, y;
    u16 tree;
    u16 ground;
    bool8 impassable; // Set the collision bits rather than keep the tile's own.
};

static const struct BerryGroundSpot sBerryGroundSpots[] =
{
    { MAP_ROUTE1_HNS,        15,  3, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_PEWTER_CITY_HNS,   37,  5, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_ROUTE6_HNS,        32,  6, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_ROUTE7_HNS,        16, 17, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_ROUTE8_HNS,        56, 13, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_ROUTE11_HNS,       57, 12, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_ROUTE13_HNS,        9, 21, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_ROUTE16_HNS,       35, 26, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_ROUTE24_HNS,        8, 12, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_ROUTE25_HNS,       61, 12, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_FUCHSIA_CITY_HNS,   6, 14, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_FUCHSIA_CITY_HNS,  18, 20, METATILE_KANTO_FRUIT_TREE_PATCH, METATILE_KANTO_PATCH_GROUND, FALSE },
    { MAP_CELADON_CITY_HNS,  55, 30, METATILE_KANTO_FRUIT_TREE,       8,                           FALSE },
    // Tall grass all around; impassable so DexNav never hides a Pokémon under the plant.
    { MAP_ROUTE3_HNS,        75, 14, METATILE_KANTO_FRUIT_TREE,       13,                          TRUE },
    { MAP_ROUTE4_HNS,        48,  3, METATILE_KANTO_FRUIT_TREE,       17,                          FALSE },
};

// Buffer coordinates are the map's own plus MAP_OFFSET.
static void SwapSpotAt(const struct BerryGroundSpot *spot, s32 x, s32 y)
{
    u16 collision;

    if (x < 0 || y < 0 || x >= gBackupMapLayout.width || y >= gBackupMapLayout.height)
        return;
    if (gBackupMapLayout.map[x + y * gBackupMapLayout.width] == MAPGRID_UNDEFINED)
        return;
    if (MapGridGetMetatileIdAt(x, y) != spot->tree)
        return;
    collision = spot->impassable ? MAPGRID_COLLISION_MASK : PACK_COLLISION(MapGridGetCollisionAt(x, y));
    MapGridSetMetatileIdAt(x, y, spot->ground | collision);
}

// Where a connected map's tile lands in the buffer, mirroring how fieldmap.c copies a connection
// strip (MAP_OFFSET rows or columns past the edge).
static bool8 ConnectedToBuffer(const struct MapConnection *connection, const struct MapLayout *connected, s32 *x, s32 *y)
{
    const struct MapLayout *current = gMapHeader.mapLayout;

    switch (connection->direction)
    {
    case CONNECTION_NORTH:
        *x += connection->offset + MAP_OFFSET;
        *y += MAP_OFFSET - connected->height;
        return *y >= 0 && *y < MAP_OFFSET;
    case CONNECTION_SOUTH:
        *x += connection->offset + MAP_OFFSET;
        *y += current->height + MAP_OFFSET;
        return *y < current->height + MAP_OFFSET * 2;
    case CONNECTION_WEST:
        *x += MAP_OFFSET - connected->width;
        *y += connection->offset + MAP_OFFSET;
        return *x >= 0 && *x < MAP_OFFSET;
    case CONNECTION_EAST:
        *x += current->width + MAP_OFFSET;
        *y += connection->offset + MAP_OFFSET;
        return *x <= current->width + MAP_OFFSET * 2;
    default:
        return FALSE;
    }
}

void BerryGround_OnMapLoad(void)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i;
    s32 c;

    for (i = 0; i < ARRAY_COUNT(sBerryGroundSpots); i++)
    {
        const struct BerryGroundSpot *spot = &sBerryGroundSpots[i];

        if (spot->map == map)
        {
            SwapSpotAt(spot, spot->x + MAP_OFFSET, spot->y + MAP_OFFSET);
            continue;
        }
        if (gMapHeader.connections == NULL)
            continue;
        for (c = 0; c < gMapHeader.connections->count; c++)
        {
            const struct MapConnection *connection = &gMapHeader.connections->connections[c];
            const struct MapHeader *connectedHeader;
            s32 x = spot->x, y = spot->y;

            if (((connection->mapGroup << 8) | connection->mapNum) != spot->map)
                continue;
            connectedHeader = Overworld_GetMapHeaderByGroupAndId(connection->mapGroup, connection->mapNum);
            if (connectedHeader == NULL || connectedHeader->mapLayout == NULL)
                continue;
            if (ConnectedToBuffer(connection, connectedHeader->mapLayout, &x, &y))
                SwapSpotAt(spot, x, y);
        }
    }
}

#else

void BerryGround_OnMapLoad(void)
{
}

#endif // IS_WAYFARER
