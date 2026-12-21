#ifndef GUARD_WAYFARER_NEWS_EVENTS_H
#define GUARD_WAYFARER_NEWS_EVENTS_H

// News events (Wayfarer only): sales and service days that televisions announce. Like
// swarms, a region's event is a pure function of the save and the day: it's on all day
// whether or not anyone watched, and nothing is saved.
// Spec: .product/specs/news-events.md.

#include "gba/types.h"
#include "wayfarer_swarms.h"

#define NEWS_EVENT_REGION_CHANCE    20  // percent of days a region with events has one
#define NEWS_EVENT_NOTICE_DAYS      2   // how many days ahead the news announces it

// The region's event (POKENEWS_*) that many days from today, or POKENEWS_NONE.
u8 NewsEvents_GetKind(enum WildSwarmRegion region, u32 daysAhead);
bool8 NewsEvents_IsOnToday(u8 newsKind);

// Scripts (data/scripts/tv.inc).
// Buffers the player's region's event, today's or else the soonest within NEWS_EVENT_NOTICE_DAYS,
// for NewsEvents_ShowReport. FALSE when it has none.
bool8 NewsEvents_BufferReport(void);
void NewsEvents_ShowReport(void);

#endif // GUARD_WAYFARER_NEWS_EVENTS_H
