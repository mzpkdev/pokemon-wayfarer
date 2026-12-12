#include "global.h"
#include "notable_wanted.h"

#if IS_WAYFARER

#include "event_data.h"
#include "notable_haunts.h"
#include "notable_moves.h"
#include "notable_trade.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "string_util.h"
#include "wild_encounter.h"
#include "constants/rtc.h"
#include "constants/wild_encounter.h"

// The haunts spec's Wanted. See notable_wanted.h for the script flow; the transaction is Trade's (notable_trade.c).

#define MAX_STAGES 8    // stages a slot steps down through, at most

// The best species seen so far by the wanted order: line value descending, then species number ascending.
struct WantedBest
{
    u16 species;
    u16 value;
};

struct WantedSearch
{
    u32 aceTypes;
    struct WantedBest shared;   // the best that shares a type with the aces
    struct WantedBest any;      // the best of any type
    u32 seen[(NUM_SPECIES + 31) / 32];  // each species is valued once
};

static u32 SpeciesTypes(u16 species)
{
    return (1u << gSpeciesInfo[species].types[0]) | (1u << gSpeciesInfo[species].types[1]);
}

static bool32 Outranks(u16 species, u16 value, const struct WantedBest *best)
{
    return best->species == SPECIES_NONE || value > best->value || (value == best->value && species < best->species);
}

static bool32 WasSeen(struct WantedSearch *search, u16 species)
{
    u32 bit = 1u << (species % 32);

    if (search->seen[species / 32] & bit)
        return TRUE;
    search->seen[species / 32] |= bit;
    return FALSE;
}

static void Consider(struct WantedSearch *search, u16 species, u16 value)
{
    if (Outranks(species, value, &search->any))
    {
        search->any.species = species;
        search->any.value = value;
    }
    if ((SpeciesTypes(species) & search->aceTypes) && Outranks(species, value, &search->shared))
    {
        search->shared.species = species;
        search->shared.value = value;
    }
}

// A predecessor's line value: its one evolution's, when that is the stage it steps down from, else its own walk.
static u16 PredecessorLineValue(u16 predecessor, u16 from, u16 fromValue)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(predecessor);
    u32 i;

    for (i = 0; evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
    {
        u16 target = evolutions[i].targetSpecies;
        if (target != from && target != SPECIES_NONE && target < NUM_SPECIES && IsSpeciesEnabled(target))
            return GetSpeciesLineValue(predecessor);
    }
    return fromValue;
}

// A table's slots: each slot's stage cap and every stage the downward rule steps it down to (never a baby form).
// A species seen before had its whole step-down chain considered then, so the chain stops there.
static void ConsiderTable(struct WantedSearch *search, const struct WildPokemonInfo *info, u32 count)
{
    u32 i, depth;

    if (info == NULL || info->wildPokemon == NULL)
        return;
    for (i = 0; i < count; i++)
    {
        u16 species = info->wildPokemon[i].species, value = 0, from = SPECIES_NONE;
        u8 level;

        for (depth = 0; depth < MAX_STAGES; depth++)
        {
            if (species == SPECIES_NONE || species >= NUM_SPECIES || WasSeen(search, species))
                break;
            value = from == SPECIES_NONE ? GetSpeciesLineValue(species) : PredecessorLineValue(species, from, value);
            Consider(search, species, value);
            from = species;
            species = GetSpeciesStepDownPredecessor(species, &level);
        }
    }
}

enum
{
    METHOD_LAND,
    METHOD_SURF,
    METHOD_ROCKS,
    METHOD_FISHING,
    METHOD_COUNT,
};

static const u8 sMethodSlotCounts[METHOD_COUNT] =
{
    [METHOD_LAND] = LAND_WILD_COUNT,
    [METHOD_SURF] = WATER_WILD_COUNT,
    [METHOD_ROCKS] = ROCK_WILD_COUNT,
    [METHOD_FISHING] = FISH_WILD_COUNT,
};

static const struct WildPokemonInfo *MethodTable(const struct WildPokemonHeader *header, u32 time, u32 method)
{
    const struct WildEncounterTypes *types = &header->encounterTypes[time];

    switch (method)
    {
    case METHOD_LAND:
        return types->landMonsInfo;
    case METHOD_SURF:
        return types->waterMonsInfo;
    case METHOD_ROCKS:
        return types->rockSmashMonsInfo;
    default:
        return types->fishingMonsInfo;
    }
}

static void ConsiderHeader(struct WantedSearch *search, const struct WildPokemonHeader *header)
{
    u32 time, method, earlier;

    // Every method counts, day and night: no slot is gated by an item, a rod or a flag for the quest. The day and
    // night tables each fill two times of day, so a table an earlier time already named is skipped.
    for (time = 0; time < TIMES_OF_DAY_COUNT; time++)
    {
        for (method = 0; method < METHOD_COUNT; method++)
        {
            const struct WildPokemonInfo *table = MethodTable(header, time, method);

            for (earlier = 0; earlier < time; earlier++)
                if (MethodTable(header, earlier, method) == table)
                    break;
            if (earlier == time)
                ConsiderTable(search, table, sMethodSlotCounts[method]);
        }
    }
}

static bool32 IsHauntMap(const struct NotableHaunt *data, u16 map)
{
    u32 i;

    for (i = 0; i < data->mapCount; i++)
        if (data->maps[i] == map)
            return TRUE;
    return FALSE;
}

u16 NotableWanted_GetWantedSpecies(u8 haunt, u8 characterId)
{
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);
    struct WantedSearch search;
    u32 i;

    if (data == NULL || GetNotableTrainerById(characterId) == NULL)
        return SPECIES_NONE;
    memset(&search, 0, sizeof(search));
    search.aceTypes = NotableTrade_AceTypes(characterId);
    for (i = 0; i < gWildMonHeaderCount; i++)
    {
        const struct WildPokemonHeader *header = &gWildMonHeaders[i];
        if (IsHauntMap(data, header->mapNum | (header->mapGroup << 8)))
            ConsiderHeader(&search, header);
    }
    return search.shared.species != SPECIES_NONE ? search.shared.species : search.any.species;
}

u8 NotableWanted_OfferSlot(u8 characterId, u16 wantedSpecies)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
    u16 wantedValue, wantedRoot, bestValue = 0;
    u8 slot, best = 0;

    if (trainer == NULL || wantedSpecies == SPECIES_NONE)
        return 0;
    wantedValue = GetSpeciesLineValue(wantedSpecies);
    wantedRoot = GetSpeciesFamilyRoot(wantedSpecies);
    // From the highest-numbered slot down, so a tie stays with the slot earliest in battle order.
    for (slot = PARTY_SIZE - 1; slot > 0; slot--)
    {
        u16 species, value;

        if ((trainer->aceMask & (1 << slot)) || trainer->roster[slot].species == SPECIES_NONE)
            continue;
        species = NotableTrade_SlotSpecies(characterId, slot);
        value = GetSpeciesLineValue(species);
        if (species == SPECIES_NONE || value > wantedValue || GetSpeciesFamilyRoot(species) == wantedRoot)
            continue;
        if (best == 0 || value > bestValue)
        {
            best = slot;
            bestValue = value;
        }
    }
    return best;
}

// --- Specials ---------------------------------------------------------------------------------------------------

static u8 Character(void)
{
    return gSpecialVar_0x8006;
}

// The wanted species for this talk, as NotableWanted_GetOffer derived it. Deriving it reads every wild table of the
// haunt's maps (171 scanlines at worst), so the talk derives it once and carries it in VAR_0x8009, as Catch me one
// carries its species there for the selection screen.
static u16 WantedSpecies(void)
{
    return gSpecialVar_0x8009;
}

// {WANTED} in STR_VAR_1 and, with an offer, {FILLER} in STR_VAR_2.
static void BufferOffer(u16 wanted, u8 slot)
{
    StringCopy(gStringVar1, GetSpeciesName(wanted));
    if (slot != 0)
        StringCopy(gStringVar2, GetSpeciesName(NotableTrade_SlotSpecies(Character(), slot)));
}

static struct Pokemon *PickedMon(void)
{
    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return NULL;
    return &gPlayerParty[gSpecialVar_0x8004];
}

bool32 NotableWanted_CanPick(struct BoxPokemon *boxmon)
{
    if (NotableTrade_FindRecord(Character()) != NULL)
        return NotableTrade_CanPick(boxmon, Character());
    return NotableTrade_CanPickWanted(boxmon, WantedSpecies());
}

u16 NotableWanted_GetOffer(void)
{
    u8 characterId = Character();
    u16 wanted;
    u8 slot;

    gSpecialVar_0x8009 = SPECIES_NONE;
    if (!NotableTrade_IsAllowed(characterId))
        return NOTABLE_TRADE_OFFER_NONE;
    // A traded slot, from a Trade or a Wanted haunt: the trade-back, exactly as Trade offers it.
    if (NotableTrade_FindRecord(characterId) != NULL)
        return NotableTrade_GetOffer();
    wanted = NotableWanted_GetWantedSpecies(VarGet(VAR_HAUNT_NUMBER), characterId);
    gSpecialVar_0x8009 = wanted;
    if (wanted == SPECIES_NONE)
        return NOTABLE_TRADE_OFFER_NONE;
    slot = NotableWanted_OfferSlot(characterId, wanted);
    BufferOffer(wanted, slot);
    return slot != 0 ? NOTABLE_TRADE_OFFER_TRADE : NOTABLE_TRADE_OFFER_NO_FAIR;
}

u16 NotableWanted_SetUp(void)
{
    u8 characterId = Character();
    u16 wanted;
    u8 slot;
    u32 i;

    if (!NotableTrade_IsAllowed(characterId))
        return NOTABLE_TRADE_REFUSAL_NO_OFFER;
    if (NotableTrade_FindRecord(characterId) != NULL)
        return NotableTrade_SetUp();
    wanted = WantedSpecies();
    slot = NotableWanted_OfferSlot(characterId, wanted);
    if (slot == 0)
        return NOTABLE_TRADE_REFUSAL_NO_OFFER;
    if (NotableTrade_CountRecords() >= NOTABLE_TRADE_RECORD_COUNT)
        return NOTABLE_TRADE_REFUSAL_POOL_FULL;
    BufferOffer(wanted, slot);
    for (i = 0; i < PARTY_SIZE; i++)
        if (NotableTrade_CanPickWanted(&gPlayerParty[i].box, wanted))
            return NOTABLE_TRADE_REFUSAL_NONE;
    return NOTABLE_TRADE_REFUSAL_NOT_READY;
}

u16 NotableWanted_CheckPick(void)
{
    struct Pokemon *picked = PickedMon();

    if (NotableTrade_FindRecord(Character()) != NULL)
        return NotableTrade_CheckValue();
    if (picked == NULL || !NotableTrade_CanPickWanted(&picked->box, WantedSpecies()))
        return NOTABLE_TRADE_PICK_UNFAIR;
    // Its partner would be left in storage with no way to unfuse.
    if (NotableTrade_IsFusedSpecies(GetMonData(picked, MON_DATA_SPECIES)))
        return NOTABLE_TRADE_PICK_FUSED;
    // The wanted species is worth at least the offer by construction: nothing is weighed.
    return NOTABLE_TRADE_PICK_ACCEPTED;
}

// The offered slot for the record's absence; a trade-back reads the record and ignores it.
static u8 PreparedSlot(void)
{
    if (NotableTrade_FindRecord(Character()) != NULL)
        return 0;
    return NotableWanted_OfferSlot(Character(), WantedSpecies());
}

void NotableWanted_Prepare(void)
{
    NotableTrade_PrepareAt(PreparedSlot());
}

void NotableWanted_Finish(void)
{
    NotableTrade_FinishAt(PreparedSlot());
}

#endif // IS_WAYFARER
