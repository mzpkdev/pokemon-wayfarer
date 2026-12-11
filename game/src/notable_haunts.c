#include "global.h"
#include "notable_haunts.h"

#if IS_WAYFARER
#include "event_data.h"
#include "notable_trainers.h"
#include "trainer_rating.h"
#include "wayfarer_daily_slots.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/notable_trainers.h"
#include "constants/pokemon.h"
#include "constants/species.h"

// Spec: the notable-haunts roadmap spec ("Haunts", "Saved state", "Load validation").

#include "data/notable_haunts/catalog.h"

STATIC_ASSERT(ARRAY_COUNT(gNotableHaunts) == NOTABLE_HAUNT_COUNT, NotableHauntCatalogCount);

static struct NotableHauntState *State(void)
{
    return &gSaveBlock3Ptr->notableHaunts;
}

static bool8 IsCharacterId(u8 characterId)
{
    return characterId >= 1 && characterId <= NOTABLE_HAUNT_TRAINER_COUNT;
}

static bool8 GetBit(const u8 *bits, u8 characterId)
{
    return (bits[(characterId - 1) / 8] >> ((characterId - 1) % 8)) & 1;
}

static void SetBit(u8 *bits, u8 characterId, bool8 value)
{
    if (value)
        bits[(characterId - 1) / 8] |= 1 << ((characterId - 1) % 8);
    else
        bits[(characterId - 1) / 8] &= ~(1 << ((characterId - 1) % 8));
}

static u8 GetNibble(const u8 *nibbles, u8 characterId)
{
    return (nibbles[(characterId - 1) / 2] >> (((characterId - 1) % 2) * 4)) & 0xF;
}

static void SetNibble(u8 *nibbles, u8 characterId, u8 value)
{
    u8 shift = ((characterId - 1) % 2) * 4;

    nibbles[(characterId - 1) / 2] = (nibbles[(characterId - 1) / 2] & ~(0xF << shift)) | ((value & 0xF) << shift);
}

// The bits of a bit array (or nibble array) past the last character are padding and stay clear.
static void ClearBitPadding(u8 *bits, u32 size)
{
    if (NOTABLE_HAUNT_TRAINER_COUNT % 8)
        bits[size - 1] &= (1 << (NOTABLE_HAUNT_TRAINER_COUNT % 8)) - 1;
}

static void ClearNibblePadding(u8 *nibbles, u32 size)
{
    if (NOTABLE_HAUNT_TRAINER_COUNT % 2)
        nibbles[size - 1] &= 0xF;
}

static bool8 BitPaddingClear(const u8 *bits, u32 size)
{
    return !(NOTABLE_HAUNT_TRAINER_COUNT % 8) || (bits[size - 1] >> (NOTABLE_HAUNT_TRAINER_COUNT % 8)) == 0;
}

static bool8 NibblePaddingClear(const u8 *nibbles, u32 size)
{
    return !(NOTABLE_HAUNT_TRAINER_COUNT % 2) || (nibbles[size - 1] >> 4) == 0;
}

const struct NotableHaunt *NotableHaunt_Get(u8 number)
{
    // The catalog is in catalog order, numbered from 1 without gaps (the generator checks it).
    if (number == 0 || number > NOTABLE_HAUNT_COUNT)
        return NULL;
    return &gNotableHaunts[number - 1];
}

bool8 NotableHaunt_IsActive(const struct NotableHaunt *haunt, u32 worldProgress)
{
    return haunt != NULL && worldProgress >= haunt->eliteTR;
}

u32 NotableHaunts_GetWorldProgress(void)
{
#if TESTING || defined(E2E_TESTING)
    if (gDailySlotsDebugFlags & DAILY_DEBUG_WORLD_PROGRESS)
        return gDailySlotsDebugWorldProgress;
#endif
    return GetTrainerRating();
}

void NotableHaunts_Reset(void)
{
    memset(State(), 0, sizeof(*State()));
}

u8 NotableHaunts_GetRewardCounter(u8 characterId)
{
    return IsCharacterId(characterId) ? GetNibble(State()->rewardCounters, characterId) : 0;
}

void NotableHaunts_SetRewardCounter(u8 characterId, u8 count)
{
    if (IsCharacterId(characterId))
        SetNibble(State()->rewardCounters, characterId, min(count, NOTABLE_HAUNT_COUNTER_MAX));
}

u8 NotableHaunts_GetEggsGiven(u8 characterId)
{
    return IsCharacterId(characterId) ? GetNibble(State()->eggsGiven, characterId) : 0;
}

void NotableHaunts_SetEggsGiven(u8 characterId, u8 count)
{
    if (IsCharacterId(characterId))
        SetNibble(State()->eggsGiven, characterId, min(count, NOTABLE_HAUNT_EGG_CAP));
}

bool8 NotableHaunts_IsEggOutstanding(u8 characterId)
{
    return IsCharacterId(characterId) && GetBit(State()->eggOutstanding, characterId);
}

void NotableHaunts_SetEggOutstanding(u8 characterId, bool8 outstanding)
{
    if (IsCharacterId(characterId))
        SetBit(State()->eggOutstanding, characterId, outstanding);
}

bool8 NotableHaunts_HandicapAttempted(u8 characterId)
{
    return IsCharacterId(characterId) && GetBit(State()->handicapAttempted, characterId);
}

bool8 NotableHaunts_HandicapBeaten(u8 characterId)
{
    return IsCharacterId(characterId) && GetBit(State()->handicapBeaten, characterId);
}

void NotableHaunts_RecordHandicap(u8 characterId, bool8 beaten)
{
    if (!IsCharacterId(characterId))
        return;
    SetBit(State()->handicapAttempted, characterId, TRUE);
    if (beaten)
        SetBit(State()->handicapBeaten, characterId, TRUE);
}

// Tate & Liza are in the registry but never placed, so they can't send or receive a parcel.
static bool8 IsPlaceableCharacter(u8 characterId)
{
    return IsCharacterId(characterId) && characterId != NOTABLE_TRAINER_TATE_LIZA;
}

static bool8 QuestUsesSearch(u8 quest)
{
    return quest == HAUNT_QUEST_LOST_SOMETHING;
}

static bool8 QuestUsesAsked(u8 quest)
{
    return quest == HAUNT_QUEST_CATCH_ME_ONE;
}

static bool8 QuestUsesOwed(u8 quest)
{
    return quest == HAUNT_QUEST_TRADE || quest == HAUNT_QUEST_WANTED || quest == HAUNT_QUEST_HANDICAP;
}

// Load validation step 1. A walk's follower is the walk's to remove once walks exist; a Swap battle saved
// mid-swap keeps the parked party as it is and gives the experience flag back, leaving the quest unfought.
static void ClearQuestInProgress(void)
{
    struct NotableHauntQuestInProgress *quest = &State()->questInProgress;

    if (quest->kind == HAUNT_IN_PROGRESS_SWAP_BATTLE)
        FlagClear(FLAG_DISABLE_EXP_GAIN);
    memset(quest, 0, sizeof(*quest));
}

// Load validation step 2: drop what the catalog and the registry no longer hold.
static void Prune(void)
{
    struct NotableHauntState *state = State();
    u32 i;

    for (i = 0; i < NOTABLE_HAUNT_OPEN_SLOTS; i++)
    {
        struct NotableHauntSlot *slot = &state->slots[i];
        const struct NotableHaunt *haunt = NotableHaunt_Get(slot->haunt);

        if (slot->haunt == 0)
            continue;   // a free slot is the checks' to judge
        if (haunt == NULL)
        {
            // A haunt no longer in the catalog frees its slot.
            memset(slot, 0, sizeof(*slot));
            continue;
        }
        if (slot->characterId != 0 && !IsCharacterId(slot->characterId))
        {
            // A character no longer in the registry leaves the haunt empty, with nothing of its placement.
            memset(slot, 0, sizeof(*slot));
            slot->haunt = haunt->number;
            continue;
        }
        if (!QuestUsesSearch(haunt->quest))
            slot->search = HAUNT_SEARCH_NONE;
        if (!QuestUsesAsked(haunt->quest))
            slot->asked = FALSE;
        if (!QuestUsesOwed(haunt->quest))
            slot->owed = FALSE;
    }
    // Counters and bits of characters no longer in the registry: the padding past the last one.
    ClearNibblePadding(state->rewardCounters, sizeof(state->rewardCounters));
    ClearNibblePadding(state->eggsGiven, sizeof(state->eggsGiven));
    ClearBitPadding(state->eggOutstanding, sizeof(state->eggOutstanding));
    ClearBitPadding(state->handicapAttempted, sizeof(state->handicapAttempted));
    ClearBitPadding(state->handicapBeaten, sizeof(state->handicapBeaten));
    // A parcel whose sender or recipient is gone, or can't be placed, is settled: nothing is paid. (The PARCEL
    // in the Bag follows the courier state once Courier exists.)
    if (state->courier.active && (!IsPlaceableCharacter(state->courier.sender) || !IsPlaceableCharacter(state->courier.recipient)))
        memset(&state->courier, 0, sizeof(state->courier));
}

static bool8 IsSlotValid(const struct NotableHauntSlot *slot)
{
    const struct NotableHaunt *haunt;

    if (slot->unused != 0)
        return FALSE;
    if (slot->haunt == 0)
        return slot->claimed == 0 && slot->characterId == 0 && slot->search == 0
            && slot->asked == 0 && slot->owed == 0 && slot->followUp == 0;
    haunt = NotableHaunt_Get(slot->haunt);
    if (haunt == NULL || slot->characterId > NOTABLE_HAUNT_TRAINER_COUNT)
        return FALSE;
    if (slot->search != HAUNT_SEARCH_NONE
     && (!QuestUsesSearch(haunt->quest) || slot->search > HAUNT_SEARCH_FOUND || slot->characterId == 0 || slot->claimed))
        return FALSE;
    if (slot->asked && (!QuestUsesAsked(haunt->quest) || slot->characterId == 0 || slot->claimed))
        return FALSE;
    if (slot->owed && (!QuestUsesOwed(haunt->quest) || slot->characterId == 0
                    || (haunt->quest == HAUNT_QUEST_HANDICAP && !NotableHaunts_HandicapAttempted(slot->characterId))))
        return FALSE;
    if (slot->followUp && slot->characterId == 0)
        return FALSE;
    return TRUE;
}

bool8 NotableHaunts_IsValid(void)
{
    const struct NotableHauntState *state = State();
    u8 hauntSeen[(NOTABLE_HAUNT_COUNT + 8) / 8] = {0};
    u8 characterSeen[(NOTABLE_HAUNT_TRAINER_COUNT + 7) / 8] = {0};
    u32 i;
    u8 characterId;

    for (i = 0; i < NOTABLE_HAUNT_OPEN_SLOTS; i++)
    {
        const struct NotableHauntSlot *slot = &state->slots[i];

        if (!IsSlotValid(slot))
            return FALSE;
        if (slot->haunt == 0)
            continue;
        // Each haunt at most once, and each placed character at most once.
        if (GetBit(hauntSeen, slot->haunt))
            return FALSE;
        SetBit(hauntSeen, slot->haunt, TRUE);
        if (slot->characterId != 0)
        {
            if (GetBit(characterSeen, slot->characterId))
                return FALSE;
            SetBit(characterSeen, slot->characterId, TRUE);
        }
    }
    for (characterId = 1; characterId <= NOTABLE_HAUNT_TRAINER_COUNT; characterId++)
    {
        if (GetBit(state->handicapBeaten, characterId) && !GetBit(state->handicapAttempted, characterId))
            return FALSE;
        if (GetNibble(state->eggsGiven, characterId) > NOTABLE_HAUNT_EGG_CAP)
            return FALSE;
        if (GetBit(state->eggOutstanding, characterId) && GetNibble(state->eggsGiven, characterId) == 0)
            return FALSE;
    }
    if (!NibblePaddingClear(state->rewardCounters, sizeof(state->rewardCounters))
     || !NibblePaddingClear(state->eggsGiven, sizeof(state->eggsGiven))
     || !BitPaddingClear(state->eggOutstanding, sizeof(state->eggOutstanding))
     || !BitPaddingClear(state->handicapAttempted, sizeof(state->handicapAttempted))
     || !BitPaddingClear(state->handicapBeaten, sizeof(state->handicapBeaten)))
        return FALSE;
    if (state->courier.unused != 0)
        return FALSE;
    if (state->courier.active)
    {
        if (!IsPlaceableCharacter(state->courier.sender) || !IsPlaceableCharacter(state->courier.recipient)
         || state->courier.sender == state->courier.recipient)
            return FALSE;
    }
    else if (state->courier.sender != 0 || state->courier.recipient != 0 || state->courier.trail)
    {
        return FALSE;
    }
    // A quest in progress names a known haunt; none is all zero.
    if (state->questInProgress.unused != 0 || state->questInProgress.unused2 != 0
     || state->questInProgress.kind > HAUNT_IN_PROGRESS_SWAP_BATTLE)
        return FALSE;
    if (state->questInProgress.kind == HAUNT_IN_PROGRESS_NONE)
        return state->questInProgress.haunt == 0;
    return NotableHaunt_Get(state->questInProgress.haunt) != NULL;
}

bool8 NotableHaunts_OnLoad(void)
{
    ClearQuestInProgress();
    Prune();
    return NotableHaunts_IsValid();
}

#endif // IS_WAYFARER
