#include "global.h"
#include "notable_haunts.h"
#include "notable_trade.h"

#if IS_WAYFARER
#include "event_data.h"
#include "item.h"
#include "notable_haunt_walk.h"
#include "notable_trainers.h"
#include "trainer_rating.h"
#include "wayfarer_daily_slots.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/regions.h"
#include "constants/notable_trainers.h"
#include "constants/pokemon.h"
#include "constants/species.h"

// Spec: the notable-haunts spec ("Haunts", "Saved state", "Load validation").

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

#if TESTING || defined(E2E_TESTING)
// In IWRAM: the test and E2E builds have no EWRAM to spare.
IWRAM_DATA u8 gNotableHauntsDebugHaunt;
IWRAM_DATA u8 gNotableHauntsDebugQuest;
static IWRAM_DATA struct NotableHaunt sDebugHaunt;
#endif

const struct NotableHaunt *NotableHaunt_Get(u8 number)
{
    // The catalog is in catalog order, numbered from 1 without gaps (the generator checks it).
    if (number == 0 || number > NOTABLE_HAUNT_COUNT)
        return NULL;
#if TESTING || defined(E2E_TESTING)
    if (number == gNotableHauntsDebugHaunt && gNotableHauntsDebugQuest != 0)
    {
        sDebugHaunt = gNotableHaunts[number - 1];
        sDebugHaunt.quest = gNotableHauntsDebugQuest;
        sDebugHaunt.proposalLine = sDebugHaunt.doneLine = sDebugHaunt.lossLine = NULL;
        return &sDebugHaunt;
    }
#endif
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

u32 NotableHaunts_GetTrainerRatingAt(const struct NotableTrainer *trainer, u32 worldProgress)
{
    return GetNotableTrainerRating(trainer, worldProgress);
}

u32 NotableHaunts_GetTrainerRating(const struct NotableTrainer *trainer)
{
    return NotableHaunts_GetTrainerRatingAt(trainer, NotableHaunts_GetWorldProgress());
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

// Tate & Liza are in the registry but never placed, so they can't send a parcel. They receive one at their Gym, as
// every Gym Leader can (either twin's object delivers).
static bool8 IsPlaceableCharacter(u8 characterId)
{
    return IsCharacterId(characterId) && characterId != NOTABLE_TRAINER_TATE_LIZA;
}

static bool8 IsCourierPair(u8 sender, u8 recipient)
{
    return IsPlaceableCharacter(sender) && IsCharacterId(recipient) && sender != recipient;
}

bool8 NotableHaunts_IsCourierActive(void)
{
    return State()->courier.active;
}

u8 NotableHaunts_GetCourierSender(void)
{
    return State()->courier.active ? State()->courier.sender : NOTABLE_TRAINER_NONE;
}

u8 NotableHaunts_GetCourierRecipient(void)
{
    return State()->courier.active ? State()->courier.recipient : NOTABLE_TRAINER_NONE;
}

bool8 NotableHaunts_IsCourierTrailSaid(void)
{
    return State()->courier.active && State()->courier.trail;
}

bool8 NotableHaunts_StartCourier(u8 sender, u8 recipient)
{
    struct NotableHauntCourier *courier = &State()->courier;

    if (courier->active || !IsCourierPair(sender, recipient))
        return FALSE;
    courier->sender = sender;
    courier->recipient = recipient;
    courier->active = TRUE;
    courier->trail = TRUE;
    return TRUE;
}

void NotableHaunts_SetCourierTrailSaid(void)
{
    if (State()->courier.active)
        State()->courier.trail = TRUE;
}

bool8 NotableHaunts_HasCourierGymWaited(void)
{
    return State()->courier.active && State()->courier.gymWaited;
}

void NotableHaunts_SetCourierGymWaited(bool8 waited)
{
    if (State()->courier.active)
        State()->courier.gymWaited = waited ? TRUE : FALSE;
}

void NotableHaunts_ClearCourier(void)
{
    memset(&State()->courier, 0, sizeof(State()->courier));
}

// The Bag follows the courier state: one PARCEL while a parcel is active, none otherwise.
static void SyncCourierParcel(void)
{
    u16 held = CountTotalItemQuantityInBag(ITEM_COURIER_PARCEL);
    u16 wanted = State()->courier.active ? 1 : 0;

    if (held > wanted)
        RemoveBagItem(ITEM_COURIER_PARCEL, held - wanted);
    // A PARCEL that can't come back (Key Items full) settles the parcel unpaid, as an unplaceable end does.
    else if (held < wanted && !AddBagItem(ITEM_COURIER_PARCEL, wanted - held))
        memset(&State()->courier, 0, sizeof(State()->courier));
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

u8 NotableHaunts_GetQuestInProgress(void)
{
    return State()->questInProgress.kind;
}

void NotableHaunts_SetQuestInProgress(u8 haunt, u8 kind)
{
    struct NotableHauntQuestInProgress *quest = &State()->questInProgress;

    memset(quest, 0, sizeof(*quest));
    if (kind != HAUNT_IN_PROGRESS_NONE && kind <= HAUNT_IN_PROGRESS_HANDICAP && NotableHaunt_Get(haunt) != NULL)
    {
        quest->haunt = haunt;
        quest->kind = kind;
    }
}

// Load validation step 1. A walk's follower goes (NotableHaunts_ClearWalkFollower); a Swap battle saved
// mid-swap keeps the parked party as it is and gives back the two flags the swap sets (no experience, no
// whiteout), leaving the quest unfought. A Handicap battle sets only the whiteout flag; its attempt is spent only
// when its battle ends (NotableHandicap_End), so one saved mid-battle comes back unspent.
static void ClearQuestInProgress(void)
{
    struct NotableHauntQuestInProgress *quest = &State()->questInProgress;

    // A walk interrupted by a reload is unfinished: its follower goes (a Notable interactions walk's stays).
    if (quest->kind == HAUNT_IN_PROGRESS_WALK)
        NotableHaunts_ClearWalkFollower();
    if (quest->kind == HAUNT_IN_PROGRESS_SWAP_BATTLE)
    {
        FlagClear(FLAG_DISABLE_EXP_GAIN);
        FlagClear(FLAG_NO_WHITEOUT);
    }
    else if (quest->kind == HAUNT_IN_PROGRESS_HANDICAP)
    {
        FlagClear(FLAG_NO_WHITEOUT);
    }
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
        // A placement naming a character outside the registry is left for the checks: an invalid save.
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
    // A parcel whose sender or recipient is gone, or whose sender can't be placed, is settled: nothing is paid.
    if (state->courier.active && (!IsPlaceableCharacter(state->courier.sender) || !IsCharacterId(state->courier.recipient)))
        memset(&state->courier, 0, sizeof(state->courier));
    SyncCourierParcel();
}

static bool8 IsSlotValid(const struct NotableHauntSlot *slot)
{
    const struct NotableHaunt *haunt;

    if (slot->haunt == 0)
        return slot->claimed == 0 && slot->characterId == 0 && slot->search == 0
            && slot->asked == 0 && slot->owed == 0 && slot->followUp == 0 && slot->stamp == 0;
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
        if (!IsCourierPair(state->courier.sender, state->courier.recipient))
            return FALSE;
    }
    else if (state->courier.sender != 0 || state->courier.recipient != 0 || state->courier.trail
          || state->courier.gymWaited)
    {
        return FALSE;
    }
    // A quest in progress names a known haunt; none is all zero.
    if (state->questInProgress.unused != 0 || state->questInProgress.unused2 != 0
     || state->questInProgress.kind > HAUNT_IN_PROGRESS_HANDICAP)
        return FALSE;
    if (state->questInProgress.kind == HAUNT_IN_PROGRESS_NONE)
        return state->questInProgress.haunt == 0;
    return NotableHaunt_Get(state->questInProgress.haunt) != NULL;
}

bool8 NotableHaunts_OnLoad(void)
{
    ClearQuestInProgress();
    Prune();
    // The traded-slot records live in PokemonStorage, not in this state, but load validation covers them too.
    NotableTrade_PruneRecords();
    return NotableHaunts_IsValid() && NotableTrade_AreRecordsValid();
}

// --- Today's placement, as saved ----------------------------------------------------------------------------

// The open slot of a haunt open today, or NULL.
static struct NotableHauntSlot *FindSlot(u8 haunt)
{
    u32 i;

    if (haunt == 0)
        return NULL;
    for (i = 0; i < NOTABLE_HAUNT_OPEN_SLOTS; i++)
    {
        if (State()->slots[i].haunt == haunt)
            return &State()->slots[i];
    }
    return NULL;
}

bool8 NotableHaunts_IsOpen(u8 haunt)
{
    return FindSlot(haunt) != NULL;
}

u8 NotableHaunts_GetPlacedCharacter(u8 haunt)
{
    const struct NotableHauntSlot *slot = FindSlot(haunt);

    return slot != NULL ? slot->characterId : 0;
}

u8 NotableHaunts_GetCharacterHaunt(u8 characterId)
{
    u32 i;

    if (!IsCharacterId(characterId))
        return 0;
    for (i = 0; i < NOTABLE_HAUNT_OPEN_SLOTS; i++)
    {
        if (State()->slots[i].haunt != 0 && State()->slots[i].characterId == characterId)
            return State()->slots[i].haunt;
    }
    return 0;
}

u8 NotableHaunts_GetOpenHauntOnMap(u16 map)
{
    u32 i;

    for (i = 0; i < NOTABLE_HAUNT_OPEN_SLOTS; i++)
    {
        const struct NotableHaunt *haunt = NotableHaunt_Get(State()->slots[i].haunt);

        if (haunt != NULL && haunt->stand.map == map)
            return haunt->number;
    }
    return 0;
}

u8 NotableHaunts_GetOpenHaunts(u8 *haunts)
{
    u32 i;
    u8 count = 0;

    // The slots hold today's open haunts in fill order, packed from the first.
    for (i = 0; i < NOTABLE_HAUNT_OPEN_SLOTS; i++)
    {
        if (State()->slots[i].haunt != 0)
            haunts[count++] = State()->slots[i].haunt;
    }
    return count;
}

bool8 NotableHaunts_IsClaimed(u8 haunt)
{
    const struct NotableHauntSlot *slot = FindSlot(haunt);

    return slot != NULL && slot->claimed;
}

// A claimed placement has nothing left to search for or ask about (load validation's checks).
void NotableHaunts_SetClaimed(u8 haunt)
{
    struct NotableHauntSlot *slot = FindSlot(haunt);

    if (slot == NULL || slot->characterId == 0)
        return;
    slot->claimed = TRUE;
    slot->search = HAUNT_SEARCH_NONE;
    slot->asked = FALSE;
}

u8 NotableHaunts_GetSearch(u8 haunt)
{
    const struct NotableHauntSlot *slot = FindSlot(haunt);

    return slot != NULL ? slot->search : HAUNT_SEARCH_NONE;
}

void NotableHaunts_SetSearch(u8 haunt, u8 search)
{
    struct NotableHauntSlot *slot = FindSlot(haunt);
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);

    if (slot != NULL && data != NULL && slot->characterId != 0 && !slot->claimed && search <= HAUNT_SEARCH_FOUND
     && QuestUsesSearch(data->quest))
        slot->search = search;
}

bool8 NotableHaunts_IsAsked(u8 haunt)
{
    const struct NotableHauntSlot *slot = FindSlot(haunt);

    return slot != NULL && slot->asked;
}

void NotableHaunts_SetAsked(u8 haunt, bool8 asked)
{
    struct NotableHauntSlot *slot = FindSlot(haunt);
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);

    if (slot != NULL && data != NULL && slot->characterId != 0 && !slot->claimed && QuestUsesAsked(data->quest))
        slot->asked = asked ? TRUE : FALSE;
}

bool8 NotableHaunts_IsOwed(u8 haunt)
{
    const struct NotableHauntSlot *slot = FindSlot(haunt);

    return slot != NULL && slot->owed;
}

void NotableHaunts_SetOwed(u8 haunt, bool8 owed)
{
    struct NotableHauntSlot *slot = FindSlot(haunt);
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);

    if (slot == NULL || data == NULL || slot->characterId == 0 || !QuestUsesOwed(data->quest))
        return;
    // A Handicap reward is owed only for the trainer's one attempt.
    if (owed && data->quest == HAUNT_QUEST_HANDICAP && !NotableHaunts_HandicapAttempted(slot->characterId))
        return;
    slot->owed = owed ? TRUE : FALSE;
}

bool8 NotableHaunts_IsFollowUp(u8 haunt)
{
    const struct NotableHauntSlot *slot = FindSlot(haunt);

    return slot != NULL && slot->followUp;
}

void NotableHaunts_SetFollowUp(u8 haunt, bool8 followUp)
{
    struct NotableHauntSlot *slot = FindSlot(haunt);

    if (slot != NULL && slot->characterId != 0)
        slot->followUp = followUp ? TRUE : FALSE;
}

// --- Recompute and sync ----------------------------------------------------------------------------------------

// Whether a placement's change touches the active parcel: the haunt held, or now holds, its sender or recipient.
static bool8 TouchesParcel(u8 before, u8 after)
{
    const struct NotableHauntCourier *courier = &State()->courier;

    if (!courier->active)
        return FALSE;
    return (before != 0 && (before == courier->sender || before == courier->recipient))
        || (after != 0 && (after == courier->sender || after == courier->recipient));
}

// The stamp's bits, 5 to an open slot, as far as the open slots go. With none open (day 1) nothing is stamped.
#define STAMP_SLOTS 6   // 30 bits

static bool8 SlotsHoldStamp(u32 stamp)
{
    const struct NotableHauntSlot *slots = State()->slots;
    u32 i;

    if (slots[0].haunt == 0)
        return FALSE;
    for (i = 0; i < STAMP_SLOTS && slots[i].haunt != 0; i++)
    {
        if (slots[i].stamp != ((stamp >> (5 * i)) & 0x1F))
            return FALSE;
    }
    return TRUE;
}

static void UpdatePlacement(bool8 always)
{
    struct NotableHauntPlacement placement;
    struct NotableHauntSlot before[NOTABLE_HAUNT_OPEN_SLOTS];
    struct NotableHauntSlot *slots = State()->slots;
    u32 i, j, day = DailySlots_GetStampedDay(), worldProgress = NotableHaunts_GetWorldProgress();
    u32 stamp;

    // A quest in progress keeps its trainer at their haunt until it ends: a walk, and a battle whose return to the
    // field loads the map (its experience can move world progress) before the quest's end reads the slot.
    if (NotableHaunts_GetQuestInProgress() != HAUNT_IN_PROGRESS_NONE)
        return;
    // Most map loads change nothing placement reads: the saved placement stands (a recompute takes most of a
    // frame).
    stamp = NotableHaunts_PlacementStamp(day, worldProgress);
    if (!always && SlotsHoldStamp(stamp))
        return;
    NotableHaunts_ComputePlacement(day, worldProgress, &placement);
    memcpy(before, slots, sizeof(before));
    memset(slots, 0, sizeof(before));
    for (i = 0; i < placement.count; i++)
    {
        const struct NotableHauntSlot *old = NULL;

        for (j = 0; j < NOTABLE_HAUNT_OPEN_SLOTS; j++)
        {
            if (before[j].haunt == placement.haunt[i])
                old = &before[j];
        }
        if (old != NULL && old->characterId == placement.characterId[i])
        {
            // The same trainer, open again today: the placement goes on, with its claim and bits.
            slots[i] = *old;
            continue;
        }
        // A new placement starts with every per-placement bit clear.
        slots[i].haunt = placement.haunt[i];
        slots[i].characterId = placement.characterId[i];
        if (TouchesParcel(old != NULL ? old->characterId : 0, placement.characterId[i]))
            State()->courier.trail = FALSE;
    }
    for (i = 0; i < placement.count; i++)
        slots[i].stamp = i < STAMP_SLOTS ? (stamp >> (5 * i)) & 0x1F : 0;
    // A haunt that closed lost its trainer too.
    for (j = 0; j < NOTABLE_HAUNT_OPEN_SLOTS; j++)
    {
        if (before[j].haunt != 0 && !NotableHaunts_IsOpen(before[j].haunt) && TouchesParcel(before[j].characterId, 0))
            State()->courier.trail = FALSE;
    }
}

void NotableHaunts_UpdatePlacement(void)
{
    UpdatePlacement(FALSE);
}

void NotableHaunts_RecomputePlacement(void)
{
    UpdatePlacement(TRUE);
}

#endif // IS_WAYFARER
