#include "global.h"
#include "event_data.h"
#include "item.h"
#include "mail.h"
#include "notable_haunts.h"
#include "notable_moves.h"
#include "notable_trade.h"
#include "notable_trainers.h"
#include "notable_wanted.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "wayfarer_daily_slots.h"
#include "wild_encounter.h"
#include "test/test.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trade.h"
#include "constants/notable_trainers.h"
#include "constants/pokeball.h"
#include "constants/species.h"

// Wanted engine (the Notable haunts spec: Wanted, acceptance item 10).

#if IS_WAYFARER

#define ONE_TYPE_OFF 31         // challenge_menu.c's value for no One-Type challenge

// World progress at a Kanto badge count, as the worked examples count it.
#define BADGES(n) ((n) * 10)

static void SetWorldProgress(u32 worldProgress)
{
    gDailySlotsDebugWorldProgress = worldProgress;
    gDailySlotsDebugFlags |= DAILY_DEBUG_WORLD_PROGRESS;
}

static void GiveMon(u32 slot, u16 species, u8 level)
{
    CreateMon(&gPlayerParty[slot], species, level, 0x1234 + slot, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gPlayerParty[slot]);
    CalculatePlayerPartyCount();
}

// The talk's state for a Wanted quest: the trainer in VAR_0x8006, the haunt in VAR_HAUNT_NUMBER.
static void ResetWanted(u8 haunt, u8 characterId, u32 worldProgress)
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    NotableTrade_ResetRecords();
    NotableHaunts_Reset();
    FlagClear(FLAG_START_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = 0;
    cs->tx_Nuzlocke_EasyMode = 0;
    cs->tx_Challenges_OneTypeChallenge = ONE_TYPE_OFF;
    cs->tx_Challenges_MaxPartyIVs = 0;
    SetWorldProgress(worldProgress);
    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("RED"));
    ClearBag();
    ClearAllMail();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    gSpecialVar_0x8004 = 0;
    gSpecialVar_0x8005 = 0;
    gSpecialVar_0x8006 = characterId;
    gSpecialVar_0x8009 = 0;
    VarSet(VAR_HAUNT_NUMBER, haunt);
}

static void EndWanted(void)
{
    NotableTrade_ResetRecords();
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
    gSpecialVar_0x8005 = 0;
    gSpecialVar_0x8009 = 0;
    VarSet(VAR_HAUNT_NUMBER, 0);
}

// The scene's swap (TradeMons): the player's POKéMON and gEnemyParty[0] change places.
static void PlayScene(void)
{
    struct Pokemon temp = gPlayerParty[gSpecialVar_0x8004];

    gPlayerParty[gSpecialVar_0x8004] = gEnemyParty[0];
    gEnemyParty[0] = temp;
}

// The Wanted script after YES, with the POKéMON in VAR_0x8004 picked.
static void RunWanted(void)
{
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NONE);
    EXPECT(NotableWanted_CanPick(&gPlayerParty[gSpecialVar_0x8004].box));
    EXPECT_EQ(NotableWanted_CheckPick(), NOTABLE_TRADE_PICK_ACCEPTED);
    EXPECT_EQ(NotableTrade_TakeHeldItem(), NOTABLE_TRADE_ITEM_TAKEN);
    EXPECT(NotableWanted_Prepare());
    EXPECT_EQ(gSpecialVar_0x8005, NOTABLE_TRADE_SCENE + gSpecialVar_0x8006);
    PlayScene();
    EXPECT(NotableWanted_Finish());
}

// --- The wanted species -----------------------------------------------------------------------------------------

struct WantedFixture
{
    u8 haunt;
    u8 characterId;
    u16 wanted;
};

// The spec's Wanted examples.
static const struct WantedFixture sWantedFixtures[] =
{
    { NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, SPECIES_ZUBAT },     // Poison, night only
    { NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_DRAKE, SPECIES_ZUBAT },        // Flying
    { NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_BROCK, SPECIES_ZUBAT },        // Flying
    { NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY, SPECIES_HORSEA },       // ties MAGIKARP at 540
    { NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_BUGSY, SPECIES_VENONAT },    // Bug, night
    { NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_ERIKA, SPECIES_BULBASAUR },  // Grass
    { NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_DRAKE, SPECIES_PIDGEY },             // Flying
};

TEST("The wanted species is the strongest local species sharing an ace type, as the spec's examples give")
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sWantedFixtures); i++)
    {
        const struct WantedFixture *fixture = &sWantedFixtures[i];
        EXPECT_EQ(NotableWanted_GetWantedSpecies(fixture->haunt, fixture->characterId), fixture->wanted);
    }
}

TEST("The wanted species counts each slot's stage cap and the stages it steps down to, and every method")
{
    // Diglett's Cave's tunnel lists GOLBAT at night, never ZUBAT: ZUBAT lives there as GOLBAT's step-down. Misty's
    // HORSEA comes from a fishing slot's SEADRA at the Cerulean Cape.
    EXPECT_EQ(GetSpeciesLineValue(SPECIES_ZUBAT), GetSpeciesLineValue(SPECIES_CROBAT));
    EXPECT_EQ(NotableWanted_GetWantedSpecies(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI), SPECIES_ZUBAT);
    EXPECT_EQ(NotableWanted_GetWantedSpecies(NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY), SPECIES_HORSEA);
    // The Cinnabar shore has surfing and fishing tables only.
    EXPECT_NE(NotableWanted_GetWantedSpecies(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_MISTY), SPECIES_NONE);
}

TEST("With no local species sharing an ace type, the wanted species is the strongest of any type")
{
    u16 wanted = NotableWanted_GetWantedSpecies(NOTABLE_HAUNT_SEAFOAM_ISLANDS, NOTABLE_TRAINER_LT_SURGE);
    u32 aceTypes = NotableTrade_AceTypes(NOTABLE_TRAINER_LT_SURGE);

    // Seafoam's first floor holds no Electric species, nor any of Surge's other ace types.
    EXPECT_NE(wanted, SPECIES_NONE);
    EXPECT(!(aceTypes & ((1u << gSpeciesInfo[wanted].types[0]) | (1u << gSpeciesInfo[wanted].types[1]))));
}

TEST("The wanted species is the same at every world progress, and none without local species or a trainer")
{
    u32 worldProgress;

    for (worldProgress = 0; worldProgress <= 200; worldProgress += 25)
    {
        SetWorldProgress(worldProgress);
        EXPECT_EQ(NotableWanted_GetWantedSpecies(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI), SPECIES_ZUBAT);
    }
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
    EXPECT_EQ(NotableWanted_GetWantedSpecies(NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_BROCK), SPECIES_NONE);
    EXPECT_EQ(NotableWanted_GetWantedSpecies(NOTABLE_HAUNT_NONE, NOTABLE_TRAINER_BROCK), SPECIES_NONE);
    EXPECT_EQ(NotableWanted_GetWantedSpecies(NOTABLE_HAUNT_COUNT + 1, NOTABLE_TRAINER_BROCK), SPECIES_NONE);
    EXPECT_EQ(NotableWanted_GetWantedSpecies(NOTABLE_HAUNT_ROUTE_1, 0), SPECIES_NONE);
}

// Reports what deriving the wanted species costs, in scanlines (1,232 cycles; 228 a frame), at every catalog haunt:
// every map, method and time of day, each slot stepped down, then the offer's line values. Over a third of a frame, so
// a talk derives it once, at the offer, and the specials after it read VAR_0x8009 (SetUp checks it once more).
#define TICKS_TO_SCANLINES(ticks) ((ticks) * 64 / 1232)

TEST("A Wanted pool reads each map's base header only, and never the Bug-Catching Contest's weekday tables")
{
    u32 contest = GetWildMonHeaderIdForMap(MAP_GROUP(MAP_NATIONAL_PARK_BUG_CONTEST_HNS),
                                           MAP_NUM(MAP_NATIONAL_PARK_BUG_CONTEST_HNS));
    u32 park = GetWildMonHeaderIdForMap(MAP_GROUP(MAP_NATIONAL_PARK_NORMAL_HNS), MAP_NUM(MAP_NATIONAL_PARK_NORMAL_HNS));
    u32 i, multi = 0;

    // The park's own table counts; none of the contest park's days do.
    EXPECT_NE(park, HEADER_NONE);
    EXPECT(NotableWanted_IsPoolHeader(park));
    EXPECT_NE(contest, HEADER_NONE);
    for (i = contest; i < gWildMonHeaderCount && gWildMonHeaders[i].mapGroup == gWildMonHeaders[contest].mapGroup
                      && gWildMonHeaders[i].mapNum == gWildMonHeaders[contest].mapNum; i++)
        EXPECT(!NotableWanted_IsPoolHeader(i));
    // A map with more than one table reads its first only.
    for (i = 0; i + 1 < gWildMonHeaderCount; i++)
    {
        if (i == contest || gWildMonHeaders[i].mapGroup != gWildMonHeaders[i + 1].mapGroup
         || gWildMonHeaders[i].mapNum != gWildMonHeaders[i + 1].mapNum)
            continue;
        multi++;
        EXPECT_EQ(NotableWanted_IsPoolHeader(i), GetWildMonHeaderIdForMap(gWildMonHeaders[i].mapGroup,
                                                                           gWildMonHeaders[i].mapNum) == i);
        EXPECT(!NotableWanted_IsPoolHeader(i + 1));
    }
    EXPECT_GT(multi, 0);
}

TEST("Wanted species cost per talk")
{
    struct Benchmark one;
    u32 haunt, worst = 0, worstHaunt = 0;

    for (haunt = 1; haunt <= NOTABLE_HAUNT_COUNT; haunt++)
    {
        // As GetOffer runs them: the wanted species, then the offer's line values and families.
        BENCHMARK(&one)
        {
            u16 wanted = NotableWanted_GetWantedSpecies(haunt, NOTABLE_TRAINER_GIOVANNI);
            NotableWanted_OfferSlot(NOTABLE_TRAINER_GIOVANNI, wanted);
        }
        if ((u32)one.ticks > worst)
        {
            worst = one.ticks;
            worstHaunt = haunt;
        }
    }
    Test_MgbaPrintf("wanted offer cost: at most %d scanlines (haunt %d)", TICKS_TO_SCANLINES(worst), worstHaunt);
    EXPECT_LT(TICKS_TO_SCANLINES(worst), 228);  // a frame, once a talk
}

// --- The offer --------------------------------------------------------------------------------------------------

struct OfferFixture
{
    u8 haunt;
    u8 characterId;
    u8 badges;
    u8 slot;        // 0-based; 0 for no fair offer
    u16 filler;
};

// The spec's Wanted examples, each trainer at a badge count where they can be drawn there.
static const struct OfferFixture sOfferFixtures[] =
{
    { NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, 1, 2, SPECIES_NIDORAN_F },
    { NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_DRAKE, 5, 1, SPECIES_SWABLU },
    { NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_BROCK, 0, 4, SPECIES_OMANYTE },  // his Crobat slot is ZUBAT's family
    { NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY, 2, 4, SPECIES_LAPRAS },
    { NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_BUGSY, 1, 5, SPECIES_SPINARAK },
    { NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_ERIKA, 5, 5, SPECIES_GLOOM },
    { NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_DRAKE, 5, 0, SPECIES_NONE },
};

TEST("The offer is the best filler worth no more than the wanted species, never of its family")
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sOfferFixtures); i++)
    {
        const struct OfferFixture *fixture = &sOfferFixtures[i];
        u16 wanted = NotableWanted_GetWantedSpecies(fixture->haunt, fixture->characterId);
        u8 slot;

        SetWorldProgress(BADGES(fixture->badges));
        slot = NotableWanted_OfferSlot(fixture->characterId, wanted);
        EXPECT_EQ(slot, fixture->slot);
        if (slot != 0)
            EXPECT_EQ(NotableTrade_SlotSpecies(fixture->characterId, slot), fixture->filler);
    }
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
}

TEST("Every offer is a filler slot worth at most the wanted species, never an ace and never of its family")
{
    u32 haunt, characterId;

    SetWorldProgress(BADGES(4));
    for (haunt = 1; haunt <= NOTABLE_HAUNT_COUNT; haunt++)
    {
        for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId += 7)
        {
            const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
            u16 wanted = NotableWanted_GetWantedSpecies(haunt, characterId);
            u8 slot = NotableWanted_OfferSlot(characterId, wanted);
            u16 filler;

            if (slot == 0)
                continue;
            filler = NotableTrade_SlotSpecies(characterId, slot);
            EXPECT(!(trainer->aceMask & (1 << slot)));
            EXPECT_LE(GetSpeciesLineValue(filler), GetSpeciesLineValue(wanted));
            EXPECT_NE(GetSpeciesFamilyRoot(filler), GetSpeciesFamilyRoot(wanted));
        }
    }
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
}

TEST("A family is the line from its root, baby forms, branches and regional lines included")
{
    EXPECT_EQ(GetSpeciesFamilyRoot(SPECIES_DARMANITAN_ZEN), SPECIES_DARUMAKA);
    EXPECT_EQ(GetSpeciesFamilyRoot(SPECIES_PIKACHU_COSPLAY), SPECIES_PICHU);
    EXPECT(NotableWanted_IsSameFamily(SPECIES_DARMANITAN_GALAR_ZEN, SPECIES_DARMANITAN_STANDARD));
    EXPECT(NotableWanted_IsSameFamily(SPECIES_SANDSLASH, SPECIES_SANDSHREW_ALOLA));
    EXPECT(NotableWanted_IsSameFamily(SPECIES_DUGTRIO, SPECIES_DIGLETT_ALOLA));
    EXPECT(NotableWanted_IsSameFamily(SPECIES_CURSOLA, SPECIES_CORSOLA));
    EXPECT(NotableWanted_IsSameFamily(SPECIES_BELLOSSOM, SPECIES_VILEPLUME));
    EXPECT(!NotableWanted_IsSameFamily(SPECIES_SANDSLASH, SPECIES_DIGLETT));
    EXPECT_EQ(GetSpeciesFamilyRoot(SPECIES_CROBAT), SPECIES_ZUBAT);
    EXPECT_EQ(GetSpeciesFamilyRoot(SPECIES_ZUBAT), SPECIES_ZUBAT);
    EXPECT_EQ(GetSpeciesFamilyRoot(SPECIES_VILEPLUME), SPECIES_ODDISH);
    EXPECT_EQ(GetSpeciesFamilyRoot(SPECIES_BELLOSSOM), SPECIES_ODDISH);
    EXPECT_EQ(GetSpeciesFamilyRoot(SPECIES_RAICHU), SPECIES_PICHU);
    EXPECT_EQ(GetSpeciesFamilyRoot(SPECIES_LAPRAS), SPECIES_LAPRAS);
}

static bool32 IsRegionalForm(u16 species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];

    return info->isAlolanForm || info->isGalarianForm || info->isHisuianForm || info->isPaldeanForm;
}

// The family match ties a regional line to its region-less one by name alone, so a regional form whose name breaks
// the "-A", "-G", "-H", "-P" pattern must fail here rather than silently form a family of its own.
TEST("Every regional form's line name is a region-less species of its family")
{
    u8 name[POKEMON_NAME_BUFFER_SIZE];
    u32 regional, species, checked = 0;

    for (regional = 1; regional < NUM_SPECIES; regional++)
    {
        u16 match = SPECIES_NONE;

        if (!IsSpeciesEnabled(regional) || !IsRegionalForm(regional))
            continue;
        NotableWanted_BufferLineName(name, regional);
        for (species = 1; species < NUM_SPECIES && match == SPECIES_NONE; species++)
        {
            if (IsSpeciesEnabled(species) && !IsRegionalForm(species)
             && StringCompare(GetSpeciesName(species), name) == 0)
                match = species;
        }
        if (match == SPECIES_NONE)
            Test_MgbaPrintf("%S (%d) names no region-less species", GetSpeciesName(regional), regional);
        EXPECT_NE(match, SPECIES_NONE);
        if (!NotableWanted_IsSameFamily(regional, match))
            Test_MgbaPrintf("%d isn't one family with %S (%d)", regional, GetSpeciesName(match), match);
        EXPECT(NotableWanted_IsSameFamily(regional, match));
        checked++;
    }
    EXPECT_GT(checked, 0);
}

TEST("A regional wanted species never gets a filler of its region-less line")
{
    // As if a table held a regional form: Giovanni's fillers worth at most 425 are his Dugtrio (slot 2) and Marowak
    // (slot 5) lines. Each regional ask skips its own family's filler, Kanto line or not.
    SetWorldProgress(BADGES(1));
    EXPECT_EQ(NotableWanted_OfferSlot(NOTABLE_TRAINER_GIOVANNI, SPECIES_MAROWAK_ALOLA), 1);
    EXPECT_EQ(NotableWanted_OfferSlot(NOTABLE_TRAINER_GIOVANNI, SPECIES_DIGLETT_ALOLA), 4);
    EXPECT_EQ(NotableWanted_OfferSlot(NOTABLE_TRAINER_GIOVANNI, SPECIES_DIGLETT), 4);
    // Janine's best filler worth at most an Alolan Muk is her Muk (slot 6), whose root is Kanto's GRIMER.
    SetWorldProgress(BADGES(4));
    EXPECT_EQ(NotableWanted_OfferSlot(NOTABLE_TRAINER_JANINE, SPECIES_ABRA), 5);   // Alakazam 500, as Muk
    EXPECT_NE(NotableWanted_OfferSlot(NOTABLE_TRAINER_JANINE, SPECIES_GRIMER_ALOLA), 5);
    EXPECT_NE(NotableWanted_OfferSlot(NOTABLE_TRAINER_JANINE, SPECIES_GRIMER), 5);
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
}

// --- The specials -----------------------------------------------------------------------------------------------

TEST("The proposal names the wanted species and the offer: STR_VAR_1 is {WANTED}, STR_VAR_2 {FILLER}")
{
    ResetWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    EXPECT_EQ(StringCompare(gStringVar1, GetSpeciesName(SPECIES_ZUBAT)), 0);
    EXPECT_EQ(StringCompare(gStringVar2, GetSpeciesName(SPECIES_NIDORAN_F)), 0);
    EndWanted();
}

TEST("With no fair offer, the talk is told so before the proposal, and YES opens nothing")
{
    ResetWanted(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_DRAKE, BADGES(5));
    GiveMon(0, SPECIES_PIDGEY, 10);
    GiveMon(1, SPECIES_RATTATA, 10);
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_NO_FAIR);
    EXPECT_EQ(StringCompare(gStringVar1, GetSpeciesName(SPECIES_PIDGEY)), 0);
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NO_OFFER);
    EndWanted();
}

TEST("Nuzlocke and One-Type runs get no Wanted trade, nor does a haunt with no local species")
{
    ResetWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    GiveMon(0, SPECIES_ZUBAT, 10);
    GiveMon(1, SPECIES_RATTATA, 10);
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_START_NUZLOCKE);
    FlagClear(FLAG_END_NUZLOCKE);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = TRUE;
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_NONE);
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NO_OFFER);
    FlagClear(FLAG_START_NUZLOCKE);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = 1;
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_NONE);
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NO_OFFER);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = ONE_TYPE_OFF;
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    VarSet(VAR_HAUNT_NUMBER, NOTABLE_HAUNT_PEWTER_MUSEUM);
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_NONE);
    EXPECT_EQ(gSpecialVar_0x8009, SPECIES_NONE);
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NO_OFFER);
    EndWanted();
}

TEST("The pick takes any form of the wanted species in the party, never an Egg or the last able one")
{
    ResetWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    GiveMon(0, SPECIES_RATTATA, 10);
    // The talk derives the wanted species once, at the offer, for the specials after it.
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    EXPECT_EQ(gSpecialVar_0x8009, SPECIES_ZUBAT);
    // Nothing to pick: NOT_READY before the screen opens.
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NOT_READY);
    GiveMon(1, SPECIES_ZUBAT, 10);
    GiveMon(2, SPECIES_GOLBAT, 30);
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NONE);
    EXPECT_EQ(StringCompare(gStringVar1, GetSpeciesName(SPECIES_ZUBAT)), 0);
    EXPECT_EQ(StringCompare(gStringVar2, GetSpeciesName(SPECIES_NIDORAN_F)), 0);
    EXPECT(!NotableWanted_CanPick(&gPlayerParty[0].box));
    EXPECT(NotableWanted_CanPick(&gPlayerParty[1].box));
    EXPECT(!NotableWanted_CanPick(&gPlayerParty[2].box));   // GOLBAT isn't ZUBAT
    // The last able POKéMON can't go.
    ZeroPlayerPartyMons();
    GiveMon(0, SPECIES_ZUBAT, 10);
    EXPECT(!NotableWanted_CanPick(&gPlayerParty[0].box));
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NOT_READY);
    EndWanted();
}

TEST("A regional form is its own line at the pick: a wanted Galarian Corsola isn't paid with a Corsola")
{
    ResetWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    GiveMon(0, SPECIES_CORSOLA, 20);
    GiveMon(1, SPECIES_CORSOLA_GALAR, 20);
    GiveMon(2, SPECIES_UNOWN_B, 20);
    GiveMon(3, SPECIES_SANDSHREW, 20);
    EXPECT(!NotableTrade_CanPickWanted(&gPlayerParty[0].box, SPECIES_CORSOLA_GALAR));
    EXPECT(NotableTrade_CanPickWanted(&gPlayerParty[1].box, SPECIES_CORSOLA_GALAR));
    EXPECT(NotableTrade_CanPickWanted(&gPlayerParty[0].box, SPECIES_CORSOLA));
    EXPECT(!NotableTrade_CanPickWanted(&gPlayerParty[1].box, SPECIES_CORSOLA));
    EXPECT(!NotableTrade_CanPickWanted(&gPlayerParty[3].box, SPECIES_SANDSHREW_ALOLA));
    // Any other form counts, as at Catch me one.
    EXPECT(NotableTrade_CanPickWanted(&gPlayerParty[2].box, SPECIES_UNOWN));
    // The talk's own species, as a table holding a Galarian Corsola would set it.
    gSpecialVar_0x8009 = SPECIES_CORSOLA_GALAR;
    EXPECT(!NotableWanted_CanPick(&gPlayerParty[0].box));
    EXPECT(NotableWanted_CanPick(&gPlayerParty[1].box));
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(NotableWanted_CheckPick(), NOTABLE_TRADE_PICK_UNFAIR);
    gSpecialVar_0x8004 = 1;
    EXPECT_EQ(NotableWanted_CheckPick(), NOTABLE_TRADE_PICK_ACCEPTED);
    EndWanted();
}

TEST("SetUp refuses a wanted species the talk didn't derive for this haunt")
{
    ResetWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    GiveMon(0, SPECIES_ZUBAT, 15);
    GiveMon(1, SPECIES_PIKACHU, 15);
    // Left over from another talk (a Catch me one's species), or never set: no trade.
    gSpecialVar_0x8009 = SPECIES_PIKACHU;
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NO_OFFER);
    gSpecialVar_0x8009 = SPECIES_NONE;
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NO_OFFER);
    // Another haunt's wanted species.
    gSpecialVar_0x8009 = NotableWanted_GetWantedSpecies(NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_GIOVANNI);
    EXPECT_NE(gSpecialVar_0x8009, SPECIES_ZUBAT);
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NO_OFFER);
    // This haunt's, however it got there.
    gSpecialVar_0x8009 = SPECIES_ZUBAT;
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NONE);
    EndWanted();
}

TEST("With the talk's wanted species lost after the pick, nothing is traded and the party is unchanged")
{
    struct Pokemon party[PARTY_SIZE];

    ResetWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    GiveMon(0, SPECIES_ZUBAT, 15);
    GiveMon(1, SPECIES_RATTATA, 15);
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NONE);
    EXPECT_EQ(NotableWanted_CheckPick(), NOTABLE_TRADE_PICK_ACCEPTED);
    EXPECT_EQ(NotableTrade_TakeHeldItem(), NOTABLE_TRADE_ITEM_TAKEN);
    gSpecialVar_0x8009 = SPECIES_NONE;
    memcpy(party, gPlayerParty, sizeof(party));
    EXPECT(!NotableWanted_Prepare());
    EXPECT_EQ(gSpecialVar_0x8005, 0);
    // The script ends before the scene; had Finish run anyway, it would write nothing.
    EXPECT(!NotableWanted_Finish());
    EXPECT_EQ(memcmp(party, gPlayerParty, sizeof(party)), 0);
    EXPECT_EQ(NotableTrade_CountRecords(), 0);
    EndWanted();
}

TEST("Finish records the slot of the filler the player received, whatever VAR_0x8009 holds after the scene")
{
    struct NotableTradedSlot *record;

    ResetWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    GiveMon(0, SPECIES_ZUBAT, 15);
    GiveMon(1, SPECIES_RATTATA, 15);
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_NONE);
    EXPECT(NotableWanted_Prepare());
    PlayScene();
    gSpecialVar_0x8009 = SPECIES_NONE;
    EXPECT(NotableWanted_Finish());
    record = NotableTrade_FindRecord(NOTABLE_TRAINER_GIOVANNI);
    EXPECT(record != NULL);
    EXPECT_EQ((u32)record->slot, 2 + 1);
    EXPECT_EQ(record->species, SPECIES_ZUBAT);
    EndWanted();
}

TEST("A Wanted trade gives the offered filler and records the wanted POKéMON in that filler's slot")
{
    struct NotableTradedSlot *record;
    struct Pokemon given;

    ResetWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    GiveMon(0, SPECIES_ZUBAT, 15);
    GiveMon(1, SPECIES_RATTATA, 15);
    given = gPlayerParty[0];
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    RunWanted();
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_NIDORAN_F);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_LEVEL), 15);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_PERSONALITY),
              NotableTrade_FillerPersonality(NOTABLE_TRAINER_GIOVANNI, 2));
    record = NotableTrade_FindRecord(NOTABLE_TRAINER_GIOVANNI);
    EXPECT(record != NULL);
    EXPECT_EQ((u32)record->slot, 2 + 1);    // Wanted's slot, not Trade's
    EXPECT_NE(NotableTrade_OfferSlot(NOTABLE_TRAINER_GIOVANNI), 2);
    EXPECT_EQ(record->species, SPECIES_ZUBAT);
    EXPECT_EQ(record->personality, GetMonData(&given, MON_DATA_PERSONALITY));
    EXPECT(NotableTrade_AreRecordsValid());
    EndWanted();
}

TEST("A trainer holding a traded slot offers the trade-back at a Wanted or a Trade haunt, for the received filler")
{
    ResetWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    GiveMon(0, SPECIES_ZUBAT, 15);
    GiveMon(1, SPECIES_RATTATA, 15);
    GiveMon(2, SPECIES_ZUBAT, 15);
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    RunWanted();

    // At a Wanted haunt: the trade-back, naming the traded POKéMON, and only the received filler can be picked.
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_TRADE_BACK);
    EXPECT_EQ(StringCompare(gStringVar2, GetSpeciesName(SPECIES_ZUBAT)), 0);
    EXPECT(NotableWanted_CanPick(&gPlayerParty[0].box));
    EXPECT(!NotableWanted_CanPick(&gPlayerParty[2].box));
    // At a Trade haunt too: the record, not Trade's offered slot, names the filler.
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_TRADE_BACK);
    EXPECT(NotableTrade_CanPick(&gPlayerParty[0].box, NOTABLE_TRAINER_GIOVANNI));
    EXPECT(!NotableTrade_CanPick(&gPlayerParty[2].box, NOTABLE_TRAINER_GIOVANNI));

    // The trade-back through Wanted's specials returns the ZUBAT and frees the record.
    gSpecialVar_0x8004 = 0;
    RunWanted();
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_ZUBAT);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_PERSONALITY),
              NotableTrade_FillerPersonality(NOTABLE_TRAINER_GIOVANNI, 2));
    EXPECT(NotableTrade_FindRecord(NOTABLE_TRAINER_GIOVANNI) == NULL);
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    EndWanted();
}

TEST("A Trade haunt's traded slot is traded back at a Wanted haunt, and the two share one slot per trainer")
{
    ResetWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_BROCK, BADGES(0));
    GiveMon(0, SPECIES_GEODUDE, 20);
    GiveMon(1, SPECIES_ZUBAT, 20);
    gSpecialVar_0x8004 = 0;
    // A Trade with Brock first.
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_NONE);
    EXPECT_EQ(NotableTrade_CheckValue(), NOTABLE_TRADE_PICK_ACCEPTED);
    NotableTrade_Prepare();
    PlayScene();
    NotableTrade_Finish();
    EXPECT_EQ(NotableTrade_CountRecords(), 1);
    // His Wanted quest is the trade-back, and the ZUBAT can't be traded alongside.
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_TRADE_BACK);
    EXPECT(!NotableWanted_CanPick(&gPlayerParty[1].box));
    EXPECT(NotableWanted_CanPick(&gPlayerParty[0].box));
    RunWanted();
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_GEODUDE);
    EXPECT_EQ(NotableTrade_CountRecords(), 0);
    EndWanted();
}

TEST("With every record in use, a new Wanted trade is refused before the pick")
{
    u32 i;

    ResetWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    GiveMon(0, SPECIES_ZUBAT, 15);
    GiveMon(1, SPECIES_RATTATA, 15);
    for (i = 0; i < NOTABLE_TRADE_RECORD_COUNT; i++)
    {
        struct NotableTradedSlot *record = &gPokemonStoragePtr->notableTradedSlots[i];
        record->characterId = NOTABLE_TRAINER_GIOVANNI + 1 + i;   // anyone but Giovanni
        record->slot = 2;
        record->species = SPECIES_GEODUDE;
    }
    EXPECT_EQ(NotableWanted_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    EXPECT_EQ(NotableWanted_SetUp(), NOTABLE_TRADE_REFUSAL_POOL_FULL);
    EndWanted();
}

#endif // IS_WAYFARER
