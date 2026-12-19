#include "global.h"
#include "battle.h"
#include "clock.h"
#include "event_data.h"
#include "fake_rtc.h"
#include "legendary_rest.h"
#include "pokemon.h"
#include "roamer.h"
#include "string_util.h"
#include "wayfarer_persistence.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/map_groups.h"

#if IS_WAYFARER

static void PrepareRestTest(void)
{
    WayfarerInitPersistentState();
    gBattleResults.legendaryDrivenOff = FALSE;
    ResetLegendaryRestDaily();
    LegendaryRest_OnMapLoad();
    gSpecialVar_0x8004 = FLAG_REST_MEWTWO;
}

TEST("Legendary rest: only a driven-off flee starts rest")
{
    u32 outcome;
    PrepareRestTest();
    ZeroEnemyPartyMons(); // Field scripts run after battle cleanup.
    for (outcome = B_OUTCOME_WON; outcome <= B_OUTCOME_CAUGHT; outcome++)
    {
        gBattleOutcome = outcome;
        if (outcome == B_OUTCOME_CAUGHT)
            EXPECT_EQ(GetLegendaryResult(), LEGENDARY_CAUGHT);
        else
            EXPECT_EQ(GetLegendaryResult(), LEGENDARY_PENDING);
        EXPECT(!FlagGet(FLAG_REST_MEWTWO));
    }
    gBattleOutcome = B_OUTCOME_MON_FLED;
    EXPECT_EQ(GetLegendaryResult(), LEGENDARY_PENDING);
    gBattleResults.legendaryDrivenOff = TRUE;
    gBattleResults.lastOpponentSpecies = SPECIES_MEWTWO;
    EXPECT_EQ(GetLegendaryResult(), LEGENDARY_DRIVEN_OFF);
    EXPECT_EQ(StringCompare(gStringVar1, GetSpeciesName(SPECIES_MEWTWO)), 0);
    EXPECT(FlagGet(FLAG_REST_MEWTWO));
}

TEST("Legendary rest: catch clears rest so the daily reset preserves caught visibility")
{
    PrepareRestTest();
    FlagSet(FLAG_REST_MEWTWO);
    FlagSet(FLAG_HIDE_MEWTWO);
    gBattleOutcome = B_OUTCOME_CAUGHT;
    EXPECT_EQ(GetLegendaryResult(), LEGENDARY_CAUGHT);
    EXPECT(!FlagGet(FLAG_REST_MEWTWO));
    ResetLegendaryRestDaily();
    LegendaryRest_OnMapLoad();
    EXPECT(FlagGet(FLAG_HIDE_MEWTWO));
}

TEST("Legendary rest: daily reset expires all 64 bits and defers visibility until map entry")
{
    u32 i;
    PrepareRestTest();
    FlagSet(FLAG_HIDE_MEWTWO);
    FlagSet(FLAG_HIDE_MOLTRES);
    FlagSet(FLAG_REST_MEWTWO);
    ResetLegendaryRestDaily();
    EXPECT(!FlagGet(FLAG_REST_MEWTWO));
    EXPECT(FlagGet(FLAG_HIDE_MEWTWO));
    EXPECT(FlagGet(FLAG_HIDE_MOLTRES));
    LegendaryRest_OnMapLoad();
    EXPECT(!FlagGet(FLAG_HIDE_MEWTWO));
    EXPECT(FlagGet(FLAG_HIDE_MOLTRES));
    for (i = 0; i < FLAG_LEGENDARY_REST_COUNT; i++)
        FlagSet(FLAG_LEGENDARY_REST_FIRST + i);
    ResetLegendaryRestDaily();
    for (i = 0; i < FLAG_LEGENDARY_REST_COUNT; i++)
        EXPECT(!FlagGet(FLAG_LEGENDARY_REST_FIRST + i));
}

TEST("Legendary rest: catching an encounter cancels an expired pending reveal")
{
    PrepareRestTest();
    FlagSet(FLAG_REST_MEWTWO);
    FlagSet(FLAG_HIDE_MEWTWO);
    ResetLegendaryRestDaily();
    gBattleOutcome = B_OUTCOME_CAUGHT;
    EXPECT_EQ(GetLegendaryResult(), LEGENDARY_CAUGHT);
    LegendaryRest_OnMapLoad();
    EXPECT(FlagGet(FLAG_HIDE_MEWTWO));
}

TEST("Legendary rest: a new rest survives a previous pending reveal")
{
    PrepareRestTest();
    FlagSet(FLAG_REST_MEWTWO);
    FlagSet(FLAG_HIDE_MEWTWO);
    ResetLegendaryRestDaily();
    gBattleOutcome = B_OUTCOME_MON_FLED;
    gBattleResults.legendaryDrivenOff = TRUE;
    gBattleResults.lastOpponentSpecies = SPECIES_MEWTWO;
    EXPECT_EQ(GetLegendaryResult(), LEGENDARY_DRIVEN_OFF);
    LegendaryRest_OnMapLoad();
    EXPECT(FlagGet(FLAG_HIDE_MEWTWO));
    EXPECT(FlagGet(FLAG_REST_MEWTWO));
    ResetLegendaryRestDaily();
    LegendaryRest_OnMapLoad();
    EXPECT(!FlagGet(FLAG_HIDE_MEWTWO));
}

TEST("Legendary rest: a pending reveal survives several day changes")
{
    PrepareRestTest();
    FlagSet(FLAG_REST_MEWTWO);
    FlagSet(FLAG_HIDE_MEWTWO);
    ResetLegendaryRestDaily();
    ResetLegendaryRestDaily();
    EXPECT(FlagGet(FLAG_HIDE_MEWTWO));
    LegendaryRest_OnMapLoad();
    EXPECT(!FlagGet(FLAG_HIDE_MEWTWO));
    // Consuming the reveal once must not clear a later story/catch hide.
    FlagSet(FLAG_HIDE_MEWTWO);
    LegendaryRest_OnMapLoad();
    EXPECT(FlagGet(FLAG_HIDE_MEWTWO));
}

TEST("Legendary rest: invalid script flag never modifies persistent state")
{
    PrepareRestTest();
    gSpecialVar_0x8004 = FLAG_CAUGHT_JIRACHI;
    gBattleResults.legendaryDrivenOff = TRUE;
    gBattleResults.lastOpponentSpecies = SPECIES_MEWTWO;
    gBattleOutcome = B_OUTCOME_MON_FLED;
    EXPECT_EQ(GetLegendaryResult(), LEGENDARY_PENDING);
    EXPECT(!FlagGet(FLAG_CAUGHT_JIRACHI));
}

TEST("Legendary rest: roamer keeps its slot and returns fully healed after resting")
{
    struct Roamer *roamer;
    u16 maxHp;
    u8 mapGroup, mapNum;
    PrepareRestTest();
    DeactivateAllRoamers();
    InitRoamer();
    gEncounteredRoamerIndex = 0;
    roamer = &gSaveBlock1Ptr->roamer[0];
    CreateRoamerMonInstance(0);
    maxHp = GetMonData(&gEnemyParty[0], MON_DATA_MAX_HP);
    roamer->hp = 1;
    roamer->statusA = STATUS1_POISON;
    roamer->statusB = 1;
    GetRoamerLocation(0, &mapGroup, &mapNum);
    EXPECT(IsRoamerAt(0, mapGroup, mapNum));
    RestEncounteredRoamer(&gEnemyParty[0]);
    EXPECT(!IsRoamerAt(0, mapGroup, mapNum));
    EXPECT(roamer->active);
    EXPECT(roamer->resting);
    EXPECT_EQ(roamer->hp, maxHp);
    EXPECT_EQ(roamer->statusA, 0);
    EXPECT_EQ(roamer->statusB, 0);
    EXPECT(!gSaveBlock1Ptr->roamer[1].resting);
    ResetLegendaryRestDaily();
    EXPECT(roamer->active);
    EXPECT(!roamer->resting);
    EXPECT_EQ(roamer->hp, maxHp);
    EXPECT(IsRoamerAt(0, mapGroup, mapNum));
}

TEST("Legendary rest: normal roamer flee preserves damage and status")
{
    u16 hp = 5;
    u32 status = STATUS1_POISON;
    PrepareRestTest();
    DeactivateAllRoamers();
    InitRoamer();
    gEncounteredRoamerIndex = 0;
    CreateRoamerMonInstance(0);
    SetMonData(&gEnemyParty[0], MON_DATA_HP, &hp);
    SetMonData(&gEnemyParty[0], MON_DATA_STATUS, &status);
    UpdateRoamerHPStatus(&gEnemyParty[0]);
    EXPECT_EQ(gSaveBlock1Ptr->roamer[0].hp, hp);
    EXPECT_EQ(gSaveBlock1Ptr->roamer[0].statusA, status);
    EXPECT(!gSaveBlock1Ptr->roamer[0].resting);
    gSaveBlock1Ptr->roamer[0].resting = TRUE;
    DeactivateAllRoamers();
    InitRoamer();
    EXPECT(!gSaveBlock1Ptr->roamer[0].resting);
}

TEST("Legendary rest: midnight and skipped days reset rest through the daily update")
{
    struct SiiRtcInfo oldClock = gSaveBlock3Ptr->fakeRTC;
    struct Time oldOffset = gSaveBlock2Ptr->localTimeOffset;
    struct WarpData oldLocation = gSaveBlock1Ptr->location;
    u16 oldDays = VarGet(VAR_DAYS);
    PrepareRestTest();
    memset(&gSaveBlock2Ptr->localTimeOffset, 0, sizeof(gSaveBlock2Ptr->localTimeOffset));
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_NEW_BARK_TOWN_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_NEW_BARK_TOWN_HNS);
    FlagSet(FLAG_SYS_CLOCK_SET);
    FakeRtc_ManuallySetTime(1, 23, 59, 59);
    InitTimeBasedEvents();
    FlagSet(FLAG_REST_MEWTWO);
    FlagSet(FLAG_HIDE_MEWTWO);
    DoTimeBasedEvents();
    EXPECT(FlagGet(FLAG_REST_MEWTWO));
    FakeRtc_AdvanceTimeBy(0, 0, 0, 1);
    DoTimeBasedEvents();
    EXPECT(!FlagGet(FLAG_REST_MEWTWO));
    EXPECT(FlagGet(FLAG_HIDE_MEWTWO));
    LegendaryRest_OnMapLoad();
    EXPECT(!FlagGet(FLAG_HIDE_MEWTWO));
    FlagSet(FLAG_REST_MEWTWO);
    FlagSet(FLAG_HIDE_MEWTWO);
    FakeRtc_AdvanceTimeBy(3, 0, 0, 0);
    DoTimeBasedEvents();
    EXPECT(!FlagGet(FLAG_REST_MEWTWO));
    EXPECT(FlagGet(FLAG_HIDE_MEWTWO));
    LegendaryRest_OnMapLoad();
    EXPECT(!FlagGet(FLAG_HIDE_MEWTWO));
    gSaveBlock3Ptr->fakeRTC = oldClock;
    gSaveBlock2Ptr->localTimeOffset = oldOffset;
    gSaveBlock1Ptr->location = oldLocation;
    VarSet(VAR_DAYS, oldDays);
}
#endif
