// News events (Wayfarer only). Spec: .product/specs/daily-swarms.md#news-events.

#include "global.h"
#include "wayfarer_news_events.h"

#if IS_WAYFARER
#include "event_data.h"
#include "string_util.h"
#include "tv.h"
#include "wayfarer_daily_slots.h"
#include "constants/tv.h"

struct NewsEventList
{
    const u8 *kinds;
    u8 count;
};

static const u8 sHoennEvents[] = { POKENEWS_SLATEPORT, POKENEWS_GAME_CORNER, POKENEWS_LILYCOVE, POKENEWS_BLENDMASTER };

// A region with no list has no events yet.
static const struct NewsEventList sNewsEventLists[WILD_SWARM_REGION_COUNT] =
{
    [WILD_SWARM_REGION_HOENN] = { sHoennEvents, ARRAY_COUNT(sHoennEvents) },
};

u8 NewsEvents_GetKind(enum WildSwarmRegion region, u32 daysAhead)
{
    const struct NewsEventList *list;

    if (region >= WILD_SWARM_REGION_COUNT)
        return POKENEWS_NONE;
    list = &sNewsEventLists[region];
    if (list->count == 0 || DailySlots_RollAhead(daysAhead, DAILY_ROLL_NEWS_EVENT, region, 0) % 100 >= NEWS_EVENT_REGION_CHANCE)
        return POKENEWS_NONE;
    return list->kinds[DailySlots_RollAhead(daysAhead, DAILY_ROLL_NEWS_EVENT_PICK, region, 0) % list->count];
}

bool8 NewsEvents_IsOnToday(u8 newsKind)
{
    u32 region;

    if (newsKind == POKENEWS_NONE)
        return FALSE;
    for (region = 0; region < WILD_SWARM_REGION_COUNT; region++)
    {
        if (NewsEvents_GetKind(region, 0) == newsKind)
            return TRUE;
    }
    return FALSE;
}

// One report a region: today's event, or else the soonest one.
bool8 NewsEvents_BufferNextReport(void)
{
    while (gSpecialVar_0x8004 < WILD_SWARM_REGION_COUNT)
    {
        enum WildSwarmRegion region = WildSwarms_RegionOfReport(gSpecialVar_0x8004++);
        u32 daysAhead;

        for (daysAhead = 0; daysAhead <= NEWS_EVENT_NOTICE_DAYS; daysAhead++)
        {
            u32 kind = NewsEvents_GetKind(region, daysAhead);

            if (kind == POKENEWS_NONE)
                continue;
            gSpecialVar_0x8005 = kind;
            gSpecialVar_0x8006 = daysAhead;
            StringCopy(gStringVar3, WildSwarms_GetRegionName(region));
            return TRUE;
        }
    }
    return FALSE;
}

void NewsEvents_ShowReport(void)
{
    ShowPokeNewsMessage(gSpecialVar_0x8005, gSpecialVar_0x8006);
}
#endif // IS_WAYFARER
