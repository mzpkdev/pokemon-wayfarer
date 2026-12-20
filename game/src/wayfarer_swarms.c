// Daily swarms (Wayfarer only). Spec: .product/specs/daily-swarms.md.

#include "global.h"
#include "wayfarer_swarms.h"

#if IS_WAYFARER
#include "event_data.h"
#include "overworld.h"
#include "region_map.h"
#include "regions.h"
#include "string_util.h"
#include "wayfarer_daily_slots.h"
#include "wayfarer_persistence.h"
#include "wild_encounter.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "data/wild_swarms.h"

static const u8 sRegionNameKanto[] = _("KANTO");
static const u8 sRegionNameJohto[] = _("JOHTO");
static const u8 sRegionNameHoenn[] = _("HOENN");
static const u8 sRegionNameSevii[] = _("the SEVII ISLANDS");
static const u8 sRegionNameAlola[] = _("ALOLA");
static const u8 sRegionNameSinjoh[] = _("SINJOH");

static const u8 *const sWildSwarmRegionNames[WILD_SWARM_REGION_COUNT] =
{
    [WILD_SWARM_REGION_KANTO]  = sRegionNameKanto,
    [WILD_SWARM_REGION_JOHTO]  = sRegionNameJohto,
    [WILD_SWARM_REGION_HOENN]  = sRegionNameHoenn,
    [WILD_SWARM_REGION_SEVII]  = sRegionNameSevii,
    [WILD_SWARM_REGION_ALOLA]  = sRegionNameAlola,
    [WILD_SWARM_REGION_SINJOH] = sRegionNameSinjoh,
};

const u8 *WildSwarms_GetRegionName(enum WildSwarmRegion region)
{
    return sWildSwarmRegionNames[region];
}

const struct WildSwarmList *WildSwarms_GetList(enum WildSwarmRegion region)
{
    return &sWildSwarmLists[region];
}

// Hoenn's map headers keep Emerald's section ids, which mean other places in the HNS
// tables, so Hoenn is told by the map's source and Sevii by its own section lists.
enum WildSwarmRegion WildSwarms_RegionOfMap(u8 mapGroup, u8 mapNum)
{
    u32 mapSec;

    if (WayfarerIsMapHoennSource(mapGroup, mapNum))
        return WILD_SWARM_REGION_HOENN;
    mapSec = Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->regionMapSectionId;
    if (GetKantoSubregion(mapSec) != KANTO_SUBREGION_KANTO)
        return WILD_SWARM_REGION_SEVII;
    switch (GetRegionForSectionId(mapSec))
    {
    case REGION_KANTO:
        return WILD_SWARM_REGION_KANTO;
    case REGION_JOHTO:
        return WILD_SWARM_REGION_JOHTO;
    case REGION_ALOLA:
        return WILD_SWARM_REGION_ALOLA;
    case REGION_HISUI:
        return WILD_SWARM_REGION_SINJOH;
    default:
        return WILD_SWARM_REGION_COUNT;
    }
}

const struct WildSwarm *WildSwarms_GetToday(enum WildSwarmRegion region)
{
    const struct WildSwarmList *list;

    if (region >= WILD_SWARM_REGION_COUNT
     || DailySlots_Roll(DAILY_ROLL_SWARM, region, 0) % 100 >= WILD_SWARM_REGION_CHANCE)
        return NULL;
    list = &sWildSwarmLists[region];
    return &list->swarms[DailySlots_Roll(DAILY_ROLL_SWARM_PICK, region, 0) % list->count];
}

const struct WildSwarm *WildSwarms_OnMap(u8 mapGroup, u8 mapNum)
{
    const struct WildSwarm *swarm = WildSwarms_GetToday(WildSwarms_RegionOfMap(mapGroup, mapNum));

    if (swarm != NULL && swarm->mapGroup == mapGroup && swarm->mapNum == mapNum)
        return swarm;
    return NULL;
}

// Report 0 is the player's own region; the others follow in table order.
enum WildSwarmRegion WildSwarms_RegionOfReport(u32 report)
{
    u32 home = WildSwarms_RegionOfMap(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);

    if (home >= WILD_SWARM_REGION_COUNT)
        return report;
    if (report == 0)
        return home;
    return report <= home ? report - 1 : report;
}

bool8 WildSwarms_BufferNextReport(void)
{
    while (gSpecialVar_0x8004 < WILD_SWARM_REGION_COUNT)
    {
        enum WildSwarmRegion region = WildSwarms_RegionOfReport(gSpecialVar_0x8004++);
        const struct WildSwarm *swarm = WildSwarms_GetToday(region);

        if (swarm == NULL)
            continue;
        WayfarerGetPlaceNameOfMap(gStringVar1, swarm->mapGroup, swarm->mapNum);
        StringCopy(gStringVar2, GetSpeciesName(GetWildSwarmLikelySpecies(swarm)));
        StringCopy(gStringVar3, WildSwarms_GetRegionName(region));
        return TRUE;
    }
    return FALSE;
}
#endif // IS_WAYFARER
