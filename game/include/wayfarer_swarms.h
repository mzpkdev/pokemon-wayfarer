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
// The news goes through the regions in this order: the player's own first, then the rest. Report 0 to WILD_SWARM_REGION_COUNT - 1.
enum WildSwarmRegion WildSwarms_RegionOfReport(u32 report);
const u8 *WildSwarms_GetRegionName(enum WildSwarmRegion region);
// Today's swarm of a region, or NULL.
const struct WildSwarm *WildSwarms_GetToday(enum WildSwarmRegion region);
// Today's swarm on a map, or NULL.
const struct WildSwarm *WildSwarms_OnMap(u8 mapGroup, u8 mapNum);

// Scripts (data/scripts/tv.inc).
// Starting at report VAR_0x8004, buffers today's next swarm (the player's region first):
// the place in STR_VAR_1, the species in STR_VAR_2 and the region in STR_VAR_3. Moves
// VAR_0x8004 past it and returns TRUE, or FALSE when no report is left.
bool8 WildSwarms_BufferNextReport(void);

#endif // GUARD_WAYFARER_SWARMS_H
