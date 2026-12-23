#ifndef GUARD_WAYFARER_TV_WORLD_LEGENDARIES_H
#define GUARD_WAYFARER_TV_WORLD_LEGENDARIES_H

// TV world news: the live static legendary encounters a "strange cry" rumour can point at, and the ways in
// shared with trainer sightings. Spec: .product/specs/tv-world-news.md#legendary-stirrings.

#include "gba/types.h"

// What any way to a place needs, not counting Fly: field moves, and at most one story gate. Where the way
// is unclear it asks for more, so a doubtful story is left out rather than untrue.
#define WAY_SURF        (1 << 0)
#define WAY_STRENGTH    (1 << 1)
#define WAY_WATERFALL   (1 << 2)
#define WAY_WHIRLPOOL   (1 << 3)
#define WAY_DIVE        (1 << 4)    // Dive's own rule is checked on the place's map
#define WAY_ROCK_SMASH  (1 << 5)

enum TvGate
{
    TV_GATE_NONE,
    TV_GATE_CERULEAN_CAVE,  // the guard has left the cave door (Masters clear)
    TV_GATE_JOHTO_SAFARI,   // the player has met Baoba at the gate
    TV_GATE_FRONTIER,       // Scott's invitation, which opens the charter
    TV_GATE_MT_SILVER,      // Oak has sent the Reception Gate's Mt. Silver guard away
    TV_GATE_INDIGO,         // the Reception Gate's north door: the Kanto guard gone (the Snorlax), or Surf from Johto
};

struct TvWayIn
{
    u8 moves;   // WAY_*
    u8 gate;    // enum TvGate
};

struct TvLegendaryStirring
{
    u8 region;                  // WILD_SWARM_REGION_*, written here rather than worked out from the map
    u8 mapGroup;                // the place reported
    u8 mapNum;
    struct TvWayIn wayIn;
    u16 restFlag;               // FLAG_REST_*
    bool8 (*isAvailable)(void); // everything it waits for is done
    bool8 (*isSettled)(void);   // caught, defeated or resolved for good; NULL when isAvailable covers it
};

extern const struct TvLegendaryStirring gTvLegendaryStirrings[];
extern const u8 gTvLegendaryStirringCount;

#endif // GUARD_WAYFARER_TV_WORLD_LEGENDARIES_H
