#ifndef GUARD_NOTABLE_TRAINERS_H
#define GUARD_NOTABLE_TRAINERS_H

#include "data.h"

#define NOTABLE_TRAINER_COUNT 38

enum NotableTrainerArchetype
{
    NOTABLE_ARCHETYPE_STEADY,
    NOTABLE_ARCHETYPE_PRODIGY,
    NOTABLE_ARCHETYPE_SLEEPER,
    NOTABLE_ARCHETYPE_VETERAN,
    NOTABLE_ARCHETYPE_RIVAL,
    NOTABLE_ARCHETYPE_LEGEND,
    NOTABLE_ARCHETYPE_STAR,
    NOTABLE_ARCHETYPE_COMEBACK,
    NOTABLE_ARCHETYPE_BURST,
};

enum NotableTrainerRegion
{
    NOTABLE_REGION_KANTO,
    NOTABLE_REGION_JOHTO,
    NOTABLE_REGION_HOENN,
};

enum NotableTrainerPlayStyle
{
    NOTABLE_STYLE_FIELD_MARSHAL,
    NOTABLE_STYLE_GAMBLER,
    NOTABLE_STYLE_HEXER,
    NOTABLE_STYLE_BRAWLER,
    NOTABLE_STYLE_TACTICIAN,
    NOTABLE_STYLE_SWEEPER,
    NOTABLE_STYLE_TURTLE,
    NOTABLE_STYLE_BOMBER,
};

// A trainer's voice bits, as message text with line breaks. The talk flow speaks the first six
// (notable-spots.md#talk-flow). {PLAYER} is the player's name; the code that prints a line sets {STR_VAR_1} to the
// buddy slot's species, {STR_VAR_2} to the reward item ({ITEM}, gift only), and {STR_VAR_3} to the ace ({ACE}).
struct NotableVoice
{
    const u8 *meet;
    const u8 *heard;
    const u8 *again;
    const u8 *hello;
    const u8 *close;
    const u8 *bye;
    // Haunt bits (notable-haunt-voice-bits roadmap spec).
    // NOT_YET and NEWS are reserved: haunts don't play them in v0.
    const u8 *notYet;
    const u8 *news;
    const u8 *ask;
    const u8 *yes;
    const u8 *no;
    const u8 *notReady;
    const u8 *praise;
    const u8 *gift;
    const u8 *quirk;
    // Phone lines (notable-trainers.md#phone-contacts): the greeting at Friend and at Close, and the farewell.
    // NULL for Tate & Liza, who give no number.
    const u8 *callHello;
    const u8 *callClose;
    const u8 *callBye;
};

struct NotableMovePoolEntry
{
    u16 move;
    u8 fromLevel; // 0: natural level-up schedule
};

// A reward pool's most entries: what a 4-bit reward counter records (notable-haunts.md#rewards-and-claims).
#define MAX_NOTABLE_REWARD_POOL 15

struct NotableRewardEntry
{
    u16 item; // ITEM_NONE: a lesson from the trainer's move pool
    u16 fromProgress; // the world progress (player TR) the entry opens at
};

struct NotableTrainer
{
    u32 characterId;
    u16 startTR;
    u16 peakTR;
    u8 archetype;
    u8 homeRegion;
    u8 playStyle;
    bool8 traveller;
    bool8 aloof;
    bool8 bossOmniscient;
    bool8 isDoubleBattle;
    struct TrainerMon roster[PARTY_SIZE];
    s8 levelOffsets[PARTY_SIZE];
    u8 aceMask;
    u8 buddySlot; // 1-6: the roster slot {BUDDY} names in voice lines
    const struct NotableMovePoolEntry *movePool;
    const struct NotableRewardEntry *rewardPool; // ordered; gates never decrease
    u8 movePoolCount;
    u8 rewardPoolCount;
};

struct NotableTrainerSnapshot
{
    const struct NotableTrainer *trainer;
    u32 worldProgress;
    u32 trainerTR;
    u64 aiFlags;
    struct TrainerMon members[PARTY_SIZE]; // indexed by stable roster slot
    u8 battleOrder[PARTY_SIZE]; // output position to roster slot
    u8 teamSize;
    u8 aceCount;
};

extern const struct NotableVoice gNotableVoices[NOTABLE_TRAINER_COUNT];

const struct NotableTrainer *GetNotableTrainerById(u32 characterId);
const struct NotableTrainer *GetNotableTrainerForEncounter(u16 trainerId);
// The character's first encounter alias (a trainer id whose battle uses their current team), or TRAINER_NONE.
u16 GetNotableTrainerEncounterForCharacter(u32 characterId);
u32 GetNotableTrainerRating(const struct NotableTrainer *trainer, u32 worldProgress);
// How far (percent) from start to peak TR an archetype's curve has come at this world progress: the same for every
// trainer of the archetype, so a caller rating many trainers works it out once per archetype.
u16 GetNotableTrainerGrowthPercent(u8 archetype, u32 worldProgress);
// A trainer's TR at a growth percent of their archetype's: GetNotableTrainerRating at that world progress.
u32 GetNotableTrainerRatingAt(const struct NotableTrainer *trainer, u16 growthPercent);
u8 GetNotableTrainerTeamLevel(u32 trainerTR);
bool32 ResolveNotableTrainerSnapshot(const struct NotableTrainer *trainer, u32 worldProgress, bool32 skipMovePool, struct NotableTrainerSnapshot *snapshot);
bool32 IsNotableTrainerCatalogValid(void);
// A roster slot's member level (0-based slot) at the world progress, whether or not it has joined the team: the
// team level at the trainer's TR plus the slot's level offset, 1 to 100. 0 for no trainer or an out-of-range slot.
u8 GetNotableTrainerSlotLevel(const struct NotableTrainer *trainer, u32 slot, u32 worldProgress);
// A roster slot's species (slot 0-5) after the downward rule, at the slot's member level for this world progress:
// teamLevel(tr) + levelOffset, clamped to 1-100. It resolves whether or not the slot has joined the team yet, as the
// ace ({ACE}) and Trade's offered filler do, and never reads a traded slot. SPECIES_NONE for a NULL trainer or a bad
// slot.
u16 GetNotableTrainerSlotSpecies(const struct NotableTrainer *trainer, u32 slot, u32 worldProgress);
// A roster slot's species on the trainer's current team at a member level: the player's POKéMON when the slot is the
// trainer's traded slot (forward only from its traded species, NotableTrade_TradedSpecies), else the slot's species
// after the downward rule. The team's snapshot resolves every member through it. SPECIES_NONE for a NULL trainer or
// a bad slot.
u16 GetNotableTrainerMemberSpecies(const struct NotableTrainer *trainer, u32 slot, u8 memberLevel);
// The buddy's species ({BUDDY} and the POKéMON beside the trainer): the buddy slot's member species at its member
// level for this world progress, so a traded buddy slot is the traded POKéMON. SPECIES_NONE without a buddy slot.
u16 GetNotableTrainerBuddySpecies(const struct NotableTrainer *trainer, u32 worldProgress);

#endif // GUARD_NOTABLE_TRAINERS_H
