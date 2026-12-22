#ifndef GUARD_WAYFARER_SWARMS_H
#define GUARD_WAYFARER_SWARMS_H

// Daily swarms (Wayfarer only): each in-game day about half the regions have one
// route where a species that doesn't live there fills half the grass encounters.
// Nothing is saved: a day's swarms are a pure function of the save and the day,
// like the daily world slots. Spec: .product/specs/daily-swarms.md.

#include "gba/types.h"

enum WildSwarmRegion
{
    WILD_SWARM_REGION_KANTO,
    WILD_SWARM_REGION_JOHTO,
    WILD_SWARM_REGION_HOENN,
    WILD_SWARM_REGION_SEVII,
    WILD_SWARM_REGION_ALOLA,
    WILD_SWARM_REGION_SINJOH,
    WILD_SWARM_REGION_COUNT,
};

#define WILD_SWARM_REGION_CHANCE    50  // percent of days a region has a swarm
#define WILD_SWARM_ENCOUNTER_CHANCE 50  // percent of the grass encounters there that are the swarm

struct WildSwarm
{
    u8 mapGroup;
    u8 mapNum;
    u16 species;    // the line's stage cap, like a wild encounter slot
};

struct WildSwarmList
{
    const struct WildSwarm *swarms;
    u8 count;
};

const struct WildSwarmList *WildSwarms_GetList(enum WildSwarmRegion region);
// The region of a map; WILD_SWARM_REGION_COUNT for a map in none of them.
enum WildSwarmRegion WildSwarms_RegionOfMap(u8 mapGroup, u8 mapNum);
// The region of the map the player is in, the only one whose news its TVs show.
enum WildSwarmRegion WildSwarms_PlayerRegion(void);
const u8 *WildSwarms_GetRegionName(enum WildSwarmRegion region);
// Today's swarm of a region, or NULL.
const struct WildSwarm *WildSwarms_GetToday(enum WildSwarmRegion region);
// Today's swarm on a map, or NULL.
const struct WildSwarm *WildSwarms_OnMap(u8 mapGroup, u8 mapNum);

// Scripts (data/scripts/tv.inc).
// Buffers today's swarm in the player's region: the place in STR_VAR_1 and the species in
// STR_VAR_2. FALSE when the region has none today.
bool8 WildSwarms_BufferReport(void);

#endif // GUARD_WAYFARER_SWARMS_H
