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
#include "constants/characters.h"
#include "constants/maps.h"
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

// Only a map's base header counts: its first. A map with one table per day or per set keeps the rest after it, and
// the Bug-Catching Contest's park has only its contest days' tables, so it counts for nothing (the wanted species
// never changes with the weekday).
bool32 NotableWanted_IsPoolHeader(u32 headerId)
{
    const struct WildPokemonHeader *header = &gWildMonHeaders[headerId];

    if (header->mapGroup == MAP_GROUP(MAP_NATIONAL_PARK_BUG_CONTEST_HNS)
     && header->mapNum == MAP_NUM(MAP_NATIONAL_PARK_BUG_CONTEST_HNS))
        return FALSE;
    return GetWildMonHeaderIdForMap(header->mapGroup, header->mapNum) == headerId;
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
        if (IsHauntMap(data, header->mapNum | (header->mapGroup << 8)) && NotableWanted_IsPoolHeader(i))
            ConsiderHeader(&search, header);
    }
    return search.shared.species != SPECIES_NONE ? search.shared.species : search.any.species;
}

// A species' name as its region-less line has it. With P_SEPARATE_REGIONAL_FORMS a regional form is a species of its
// own, with its own dex number, form table and, sometimes, cry, and its name is the region-less one's plus "-A", "-G",
// "-H" or "-P" ("SANDSHREW-A"): the name is all that ties it to its region-less line, so the suffix is dropped.
void NotableWanted_BufferLineName(u8 *dst, u16 species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];
    u32 length;

    StringCopy(dst, GetSpeciesName(species));
    length = StringLength(dst);
    if ((info->isAlolanForm || info->isGalarianForm || info->isHisuianForm || info->isPaldeanForm)
     && length >= 2 && dst[length - 2] == CHAR_HYPHEN)
        dst[length - 2] = EOS;
}

bool32 NotableWanted_IsSameFamily(u16 a, u16 b)
{
    u16 rootA = GetSpeciesFamilyRoot(a), rootB = GetSpeciesFamilyRoot(b);
    u8 nameA[POKEMON_NAME_BUFFER_SIZE], nameB[POKEMON_NAME_BUFFER_SIZE];

    if (rootA == rootB)
        return TRUE;
    // A regional line shares its family with the region-less one: an Alolan Sandshrew's is a Sandslash's.
    NotableWanted_BufferLineName(nameA, rootA);
    NotableWanted_BufferLineName(nameB, rootB);
    return StringCompare(nameA, nameB) == 0;
}

u8 NotableWanted_OfferSlot(u8 characterId, u16 wantedSpecies)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
    u16 wantedValue, bestValue = 0;
    u8 slot, best = 0;

    if (trainer == NULL || wantedSpecies == SPECIES_NONE)
        return 0;
    wantedValue = GetSpeciesLineValue(wantedSpecies);
    // From the highest-numbered slot down, so a tie stays with the slot earliest in battle order.
    for (slot = PARTY_SIZE - 1; slot > 0; slot--)
    {
        u16 species, value;

        if ((trainer->aceMask & (1 << slot)) || trainer->roster[slot].species == SPECIES_NONE)
            continue;
        species = NotableTrade_SlotSpecies(characterId, slot);
        value = GetSpeciesLineValue(species);
        if (species == SPECIES_NONE || value > wantedValue || NotableWanted_IsSameFamily(species, wantedSpecies))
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

u16 NotableWanted_OfferFor(u8 haunt, u8 characterId, u16 *wanted)
{
    *wanted = SPECIES_NONE;
    if (!NotableTrade_IsAllowed(characterId))
        return NOTABLE_TRADE_OFFER_NONE;
    // A traded slot, from a Trade or a Wanted haunt: the trade-back, exactly as Trade offers it.
    if (NotableTrade_FindRecord(characterId) != NULL)
        return NOTABLE_TRADE_OFFER_TRADE_BACK;
    *wanted = NotableWanted_GetWantedSpecies(haunt, characterId);
    if (*wanted == SPECIES_NONE)
        return NOTABLE_TRADE_OFFER_NONE;
    return NotableWanted_OfferSlot(characterId, *wanted) != 0 ? NOTABLE_TRADE_OFFER_TRADE : NOTABLE_TRADE_OFFER_NO_FAIR;
}

u16 NotableWanted_GetOffer(void)
{
    u16 offer = NotableWanted_OfferFor(VarGet(VAR_HAUNT_NUMBER), Character(), &gSpecialVar_0x8009);

    if (offer == NOTABLE_TRADE_OFFER_TRADE_BACK)
        return NotableTrade_GetOffer();
    if (offer != NOTABLE_TRADE_OFFER_NONE)
        BufferOffer(WantedSpecies(), NotableWanted_OfferSlot(Character(), WantedSpecies()));
    return offer;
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
    // The talk's wanted species must be this haunt's: VAR_0x8009 left over from another talk or quest (a script that
    // skipped GetOffer) never names what is traded. Once checked here, the specials after it read it as it stands.
    wanted = WantedSpecies();
    if (wanted == SPECIES_NONE || wanted != NotableWanted_GetWantedSpecies(VarGet(VAR_HAUNT_NUMBER), characterId))
        return NOTABLE_TRADE_REFUSAL_NO_OFFER;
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

u16 NotableWanted_Prepare(void)
{
    // A trade-back reads the record and ignores the slot.
    if (NotableTrade_FindRecord(Character()) != NULL)
        return NotableTrade_PrepareAt(0);
    // With no offer (VAR_0x8009 lost since SetUp), nothing is prepared and the scene must not play.
    return NotableTrade_PrepareAt(NotableWanted_OfferSlot(Character(), WantedSpecies()));
}

u16 NotableWanted_Finish(void)
{
    struct Pokemon *received = PickedMon();

    if (NotableTrade_FindRecord(Character()) != NULL)
        return NotableTrade_FinishAt(0);
    // The slot is read from the filler the player now holds, not derived again, so the record always names the slot
    // the scene handed over.
    if (received == NULL)
        return FALSE;
    return NotableTrade_FinishAt(NotableTrade_ReceivedFillerSlot(received, Character()));
}

#endif // IS_WAYFARER
