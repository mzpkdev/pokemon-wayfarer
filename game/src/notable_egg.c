#include "global.h"
#include "challenge_menu.h"
#include "daycare.h"
#include "event_data.h"
#include "notable_egg.h"
#include "notable_haunt_talk.h"
#include "notable_haunts.h"
#include "notable_trainers.h"
#include "nuzlocke.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "constants/moves.h"
#include "constants/notable_haunts.h"

#if IS_WAYFARER

// Keeps an egg's personality apart from the other per-trainer POKéMON the haunts derive, such as
// Trade's received filler.
#define NOTABLE_EGG_PERSONALITY_SALT 0x45676753 // "Eggs"

// The authored species is read, as the battle snapshot reads it: the snapshot only steps a slot down
// its own line, which breeding walks back anyway, so world progress plays no part.
u16 GetNotableEggSpecies(const struct NotableTrainer *trainer)
{
    u32 slot;
    u16 species;

    if (trainer == NULL)
        return SPECIES_NONE;
    // The filler slot Trade's offer names; slot 0 is always an ace, so 0 is none.
    slot = NotableHaunt_FillerSlot(trainer);
    if (slot == 0)
        return SPECIES_NONE;
    species = trainer->roster[slot].species;
    if (species == SPECIES_NONE || !IsSpeciesEnabled(species))
        return SPECIES_NONE;
    return GetBreedingOffspringSpecies(species);
}

static bool32 IsEggMoveOf(u16 species, u16 move)
{
    const u16 *eggMoves = GetSpeciesEggMoves(species);
    u32 i;

    for (i = 0; eggMoves[i] != MOVE_UNAVAILABLE; i++)
    {
        if (eggMoves[i] == move)
            return TRUE;
    }
    return FALSE;
}

u16 GetNotableEggMove(const struct NotableTrainer *trainer, struct Pokemon *egg)
{
    u16 species = GetMonData(egg, MON_DATA_SPECIES);
    u32 i;

    if (trainer == NULL || trainer->movePool == NULL)
        return MOVE_NONE;
    for (i = 0; i < trainer->movePoolCount; i++)
    {
        u16 move = trainer->movePool[i].move;
        if (move != MOVE_NONE && IsEggMoveOf(species, move) && !MonKnowsMove(egg, move))
            return move;
    }
    return MOVE_NONE;
}

// A 32-bit integer finalizer: every input bit moves about half the output bits.
static u32 MixBits(u32 value)
{
    value ^= value >> 16;
    value *= 0x7FEB352D;
    value ^= value >> 15;
    value *= 0x846CA68B;
    value ^= value >> 16;
    return value;
}

u32 GetNotableEggPersonality(u8 characterId, u8 count)
{
    return MixBits(NOTABLE_EGG_PERSONALITY_SALT ^ ((u32)characterId << 8) ^ count);
}

bool32 CreateNotableEgg(struct Pokemon *mon, u8 characterId, u8 count)
{
    return CreateNotableEggFrom(mon, GetNotableTrainerById(characterId), count);
}

bool32 CreateNotableEggFrom(struct Pokemon *mon, const struct NotableTrainer *trainer, u8 count)
{
    u16 species = GetNotableEggSpecies(trainer);
    u16 move;
    bool8 isShiny = FALSE;

    if (species == SPECIES_NONE || count == 0 || count > NOTABLE_HAUNT_EGG_CAP)
        return FALSE;
    CreateEggWithPersonality(mon, species, GetNotableEggPersonality(trainer->characterId, count));
    // Shininess is stored against the OT ID, so it is cleared once the player's OT is set, as giving
    // sets it again unchanged.
    SetMonData(mon, MON_DATA_OT_NAME, gSaveBlock2Ptr->playerName);
    SetMonData(mon, MON_DATA_OT_GENDER, &gSaveBlock2Ptr->playerGender);
    SetMonData(mon, MON_DATA_OT_ID, gSaveBlock2Ptr->playerTrainerId);
    SetMonData(mon, MON_DATA_IS_SHINY, &isShiny);
    // The trainer's touch, added as the Day Care adds an inherited egg move.
    move = GetNotableEggMove(trainer, mon);
    if (move != MOVE_NONE && GiveMoveToMon(mon, move) == MON_HAS_MAX_MOVES)
        DeleteFirstMoveAndGiveMoveToMon(mon, move);
    return TRUE;
}

bool32 CanNotableTrainerGiveEgg(u8 characterId)
{
    if (IsNuzlockeActive() || IsNuzlockeEasyActive() || IsOneTypeChallengeActive())
        return FALSE;
    if (NotableHaunts_IsEggOutstanding(characterId) || NotableHaunts_GetEggsGiven(characterId) >= NOTABLE_HAUNT_EGG_CAP)
        return FALSE;
    return GetNotableEggSpecies(GetNotableTrainerById(characterId)) != SPECIES_NONE;
}

enum
{
    MATCH_NONE,
    MATCH_EGG,
    MATCH_HATCHLING,
};

// Personality and OT ID sit unencrypted in the header, so a slot that isn't a match costs two compares.
static u32 MatchBoxMon(struct BoxPokemon *boxMon, u32 personality, u32 otId)
{
    if (boxMon->personality != personality || boxMon->otId != otId
     || !GetBoxMonData(boxMon, MON_DATA_SANITY_HAS_SPECIES))
        return MATCH_NONE;
    if (GetBoxMonData(boxMon, MON_DATA_IS_EGG))
        return MATCH_EGG;
    // Hatching sets met level 0; a POKéMON caught or traded has its met level.
    if (GetBoxMonData(boxMon, MON_DATA_MET_LEVEL) == 0)
        return MATCH_HATCHLING;
    return MATCH_NONE;
}

static void SetLocation(struct NotableEggLocation *where, u32 box, u32 position)
{
    if (where != NULL)
    {
        where->box = box;
        where->position = position;
    }
}

// A hatchling anywhere wins over an egg, so a hatched follow-up plays as soon as one exists.
u32 FindNotableEgg(u8 characterId, struct NotableEggLocation *where)
{
    u32 personality, otId, box, position, match, found = NOTABLE_EGG_GONE;

    SetLocation(where, NOTABLE_EGG_IN_PARTY, 0);
    if (!NotableHaunts_IsEggOutstanding(characterId))
        return NOTABLE_EGG_GONE;
    personality = GetNotableEggPersonality(characterId, NotableHaunts_GetEggsGiven(characterId));
    otId = READ_OTID_FROM_SAVE;

    for (position = 0; position < PARTY_SIZE; position++)
    {
        match = MatchBoxMon(&gPlayerParty[position].box, personality, otId);
        if (match == MATCH_HATCHLING)
        {
            SetLocation(where, NOTABLE_EGG_IN_PARTY, position);
            return NOTABLE_EGG_HATCHLING;
        }
        if (match == MATCH_EGG && found == NOTABLE_EGG_GONE)
        {
            SetLocation(where, NOTABLE_EGG_IN_PARTY, position);
            found = NOTABLE_EGG_EGG;
        }
    }
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (position = 0; position < IN_BOX_COUNT; position++)
        {
            match = MatchBoxMon(GetBoxedMonPtr(box, position), personality, otId);
            if (match == MATCH_HATCHLING)
            {
                SetLocation(where, box, position);
                return NOTABLE_EGG_HATCHLING;
            }
            if (match == MATCH_EGG && found == NOTABLE_EGG_GONE)
            {
                SetLocation(where, box, position);
                found = NOTABLE_EGG_EGG;
            }
        }
    }
    // An egg can't be left at the Day Care, so only a hatchling counts there.
    for (position = 0; position < DAYCARE_MON_COUNT; position++)
    {
        if (MatchBoxMon(&gSaveBlock1Ptr->daycare.mons[position].mon, personality, otId) == MATCH_HATCHLING)
        {
            SetLocation(where, NOTABLE_EGG_IN_DAYCARE, position);
            return NOTABLE_EGG_HATCHLING;
        }
    }
    return found;
}

bool8 NotableEgg_CanPropose(void)
{
    return CanNotableTrainerGiveEgg(gSpecialVar_0x8004);
}

// Gives the next egg and counts it, so the gift and the trainer's state change together. The haunt's
// claim and follow-up bits are the calling script's, set right after this in the same script.
u16 NotableEgg_Give(void)
{
    u8 characterId = gSpecialVar_0x8004;
    u8 count;
    u8 result;
    struct Pokemon mon;

    if (!CanNotableTrainerGiveEgg(characterId))
        return MON_CANT_GIVE;
    count = NotableHaunts_GetEggsGiven(characterId) + 1;
    if (!CreateNotableEgg(&mon, characterId, count))
        return MON_CANT_GIVE;
    // A party limit of 1 sends the egg to the PC, as the giveegg command does.
    if (GetMaxPartySize() == 1)
        result = CopyMonToPC(&mon);
    else
        result = GiveCapturedMonToPlayer(&mon);
    if (result != MON_CANT_GIVE)
    {
        NotableHaunts_SetEggsGiven(characterId, count);
        NotableHaunts_SetEggOutstanding(characterId, TRUE);
    }
    return result;
}

u16 NotableEgg_Find(void)
{
    return FindNotableEgg(gSpecialVar_0x8004, NULL);
}

// The player gives the egg back: it leaves the party or its box, and the egg is settled.
bool8 NotableEgg_TakeBack(void)
{
    u8 characterId = gSpecialVar_0x8004;
    struct NotableEggLocation where;

    if (FindNotableEgg(characterId, &where) != NOTABLE_EGG_EGG)
        return FALSE;
    if (where.box == NOTABLE_EGG_IN_PARTY)
    {
        ZeroMonData(&gPlayerParty[where.position]);
        CompactPartySlots();
        CalculatePlayerPartyCount();
    }
    else
    {
        ZeroBoxMonAt(where.box, where.position);
    }
    NotableHaunts_SetEggOutstanding(characterId, FALSE);
    return TRUE;
}

// The eggs-given count stays, so the trainer's next egg is a new one.
void NotableEgg_Settle(void)
{
    NotableHaunts_SetEggOutstanding(gSpecialVar_0x8004, FALSE);
}

#endif // IS_WAYFARER
