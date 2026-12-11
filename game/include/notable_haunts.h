#ifndef GUARD_NOTABLE_HAUNTS_H
#define GUARD_NOTABLE_HAUNTS_H

// Notable haunts: the haunt catalog and the haunts' saved state.
// Spec: the notable-haunts roadmap spec ("Haunts", "Saved state", "Load validation", "Test hooks and budgets").
// The catalog is generated from tools/notable_haunts/catalog.json; nothing places a trainer at a haunt yet.

#include "global.h"
#include "constants/notable_haunts.h"

#if IS_WAYFARER

// A tile on one map: the standing tile, a buddy tile, a lost spot, or a warp a walk ends or gives up at.
struct NotableHauntTile
{
    u16 map;   // MAP_* (number | group << 8)
    u8 x;
    u8 y;
};

// One lost spot of a Lost something haunt: its tile and the hint that follows "around here,".
struct NotableHauntLostSpot
{
    struct NotableHauntTile tile;
    const u8 *hint;
};

// A walk's exit or wrong exit: the warp at the tile, or, with an edge, that whole edge of the map.
struct NotableHauntExit
{
    struct NotableHauntTile tile;   // x and y are 0 for an edge
    u8 edge;                        // HAUNT_EDGE_*
};

struct NotableHaunt
{
    const u8 *name;                             // {PLACE}, at most 20 characters
    const u16 *maps;                            // the quest maps, in the spec's order (stand.map is among them)
    const struct NotableHauntLostSpot *lostSpots;
    const struct NotableHauntExit *exit;        // Walk with me: the exit (NULL by sea: the ship's next port)
    const struct NotableHauntExit *wrongExits;  // Walk with me: every other way out of the quest maps
    const u8 *proposalLine;                     // NULL: the quest type's own line
    const u8 *doneLine;                         // NULL: none, or the quest type's own
    const u8 *lossLine;                         // NULL: NOT_READY
    u32 themeMask;                              // 1 << TYPE_*: zero to three types
    struct NotableHauntTile stand;
    struct NotableHauntTile buddy;              // map MAP_UNDEFINED: the haunt names no buddy tile
    u16 questArg;                               // Catch me one: SPECIES_*; Bring me: HAUNT_ITEM_KIND_*
    u16 activities;                             // HAUNT_ACTIVITY_* bits: one or two
    u8 number;                                  // catalog number, 1-127 (the saved slot's 7 bits)
    u8 region:3;                                // HAUNT_REGION_*
    u8 setting:1;                               // HAUNT_SETTING_*
    u8 bySea:1;                                 // Walk with me by sea
    u8 capacity:3;                              // 1 in v0
    u8 quest;                                   // HAUNT_QUEST_*
    u8 eliteTR;                                 // 0: always active; else the world progress it needs
    u8 hometown;                                // HAUNT_HOMETOWN_*
    u8 mapCount;
    u8 lostSpotCount;
    u8 wrongExitCount;
};

extern const struct NotableHaunt gNotableHaunts[NOTABLE_HAUNT_COUNT];

// The haunt with this catalog number, or NULL for 0 or a number the catalog doesn't hold.
const struct NotableHaunt *NotableHaunt_Get(u8 number);
// An elite haunt is active only while world progress is at least its gate.
bool8 NotableHaunt_IsActive(const struct NotableHaunt *haunt, u32 worldProgress);

// World progress as placement reads it: the player's TR, or the test hook's value when it is set.
u32 NotableHaunts_GetWorldProgress(void);

// New Game: every open slot free, every counter and bit clear, no parcel and no quest in progress.
void NotableHaunts_Reset(void);
// Load validation steps 1-3: clear the quest in progress, prune what the catalog and the registry no longer
// hold, then check. FALSE means an invalid save. Step 4 (recompute the placement) belongs to placement.
bool8 NotableHaunts_OnLoad(void);
// Load validation step 3 alone: the checks, without changing anything.
bool8 NotableHaunts_IsValid(void);

// Per-trainer state, by characterId (1-38). Out-of-range ids read 0 and are never written.
u8 NotableHaunts_GetRewardCounter(u8 characterId);
void NotableHaunts_SetRewardCounter(u8 characterId, u8 count);
u8 NotableHaunts_GetEggsGiven(u8 characterId);
void NotableHaunts_SetEggsGiven(u8 characterId, u8 count);
bool8 NotableHaunts_IsEggOutstanding(u8 characterId);
void NotableHaunts_SetEggOutstanding(u8 characterId, bool8 outstanding);
bool8 NotableHaunts_HandicapAttempted(u8 characterId);
bool8 NotableHaunts_HandicapBeaten(u8 characterId);
// Records the one handicap attempt (attempted, and beaten on a win). The bits never clear.
void NotableHaunts_RecordHandicap(u8 characterId, bool8 beaten);

#endif // IS_WAYFARER

#endif // GUARD_NOTABLE_HAUNTS_H
