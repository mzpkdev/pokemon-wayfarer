#include "global.h"
#include "notable_trade.h"

#if IS_WAYFARER

#include "battle.h"
#include "battle_ai_util.h"
#include "battle_main.h"
#include "challenge_menu.h"
#include "data.h"
#include "event_data.h"
#include "item.h"
#include "mail.h"
#include "notable_haunt_talk.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "notable_moves.h"
#include "notable_swap_battle.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "wayfarer_daily_slots.h"
#include "constants/characters.h"
#include "constants/event_objects.h"
#include "constants/form_change_types.h"
#include "constants/items.h"
#include "constants/party_menu.h"
#include "constants/pokeball.h"
#include "constants/region_map_sections.h"

// The haunts spec's Trade, Trade-back and Trade engine. See notable_trade.h for the script flow.

#define LINE_VALUE_MAX_DEPTH 4
#define FILLER_PERSONALITY_SEED 0x54524144 // "TRAD"
#define FILLER_IV_MIN 10

// --- Line values ------------------------------------------------------------------------------------------------

static bool32 IsBattleOnlyForm(u16 species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];

    return info->isMegaEvolution || info->isPrimalReversion || info->isUltraBurst || info->isGigantamax
        || info->isTeraForm || info->isTotem;
}

static bool32 IsLineTarget(u16 species)
{
    return species != SPECIES_NONE && species < NUM_SPECIES && IsSpeciesEnabled(species) && !IsBattleOnlyForm(species);
}

static u16 LineValueAt(u16 species, u32 depth)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(species);
    u16 best = 0;
    bool32 evolves = FALSE;
    u32 i;

    if (evolutions != NULL && depth < LINE_VALUE_MAX_DEPTH)
    {
        for (i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
        {
            u16 value;
            if (!IsLineTarget(evolutions[i].targetSpecies))
                continue;
            evolves = TRUE;
            value = LineValueAt(evolutions[i].targetSpecies, depth + 1);
            if (value > best)
                best = value;
        }
    }
    return evolves ? best : GetTotalBaseStat(species);
}

u16 GetSpeciesLineValue(u16 species)
{
    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return 0;
    return LineValueAt(species, 0);
}

// --- The offer and the received filler --------------------------------------------------------------------------

static const struct NotableTrainer *TradeTrainer(u8 characterId)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);

    // Tate & Liza battle as a pair and are never placed at a haunt.
    if (trainer == NULL || trainer->isDoubleBattle)
        return NULL;
    return trainer;
}

u8 NotableTrade_OfferSlot(u8 characterId)
{
    const struct NotableTrainer *trainer = TradeTrainer(characterId);

    return trainer != NULL ? NotableHaunt_FillerSlot(trainer) : 0;
}

u16 NotableTrade_SlotSpecies(u8 characterId, u8 slot)
{
    const struct NotableTrainer *trainer = TradeTrainer(characterId);

    if (trainer == NULL || slot == 0)
        return SPECIES_NONE;
    // As the talk flow's proposal names it.
    return GetNotableTrainerSlotSpecies(trainer, slot, NotableHaunts_GetWorldProgress());
}

u16 NotableTrade_OfferSpecies(u8 characterId)
{
    return NotableTrade_SlotSpecies(characterId, NotableTrade_OfferSlot(characterId));
}

u32 NotableTrade_FillerPersonality(u8 characterId, u8 slot)
{
    u32 otId = NotableSwap_AceOtId(characterId);
    u32 attempt = 0;
    u32 personality;

    do
        personality = Hash32(FILLER_PERSONALITY_SEED, characterId, slot, attempt++, 0);
    while (GET_SHINY_VALUE(otId, personality) < SHINY_ODDS);
    return personality;
}

// The trainer's name cut to maxLength characters, ended with EOS at dst[maxLength] at the latest.
static void BufferTrainerName(u8 characterId, u8 *dst, u32 maxLength)
{
    const u8 *name = GetTrainerNameFromId(GetNotableTrainerEncounterForCharacter(characterId));
    u32 i;

    for (i = 0; i < maxLength && name[i] != EOS; i++)
        dst[i] = name[i];
    dst[i] = EOS;
}

u32 NotableTrade_FillerIVs(u8 characterId, u8 slot)
{
    u32 ivs = 0, i;
    bool32 allMax = TRUE;

    // From the personality's seed: each IV 10 to 31, as the in-game trades' are, and never all 31.
    for (i = 0; i < NUM_STATS; i++)
    {
        u32 iv = FILLER_IV_MIN + Hash32(FILLER_PERSONALITY_SEED, characterId, slot, i, 1) % (MAX_PER_STAT_IVS - FILLER_IV_MIN + 1);
        if (iv != MAX_PER_STAT_IVS)
            allMax = FALSE;
        ivs |= iv << (5 * i);
    }
    if (allMax)
        ivs ^= 1;   // HP 30
    return ivs;
}

static void SetIVsFollowingChallenge(struct Pokemon *mon, u32 ivs)
{
    // As other gifts do: the Max party IVs challenge decides the IVs of every POKéMON the player receives.
    if (gSaveBlock3Ptr->challengeSettings.tx_Challenges_MaxPartyIVs == 0)
        SetMonData(mon, MON_DATA_IVS, &ivs);
    else
        SetBoxMonIVs(&mon->box, USE_RANDOM_IVS);
}

void NotableTrade_BuildFillerAt(u8 characterId, u8 slot, u8 level, struct Pokemon *mon)
{
    const struct NotableTrainer *trainer = TradeTrainer(characterId);
    u16 species = StepDownSpeciesToLevel(NotableTrade_SlotSpecies(characterId, slot), level);
    metloc_u8_t metLocation = METLOC_IN_GAME_TRADE;
    u32 ball = BALL_POKE;
    u32 data;

    ZeroMonData(mon);
    if (trainer == NULL || species == SPECIES_NONE)
        return;
    CreateMon(mon, species, level, NotableTrade_FillerPersonality(characterId, slot),
              OTID_STRUCT_PRESET(NotableSwap_AceOtId(characterId)));
    // The Swap battle's owner: the trainer's fixed OT ID, their name cut to an OT name, and their gender.
    NotableSwap_SetAceOwner(mon, GetNotableTrainerEncounterForCharacter(characterId), characterId);
    data = FALSE;
    SetMonData(mon, MON_DATA_IS_SHINY, &data);
    data = GetNotableTrainerSlotAbilityNum(&trainer->roster[slot], species);
    SetMonData(mon, MON_DATA_ABILITY_NUM, &data);
    data = trainer->roster[slot].nature;
    SetMonData(mon, MON_DATA_HIDDEN_NATURE, &data);
    SetIVsFollowingChallenge(mon, NotableTrade_FillerIVs(characterId, slot));
    GiveMonInitialMoveset(mon);
    SetMonData(mon, MON_DATA_POKEBALL, &ball);
    SetMonData(mon, MON_DATA_MET_LOCATION, &metLocation);
    CalculateMonStats(mon);
}

void NotableTrade_BuildFiller(u8 characterId, u8 level, struct Pokemon *mon)
{
    NotableTrade_BuildFillerAt(characterId, NotableTrade_OfferSlot(characterId), level, mon);
}

// --- The pick ---------------------------------------------------------------------------------------------------

static s32 PartyIndexOf(const struct BoxPokemon *boxmon)
{
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++)
        if (boxmon == &gPlayerParty[i].box)
            return i;
    return -1;
}

static bool32 IsAble(struct Pokemon *mon)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

    return species != SPECIES_NONE && species != SPECIES_EGG && GetMonData(mon, MON_DATA_HP) != 0;
}

// A party member that is neither an Egg nor the player's last able POKéMON.
static bool32 CanGiveAway(s32 partyIndex)
{
    u32 species;
    s32 i;

    if (partyIndex < 0)
        return FALSE;
    species = GetMonData(&gPlayerParty[partyIndex], MON_DATA_SPECIES_OR_EGG);
    if (species == SPECIES_NONE || species == SPECIES_EGG)
        return FALSE;
    if (!IsAble(&gPlayerParty[partyIndex]))
        return TRUE;
    for (i = 0; i < PARTY_SIZE; i++)
        if (i != partyIndex && IsAble(&gPlayerParty[i]))
            return TRUE;
    return FALSE;
}

// The species the POKéMON becomes once its held item is taken: an item-held form (an Arceus plate, a Giratina orb)
// reverts, so the pick and the value check judge the POKéMON the trainer receives.
static u16 SpeciesWithoutHeldItem(const struct BoxPokemon *boxmon)
{
    struct BoxPokemon copy = *boxmon;
    u16 item = ITEM_NONE;

    SetBoxMonData(&copy, MON_DATA_HELD_ITEM, &item);
    TryBoxMonFormChange(&copy, FORM_CHANGE_ITEM_HOLD);
    return GetBoxMonData(&copy, MON_DATA_SPECIES);
}

// A fused form (Kyurem-Black or White, Necrozma's Dusk Mane or Dawn Wings, a Calyrex rider), whose partner waits
// in storage to be unfused.
bool32 NotableTrade_IsFusedSpecies(u16 species)
{
    const struct Fusion *fusions;
    u32 i;

    if (species >= NUM_SPECIES || (fusions = gFusionTablePointers[species]) == NULL)
        return FALSE;
    for (i = 0; fusions[i].fusionStorageIndex != FUSION_TERMINATOR; i++)
        if (fusions[i].fusingIntoMon == species)
            return TRUE;
    return FALSE;
}

// The types of the trainer's ace slots' authored species, as placement's score reads them.
static u32 AceTypeMask(const struct NotableTrainer *trainer)
{
    u32 mask = 0, slot;

    for (slot = 0; slot < PARTY_SIZE; slot++)
    {
        u16 species = trainer->roster[slot].species;
        if ((trainer->aceMask & (1 << slot)) && species != SPECIES_NONE)
            mask |= (1u << gSpeciesInfo[species].types[0]) | (1u << gSpeciesInfo[species].types[1]);
    }
    return mask;
}

u32 NotableTrade_AceTypes(u8 characterId)
{
    const struct NotableTrainer *trainer = TradeTrainer(characterId);

    return trainer != NULL ? AceTypeMask(trainer) : 0;
}

static bool32 IsReceivedFiller(struct Pokemon *mon, u8 characterId, u8 slot)
{
    u8 name[PLAYER_NAME_LENGTH + 1];
    u8 expected[PLAYER_NAME_LENGTH + 1];

    if (GetMonData(mon, MON_DATA_PERSONALITY) != NotableTrade_FillerPersonality(characterId, slot)
     || GetMonData(mon, MON_DATA_OT_ID) != NotableSwap_AceOtId(characterId))
        return FALSE;
    GetMonData(mon, MON_DATA_OT_NAME, name);
    BufferTrainerName(characterId, expected, PLAYER_NAME_LENGTH);
    return StringCompare(name, expected) == 0;
}

bool32 NotableTrade_CanPick(struct BoxPokemon *boxmon, u8 characterId)
{
    const struct NotableTrainer *trainer = TradeTrainer(characterId);
    const struct NotableTradedSlot *record;
    s32 partyIndex = PartyIndexOf(boxmon);
    u16 species;

    if (trainer == NULL || !CanGiveAway(partyIndex))
        return FALSE;
    record = NotableTrade_FindRecord(characterId);
    if (record != NULL)
        return IsReceivedFiller(&gPlayerParty[partyIndex], characterId, record->slot - 1);
    species = SpeciesWithoutHeldItem(boxmon);
    return (AceTypeMask(trainer) & ((1u << gSpeciesInfo[species].types[0]) | (1u << gSpeciesInfo[species].types[1]))) != 0;
}

// A regional form is its own line: both species are of the same region's form, or neither is a regional one.
static bool32 IsSameRegionalLine(u16 a, u16 b)
{
    const struct SpeciesInfo *x = &gSpeciesInfo[a], *y = &gSpeciesInfo[b];

    return x->isAlolanForm == y->isAlolanForm && x->isGalarianForm == y->isGalarianForm
        && x->isHisuianForm == y->isHisuianForm && x->isPaldeanForm == y->isPaldeanForm;
}

bool32 NotableTrade_CanPickWanted(struct BoxPokemon *boxmon, u16 wantedSpecies)
{
    s32 partyIndex = PartyIndexOf(boxmon);
    u16 species;

    if (wantedSpecies == SPECIES_NONE || wantedSpecies >= NUM_SPECIES || !CanGiveAway(partyIndex))
        return FALSE;
    species = SpeciesWithoutHeldItem(boxmon);
    return SpeciesToNationalPokedexNum(species) == SpeciesToNationalPokedexNum(wantedSpecies)
        && IsSameRegionalLine(species, wantedSpecies);
}


// --- Traded-slot records ----------------------------------------------------------------------------------------

static struct NotableTradedSlot *Records(void)
{
    return gPokemonStoragePtr->notableTradedSlots;
}

struct NotableTradedSlot *NotableTrade_FindRecord(u8 characterId)
{
    struct NotableTradedSlot *records = Records();
    u32 i;

    if (characterId == 0)
        return NULL;
    for (i = 0; i < NOTABLE_TRADE_RECORD_COUNT; i++)
        if (records[i].slot != 0 && records[i].characterId == characterId)
            return &records[i];
    return NULL;
}

static struct NotableTradedSlot *FreeRecord(void)
{
    struct NotableTradedSlot *records = Records();
    u32 i;

    for (i = 0; i < NOTABLE_TRADE_RECORD_COUNT; i++)
        if (records[i].slot == 0)
            return &records[i];
    return NULL;
}

u32 NotableTrade_CountRecords(void)
{
    const struct NotableTradedSlot *records = Records();
    u32 i, count = 0;

    for (i = 0; i < NOTABLE_TRADE_RECORD_COUNT; i++)
        if (records[i].slot != 0)
            count++;
    return count;
}

void NotableTrade_ResetRecords(void)
{
    memset(Records(), 0, sizeof(gPokemonStoragePtr->notableTradedSlots));
}

// A name as the record holds it: up to the field's length, then EOS to its end.
static void CopyNameToRecord(u8 *dst, const u8 *src, u32 length)
{
    u32 i;
    bool32 ended = FALSE;

    for (i = 0; i < length; i++)
    {
        if (src[i] == EOS)
            ended = TRUE;
        dst[i] = ended ? EOS : src[i];
    }
}

static void CopyNameFromRecord(u8 *dst, const u8 *src, u32 length)
{
    memcpy(dst, src, length);
    dst[length] = EOS;
}

// Ended within its length: not empty, and nothing but EOS after its first EOS.
static bool32 IsRecordNameValid(const u8 *name, u32 length)
{
    u32 i;
    bool32 ended = FALSE;

    if (name[0] == EOS)
        return FALSE;
    for (i = 0; i < length; i++)
    {
        if (name[i] == EOS)
            ended = TRUE;
        else if (ended)
            return FALSE;
    }
    return TRUE;
}

static bool32 IsRecordSpeciesValid(u16 species)
{
    return IsLineTarget(species) && species != SPECIES_EGG;
}

static bool32 IsFillerSlot(const struct NotableTrainer *trainer, u32 slot)
{
    return slot >= 2 && slot <= PARTY_SIZE && !(trainer->aceMask & (1 << (slot - 1)))
        && trainer->roster[slot - 1].species != SPECIES_NONE;
}

u8 NotableTrade_ReceivedFillerSlot(struct Pokemon *mon, u8 characterId)
{
    const struct NotableTrainer *trainer = TradeTrainer(characterId);
    u8 slot;

    for (slot = 1; trainer != NULL && slot < PARTY_SIZE; slot++)
        if (IsFillerSlot(trainer, slot + 1) && IsReceivedFiller(mon, characterId, slot))
            return slot;
    return 0;
}

void NotableTrade_PruneRecords(void)
{
    struct NotableTradedSlot *records = Records();
    u32 i;

    for (i = 0; i < NOTABLE_TRADE_RECORD_COUNT; i++)
    {
        const struct NotableTrainer *trainer;
        struct NotableTradedSlot *record = &records[i];

        // A free record, or a slot out of range, is the checks' to judge.
        if (record->slot < 2 || record->slot > PARTY_SIZE)
            continue;
        // Freed: the trainer is gone, the species is gone or now an Egg or a battle-only form, or the slot is no
        // longer a filler. The slot reverts to its authored filler; nothing is paid back.
        trainer = TradeTrainer(record->characterId);
        if (trainer == NULL || !IsRecordSpeciesValid(record->species) || !IsFillerSlot(trainer, record->slot))
            memset(record, 0, sizeof(*record));
    }
}

static bool32 IsZero(const void *data, u32 size)
{
    const u8 *bytes = data;
    u32 i;

    for (i = 0; i < size; i++)
        if (bytes[i] != 0)
            return FALSE;
    return TRUE;
}

bool8 NotableTrade_AreRecordsValid(void)
{
    const struct NotableTradedSlot *records = Records();
    u8 characterSeen[(NOTABLE_TRAINER_COUNT + 8) / 8] = {0};
    u32 i;

    for (i = 0; i < NOTABLE_TRADE_RECORD_COUNT; i++)
    {
        const struct NotableTradedSlot *record = &records[i];

        if (record->slot == 0)
        {
            if (!IsZero(record, sizeof(*record)))
                return FALSE;
            continue;
        }
        if (TradeTrainer(record->characterId) == NULL || (characterSeen[record->characterId / 8] & (1 << (record->characterId % 8))))
            return FALSE;
        characterSeen[record->characterId / 8] |= 1 << (record->characterId % 8);
        if (record->slot < 2 || record->slot > PARTY_SIZE || record->tradeLevel < 1 || record->tradeLevel > MAX_LEVEL
         || record->nature >= NUM_NATURES || record->abilityNum >= NUM_ABILITY_SLOTS || record->ball >= POKEBALL_COUNT
         || !IsRecordSpeciesValid(record->species)
         || !IsRecordNameValid(record->nickname, POKEMON_NAME_LENGTH) || !IsRecordNameValid(record->otName, PLAYER_NAME_LENGTH)
         || !IsZero(record->reserved, sizeof(record->reserved)))
            return FALSE;
    }
    return TRUE;
}

static void WriteRecord(struct NotableTradedSlot *record, struct Pokemon *mon, u8 characterId, u8 slot, u8 tradeLevel)
{
    u8 name[POKEMON_NAME_BUFFER_SIZE];

    memset(record, 0, sizeof(*record));
    record->personality = GetMonData(mon, MON_DATA_PERSONALITY);
    record->otId = GetMonData(mon, MON_DATA_OT_ID);
    record->species = GetMonData(mon, MON_DATA_SPECIES);
    GetMonData(mon, MON_DATA_OT_NAME, name);
    CopyNameToRecord(record->otName, name, PLAYER_NAME_LENGTH);
    GetMonData(mon, MON_DATA_NICKNAME, name);
    CopyNameToRecord(record->nickname, name, POKEMON_NAME_LENGTH);
    record->ivs = GetMonData(mon, MON_DATA_IVS);
    record->abilityNum = GetMonData(mon, MON_DATA_ABILITY_NUM);
    record->characterId = characterId;
    record->slot = slot + 1;
    record->tradeLevel = tradeLevel;
    record->nature = GetMonData(mon, MON_DATA_HIDDEN_NATURE);
    record->shiny = GetMonData(mon, MON_DATA_IS_SHINY);
    record->otGender = GetMonData(mon, MON_DATA_OT_GENDER);
    record->ball = GetMonData(mon, MON_DATA_POKEBALL);
    record->language = GetMonData(mon, MON_DATA_LANGUAGE);
}

// The record's POKéMON as the species at the level: everything the record holds (personality, OT, nickname, IVs,
// ability, nature, shininess, ball, language), nothing else.
static void CreateFromRecord(const struct NotableTradedSlot *record, u16 species, u8 level, struct Pokemon *mon)
{
    u8 name[POKEMON_NAME_BUFFER_SIZE];
    u32 data;

    ZeroMonData(mon);
    CreateMon(mon, species, level, record->personality, OTID_STRUCT_PRESET(record->otId));
    CopyNameFromRecord(name, record->nickname, POKEMON_NAME_LENGTH);
    // A POKéMON never nicknamed takes its new species' name, as an evolution would give it.
    if (species != record->species && StringCompare(name, GetSpeciesName(record->species)) == 0)
        StringCopy(name, GetSpeciesName(species));
    SetMonData(mon, MON_DATA_NICKNAME, name);
    CopyNameFromRecord(name, record->otName, PLAYER_NAME_LENGTH);
    SetMonData(mon, MON_DATA_OT_NAME, name);
    data = record->otGender;
    SetMonData(mon, MON_DATA_OT_GENDER, &data);
    data = record->shiny;
    SetMonData(mon, MON_DATA_IS_SHINY, &data);
    data = record->ivs;
    SetMonData(mon, MON_DATA_IVS, &data);
    data = record->abilityNum;
    SetMonData(mon, MON_DATA_ABILITY_NUM, &data);
    data = record->nature;
    SetMonData(mon, MON_DATA_HIDDEN_NATURE, &data);
    data = record->ball;
    SetMonData(mon, MON_DATA_POKEBALL, &data);
    data = record->language;
    SetMonData(mon, MON_DATA_LANGUAGE, &data);
}

// The player's POKéMON back from its record, at the level of the filler handed back (never below the trade level),
// at the stage the forward rule reaches, with its level-up moveset and no held item.
static void BuildFromRecord(const struct NotableTradedSlot *record, u8 level, struct Pokemon *mon)
{
    metloc_u8_t metLocation = METLOC_IN_GAME_TRADE;

    if (level < record->tradeLevel)
        level = record->tradeLevel;
    CreateFromRecord(record, EvolveSpeciesForwardToLevel(record->species, level, record->personality), level, mon);
    GiveMonInitialMoveset(mon);
    SetMonData(mon, MON_DATA_MET_LOCATION, &metLocation);
    CalculateMonStats(mon);
}

// --- The traded slot on the trainer's team -----------------------------------------------------------------------

static const struct NotableTradedSlot *TradedRecordAt(u8 characterId, u32 slot)
{
    const struct NotableTradedSlot *record = NotableTrade_FindRecord(characterId);

    return record != NULL && record->slot == slot + 1 ? record : NULL;
}

bool32 NotableTrade_IsTradedSlot(u8 characterId, u32 slot)
{
    return TradedRecordAt(characterId, slot) != NULL;
}

u16 NotableTrade_TradedSpecies(u8 characterId, u32 slot, u8 memberLevel)
{
    const struct NotableTradedSlot *record = TradedRecordAt(characterId, slot);

    if (record == NULL)
        return SPECIES_NONE;
    return EvolveSpeciesForwardToLevel(record->species, memberLevel, record->personality);
}

u16 NotableTrade_TradedObjectFlags(u8 characterId, u32 slot, u16 species)
{
    const struct NotableTrainer *trainer = TradeTrainer(characterId);
    const struct NotableTradedSlot *record = TradedRecordAt(characterId, slot);
    u16 flags = 0;

    if (trainer == NULL || record == NULL || (trainer->aceMask & (1 << slot)) || species == SPECIES_NONE
     || species >= NUM_SPECIES)
        return 0;
    if (record->shiny)
        flags |= OBJ_EVENT_MON_SHINY;
#if P_GENDER_DIFFERENCES
    // Only with a female palette: the follower palette's tag carries the bit only then, and the haunt's palette count
    // matches tags.
    if (gSpeciesInfo[species].overworldShinyPaletteFemale != NULL
     && GetGenderFromSpeciesAndPersonality(species, record->personality) == MON_FEMALE)
        flags |= OBJ_EVENT_MON_FEMALE;
#endif
    return flags;
}

void NotableTrade_ApplyTradedIdentity(u8 characterId, struct Pokemon *mon)
{
    const struct NotableTradedSlot *record = NotableTrade_FindRecord(characterId);
    u16 moves[MAX_MON_MOVES], species, heldItem;
    u8 evs[NUM_STATS], level, friendship, teraType, dynamaxLevel, gigantamax;
    u32 i, hp;

    if (record == NULL || mon == NULL || (species = GetMonData(mon, MON_DATA_SPECIES)) == SPECIES_NONE)
        return;
    // What the trainer's team gave the member: the slot's level, moves, held item and EVs, and the gimmicks.
    level = GetMonData(mon, MON_DATA_LEVEL);
    for (i = 0; i < MAX_MON_MOVES; i++)
        moves[i] = GetMonData(mon, MON_DATA_MOVE1 + i);
    heldItem = GetMonData(mon, MON_DATA_HELD_ITEM);
    for (i = 0; i < NUM_STATS; i++)
        evs[i] = GetMonData(mon, MON_DATA_HP_EV + i);
    friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
    teraType = GetMonData(mon, MON_DATA_TERA_TYPE);
    dynamaxLevel = GetMonData(mon, MON_DATA_DYNAMAX_LEVEL);
    gigantamax = GetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR);
    CreateFromRecord(record, species, level, mon);
    for (i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(mon, moves[i], i);
    SetMonData(mon, MON_DATA_HELD_ITEM, &heldItem);
    for (i = 0; i < NUM_STATS; i++)
        SetMonData(mon, MON_DATA_HP_EV + i, &evs[i]);
    SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
    SetMonData(mon, MON_DATA_TERA_TYPE, &teraType);
    SetMonData(mon, MON_DATA_DYNAMAX_LEVEL, &dynamaxLevel);
    SetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR, &gigantamax);
    CalculateMonStats(mon);
    hp = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &hp);
}

// --- The scene --------------------------------------------------------------------------------------------------

void NotableTrade_BufferScenePartner(u8 *dst, u32 maxLength)
{
    BufferTrainerName(gSpecialVar_0x8005 - NOTABLE_TRADE_SCENE, dst, maxLength);
}

// --- Specials ---------------------------------------------------------------------------------------------------

static u8 Character(void)
{
    return gSpecialVar_0x8006;
}

// A trade hands the player a POKéMON the run didn't choose, so a Nuzlocke (either mode) or One-Type run has none.
bool32 NotableTrade_IsAllowed(u8 characterId)
{
    return TradeTrainer(characterId) != NULL && !NotableInteractions_IsNuzlockeRun() && !IsOneTypeChallengeActive();
}

static bool32 IsOfferable(u8 characterId)
{
    return NotableTrade_IsAllowed(characterId) && NotableTrade_OfferSlot(characterId) != 0;
}

static struct Pokemon *PickedMon(void)
{
    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return NULL;
    return &gPlayerParty[gSpecialVar_0x8004];
}

u16 NotableTrade_OfferFor(u8 characterId, u8 *name)
{
    const struct NotableTradedSlot *record;

    if (!IsOfferable(characterId))
        return NOTABLE_TRADE_OFFER_NONE;
    record = NotableTrade_FindRecord(characterId);
    if (record != NULL)
    {
        if (name != NULL)
            CopyNameFromRecord(name, record->nickname, POKEMON_NAME_LENGTH);
        return NOTABLE_TRADE_OFFER_TRADE_BACK;
    }
    if (name != NULL)
        StringCopy(name, GetSpeciesName(NotableTrade_OfferSpecies(characterId)));
    return NOTABLE_TRADE_OFFER_TRADE;
}

u16 NotableTrade_GetOffer(void)
{
    return NotableTrade_OfferFor(Character(), gStringVar2);
}

u16 NotableTrade_SetUp(void)
{
    u8 characterId = Character();
    u32 i;

    if (!IsOfferable(characterId))
        return NOTABLE_TRADE_REFUSAL_NO_OFFER;
    if (NotableTrade_FindRecord(characterId) == NULL && FreeRecord() == NULL)
        return NOTABLE_TRADE_REFUSAL_POOL_FULL;
    for (i = 0; i < PARTY_SIZE; i++)
        if (NotableTrade_CanPick(&gPlayerParty[i].box, characterId))
            return NOTABLE_TRADE_REFUSAL_NONE;
    return NOTABLE_TRADE_REFUSAL_NOT_READY;
}

u16 NotableTrade_CheckValue(void)
{
    struct Pokemon *picked = PickedMon();
    u8 characterId = Character();

    if (picked == NULL || !NotableTrade_CanPick(&picked->box, characterId))
        return NOTABLE_TRADE_PICK_UNFAIR;
    // Its partner would be left in storage with no way to unfuse.
    if (NotableTrade_IsFusedSpecies(GetMonData(picked, MON_DATA_SPECIES)))
        return NOTABLE_TRADE_PICK_FUSED;
    // A trade-back is a reversal: nothing is weighed.
    if (NotableTrade_FindRecord(characterId) != NULL)
        return NOTABLE_TRADE_PICK_ACCEPTED;
    if (GetSpeciesLineValue(SpeciesWithoutHeldItem(&picked->box)) < GetSpeciesLineValue(NotableTrade_OfferSpecies(characterId)))
        return NOTABLE_TRADE_PICK_UNFAIR;
    return NOTABLE_TRADE_PICK_ACCEPTED;
}

u16 NotableTrade_TakeHeldItem(void)
{
    struct Pokemon *picked = PickedMon();
    u16 item;

    if (picked == NULL)
        return NOTABLE_TRADE_ITEM_BAG_FULL;
    item = GetMonData(picked, MON_DATA_HELD_ITEM);
    if (ItemIsMail(item))
    {
        // As the party menu's "send to PC": the letter, message and all, goes to the PC mailbox.
        if (TakeMailFromMonAndSave(picked) == MAIL_NONE)
            return NOTABLE_TRADE_ITEM_MAILBOX_FULL;
    }
    else if (item != ITEM_NONE)
    {
        if (!AddBagItem(item, 1))
            return NOTABLE_TRADE_ITEM_BAG_FULL;
        item = ITEM_NONE;
        SetMonData(picked, MON_DATA_HELD_ITEM, &item);
    }
    // An item-held form reverts without its item, as when the party menu takes it.
    TryFormChange(picked, FORM_CHANGE_ITEM_HOLD);
    return NOTABLE_TRADE_ITEM_TAKEN;
}

bool32 NotableTrade_PrepareAt(u8 slot)
{
    struct Pokemon *picked = PickedMon();
    const struct NotableTradedSlot *record;
    const struct NotableTrainer *trainer;
    u8 characterId = Character();
    u8 level;

    if (picked == NULL)
        return FALSE;
    level = GetMonData(picked, MON_DATA_LEVEL);
    record = NotableTrade_FindRecord(characterId);
    if (record != NULL)
    {
        BuildFromRecord(record, level, &gEnemyParty[0]);
    }
    else
    {
        // Only a filler is ever handed over; anything else leaves the scene unprepared.
        trainer = TradeTrainer(characterId);
        if (trainer == NULL || !IsFillerSlot(trainer, slot + 1))
            return FALSE;
        NotableTrade_BuildFillerAt(characterId, slot, level, &gEnemyParty[0]);
    }
    gSpecialVar_0x8005 = NOTABLE_TRADE_SCENE + characterId;
    return TRUE;
}

void NotableTrade_Prepare(void)
{
    NotableTrade_PrepareAt(NotableTrade_OfferSlot(Character()));
}

bool32 NotableTrade_FinishAt(u8 slot)
{
    struct NotableTradedSlot *record;
    u8 characterId = Character();

    // After the scene, gEnemyParty[0] holds the POKéMON the player gave.
    record = NotableTrade_FindRecord(characterId);
    if (record != NULL)
    {
        // Traded back: the slot is its own filler again.
        memset(record, 0, sizeof(*record));
        return TRUE;
    }
    record = FreeRecord();
    if (record == NULL || slot == 0)
        return FALSE;
    WriteRecord(record, &gEnemyParty[0], characterId, slot, GetMonData(&gEnemyParty[0], MON_DATA_LEVEL));
    return TRUE;
}

void NotableTrade_Finish(void)
{
    NotableTrade_FinishAt(NotableTrade_OfferSlot(Character()));
}

#endif // IS_WAYFARER
