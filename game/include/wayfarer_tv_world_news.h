#ifndef GUARD_WAYFARER_TV_WORLD_NEWS_H
#define GUARD_WAYFARER_TV_WORLD_NEWS_H

// TV world news (Wayfarer only): one story per broadcast after the news, about what is true in
// the TV's region now, or the player's own newest badge or League win, which airs everywhere.
// Spec: .product/specs/tv-world-news.md.

#include "gba/types.h"
#include "constants/tv.h"

#define TV_RISING_TRAINER_DAYS  2       // days, counting the deed's own, that every TV leads with it
#define TV_RECORD_SEEDED        0xA5    // the snapshot below has been taken

#define TV_DEED_NONE    0
#define TV_DEED_BADGE   1
#define TV_DEED_LEAGUE  2

// The player's newest deed and the snapshot it is found against (PokemonStorage).
struct TvWorldNewsRecord
{
    u8 badges[3];       // last seen badge bits: Kanto, Johto, Hoenn
    u8 stages;          // last seen cleared League stages, 1 << CIRCUIT_STAGE_*
    u8 deedKind;        // TV_DEED_*
    u8 deedRegion;      // a badge's region: 0 Kanto, 1 Johto, 2 Hoenn
    u8 deedDetail;      // the badge index, or the CIRCUIT_STAGE_*
    u8 seeded;          // TV_RECORD_SEEDED once the snapshot has been taken
    u16 deedDay;        // low 16 bits of the day it was recorded
    u8 padding[2];
};

void TvWorldNews_InitNewGame(void);
// Map load, after the daily state: records a new badge or League win.
void TvWorldNews_OnMapLoad(void);

// Scripts (data/scripts/tv.inc): buffers the story for the TV's region and returns its TV_STORY_*.
u16 TvWorldNews_BufferStory(void);

// The kinds a region's day draws between (the rising trainer story comes before them).
enum TvStoryKind
{
    TV_KIND_SIGHTING,   // subject: a haunt's catalog number
    TV_KIND_STIRRING,   // subject: an index in gTvLegendaryStirrings
    TV_KIND_HARBOR,     // subject: port * 2, plus 1 for the night sailing
    TV_KIND_COUNT,
};

#define TV_NO_SUBJECT 0xFFFF

// The story (TV_STORY_*) a region would air now, without buffering.
u8 TvWorldNews_GetStory(u8 region);
// The subject of a kind a region would air if that kind won, or TV_NO_SUBJECT.
u16 TvWorldNews_PickSubject(u8 kind, u8 region);

#endif // GUARD_WAYFARER_TV_WORLD_NEWS_H
