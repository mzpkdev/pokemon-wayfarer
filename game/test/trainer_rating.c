#include "global.h"
#include "config/league_circuit.h"
#include "config/notable_trainers.h"
#include "caps.h"
#include "event_data.h"
#include "league_circuit.h"
#include "league_run_helpers.h"
#include "load_save.h"
#include "save.h"
#include "test/test.h"
#include "wayfarer_world.h"
#include "trainer_rating.h"
#include "wayfarer_persistence.h"
#include "gba/flash_internal.h"
#include "constants/heal_locations.h"
#include "constants/wayfarer_origin.h"

#if IS_WAYFARER

#if WAYFARER_V0_TRAINERS
TEST("V0 Trainer Rating derives every badge count without league-win contribution")
{
    u32 badges, clears, index;

    for (badges = 0; badges <= 24; badges++)
    {
        for (index = 0; index < 24; index++)
            SetBadgeStateForRegion(REGION_KANTO + index / 8, index % 8, index < badges);
        for (clears = 0; clears < 8; clears++)
        {
            u32 expected = badges <= 8 ? badges * 10 : 80 + (badges - 8) * 5;
            SetCircuitClearForTesting(CIRCUIT_STAGE_INDIGO, (clears & 1) != 0);
            SetCircuitClearForTesting(CIRCUIT_STAGE_MASTERS, (clears & 2) != 0);
            SetCircuitClearForTesting(CIRCUIT_STAGE_HOENN, (clears & 4) != 0);
            SetTrainerRating(0);
            EXPECT_EQ(CalculateLeagueCircuitTrainerRating(), expected);
            EXPECT_EQ(GetTrainerRating(), expected);
            EXPECT_EQ(gSaveBlock3Ptr->wayfarerHoenn.trainerRatingHighWater, expected);
        }
    }
}

TEST("V0 Trainer Rating keeps uncapped saved high water and level cap flattens")
{
    u32 index;
    for (index = 0; index < 24; index++)
        SetBadgeStateForRegion(REGION_KANTO + index / 8, index % 8, FALSE);
    SetTrainerRating(0);
    EXPECT_EQ(GetTrainerRating(), 0);
    SetTrainerRating(65536);
    EXPECT_EQ(GetTrainerRating(), 65536);
    EXPECT_EQ(GetTrainerRatingSoftLevelCap(), 100);
    SetTrainerRating(100);
    EXPECT_EQ(GetTrainerRating(), 100);
    EXPECT_EQ(GetTrainerRatingSoftLevelCap(), 63);
    for (index = 0; index < 8; index++)
        SetBadgeStateForRegion(REGION_JOHTO, index, TRUE);
    EXPECT_EQ(GetTrainerRating(), 100);
    SetTrainerRating(0);
    EXPECT_EQ(GetTrainerRating(), 80);
}

TEST("V0 Trainer Rating level cap follows reviewed badge milestones")
{
    static const u16 anchors[][2] = {
        { 0, 15 }, { 40, 28 }, { 80, 50 }, { 120, 75 }, { 160, 100 },
    };
    u32 i;
    for (i = 0; i < ARRAY_COUNT(anchors); i++)
    {
        SetTrainerRating(anchors[i][0]);
        EXPECT_EQ(GetTrainerRatingSoftLevelCap(), anchors[i][1]);
    }
    SetTrainerRating(20);
    EXPECT_EQ(GetTrainerRatingSoftLevelCap(), 22);
    SetTrainerRating(65536);
    EXPECT_EQ(GetTrainerRatingSoftLevelCap(), 100);
}

TEST("V0 Trainer Rating high water survives a production save above u16")
{
    u8 loadStatus;

    CheckForFlashMemory();
    if (gFlashMemoryPresent != TRUE)
    {
        gFlashMemoryPresent = TRUE;
        InitFlashTimer();
    }
    ASSUME(gPokemonStoragePtr != NULL);
    ClearSaveData();
    Save_ResetSaveCounters();
    gSaveBlock1Ptr->saveVersionMagic = SAVE_VERSION_MAGIC;
    gSaveBlock1Ptr->saveVersion = SAVE_VERSION;
    WayfarerInitPersistentState();
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
    gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation = HEAL_LOCATION_NEW_BARK_TOWN_HNS;
    SetTrainerRating(65536);
    WayfarerWorld_InitNewGame();  // a saved game always has a seeded world state
    HandleSavingData(SAVE_NORMAL);
    ClearSav1();
    ClearSav2();
    ClearSav3();
    loadStatus = LoadGameSave(SAVE_NORMAL);
    EXPECT_EQ(loadStatus, SAVE_STATUS_OK);
    EXPECT_EQ(GetTrainerRating(), 65536);
    ClearSaveData();
    Save_ResetSaveCounters();
}
#else

TEST("Trainer Rating initializes new Wayfarer saves at zero")
{
    SetTrainerRating(TRAINER_RATING_MAX);
    InitializeTrainerRatingForNewGame();
    EXPECT_EQ(VarGet(VAR_TRAINER_RATING), 0);
    EXPECT_EQ(GetTrainerRating(), 0);
}

TEST("Trainer Rating clamps to its supported range")
{
    EXPECT_EQ(ClampTrainerRating(0), 0);
    EXPECT_EQ(ClampTrainerRating(TRAINER_RATING_MIN), 0);
    EXPECT_EQ(ClampTrainerRating(TRAINER_RATING_MAX), TRAINER_RATING_MAX);
    EXPECT_EQ(ClampTrainerRating(TRAINER_RATING_MAX + 1), TRAINER_RATING_MAX);
    EXPECT_EQ(ClampTrainerRating(65535), TRAINER_RATING_MAX);
}

TEST("Trainer Rating preserves seeded high-water values and clamps corrupt saved values")
{
    SetTrainerRating(17);
    EXPECT_EQ(GetTrainerRating(), 17);
    EXPECT_EQ(VarGet(VAR_TRAINER_RATING), 17);

    VarSet(VAR_TRAINER_RATING, 65535);
    EXPECT_EQ(GetTrainerRating(), TRAINER_RATING_MAX);
    EXPECT_EQ(VarGet(VAR_TRAINER_RATING), TRAINER_RATING_MAX);
}

#if WAYFARER_LEAGUE_CIRCUIT_ENABLED
TEST("Trainer Rating derives every badge total and every canonical circuit clear combination")
{
    static const u8 sBadgeRatings[] =
    {
        0, 4, 8, 12, 16, 22, 28, 34, 40,
        41, 42, 43, 44, 45, 46, 47, 48,
        49, 50, 51, 52, 53, 54, 55, 56,
    };
    u8 badges, clears, index;
    for (badges = 0; badges <= 24; badges++)
    {
        for (index = 0; index < 24; index++)
            SetBadgeStateForRegion(REGION_KANTO + index / 8, index % 8, index < badges);
        for (clears = 0; clears < 8; clears++)
        {
            u8 expected = sBadgeRatings[badges];
            SetCircuitClearForTesting(CIRCUIT_STAGE_INDIGO, (clears & 1) != 0);
            SetCircuitClearForTesting(CIRCUIT_STAGE_MASTERS, (clears & 2) != 0);
            SetCircuitClearForTesting(CIRCUIT_STAGE_HOENN, (clears & 4) != 0);
            if (clears & 1)
                expected += 8;
            if (clears & 2)
                expected += 8;
            if (clears & 4)
                expected += 8;
            SetTrainerRating(0);
            EXPECT_EQ(CalculateLeagueCircuitTrainerRating(), expected);
            EXPECT_EQ(GetTrainerRating(), expected);
            EXPECT_EQ(VarGet(VAR_TRAINER_RATING), expected);
        }
    }
}

TEST("Trainer Rating circuit milestones preserve the independent party cap curve")
{
    static const u8 sMilestones[][4] =
    {
        { 0, 0, 0, 15 }, { 4, 0, 16, 23 }, { 8, 0, 40, 42 },
        { 8, 1, 48, 52 }, { 16, 1, 56, 62 }, { 16, 3, 64, 78 },
        { 24, 3, 72, 89 }, { 24, 7, 80, 100 },
    };
    u8 row, index;
    for (row = 0; row < ARRAY_COUNT(sMilestones); row++)
    {
        for (index = 0; index < 24; index++)
            SetBadgeStateForRegion(REGION_KANTO + index / 8, index % 8, index < sMilestones[row][0]);
        SetCircuitClearForTesting(CIRCUIT_STAGE_INDIGO, (sMilestones[row][1] & 1) != 0);
        SetCircuitClearForTesting(CIRCUIT_STAGE_MASTERS, (sMilestones[row][1] & 2) != 0);
        SetCircuitClearForTesting(CIRCUIT_STAGE_HOENN, (sMilestones[row][1] & 4) != 0);
        SetTrainerRating(0);
        EXPECT_EQ(GetTrainerRating(), sMilestones[row][2]);
        EXPECT_EQ(GetTrainerRatingSoftLevelCap(), sMilestones[row][3]);
    }
}

TEST("Trainer Rating stays at its high-water mark after cleanup and failed League attempts")
{
    u8 index;
    u16 savedRating;
    for (index = 0; index < 8; index++)
        SetBadgeStateForRegion(REGION_HOENN, index, TRUE);
    EXPECT(Test_CompleteAndRecordLeague(REGION_KANTO));
    EXPECT_EQ(GetTrainerRating(), 48);
    savedRating = VarGet(VAR_TRAINER_RATING);
    for (index = 0; index < 8; index++)
        SetBadgeStateForRegion(REGION_HOENN, index, FALSE);
    SetGameClearStateForRegion(REGION_KANTO, FALSE);
    EXPECT_EQ(CalculateLeagueCircuitTrainerRating(), 8);
    EXPECT_EQ(GetTrainerRating(), 48);
    EXPECT(!TryRecordLeagueClear(REGION_JOHTO));
    EXPECT_EQ(GetTrainerRating(), 48);
    VarSet(VAR_TRAINER_RATING, savedRating);
    EXPECT_EQ(GetTrainerRating(), 48);
    EXPECT_EQ(GetTrainerRating(), 48);
}

TEST("Trainer Rating high-water value survives production save and load after title projection changes")
{
    u8 badge;
    u8 loadStatus;

    CheckForFlashMemory();
    if (gFlashMemoryPresent != TRUE)
    {
        gFlashMemoryPresent = TRUE;
        InitFlashTimer();
    }
    ASSUME(gPokemonStoragePtr != NULL);
    ClearSaveData();
    Save_ResetSaveCounters();
    gSaveBlock1Ptr->saveVersionMagic = SAVE_VERSION_MAGIC;
    gSaveBlock1Ptr->saveVersion = SAVE_VERSION;
    WayfarerInitPersistentState();
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
    gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation = HEAL_LOCATION_NEW_BARK_TOWN_HNS;
    for (badge = 0; badge < 8; badge++)
        SetBadgeStateForRegion(REGION_HOENN, badge, TRUE);
    EXPECT(Test_CompleteAndRecordLeague(REGION_KANTO));
    EXPECT_EQ(GetTrainerRating(), 48);
    SetGameClearStateForRegion(REGION_KANTO, FALSE);
    HandleSavingData(SAVE_NORMAL);
    ClearSav1();
    ClearSav2();
    ClearSav3();
    loadStatus = LoadGameSave(SAVE_NORMAL);
    ClearSaveData();
    Save_ResetSaveCounters();
    EXPECT_EQ(loadStatus, SAVE_STATUS_OK);
    EXPECT_EQ(GetGlobalBadgeCount(), 8);
    EXPECT(!GetChampionStateForRegion(REGION_KANTO));
    EXPECT(HasCommittedFirstIndigoVictory());
    EXPECT_EQ(CalculateLeagueCircuitTrainerRating(), 48);
    EXPECT_EQ(GetTrainerRating(), 48);
    EXPECT_EQ(VarGet(VAR_TRAINER_RATING), 48);
}
#else
TEST("Trainer Rating rollback preserves saved Rating without circuit badge derivation")
{
    u8 index;

    for (index = 0; index < 8; index++)
    {
        SetBadgeStateForRegion(REGION_HOENN, index, TRUE);
        SetBadgeStateForRegion(REGION_JOHTO, index, TRUE);
    }
    SetChampionStateForRegion(REGION_KANTO, TRUE);
    SetChampionStateForRegion(REGION_JOHTO, TRUE);
    SetChampionStateForRegion(REGION_HOENN, TRUE);

    SetTrainerRating(0);
    EXPECT_EQ(GetTrainerRating(), 0);
    EXPECT_EQ(VarGet(VAR_TRAINER_RATING), 0);

    SetTrainerRating(17);
    EXPECT_EQ(GetTrainerRating(), 17);
    EXPECT_EQ(VarGet(VAR_TRAINER_RATING), 17);
}
#endif

TEST("Trainer Rating soft cap interpolates every seeded rating monotonically")
{
    static const u8 sExpectedAnchors[][2] =
    {
        { 0, 15 }, { 4, 16 }, { 8, 18 }, { 16, 23 }, { 30, 30 },
        { 40, 42 }, { 55, 60 }, { 65, 80 }, { 80, 100 },
    };
    u8 rating;
    u8 previousCap = 0;
    u8 i;

    for (rating = TRAINER_RATING_MIN; rating <= TRAINER_RATING_MAX; rating++)
    {
        SetTrainerRating(rating);
        EXPECT_GE(GetTrainerRatingSoftLevelCap(), previousCap);
        previousCap = GetTrainerRatingSoftLevelCap();
    }
    for (i = 0; i < ARRAY_COUNT(sExpectedAnchors); i++)
    {
        SetTrainerRating(sExpectedAnchors[i][0]);
        EXPECT_EQ(GetTrainerRatingSoftLevelCap(), sExpectedAnchors[i][1]);
    }
    SetTrainerRating(1);
    EXPECT_EQ(GetTrainerRatingSoftLevelCap(), 15);
    SetTrainerRating(2);
    EXPECT_EQ(GetTrainerRatingSoftLevelCap(), 16);
}
#endif // WAYFARER_V0_TRAINERS

TEST("Trainer Rating experience reduction grants full experience through the cap")
{
    u16 species = SPECIES_BULBASAUR;
    u32 capExp;

    SetTrainerRating(0);
    capExp = gExperienceTables[gSpeciesInfo[species].growthRate][GetTrainerRatingSoftLevelCap()];
    EXPECT_EQ(ApplyTrainerRatingExperienceReduction(species, capExp - 5, 5), 5);
    EXPECT_EQ(ApplyTrainerRatingExperienceReduction(species, capExp - 5, 6), 5 + 1);
    EXPECT_EQ(ApplyTrainerRatingExperienceReduction(species, capExp, 8), 4);
    EXPECT_EQ(ApplyTrainerRatingExperienceReduction(species, capExp, 1), 1);
    EXPECT_EQ(ApplyTrainerRatingExperienceReduction(species, capExp, 0), 0);
}

TEST("Level Cap challenge follows Trainer Rating, not Johto or Kanto badge flags")
{
    u32 rating;

    gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = 1;
    for (rating = 0; rating <= 160; rating += 20)
    {
        SetTrainerRating(rating);
        EXPECT_EQ(GetCurrentLevelCap(), GetTrainerRatingSoftLevelCap());
    }
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = 2;
    SetTrainerRating(40);
    EXPECT_EQ(GetCurrentLevelCap(), GetTrainerRatingSoftLevelCap());
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_LevelCap = 0;
}

TEST("Hoenn post-game reads Hoenn's own clear, not another region's")
{
    SetGameClearStateForRegion(REGION_HOENN, FALSE);
    SetGameClearStateForRegion(REGION_JOHTO, TRUE);
    EXPECT(FlagGet(FLAG_SYS_GAME_CLEAR));
    EXPECT(!IsHoennGameClear());
    SetGameClearStateForRegion(REGION_HOENN, TRUE);
    EXPECT(IsHoennGameClear());
    SetGameClearStateForRegion(REGION_JOHTO, FALSE);
    EXPECT(IsHoennGameClear());
    SetGameClearStateForRegion(REGION_HOENN, FALSE);
}

// The PC's HALL OF FAME and the post-game easy-chat words follow any League's clear, HOENN's included, and the
// PC script branches on the same answer as its menu.
TEST("Any region's clear unlocks the PC's Hall of Fame and the post-game words")
{
    SetGameClearStateForRegion(REGION_HOENN, FALSE);
    SetGameClearStateForRegion(REGION_JOHTO, FALSE);
    SetGameClearStateForRegion(REGION_KANTO, FALSE);
    FlagClear(FLAG_SYS_GAME_CLEAR);
    EXPECT(!HasAnyRegionGameClear());
    EXPECT_EQ(HasAnyRegionGameClearForScript(), FALSE);

    SetGameClearStateForRegion(REGION_HOENN, TRUE);
    EXPECT(!FlagGet(FLAG_SYS_GAME_CLEAR));
    EXPECT(HasAnyRegionGameClear());
    EXPECT_EQ(HasAnyRegionGameClearForScript(), TRUE);
    SetGameClearStateForRegion(REGION_HOENN, FALSE);

    SetGameClearStateForRegion(REGION_JOHTO, TRUE);
    EXPECT(HasAnyRegionGameClear());
    SetGameClearStateForRegion(REGION_JOHTO, FALSE);

    SetGameClearStateForRegion(REGION_KANTO, TRUE);
    EXPECT(HasAnyRegionGameClear());
    SetGameClearStateForRegion(REGION_KANTO, FALSE);
    FlagClear(FLAG_SYS_GAME_CLEAR);
}

#endif // IS_WAYFARER
