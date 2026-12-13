#ifndef GUARD_NOTABLE_HAUNTS_H
#define GUARD_NOTABLE_HAUNTS_H

// Notable haunts: the haunt catalog and the haunts' saved state.
// Spec: the notable-haunts spec ("Haunts", "Saved state", "Load validation", "Test hooks and budgets").
// The catalog is generated from tools/notable_haunts/catalog.json. Placement decides who holds which haunt; the
// map objects and the talk flow read it through the placement API below.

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
    u32 nextDoor;                               // 1 << HAUNT_HOMETOWN_*: the Gym towns it is next door to
    u8 mapCount;
    u8 lostSpotCount;
    u8 wrongExitCount;
};

// A Gym's badge: REGION_* and its index there.
struct NotableHauntBadge
{
    u8 region;
    u8 index;
};

// A Gym's own leader objects: the Gym's map (MAP_*) and their local ids, 0 past the last (twins have two); then
// the leader's own object on their home map (MAP_*, local id), 0 for none.
struct NotableHauntGymObject
{
    u16 map;
    u8 localIds[2];
    u16 townMap;
    u8 townLocalId;
};

extern const struct NotableHaunt gNotableHaunts[NOTABLE_HAUNT_COUNT];

#if TESTING || defined(E2E_TESTING)
// A test's stand-in quest: while gNotableHauntsDebugQuest is a HAUNT_QUEST_*, NotableHaunt_Get gives haunt
// gNotableHauntsDebugHaunt that quest, with the quest type's own lines. Everything that reads the haunt through
// NotableHaunt_Get sees it, placement's draw included, so a test sets it after placement to keep the trainer placed
// there. For a quest type no catalog haunt uses yet, or one played at a haunt other than its own.
extern u8 gNotableHauntsDebugHaunt;
extern u8 gNotableHauntsDebugQuest;
#endif
extern const u8 gNotableHauntTrainerHometowns[];                    // by characterId: HAUNT_HOMETOWN_*
extern const struct NotableHauntBadge gNotableHauntHometownBadges[];  // by HAUNT_HOMETOWN_*
extern const struct NotableHauntGymObject gNotableHauntFaceOnlyGyms[]; // by HAUNT_HOMETOWN_*: no world record

// The haunt with this catalog number, or NULL for 0 or a number the catalog doesn't hold.
const struct NotableHaunt *NotableHaunt_Get(u8 number);
// An elite haunt is active only while world progress is at least its gate.
bool8 NotableHaunt_IsActive(const struct NotableHaunt *haunt, u32 worldProgress);

// World progress as placement reads it: the player's TR, or the test hook's value when it is set.
u32 NotableHaunts_GetWorldProgress(void);

// The Handicap gate and a Handicap haunt's reach band (spec placeholders): a trainer's haunt TR from
// HANDICAP_MARGIN to HANDICAP_BAND above world progress. Placement draws from the band; the gate
// (NotableHandicap_IsGateOpen) needs only the margin.
#define HANDICAP_MARGIN 40
#define HANDICAP_BAND   70

struct NotableTrainer;
// A trainer's TR at the haunts: their growth TR at the world progress (GetNotableTrainerRating), for every character.
// A league-scaled one (Blue, the Elite Four, Lance) isn't in a circuit at a haunt, so the circuit's battle rating
// never applies. Placement, the Handicap gate and the haunt battles' teams (Swap, Handicap, One on one) all read it,
// so the ace a battle fields is the one the gate compared against.
u32 NotableHaunts_GetTrainerRatingAt(const struct NotableTrainer *trainer, u32 worldProgress);
u32 NotableHaunts_GetTrainerRating(const struct NotableTrainer *trainer);

// New Game: every open slot free, every counter and bit clear, no parcel and no quest in progress.
void NotableHaunts_Reset(void);
// Load validation steps 1-3: clear the quest in progress, prune what the catalog and the registry no longer
// hold, then check. FALSE means an invalid save. Step 4 (recompute the placement) belongs to placement.
bool8 NotableHaunts_OnLoad(void);
// Load validation step 3 alone: the checks, without changing anything.
bool8 NotableHaunts_IsValid(void);

// --- Placement (spec "Placement") ---------------------------------------------------------------------------
// Each day some active haunts open, region by region, and each open haunt draws at most one trainer. The
// placement is a pure function of the day, world progress, the accepted league event, the resolved partner and
// the catalogs; the saved open slots hold today's placement and its per-placement bits.

// A computed placement: the open haunts in fill order, and the trainer each holds (0: empty today).
struct NotableHauntPlacement
{
    u8 haunt[NOTABLE_HAUNT_OPEN_SLOTS];         // catalog numbers, in fill order
    u8 characterId[NOTABLE_HAUNT_OPEN_SLOTS];   // 0: the haunt is open but nobody qualifies
    u8 count;                                   // open haunts today
};

// The placement for a day and world progress, from the current event lineup and partner. Pure: reads no saved
// haunt state, writes nothing. Day 1 opens nothing.
void NotableHaunts_ComputePlacement(u32 day, u32 worldProgress, struct NotableHauntPlacement *placement);
#if TESTING
void NotableHaunts_ComputePlacementOpening(u32 day, u32 worldProgress, u8 open, struct NotableHauntPlacement *placement);
#endif
// Recompute today's placement (the daily slots' stamped day, NotableHaunts_GetWorldProgress) and sync the saved
// open slots: a haunt whose trainer changed, or that closed and reopened, starts with every per-placement bit
// clear, and the courier's trail bit clears when such a haunt held or now holds its sender or recipient. Waits
// while a walk is in progress. Called on each map load (after DailySlots_OnMapLoad), after a load's checks, and
// whenever an input changes (world progress, league event, partner).
void NotableHaunts_UpdatePlacement(void);
// The same, even when the inputs' stamp says nothing changed (load validation step 4).
void NotableHaunts_RecomputePlacement(void);
// A fingerprint of placement's inputs (beyond the catalogs), kept in the open slots' stamp bits.
u32 NotableHaunts_PlacementStamp(u32 day, u32 worldProgress);

// Today's saved placement. A haunt that is closed today reads as not open and holds no one.
bool8 NotableHaunts_IsOpen(u8 haunt);
// The trainer placed at an open haunt today, or 0 (closed, empty, or not a haunt).
u8 NotableHaunts_GetPlacedCharacter(u8 haunt);
// The haunt this trainer holds today, or 0. Placement pins a world trainer there (WayfarerWorld_BuildContext).
u8 NotableHaunts_GetCharacterHaunt(u8 characterId);
// The open haunt whose standing tile is on this map (MAP_*), or 0. No two haunts share a map.
u8 NotableHaunts_GetOpenHauntOnMap(u16 map);
// Today's open haunts, in fill order, into haunts[NOTABLE_HAUNT_OPEN_SLOTS]; returns how many.
u8 NotableHaunts_GetOpenHaunts(u8 *haunts);

// A trainer's hometown (HAUNT_HOMETOWN_*, NONE for all but Gym Leaders): the city of their badge encounter.
u8 NotableHaunts_GetTrainerHometown(u8 characterId);
// Whether a Gym Leader's own Gym object shows, as the story has it (its template's flag clear): Giovanni's stays
// hidden until his finale. A successor's (Blue's at Viridian) only once they hold the Gym. FALSE for anyone else.
bool8 NotableHaunts_IsGymObjectShown(u8 characterId);
// A Gym Leader with no world record (a face-only sprite: Roxanne, Brawly, Wattson, Flannery, Winona, Tate & Liza).
// They never travel, so they are at home whenever their Gym object is shown.
bool8 NotableHaunts_IsFaceOnlyLeader(u8 characterId);
// Whether this object (map MAP_*, local id) is one of a face-only leader's own Gym objects: either twin's for
// Tate & Liza.
bool8 NotableHaunts_IsFaceOnlyGymObject(u8 characterId, u16 map, u8 localId);
// Whether this object (map MAP_*, local id) is a face-only leader's own object on their home map, outside their
// Gym: Wattson's in Mauville while he waits there with his New Mauville request.
bool8 NotableHaunts_IsFaceOnlyTownObject(u8 characterId, u16 map, u8 localId);

// Per-placement bits of an open haunt (spec "Saved state"). Each reads 0 at a closed haunt, and a write to a
// closed haunt does nothing. They clear whenever the haunt's trainer changes or the haunt closes.
bool8 NotableHaunts_IsClaimed(u8 haunt);                    // this placement's quest has paid out
void NotableHaunts_SetClaimed(u8 haunt);
u8 NotableHaunts_GetSearch(u8 haunt);                       // Lost something: HAUNT_SEARCH_*
void NotableHaunts_SetSearch(u8 haunt, u8 search);
bool8 NotableHaunts_IsAsked(u8 haunt);                      // Catch me one: the species has been asked for
void NotableHaunts_SetAsked(u8 haunt, bool8 asked);
bool8 NotableHaunts_IsOwed(u8 haunt);                       // Trade, Wanted, Handicap: a reward is owed
void NotableHaunts_SetOwed(u8 haunt, bool8 owed);
bool8 NotableHaunts_IsFollowUp(u8 haunt);                   // Egg sitting's follow-up has been said
void NotableHaunts_SetFollowUp(u8 haunt, bool8 followUp);

// Per-trainer state, by characterId (1-38). Out-of-range ids read 0 and are never written.
u8 NotableHaunts_GetRewardCounter(u8 characterId);
void NotableHaunts_SetRewardCounter(u8 characterId, u8 count);
u8 NotableHaunts_GetEggsGiven(u8 characterId);
void NotableHaunts_SetEggsGiven(u8 characterId, u8 count);
bool8 NotableHaunts_IsEggOutstanding(u8 characterId);
void NotableHaunts_SetEggOutstanding(u8 characterId, bool8 outstanding);

// The one Courier parcel (spec "Courier"). The getters read NOTABLE_TRAINER_NONE / FALSE with no active parcel.
bool8 NotableHaunts_IsCourierActive(void);
u8 NotableHaunts_GetCourierSender(void);
u8 NotableHaunts_GetCourierRecipient(void);
bool8 NotableHaunts_IsCourierTrailSaid(void);   // the trail bit: set at the gift and when the trail plays
// Saves a new active parcel with its trail bit set; FALSE, with nothing changed, while one is active or for an
// end that can't be placed. The PARCEL itself is the caller's.
bool8 NotableHaunts_StartCourier(u8 sender, u8 recipient);
void NotableHaunts_SetCourierTrailSaid(void);
// The last delivery at the recipient's Gym waited: the Gym's own script runs once before the next (Courier engine).
bool8 NotableHaunts_HasCourierGymWaited(void);
void NotableHaunts_SetCourierGymWaited(bool8 waited);
void NotableHaunts_ClearCourier(void);
bool8 NotableHaunts_HandicapAttempted(u8 characterId);
bool8 NotableHaunts_HandicapBeaten(u8 characterId);
// Records the one handicap attempt (attempted, and beaten on a win). The bits never clear.
void NotableHaunts_RecordHandicap(u8 characterId, bool8 beaten);

// The quest in progress (HAUNT_IN_PROGRESS_*). A Swap or Handicap battle marks itself from its set-up to its end, so a
// save written in between comes back undone (load validation step 1). The haunt must be a known one; kind
// HAUNT_IN_PROGRESS_NONE clears the mark.
u8 NotableHaunts_GetQuestInProgress(void);
void NotableHaunts_SetQuestInProgress(u8 haunt, u8 kind);

#endif // IS_WAYFARER

#endif // GUARD_NOTABLE_HAUNTS_H
