#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "load_save.h"
#include "main.h"
#include "malloc.h"
#include "event_scripts.h"
#include "field_screen_effect.h"
#include "field_specials.h"
#include "overworld.h"
#include "pokemon.h"
#include "region_map.h"
#include "regions.h"
#include "save.h"
#include "script.h"
#include "trainer_rating.h"
#include "wayfarer_persistence.h"
#include "league_events.h"
#include "wayfarer_sevii_story.h"
#include "wayfarer_sevii_state.h"
#include "wayfarer_origin.h"
#include "wayfarer_appearance.h"
#include "wayfarer_kanto_opening.h"
#include "wayfarer_ss_anne.h"
#include "test/test.h"
#include "test/overworld_script.h"
#include "wayfarer_world.h"
#include "gba/flash_internal.h"
#include "agb_flash.h"
#include "constants/heal_locations.h"
#include "constants/opponents.h"
#include "constants/maps.h"
#include "constants/songs.h"
#include "constants/weather.h"
#include "config/league_circuit.h"

#if IS_WAYFARER

TEST("Wayfarer Power Plant Zapdos requires its scaled TR threshold and unresolved dedicated state")
{
    FlagClear(FLAG_WAYFARER_POWER_PLANT_ZAPDOS_RESOLVED);
    EXPECT_NE(FLAG_WAYFARER_POWER_PLANT_ZAPDOS_RESOLVED, FLAG_HIDE_ZAPDOS);

    SetTrainerRating(WAYFARER_BIRD_CAPTURE_TR - 1);
    EXPECT(!WayfarerPowerPlant_IsZapdosEligible());

    SetTrainerRating(WAYFARER_BIRD_CAPTURE_TR);
    EXPECT(WayfarerPowerPlant_IsZapdosEligible());

    FlagSet(FLAG_WAYFARER_POWER_PLANT_ZAPDOS_RESOLVED);
    EXPECT(!WayfarerPowerPlant_IsZapdosEligible());
}

TEST("Mt. Silver Moltres waits for the birds' TR threshold, like its Mt. Ember twin")
{
    EXPECT_EQ(WAYFARER_BIRD_CAPTURE_TR, WAYFARER_LEGENDARY_TR);

    SetTrainerRating(WAYFARER_BIRD_CAPTURE_TR - 1);
    EXPECT(!WayfarerMtSilver_IsMoltresEligible());

    SetTrainerRating(WAYFARER_BIRD_CAPTURE_TR);
    EXPECT(WayfarerMtSilver_IsMoltresEligible());
}

TEST("Cerulean Cave Mewtwo waits for the legendary TR threshold on top of its guard")
{
    SetTrainerRating(WAYFARER_LEGENDARY_TR - 1);
    EXPECT(!WayfarerCeruleanCave_IsMewtwoEligible());

    SetTrainerRating(WAYFARER_LEGENDARY_TR);
    EXPECT(WayfarerCeruleanCave_IsMewtwoEligible());
}

TEST("Late Hoenn legendaries wait for the resolved crisis and the legendary TR, never a Hall of Fame")
{
    VarSet(WAYFARER_HOENN_SKY_PILLAR_STATE_VAR, 1);
    SetTrainerRating(WAYFARER_LEGENDARY_TR);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    EXPECT(!WayfarerHoenn_IsLateLegendaryReady());

    VarSet(WAYFARER_HOENN_SKY_PILLAR_STATE_VAR, 2);
    EXPECT(WayfarerHoenn_IsLateLegendaryReady());
    VarSet(WAYFARER_HOENN_SKY_PILLAR_STATE_VAR, 3);
    EXPECT(WayfarerHoenn_IsLateLegendaryReady());

    SetTrainerRating(WAYFARER_LEGENDARY_TR - 1);
    EXPECT(!WayfarerHoenn_IsLateLegendaryReady());
}

TEST("Team Aqua's Mt. Pyre lead is true only between Mt. Chimney and the orb theft")
{
    FlagClear(WAYFARER_HOENN_MT_CHIMNEY_DONE_FLAG);
    FlagClear(WAYFARER_HOENN_MT_PYRE_ORB_FLAG);
    EXPECT(!WayfarerHoenn_IsMtPyreLead());

    FlagSet(WAYFARER_HOENN_MT_CHIMNEY_DONE_FLAG);
    EXPECT(WayfarerHoenn_IsMtPyreLead());

    FlagSet(WAYFARER_HOENN_MT_PYRE_ORB_FLAG);
    EXPECT(!WayfarerHoenn_IsMtPyreLead());
}

TEST("Abnormal weather reaches the Hoenn scripts, and a beaten legendary is not reported again")
{
    u32 i;

    FlagClear(HOENN_FLAG_ID(0x1BF));
    FlagSet(HOENN_FLAG_ID(0x1BE)); // Kyogre beaten: only Groudon's drought is left.
    for (i = 0; i < 32; i++)
    {
        CreateAbnormalWeatherEvent();
        EXPECT_GE(VarGet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION)), TERRA_CAVE_LOCATIONS_START);
        EXPECT_LT(VarGet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION)), MARINE_CAVE_LOCATIONS_START);
        EXPECT(!GetAbnormalWeatherMapNameAndType());
    }

    FlagClear(HOENN_FLAG_ID(0x1BE));
    FlagSet(HOENN_FLAG_ID(0x1BF)); // Groudon beaten: only Kyogre's rain is left.
    for (i = 0; i < 32; i++)
    {
        CreateAbnormalWeatherEvent();
        EXPECT_GE(VarGet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION)), MARINE_CAVE_LOCATIONS_START);
        EXPECT(GetAbnormalWeatherMapNameAndType());
    }
}

TEST("Abnormal weather ends on its own route after 1000 steps")
{
    VarSet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION), ABNORMAL_WEATHER_ROUTE_114_NORTH);
    VarSet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_STEP_COUNTER), 999);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE114);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE114);

    EXPECT(AbnormalWeatherHasExpired());
    EXPECT_EQ(VarGet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_STEP_COUNTER)), 0);
}

TEST("Abnormal weather lapses quietly away from its route")
{
    VarSet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION), ABNORMAL_WEATHER_ROUTE_114_NORTH);
    VarSet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_STEP_COUNTER), 999);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_NEW_BARK_TOWN_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_NEW_BARK_TOWN_HNS);

    EXPECT(!AbnormalWeatherHasExpired());
    EXPECT_EQ(VarGet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION)), ABNORMAL_WEATHER_NONE);
    EXPECT_EQ(VarGet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_STEP_COUNTER)), 0);
}

TEST("Abnormal weather outlasting the player in a cave waits for them to leave")
{
    VarSet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION), ABNORMAL_WEATHER_ROUTE_114_NORTH);
    VarSet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_STEP_COUNTER), 999);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_TERRA_CAVE_END);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_TERRA_CAVE_END);

    EXPECT(!AbnormalWeatherHasExpired());
    EXPECT_EQ(VarGet(HOENN_VAR_ID(VAR_SHOULD_END_ABNORMAL_WEATHER)), 1);
    EXPECT_EQ(VarGet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION)), ABNORMAL_WEATHER_ROUTE_114_NORTH);
}

TEST("A whiteout clears abnormal weather that was due to end")
{
    VarSet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION), ABNORMAL_WEATHER_ROUTE_114_NORTH);
    VarSet(HOENN_VAR_ID(VAR_SHOULD_END_ABNORMAL_WEATHER), 1);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_TERRA_CAVE_END);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_TERRA_CAVE_END);
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_WOBBUFFET, 5, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();

    DoWhiteOut();

    EXPECT_EQ(VarGet(HOENN_VAR_ID(VAR_SHOULD_END_ABNORMAL_WEATHER)), 0);
    EXPECT_EQ(VarGet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION)), ABNORMAL_WEATHER_NONE);
}

TEST("Kyogre's rain reaches the underwater route's escape warp and ends like Groudon's drought")
{
    VarSet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION), ABNORMAL_WEATHER_ROUTE_105_NORTH);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_UNDERWATER_ROUTE105);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_UNDERWATER_ROUTE105);

    RUN_OVERWORLD_SCRIPT(
        call AbnormalWeather_Underwater_SetupEscapeWarp;
    );

    EXPECT_EQ(gSaveBlock1Ptr->escapeWarp.mapGroup, MAP_GROUP(MAP_ROUTE105));
    EXPECT_EQ(gSaveBlock1Ptr->escapeWarp.mapNum, MAP_NUM(MAP_ROUTE105));
    EXPECT_EQ(gSaveBlock1Ptr->escapeWarp.x, 11);
    EXPECT_EQ(gSaveBlock1Ptr->escapeWarp.y, 29);

    VarSet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_STEP_COUNTER), 999);
    EXPECT(!AbnormalWeatherHasExpired());
    EXPECT_EQ(VarGet(HOENN_VAR_ID(VAR_SHOULD_END_ABNORMAL_WEATHER)), 1);

    VarSet(HOENN_VAR_ID(VAR_SHOULD_END_ABNORMAL_WEATHER), 0);
    VarSet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_STEP_COUNTER), 999);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE105);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE105);
    EXPECT(AbnormalWeatherHasExpired());
}

TEST("Wayfarer new-game state hides Blue until the Anne visitor scene")
{
    FlagClear(FLAG_WAYFARER_SS_ANNE_HIDE_BLUE);
    WayfarerInitPersistentState();
    EXPECT(FlagGet(FLAG_WAYFARER_SS_ANNE_HIDE_BLUE));
}

TEST("Wayfarer S.S. Anne access remains open until every one-time receipt is complete")
{
    static const u16 receiptFlags[] =
    {
        FLAG_WAYFARER_SS_ANNE_ITEM_TM31, FLAG_WAYFARER_SS_ANNE_ITEM_TM44,
        FLAG_WAYFARER_SS_ANNE_BLUE_MET, FLAG_WAYFARER_SS_ANNE_CAPTAIN_REWARDED,
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(receiptFlags); i++)
        FlagSet(receiptFlags[i]);
    for (i = 0; i < TRAINER_WAYFARER_SS_ANNE_COUNT; i++)
        WayfarerSSAnneTrainerDefeatSet(i);
    EXPECT(!WayfarerSSAnneHasUnfinishedContent());

    FlagClear(FLAG_WAYFARER_SS_ANNE_ITEM_TM31);
    EXPECT(WayfarerSSAnneHasUnfinishedContent());
    FlagSet(FLAG_WAYFARER_SS_ANNE_ITEM_TM31);
    FlagClear(FLAG_WAYFARER_SS_ANNE_CAPTAIN_REWARDED);
    EXPECT(WayfarerSSAnneHasUnfinishedContent());
    FlagSet(FLAG_WAYFARER_SS_ANNE_CAPTAIN_REWARDED);
    WayfarerSSAnneTrainerDefeatClear(0);
    EXPECT(WayfarerSSAnneHasUnfinishedContent());
    WayfarerSSAnneTrainerDefeatSet(0);
    EXPECT(!WayfarerSSAnneHasUnfinishedContent());
}

TEST("Wayfarer S.S. Anne daily item spots don't count toward completion")
{
    static const u16 receiptFlags[] =
    {
        FLAG_WAYFARER_SS_ANNE_ITEM_TM31, FLAG_WAYFARER_SS_ANNE_ITEM_TM44,
        FLAG_WAYFARER_SS_ANNE_BLUE_MET, FLAG_WAYFARER_SS_ANNE_CAPTAIN_REWARDED,
    };
    static const u16 dailyFlags[] =
    {
        FLAG_WAYFARER_SS_ANNE_ITEM_STARDUST, FLAG_WAYFARER_SS_ANNE_ITEM_X_ATTACK,
        FLAG_WAYFARER_SS_ANNE_ITEM_ETHER, FLAG_WAYFARER_SS_ANNE_ITEM_SUPER_POTION,
        FLAG_WAYFARER_SS_ANNE_ITEM_GREAT_BALL, FLAG_WAYFARER_SS_ANNE_ITEM_HYPER_POTION,
        FLAG_WAYFARER_SS_ANNE_ITEM_CHESTO_BERRY, FLAG_WAYFARER_SS_ANNE_ITEM_PECHA_BERRY,
        FLAG_WAYFARER_SS_ANNE_ITEM_CHERI_BERRY,
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(receiptFlags); i++)
        FlagSet(receiptFlags[i]);
    for (i = 0; i < ARRAY_COUNT(dailyFlags); i++)
        FlagClear(dailyFlags[i]);
    for (i = 0; i < TRAINER_WAYFARER_SS_ANNE_COUNT; i++)
        WayfarerSSAnneTrainerDefeatSet(i);
    EXPECT(!WayfarerSSAnneHasUnfinishedContent());
}

TEST("Wayfarer Bill rescue state is distinct from Anne completion state")
{
    FlagClear(FLAG_WAYFARER_BILL_RESCUED);
    FlagClear(FLAG_WAYFARER_BILL_SS_TICKET_SETTLED);
    EXPECT_NE(FLAG_WAYFARER_BILL_RESCUED, FLAG_WAYFARER_SS_ANNE_TRAINER_TREVOR);
    EXPECT_NE(FLAG_WAYFARER_BILL_SS_TICKET_SETTLED, FLAG_WAYFARER_BILL_RESCUED);
    EXPECT(!FlagGet(FLAG_WAYFARER_BILL_RESCUED));
    EXPECT(!FlagGet(FLAG_WAYFARER_BILL_SS_TICKET_SETTLED));

    FlagSet(FLAG_WAYFARER_BILL_RESCUED);
    EXPECT(FlagGet(FLAG_WAYFARER_BILL_RESCUED));
    EXPECT(!FlagGet(FLAG_WAYFARER_BILL_SS_TICKET_SETTLED));
    FlagSet(FLAG_WAYFARER_BILL_SS_TICKET_SETTLED);
    EXPECT(FlagGet(FLAG_WAYFARER_BILL_SS_TICKET_SETTLED));
}

extern int GameClear(void);

// A sector and a SaveBlock3 image for the save tests that use them, allocated per test (AllocTestBuffers): the test
// ELF's EWRAM is nearly full, and the runner resets and leak-checks the heap around every test.
EWRAM_DATA static struct SaveSector *sWayfarerTestSectorPtr = NULL;
EWRAM_DATA static u8 (*sWayfarerExpectedSaveBlock3Ptr)[sizeof(struct SaveBlock3)] = NULL;
#define sWayfarerTestSector (*sWayfarerTestSectorPtr)
#define sWayfarerExpectedSaveBlock3 (*sWayfarerExpectedSaveBlock3Ptr)

static void AllocTestBuffers(void)
{
    sWayfarerTestSectorPtr = AllocZeroed(sizeof(*sWayfarerTestSectorPtr));
    sWayfarerExpectedSaveBlock3Ptr = AllocZeroed(sizeof(*sWayfarerExpectedSaveBlock3Ptr));
}

static void FreeTestBuffers(void)
{
    TRY_FREE_AND_SET_NULL(sWayfarerTestSectorPtr);
    TRY_FREE_AND_SET_NULL(sWayfarerExpectedSaveBlock3Ptr);
}

TEST("Wayfarer Hoenn variables use an isolated full-size bank")
{
    const u16 first = HOENN_VAR_ID(0x4000);
    const u16 last = HOENN_VAR_ID(0x40FF);

    EXPECT_NE(first, 0);
    EXPECT_NE(first, VARS_START);
    EXPECT(VarSet(first, 1234));
    EXPECT(VarSet(last, 5678));
    EXPECT_EQ(VarGet(first), 1234);
    EXPECT_EQ(VarGet(last), 5678);
    EXPECT_EQ(VarGet(VARS_START), 0);

    ClearTempFieldEventData();
    EXPECT_EQ(VarGet(first), 0);
    EXPECT_EQ(VarGet(last), 5678);
}

TEST("Wayfarer Sevii flags and variables use the dedicated SaveBlock3 bank")
{
    const u16 lastFlag = WAYFARER_SEVII_FLAG_ID(WAYFARER_SEVII_FLAG_COUNT - 1);
    const u16 lastVar = WAYFARER_SEVII_VAR_ID(WAYFARER_SEVII_VAR_COUNT - 1);

    WayfarerSeviiInitPersistentState();
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_DOTTED_HOLE_OPEN) == FALSE);
    EXPECT_EQ(VarGet(VAR_WAYFARER_SEVII_SELPHY_REQUESTED_SPECIES), 0);
    FlagSet(FLAG_WAYFARER_SEVII_DOTTED_HOLE_OPEN);
    FlagSet(lastFlag);
    EXPECT(VarSet(VAR_WAYFARER_SEVII_SELPHY_REQUESTED_SPECIES, SPECIES_MEOWTH));
    EXPECT(VarSet(lastVar, 0xBEEF));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_DOTTED_HOLE_OPEN));
    EXPECT(FlagGet(lastFlag));
    EXPECT_EQ(VarGet(VAR_WAYFARER_SEVII_SELPHY_REQUESTED_SPECIES), SPECIES_MEOWTH);
    EXPECT_EQ(VarGet(lastVar), 0xBEEF);
    FlagToggle(lastFlag);
    FlagClear(FLAG_WAYFARER_SEVII_DOTTED_HOLE_OPEN);
    EXPECT(!FlagGet(lastFlag));
    EXPECT(!FlagGet(FLAG_WAYFARER_SEVII_DOTTED_HOLE_OPEN));
}

TEST("Wayfarer Sevii initialization and Tower record validation are atomic")
{
    struct WayfarerSeviiTrainerTowerRecords *records;

    WayfarerSeviiInitPersistentState();
    records = WayfarerSevii_GetTrainerTowerRecords();
    EXPECT(records != NULL);
    EXPECT(WayfarerSeviiPersistentStateIsValid());
    EXPECT_EQ(sizeof(gSaveBlock3Ptr->wayfarerSevii), 208);
    EXPECT_EQ(VarGet(VAR_WAYFARER_SEVII_HERACROSS_SIZE_RECORD), WAYFARER_SEVII_HERACROSS_DEFAULT_SIZE_RECORD);
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_RETURNED_LOSTELLE));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_RETURNED_SELPHY));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_DOTTED_HOLE_SCIENTIST));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_LOCAL_ROCKETS));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_COMBATANTS));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_GIDEON));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_RUBY_GUARDS));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_RIVALS));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_THREE_ISLAND_BIKERS));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_ADMIN_1));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_GRUNT_47));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_GRUNT_48));
    EXPECT(FlagGet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_ADMIN_2));

    records->bestTime[CHALLENGE_TYPE_SINGLE] = 1234;
    EXPECT(!WayfarerSeviiPersistentStateIsValid());
    records->completedMask = 1 << CHALLENGE_TYPE_SINGLE;
    EXPECT(WayfarerSeviiPersistentStateIsValid());
    records->pendingPrize = ITEM_UP_GRADE;
    EXPECT(WayfarerSeviiPersistentStateIsValid());
    records->pendingPrize = ITEM_MASTER_BALL;
    EXPECT(!WayfarerSeviiPersistentStateIsValid());

    WayfarerSeviiInitPersistentState();
    EXPECT(WayfarerSeviiPersistentStateIsValid());
    EXPECT_EQ(records->bestTime[CHALLENGE_TYPE_SINGLE], 0);
    EXPECT_EQ(records->pendingPrize, ITEM_NONE);
}

TEST("Wayfarer Sevii Trainer defeat bits cover the fixed allocation")
{
    WayfarerSeviiInitPersistentState();
    WayfarerSeviiTrainerDefeatSet(0);
    WayfarerSeviiTrainerDefeatSet(WAYFARER_SEVII_TRAINER_COUNT - 1);
    EXPECT(WayfarerSeviiTrainerDefeatGet(0));
    EXPECT(WayfarerSeviiTrainerDefeatGet(WAYFARER_SEVII_TRAINER_COUNT - 1));
    EXPECT(!WayfarerSeviiTrainerDefeatGet(WAYFARER_SEVII_TRAINER_COUNT));
    WayfarerSeviiTrainerDefeatSet(WAYFARER_SEVII_TRAINER_COUNT);
    EXPECT(!WayfarerSeviiTrainerDefeatGet(WAYFARER_SEVII_TRAINER_COUNT));
    WayfarerSeviiTrainerDefeatClear(0);
    EXPECT(!WayfarerSeviiTrainerDefeatGet(0));
    WayfarerSeviiTrainerDefeatClear(WAYFARER_SEVII_TRAINER_COUNT);
}

TEST("Wayfarer Sevii rematch state is packed and bounds safe")
{
    WayfarerSeviiInitPersistentState();
    WayfarerSeviiRematchStageSet(0, 3);
    WayfarerSeviiRematchStageSet(3, 2);
    WayfarerSeviiRematchStageSet(WAYFARER_SEVII_REMATCH_FAMILY_COUNT - 1, 1);
    EXPECT_EQ(WayfarerSeviiRematchStageGet(0), 3);
    EXPECT_EQ(WayfarerSeviiRematchStageGet(3), 2);
    EXPECT_EQ(WayfarerSeviiRematchStageGet(WAYFARER_SEVII_REMATCH_FAMILY_COUNT - 1), 1);
    EXPECT_EQ(WayfarerSeviiRematchStageGet(WAYFARER_SEVII_REMATCH_FAMILY_COUNT), 0);
    WayfarerSeviiRematchStageSet(WAYFARER_SEVII_REMATCH_FAMILY_COUNT, 3);

    WayfarerSeviiRematchPendingSet(0, TRUE);
    WayfarerSeviiRematchPendingSet(WAYFARER_SEVII_REMATCH_FAMILY_COUNT - 1, TRUE);
    EXPECT(WayfarerSeviiRematchPendingGet(0));
    EXPECT(WayfarerSeviiRematchPendingGet(WAYFARER_SEVII_REMATCH_FAMILY_COUNT - 1));
    EXPECT(!WayfarerSeviiRematchPendingGet(WAYFARER_SEVII_REMATCH_FAMILY_COUNT));
    WayfarerSeviiRematchPendingSet(WAYFARER_SEVII_REMATCH_FAMILY_COUNT, TRUE);
    WayfarerSeviiRematchClearAllPending();
    EXPECT(!WayfarerSeviiRematchPendingGet(0));
    EXPECT(!WayfarerSeviiRematchPendingGet(WAYFARER_SEVII_REMATCH_FAMILY_COUNT - 1));
}

TEST("Wayfarer common-script source follows the map catalog")
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F);
    EXPECT(WayfarerIsCurrentMapHoennSource());

    // HnS reuses Hoenn geography for several maps; source must not be inferred
    // from the region-map section.
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS);
    EXPECT(!WayfarerIsCurrentMapHoennSource());
}

TEST("Wayfarer Hoenn starter state initializes to no choice and no delivery")
{
    VarSet(VAR_HOENN_STARTER_CHOICE, HOENN_STARTER_CHOICE_TORCHIC);
    FlagSet(FLAG_HOENN_STARTER_RECEIVED);
    FlagClear(WAYFARER_HOENN_HIDE_ROUTE_103_RIVAL_FLAG);

    WayfarerInitPersistentState();

    EXPECT_EQ(VarGet(VAR_HOENN_STARTER_CHOICE), HOENN_STARTER_CHOICE_NONE);
    EXPECT(!FlagGet(FLAG_HOENN_STARTER_RECEIVED));
    EXPECT(FlagGet(HOENN_FLAG_ID(WAYFARER_HOENN_HIDE_ROUTE_103_RIVAL_FLAG)));
    EXPECT(!FlagGet(WAYFARER_HOENN_HIDE_ROUTE_103_RIVAL_FLAG));
}

TEST("Wayfarer current region follows map source rather than reused Hoenn map sections")
{
    WayfarerInitPersistentState();

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_BATTLE_FRONTIER_OUTSIDE_WEST);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_WEST);
    EXPECT_EQ(WayfarerGetCurrentMapRegion(), REGION_HOENN);

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS);
    EXPECT_EQ(WayfarerGetCurrentMapRegion(), REGION_JOHTO);

    WayfarerSetSavedCurrentRegion(REGION_KANTO);
    EXPECT_EQ(WayfarerGetCurrentMapRegion(), REGION_KANTO);

    // Entering Hoenn must not replace the last Kanto/Johto context used by
    // HNS-source special maps.
    WayfarerSetSavedCurrentRegion(REGION_HOENN);
    EXPECT_EQ(WayfarerGetCurrentMapRegion(), REGION_KANTO);
}

TEST("Wayfarer global current region and battle music use Hoenn map provenance")
{
    u32 previousBattleTypeFlags = gBattleTypeFlags;
    const struct MapHeader *header;

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE111);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE111);
    header = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->location.mapGroup,
                                                gSaveBlock1Ptr->location.mapNum);
    gMapHeader = *header;
    gBattleTypeFlags = 0;

    // Route 111's raw Hoenn section id collides with an HNS range. Global
    // gameplay dispatch must use map provenance rather than that presentation id.
    EXPECT_NE(GetRegionForSectionId(gMapHeader.regionMapSectionId), REGION_HOENN);
    EXPECT_EQ(GetCurrentRegion(), REGION_HOENN);
    EXPECT_EQ(GetBattleBGM(), MUS_VS_WILD);

    gBattleTypeFlags = previousBattleTypeFlags;
}

TEST("Wayfarer HNS side regions retain their explicit runtime identity")
{
    WayfarerInitPersistentState();
    WayfarerSetSavedCurrentRegion(REGION_KANTO);

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_AKALA_ISLE_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_AKALA_ISLE_HNS);
    EXPECT_EQ(GetCurrentRegion(), REGION_ALOLA);
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_KANTO);

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_NEWSINJOH_HOTSPRINGS_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_NEWSINJOH_HOTSPRINGS_HNS);
    EXPECT_EQ(GetCurrentRegion(), REGION_HISUI);
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_KANTO);
}

static void SetTestLocation(u16 map)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
}

TEST("Wayfarer Sevii maps are Galar while saved region context stays Kanto")
{
    static const u16 sSeviiMaps[] = {
        MAP_ONE_ISLAND,
        MAP_FOUR_ISLAND_POKEMON_DAY_CARE,
        MAP_FOUR_ISLAND_ICEFALL_CAVE_1F,
        MAP_SIX_ISLAND_DOTTED_HOLE_B4F,
        MAP_SEVEN_ISLAND,
    };
    u32 i;

    WayfarerInitPersistentState();
    WayfarerSetSavedCurrentRegion(REGION_KANTO);

    for (i = 0; i < ARRAY_COUNT(sSeviiMaps); i++)
    {
        SetTestLocation(sSeviiMaps[i]);
        EXPECT_EQ(GetCurrentRegion(), REGION_GALAR);
        EXPECT_EQ(WayfarerGetCurrentRegionForScript(), REGION_GALAR);
        // Galar is not a league region: leagues, badges and the saved context
        // keep reading Kanto.
        WayfarerUpdateHnsRegionContextForMap(MAP_GROUP(sSeviiMaps[i]), MAP_NUM(sSeviiMaps[i]));
        EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_KANTO);
    }
}

TEST("Wayfarer Sevii keeps the Kanto battle themes under Galar")
{
    u32 previousBattleTypeFlags = gBattleTypeFlags;

    WayfarerInitPersistentState();
    gBattleTypeFlags = 0;
    SetTestLocation(MAP_ONE_ISLAND);
    EXPECT_EQ(GetCurrentRegion(), REGION_GALAR);
    EXPECT_EQ(GetBattleBGM(), MUS_HG_VS_WILD_KANTO);
    gBattleTypeFlags = previousBattleTypeFlags;
}

TEST("Wayfarer Sinjoh maps are Hisui")
{
    static const u16 sSinjohMaps[] = {
        MAP_NEW_SINJOH_HNS,
        MAP_ROUTE49_HNS,
        MAP_SNOWSWEPT_CAVERN_HNS,
        MAP_SINJOH_RUINS_HNS,
    };
    u32 i;

    WayfarerInitPersistentState();
    for (i = 0; i < ARRAY_COUNT(sSinjohMaps); i++)
    {
        SetTestLocation(sSinjohMaps[i]);
        EXPECT_EQ(GetCurrentRegion(), REGION_HISUI);
    }
}

TEST("Wayfarer region-conditioned evolutions follow the map region")
{
    struct Pokemon mon;

    WayfarerInitPersistentState();

    // Galar-only: Koffing becomes Galarian Weezing in Sevii, Weezing elsewhere.
    CreateMon(&mon, SPECIES_KOFFING, 35, 32, OTID_STRUCT_PRESET(0));
    SetTestLocation(MAP_ONE_ISLAND);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, 0),
              SPECIES_WEEZING_GALAR);
    SetTestLocation(MAP_NEW_SINJOH_HNS);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, 0),
              SPECIES_WEEZING);

    // Hisui-only: Hisuian Qwilfish with Barb Barrage becomes Overqwil in
    // Sinjoh only.
    CreateMon(&mon, SPECIES_QWILFISH_HISUI, 30, 32, OTID_STRUCT_PRESET(0));
    SetMonMoveSlot(&mon, MOVE_BARB_BARRAGE, 0);
    SetTestLocation(MAP_NEW_SINJOH_HNS);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, 0),
              SPECIES_OVERQWIL);
    SetTestLocation(MAP_ONE_ISLAND);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, 0),
              SPECIES_NONE);
}

TEST("Wayfarer inert Sinnoh maps do not update saved region state")
{
    WayfarerInitPersistentState();
    WayfarerSetSavedCurrentRegion(REGION_KANTO);
    WayfarerSetSavedCurrentRegion(REGION_HOENN);

    WayfarerUpdateHnsRegionContextForMap(MAP_GROUP(MAP_TWINLEAF_TOWN),
                                        MAP_NUM(MAP_TWINLEAF_TOWN));

    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_HOENN);
    EXPECT_EQ(gSaveBlock3Ptr->wayfarerHoenn.hnsRegionContext, REGION_KANTO);
}

TEST("Wayfarer explicit HNS map transitions update special-map fallback context")
{
    WayfarerInitPersistentState();

    SetWarpDestinationToMapWarp(MAP_GROUP(MAP_PALLET_TOWN_HNS),
                                MAP_NUM(MAP_PALLET_TOWN_HNS), WARP_ID_NONE);
    WarpIntoMap();
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_KANTO);

    SetWarpDestinationToMapWarp(MAP_GROUP(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS),
                                MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS), WARP_ID_NONE);
    WarpIntoMap();
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_KANTO);
    EXPECT_EQ(GetCurrentRegion(), REGION_KANTO);

    SetWarpDestinationToMapWarp(MAP_GROUP(MAP_NEW_BARK_TOWN_HNS),
                                MAP_NUM(MAP_NEW_BARK_TOWN_HNS), WARP_ID_NONE);
    WarpIntoMap();
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_JOHTO);

    SetWarpDestinationToMapWarp(MAP_GROUP(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS),
                                MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS), WARP_ID_NONE);
    WarpIntoMap();
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_JOHTO);
    EXPECT_EQ(GetCurrentRegion(), REGION_JOHTO);
}

TEST("Wayfarer direct Hoenn warps update the saved region without replacing HNS context")
{
    WayfarerInitPersistentState();
    WayfarerSetSavedCurrentRegion(REGION_KANTO);

    SetWarpDestinationToMapWarp(MAP_GROUP(MAP_LITTLEROOT_TOWN),
                                MAP_NUM(MAP_LITTLEROOT_TOWN), WARP_ID_NONE);
    WarpIntoMap();
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_HOENN);
    EXPECT_EQ(GetCurrentRegion(), REGION_HOENN);

    SetWarpDestinationToMapWarp(MAP_GROUP(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS),
                                MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS), WARP_ID_NONE);
    WarpIntoMap();
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_HOENN);
    EXPECT_EQ(GetCurrentRegion(), REGION_KANTO);
}

TEST("Wayfarer Hoenn Town Map uses Hoenn art grid and section semantics")
{
    const struct MapHeader *header;
    const struct RegionMapLocation *entries;
    struct RegionMap *regionMap;
    const u16 petalburgVisited = HOENN_FLAG_ID(WAYFARER_HOENN_VISITED_FLAG_START + 7);

    FlagClear(petalburgVisited);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_PETALBURG_CITY);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_PETALBURG_CITY);
    header = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->location.mapGroup,
                                                gSaveBlock1Ptr->location.mapNum);
    entries = GetActiveRegionMapEntries();

    EXPECT(header != NULL);
    EXPECT_NE(header->regionMapSectionId, 0);
    EXPECT_EQ(header->regionMapSectionId, 7);
    EXPECT_GT(entries[header->regionMapSectionId].width, 0);
    EXPECT_GT(entries[header->regionMapSectionId].height, 0);
    EXPECT_EQ(GetRegionMapType(header->regionMapSectionId), REGION_MAP_HOENN);
    EXPECT_EQ(GetRegionMapSecIdAt(2, 11), header->regionMapSectionId);

    // InitRegionMap drives the complete LoadRegionMapGfx state machine,
    // including art selection, cursor initialization, and mapsec typing.
    gMapHeader = *header;
    // Heap, not EWRAM: the mechanics-test ELF has no static room to spare.
    regionMap = Alloc(sizeof(*regionMap));
    ASSUME(regionMap != NULL);
    InitRegionMap(regionMap, FALSE);
    EXPECT_EQ(regionMap->mapSecId, header->regionMapSectionId);
    EXPECT_EQ(regionMap->cursorPosX, 2);
    EXPECT_EQ(regionMap->cursorPosY, 11);
    EXPECT_EQ(regionMap->mapSecType, MAPSECTYPE_CITY_CANTFLY);

    FlagSet(petalburgVisited);
    InitRegionMap(regionMap, FALSE);
    EXPECT_EQ(regionMap->mapSecType, MAPSECTYPE_CITY_CANFLY);
    FlagClear(petalburgVisited);
    Free(regionMap);
}

TEST("Wayfarer HNS Battle Frontier whiteout uses HNS lifecycle cleanup")
{
    const u16 hoennStoryFlag = HOENN_FLAG_ID(0x4FB);
    const u16 hoennStoryVar = HOENN_VAR_ID(0x4096);

    WayfarerInitPersistentState();
    WayfarerSetSavedCurrentRegion(REGION_HOENN);
    SetRegionVisitedState(REGION_HOENN, FALSE);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS);
    FlagSet(FLAG_NO_WILD_CATCHING);
    FlagSet(FLAG_NO_WILD_RUNNING);
    FlagSet(hoennStoryFlag);
    VarSet(hoennStoryVar, 2);

    EXPECT_EQ(WayfarerGetCurrentRegionForScript(), REGION_JOHTO);
    EXPECT(!WayfarerShouldWhiteOutToLavaridge());
    RunScriptImmediately(EventScript_WhiteOut);

    EXPECT(!FlagGet(FLAG_NO_WILD_CATCHING));
    EXPECT(!FlagGet(FLAG_NO_WILD_RUNNING));
    EXPECT(FlagGet(hoennStoryFlag));
    EXPECT_EQ(VarGet(hoennStoryVar), 2);
    EXPECT(!GetRegionVisitedState(REGION_HOENN));
}

TEST("Wayfarer heal locations update saved region through map provenance")
{
    WayfarerInitPersistentState();
    WayfarerSetSavedCurrentRegion(REGION_KANTO);

    SetLastHealLocationWarp(HEAL_LOCATION_BATTLE_FRONTIER_OUTSIDE_EAST_HNS);
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_KANTO);

    SetLastHealLocationWarp(HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F);
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_HOENN);
    EXPECT_EQ(WayfarerGetRegionForMap(MAP_GROUP(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS),
                                     MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS)),
              REGION_KANTO);

    SetLastHealLocationWarp(HEAL_LOCATION_NEW_BARK_TOWN_HNS);
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_JOHTO);
    EXPECT_EQ(WayfarerGetRegionForMap(MAP_GROUP(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS),
                                     MAP_NUM(MAP_BATTLE_FRONTIER_OUTSIDE_WEST_HNS)),
              REGION_JOHTO);
}

TEST("Wayfarer Masters maps use Kanto while legacy Indigo healing remains Johto")
{
    MainCallback testCallback = gMain.callback2;

    WayfarerInitPersistentState();
    WayfarerSetSavedCurrentRegion(REGION_KANTO);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_POKEMON_LEAGUE_HALL_OF_FAME_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_POKEMON_LEAGUE_HALL_OF_FAME_HNS);
    FlagClear(FLAG_IS_CHAMPION);
    FlagClear(FLAG_IS_KANTO_CHAMPION);
    FlagClear(FLAG_SYS_GAME_CLEAR);

    EXPECT_EQ(WayfarerGetCurrentMapRegion(), REGION_KANTO);
#if !WAYFARER_LEAGUE_CIRCUIT_ENABLED
    GameClear();
    SetMainCallback2(testCallback);
    EXPECT(FlagGet(FLAG_IS_CHAMPION));
    EXPECT(!FlagGet(FLAG_IS_KANTO_CHAMPION));
    EXPECT(GetGameClearStateForRegion(REGION_JOHTO));
    EXPECT(!GetGameClearStateForRegion(REGION_KANTO));
#else
    (void)testCallback;
#endif

    WayfarerSetSavedCurrentRegion(REGION_KANTO);
    SetLastHealLocationWarp(HEAL_LOCATION_INDIGO_PLATEAU_HNS);
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_JOHTO);
}

TEST("Wayfarer field move flags follow map source and reset both banks")
{
    const u16 hoennStrength = HOENN_FLAG_ID(WAYFARER_HOENN_USE_STRENGTH_FLAG);
    const u16 hoennFlash = HOENN_FLAG_ID(WAYFARER_HOENN_USE_FLASH_FLAG);

    WayfarerFieldMoveFlagClear(FLAG_SYS_USE_STRENGTH);
    WayfarerFieldMoveFlagClear(FLAG_SYS_USE_FLASH);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F);

    // Hoenn's common Strength script writes this source-mapped flag.
    FlagSet(hoennStrength);
    WayfarerFieldMoveFlagSet(FLAG_SYS_USE_FLASH);
    EXPECT(WayfarerFieldMoveFlagGet(FLAG_SYS_USE_STRENGTH));
    EXPECT(WayfarerFieldMoveFlagGet(FLAG_SYS_USE_FLASH));
    EXPECT(!FlagGet(FLAG_SYS_USE_STRENGTH));
    EXPECT(!FlagGet(FLAG_SYS_USE_FLASH));
    EXPECT(FlagGet(hoennFlash));

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_NEW_BARK_TOWN_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_NEW_BARK_TOWN_HNS);
    EXPECT(!WayfarerFieldMoveFlagGet(FLAG_SYS_USE_STRENGTH));
    WayfarerFieldMoveFlagSet(FLAG_SYS_USE_STRENGTH);
    EXPECT(FlagGet(FLAG_SYS_USE_STRENGTH));

    WayfarerFieldMoveFlagClear(FLAG_SYS_USE_STRENGTH);
    WayfarerFieldMoveFlagClear(FLAG_SYS_USE_FLASH);
    EXPECT(!FlagGet(FLAG_SYS_USE_STRENGTH));
    EXPECT(!FlagGet(hoennStrength));
    EXPECT(!FlagGet(hoennFlash));
}

TEST("Wayfarer Hoenn persistent flags route without touching HnS flags")
{
    const u16 hoennFlag = HOENN_FLAG_ID(0x52);

    EXPECT_NE(hoennFlag, 0);
    EXPECT_NE(hoennFlag, 0x52);
    FlagSet(hoennFlag);
    EXPECT(FlagGet(hoennFlag));
    EXPECT(!FlagGet(0x52));
    FlagToggle(hoennFlag);
    EXPECT(!FlagGet(hoennFlag));
}

TEST("Wayfarer clears Hoenn daily flags separately")
{
    const u16 storyFlag = HOENN_FLAG_ID(0x52);
    const u16 dailyFlag = HOENN_FLAG_ID(WAYFARER_HOENN_DAILY_FLAGS_START + 1);

    FlagSet(storyFlag);
    FlagSet(dailyFlag);
    ClearDailyFlags();
    EXPECT(FlagGet(storyFlag));
    EXPECT(!FlagGet(dailyFlag));
}

TEST("Lavender Tower state survives the daily flag reset")
{
    const u16 towerFlags[] = {
        FLAG_WAYFARER_TOWER_MAROWAK_CALMED,
        FLAG_WAYFARER_TOWER_FUJI_RESCUED,
        FLAG_WAYFARER_TOWER_HIDE_ROCKET_1,
        FLAG_WAYFARER_TOWER_HIDDEN_5F_BIG_MUSHROOM,
        FLAG_WAYFARER_TOWER_HIDE_7F_SOOTHE_BELL,
        FLAG_WAYFARER_TOWER_HIDE_6F_RARE_CANDY,
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(towerFlags); i++)
        FlagSet(towerFlags[i]);
    FlagSet(FLAG_DAILY_SOOTOPOLIS_RECEIVED_BERRY);
    ClearDailyFlags();
    EXPECT(!FlagGet(FLAG_DAILY_SOOTOPOLIS_RECEIVED_BERRY));
    for (i = 0; i < ARRAY_COUNT(towerFlags); i++)
    {
        EXPECT(FlagGet(towerFlags[i]));
        FlagClear(towerFlags[i]);
    }
}

TEST("Wayfarer regional badges and League state are isolated")
{
    SetChampionStateForRegion(REGION_JOHTO, FALSE);
    SetChampionStateForRegion(REGION_KANTO, FALSE);
    SetChampionStateForRegion(REGION_HOENN, FALSE);
    SetBadgeStateForRegion(REGION_JOHTO, 0, TRUE);
    SetBadgeStateForRegion(REGION_KANTO, 1, TRUE);
    SetBadgeStateForRegion(REGION_HOENN, 2, TRUE);
    EXPECT_EQ(GetBadgeCountForRegion(REGION_JOHTO), 1);
    EXPECT_EQ(GetBadgeCountForRegion(REGION_KANTO), 1);
    EXPECT_EQ(GetBadgeCountForRegion(REGION_HOENN), 1);

    SetChampionStateForRegion(REGION_JOHTO, TRUE);
    SetChampionStateForRegion(REGION_HOENN, TRUE);
    SetChampionStateForRegion(REGION_HOENN, FALSE);
    EXPECT(GetChampionStateForRegion(REGION_JOHTO));
    EXPECT(!GetChampionStateForRegion(REGION_HOENN));

    SetGameClearStateForRegion(REGION_JOHTO, TRUE);
    EXPECT(GetGameClearStateForRegion(REGION_JOHTO));
    EXPECT(!GetGameClearStateForRegion(REGION_KANTO));
    EXPECT(!GetGameClearStateForRegion(REGION_HOENN));

    SetGameClearStateForRegion(REGION_KANTO, TRUE);
    SetGameClearStateForRegion(REGION_JOHTO, FALSE);
    EXPECT(!GetGameClearStateForRegion(REGION_JOHTO));
    EXPECT(GetGameClearStateForRegion(REGION_KANTO));
    EXPECT(!GetGameClearStateForRegion(REGION_HOENN));

    FlagClear(FLAG_SYS_GAME_CLEAR);
    SetGameClearStateForRegion(REGION_HOENN, TRUE);
    EXPECT(!FlagGet(FLAG_SYS_GAME_CLEAR));
    SetGameClearStateForRegion(REGION_HOENN, FALSE);
    EXPECT(GetGameClearStateForRegion(REGION_KANTO));
    EXPECT(!GetGameClearStateForRegion(REGION_HOENN));
}

TEST("Oak's Kanto badge count ignores Johto and Hoenn progress")
{
    u8 badge;

    for (badge = 0; badge < 8; badge++)
    {
        SetBadgeStateForRegion(REGION_KANTO, badge, FALSE);
        SetBadgeStateForRegion(REGION_JOHTO, badge, TRUE);
        SetBadgeStateForRegion(REGION_HOENN, badge, TRUE);
    }
    EXPECT_EQ(WayfarerGetKantoBadgeCountForScript(), 0);

    for (badge = 0; badge < 8; badge++)
    {
        SetBadgeStateForRegion(REGION_KANTO, badge, TRUE);
        EXPECT_EQ(WayfarerGetKantoBadgeCountForScript(), badge + 1);
    }
    EXPECT_EQ(WayfarerGetKantoBadgeCountForScript(), 8);
}

TEST("Wayfarer Hoenn visited state is region aware")
{
    const u16 littleroot = HOENN_FLAG_ID(WAYFARER_HOENN_VISITED_FLAG_START);

    WayfarerInitPersistentState();
    EXPECT(!GetRegionVisitedState(REGION_JOHTO));
    SetRegionVisitedState(REGION_JOHTO, TRUE);
    EXPECT(GetRegionVisitedState(REGION_JOHTO));
    EXPECT(!GetRegionVisitedState(REGION_KANTO));
    EXPECT(!GetRegionVisitedState(REGION_HOENN));
    SetLocationVisitedStateForRegion(REGION_HOENN, littleroot, FALSE);
    EXPECT(!GetRegionVisitedState(REGION_HOENN));
    SetRegionVisitedState(REGION_KANTO, TRUE);
    EXPECT(GetRegionVisitedState(REGION_KANTO));
    EXPECT(FlagGet(FLAG_VISITED_KANTO));
    SetLocationVisitedStateForRegion(REGION_HOENN, littleroot, TRUE);
    EXPECT(GetRegionVisitedState(REGION_HOENN));
    EXPECT(GetLocationVisitedStateForRegion(REGION_HOENN, littleroot));
    EXPECT(!GetLocationVisitedStateForRegion(REGION_JOHTO, littleroot));
}

TEST("Wayfarer actual Kanto map entry marks the legacy visited flag as well as current region")
{
    WayfarerInitPersistentState();
    FlagClear(FLAG_VISITED_KANTO);
    WayfarerSetSavedCurrentRegion(REGION_HOENN);
    EXPECT(!GetRegionVisitedState(REGION_KANTO));
    WayfarerUpdateHnsRegionContextForMap(MAP_GROUP(MAP_VERMILION_CITY_PORT_INSIDE_HNS),
                                       MAP_NUM(MAP_VERMILION_CITY_PORT_INSIDE_HNS));
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_KANTO);
    EXPECT(GetRegionVisitedState(REGION_KANTO));
    EXPECT(FlagGet(FLAG_VISITED_KANTO));
    EXPECT(gSaveBlock3Ptr->wayfarerHoenn.visitedRegions & (1 << REGION_KANTO));
    WayfarerSetSavedCurrentRegion(REGION_JOHTO);
    EXPECT(GetRegionVisitedState(REGION_KANTO));
    EXPECT(GetRegionVisitedState(REGION_JOHTO));
    EXPECT(GetRegionVisitedState(REGION_HOENN));
}

TEST("Wayfarer Hoenn Trainer defeat bits accept only mapped Hoenn ids")
{
    const u16 first = WAYFARER_HOENN_TRAINER_OFFSET + 1;
    const u16 last = WAYFARER_HOENN_TRAINER_OFFSET + WAYFARER_HOENN_TRAINERS_COUNT - 1;

    WayfarerHoennTrainerFlagSet(first);
    WayfarerHoennTrainerFlagSet(last);
    EXPECT(WayfarerHoennTrainerFlagGet(first));
    EXPECT(WayfarerHoennTrainerFlagGet(last));
    EXPECT(!WayfarerHoennTrainerFlagGet(WAYFARER_HOENN_TRAINER_OFFSET));
    EXPECT(!WayfarerHoennTrainerFlagGet(TRAINERS_COUNT_WAYFARER));
    WayfarerHoennTrainerFlagClear(first);
    EXPECT(!WayfarerHoennTrainerFlagGet(first));
    EXPECT(WayfarerHoennTrainerFlagGet(last));
}

TEST("Wayfarer initialization clears all Hoenn state as one unit")
{
    FlagSet(HOENN_FLAG_ID(0x52));
    VarSet(HOENN_VAR_ID(0x40FF), 1234);
    SetBadgeStateForRegion(REGION_HOENN, 0, TRUE);
    WayfarerHoennTrainerFlagSet(WAYFARER_HOENN_TRAINER_OFFSET + 1);
    WayfarerSetHoennStateInitialized(TRUE);
    WayfarerSetSavedCurrentRegion(REGION_HOENN);

    WayfarerInitPersistentState();
    EXPECT(!FlagGet(HOENN_FLAG_ID(0x52)));
    EXPECT_EQ(VarGet(HOENN_VAR_ID(0x40FF)), 0);
    EXPECT_EQ(GetBadgeCountForRegion(REGION_HOENN), 0);
    EXPECT(!WayfarerHoennTrainerFlagGet(WAYFARER_HOENN_TRAINER_OFFSET + 1));
    EXPECT(!WayfarerHoennStateIsInitialized());
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_JOHTO);
}

TEST("Wayfarer invalid saved region falls back safely")
{
    gSaveBlock1Ptr->location.mapGroup = -1;
    gSaveBlock1Ptr->location.mapNum = -1;
    gSaveBlock3Ptr->wayfarerHoenn.currentRegion = REGION_NONE;
    WayfarerValidatePersistentState();
    EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_JOHTO);
}

TEST("Wayfarer invalid saved origin is rejected without rebuilding regional state")
{
    WayfarerInitPersistentState();
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = 0xFFFF;
    VarSet(VAR_HOENN_STARTER_CHOICE, HOENN_STARTER_CHOICE_TORCHIC);
    FlagSet(FLAG_HOENN_STARTER_RECEIVED);
    EXPECT(!WayfarerPersistentStateIsValid());
    WayfarerValidatePersistentState();
    EXPECT_EQ(gSaveBlock3Ptr->wayfarerHoenn.startingOriginId, 0xFFFF);
    EXPECT_EQ(VarGet(VAR_HOENN_STARTER_CHOICE), HOENN_STARTER_CHOICE_TORCHIC);
    EXPECT(FlagGet(FLAG_HOENN_STARTER_RECEIVED));
}

TEST("Wayfarer SaveBlock3 chunks round trip without replacing sector payloads")
{
    u8 *saved = (u8 *)gSaveBlock3Ptr;
    u8 (*chunks)[SAVE_BLOCK_3_CHUNK_SIZE] = Alloc(NUM_SECTORS_PER_SLOT * SAVE_BLOCK_3_CHUNK_SIZE);
    u32 i;
    u32 sectorId;
    u32 lastUsedSector = (sizeof(struct SaveBlock3) - 1) / SAVE_BLOCK_3_CHUNK_SIZE;

    AllocTestBuffers();
    ASSUME(chunks != NULL);

    for (i = 0; i < sizeof(sWayfarerExpectedSaveBlock3); i++)
        sWayfarerExpectedSaveBlock3[i] = (i * 37 + 11) & 0xFF;
    memcpy(saved, sWayfarerExpectedSaveBlock3, sizeof(sWayfarerExpectedSaveBlock3));

    for (sectorId = 0; sectorId < NUM_SECTORS_PER_SLOT; sectorId++)
    {
        memset(&sWayfarerTestSector, 0xA5, sizeof(sWayfarerTestSector));
        Test_CopySaveBlock3ToSector(sectorId, &sWayfarerTestSector);
        memcpy(chunks[sectorId], sWayfarerTestSector.saveBlock3Chunk, SAVE_BLOCK_3_CHUNK_SIZE);
        EXPECT_EQ(sWayfarerTestSector.data[0], 0xA5);
        EXPECT_EQ(sWayfarerTestSector.data[SECTOR_DATA_SIZE - 1], 0xA5);
    }

    memset(saved, 0, sizeof(sWayfarerExpectedSaveBlock3));
    for (sectorId = 0; sectorId < NUM_SECTORS_PER_SLOT; sectorId++)
    {
        memcpy(sWayfarerTestSector.saveBlock3Chunk, chunks[sectorId], SAVE_BLOCK_3_CHUNK_SIZE);
        Test_CopySaveBlock3FromSector(sectorId, &sWayfarerTestSector);
    }

    for (i = 0; i < sizeof(sWayfarerExpectedSaveBlock3); i++)
        EXPECT_EQ(saved[i], sWayfarerExpectedSaveBlock3[i]);
    EXPECT(Test_GetSaveBlock3ChunkSize(lastUsedSector) > 0);
    EXPECT_EQ(Test_GetSaveBlock3ChunkSize(lastUsedSector + 1), 0);
    Free(chunks);
    FreeTestBuffers();
}

#if !WAYFARER_LEAGUE_EVENTS
TEST("Wayfarer incremental partial save commits and reloads every SaveBlock3 chunk")
{
    u8 *saveBlock3Bytes = (u8 *)gSaveBlock3Ptr;
    u8 *storageBytes = (u8 *)gPokemonStoragePtr;
    u32 i;
    u32 j;
    u32 sectorId;
    u32 physicalSector;
    u32 storageOffset;
    u32 chunkOffset;
    u32 chunkSize;
    u32 lastUsedSector = (sizeof(struct SaveBlock3) - 1) / SAVE_BLOCK_3_CHUNK_SIZE;
    u32 incrementalCalls = 0;
    u8 loadStatus;
    bool32 incrementalFinished = FALSE;
    bool32 flashLayoutValid = TRUE;
    bool32 saveBlock3RoundTrip = TRUE;
    bool32 storageRoundTrip = TRUE;

    AllocTestBuffers();
    CheckForFlashMemory();
    if (gFlashMemoryPresent != TRUE)
    {
        // The headless test ROM may be probed before mGBA infers its save
        // type. IdentifyFlash has still installed the default 1M handlers.
        gFlashMemoryPresent = TRUE;
        InitFlashTimer();
    }
    ASSUME(gPokemonStoragePtr != NULL);

    ClearSaveData();
    Save_ResetSaveCounters();
    ClearSav1();
    ClearSav2();
    ClearSav3();
    memset(storageBytes, 0, sizeof(*gPokemonStoragePtr));

    // Seed a complete valid slot. Incremental saves replace the active slot,
    // so the untouched storage sectors need to exist before the partial save.
    gSaveBlock1Ptr->saveVersionMagic = SAVE_VERSION_MAGIC;
    gSaveBlock1Ptr->saveVersion = SAVE_VERSION;
    gSaveBlock1Ptr->location.mapGroup = 0;
    gSaveBlock1Ptr->location.mapNum = 0;
    WayfarerInitPersistentState();
    for (i = 0; i < sizeof(*gPokemonStoragePtr); i++)
        storageBytes[i] = (i * 13 + 0x31) & 0xFF;
    HandleSavingData(SAVE_NORMAL);

    // Change every byte carried by the sidecar, while making its validated
    // metadata deliberate so loading does not normalize the expected image.
    for (i = 0; i < sizeof(sWayfarerExpectedSaveBlock3); i++)
        saveBlock3Bytes[i] = (i * 37 + 0x5B) & 0xFF;
    gSaveBlock3Ptr->wayfarerHoenn.magic = WAYFARER_HOENN_STATE_MAGIC;
    gSaveBlock3Ptr->wayfarerHoenn.playerAppearanceId = APPEARANCE_GOLD;
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
    gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation = HEAL_LOCATION_NEW_BARK_TOWN_HNS;
    gSaveBlock3Ptr->wayfarerHoenn.initialized = TRUE;
    gSaveBlock3Ptr->wayfarerHoenn.currentRegion = REGION_JOHTO;
    gSaveBlock3Ptr->wayfarerHoenn.hnsRegionContext = REGION_JOHTO;
    gSaveBlock3Ptr->wayfarerHoenn.visitedRegions = 1 << REGION_JOHTO;
    memset(&gSaveBlock3Ptr->wayfarerHoenn.leagueRun, 0, sizeof(gSaveBlock3Ptr->wayfarerHoenn.leagueRun));
    memset(&gSaveBlock3Ptr->wayfarerCoast, 0, sizeof(gSaveBlock3Ptr->wayfarerCoast));
    gSaveBlock3Ptr->wayfarerCoast.magic = WAYFARER_COAST_STATE_MAGIC;
    gSaveBlock3Ptr->wayfarerCoast.flags[0] = 0xA5;
    gSaveBlock3Ptr->wayfarerCoast.vars[0] = 0x1234;
    gSaveBlock3Ptr->wayfarerCoast.vars[WAYFARER_COAST_VAR_COUNT - 1] = 0xABCD;
    memset(&gSaveBlock3Ptr->wayfarerSevii, 0, sizeof(gSaveBlock3Ptr->wayfarerSevii));
    gSaveBlock3Ptr->wayfarerSevii.magic = WAYFARER_SEVII_STATE_MAGIC;
    WayfarerSeviiRematchStageSet(63, 3);
    WayfarerSeviiRematchPendingSet(63, TRUE);
    WayfarerKanto_InitializeOpening();
    InitLeagueEventState();
    memcpy(sWayfarerExpectedSaveBlock3, saveBlock3Bytes, sizeof(sWayfarerExpectedSaveBlock3));

    // If a storage sector payload is accidentally replaced instead of merely
    // carrying a new sidecar, this different in-memory image will expose it.
    memset(storageBytes, 0xC7, sizeof(*gPokemonStoragePtr));
    if (WriteSaveBlock2())
        flashLayoutValid = FALSE;
    while (!incrementalFinished && incrementalCalls < NUM_SECTORS_PER_SLOT + 2)
    {
        incrementalFinished = WriteSaveBlock1Sector();
        incrementalCalls++;
    }
    if (!incrementalFinished
     || incrementalCalls != lastUsedSector + 1
     || gDamagedSaveSectors != 0)
        flashLayoutValid = FALSE;

    // Inspect the active rotated slot directly. This checks the deferred
    // sector-4 signature as well as each SaveBlock3 chunk written beyond it.
    for (sectorId = 0; sectorId < NUM_SECTORS_PER_SLOT; sectorId++)
    {
        physicalSector = (sectorId + gLastWrittenSector) % NUM_SECTORS_PER_SLOT;
        physicalSector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);
        ReadFlash(physicalSector, 0, (u8 *)&sWayfarerTestSector, SECTOR_SIZE);
        if (sWayfarerTestSector.id != sectorId
         || sWayfarerTestSector.signature != SECTOR_SIGNATURE
         || sWayfarerTestSector.counter != gSaveCounter)
            flashLayoutValid = FALSE;

        chunkSize = Test_GetSaveBlock3ChunkSize(sectorId);
        chunkOffset = sectorId * SAVE_BLOCK_3_CHUNK_SIZE;
        for (j = 0; j < chunkSize; j++)
        {
            if (sWayfarerTestSector.saveBlock3Chunk[j] != sWayfarerExpectedSaveBlock3[chunkOffset + j])
                flashLayoutValid = FALSE;
        }

        if (sectorId >= SECTOR_ID_PKMN_STORAGE_START)
        {
            storageOffset = (sectorId - SECTOR_ID_PKMN_STORAGE_START) * SECTOR_DATA_SIZE;
            for (j = 0; j < SECTOR_DATA_SIZE && storageOffset + j < sizeof(*gPokemonStoragePtr); j++)
            {
                if (sWayfarerTestSector.data[j] != ((storageOffset + j) * 13 + 0x31) % 256)
                    flashLayoutValid = FALSE;
            }
        }
    }

    ClearSav1();
    ClearSav2();
    ClearSav3();
    memset(storageBytes, 0, sizeof(*gPokemonStoragePtr));
    loadStatus = LoadGameSave(SAVE_NORMAL);

    for (i = 0; i < sizeof(sWayfarerExpectedSaveBlock3); i++)
    {
        if (saveBlock3Bytes[i] != sWayfarerExpectedSaveBlock3[i])
            saveBlock3RoundTrip = FALSE;
    }
    for (i = 0; i < sizeof(*gPokemonStoragePtr); i++)
    {
        if (storageBytes[i] != (i * 13 + 0x31) % 256)
            storageRoundTrip = FALSE;
    }

    // Leave the runner's private flash image clean even when the assertions
    // below report a regression.
    ClearSaveData();
    Save_ResetSaveCounters();

    EXPECT(flashLayoutValid);
    EXPECT_EQ(loadStatus, SAVE_STATUS_OK);
    EXPECT_EQ(gSaveFileStatus, SAVE_STATUS_OK);
    EXPECT(saveBlock3RoundTrip);
    EXPECT(storageRoundTrip);
    EXPECT(lastUsedSector >= SECTOR_ID_PKMN_STORAGE_START);
    FreeTestBuffers();
}
#endif

static void PrepareOriginFlashFixture(void)
{
    CheckForFlashMemory();
    if (gFlashMemoryPresent != TRUE)
    {
        gFlashMemoryPresent = TRUE;
        InitFlashTimer();
    }
    ClearSaveData();
    Save_ResetSaveCounters();
    ClearSav1();
    ClearSav2();
    ClearSav3();
    memset(gPokemonStoragePtr, 0, sizeof(*gPokemonStoragePtr));
    gSaveBlock1Ptr->saveVersionMagic = SAVE_VERSION_MAGIC;
    gSaveBlock1Ptr->saveVersion = SAVE_VERSION;
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_OLIVINE_CITY_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_OLIVINE_CITY_HNS);
    WayfarerInitPersistentState();
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
    gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation = HEAL_LOCATION_OLIVINE_CITY_HNS;
    WayfarerWorld_InitNewGame();  // a saved game always has a seeded world state
}

#if WAYFARER_LEAGUE_EVENTS
TEST("Wayfarer multiplayer incremental save API commits a complete event image")
{
    u8 *tail;
    bool8 startFailed, finished;
    bool8 boundedWrites = TRUE;
    u8 status;
    u8 calls = 0;
    u16 before;

    ASSUME(gPokemonStoragePtr != NULL);
    PrepareOriginFlashFixture();
    gFlashMemoryPresent = FALSE;
    EXPECT(WriteSaveBlock2());
    EXPECT(!WriteSaveBlock1Sector());
    gFlashMemoryPresent = TRUE;
    tail = (u8 *)&gPokemonStoragePtr->leagueEventTeams;
    tail[sizeof(struct LeagueSavedTeams) - 1] = 0x83;
    gSaveBlock3Ptr->wayfarerCoast.flags[0] = 0x47;
    startFailed = WriteSaveBlock2();
    boundedWrites = gIncrementalSectorId == 1;
    finished = FALSE;
    while (!finished && calls < NUM_SECTORS_PER_SLOT + 4 && !gDamagedSaveSectors)
    {
        before = gIncrementalSectorId;
        finished = WriteSaveBlock1Sector();
        if (gIncrementalSectorId < before || gIncrementalSectorId > before + 1)
            boundedWrites = FALSE;
        calls++;
    }
    memset(&gPokemonStoragePtr->leagueEventTeams, 0, sizeof(gPokemonStoragePtr->leagueEventTeams));
    ClearSav1();
    ClearSav2();
    ClearSav3();
    status = LoadGameSave(SAVE_NORMAL);
    EXPECT(!startFailed);
    EXPECT(boundedWrites);
    EXPECT(finished);
    EXPECT_EQ(status, SAVE_STATUS_OK);
    EXPECT_EQ(gSaveBlock3Ptr->wayfarerCoast.flags[0], 0x47);
    EXPECT_EQ(((u8 *)&gPokemonStoragePtr->leagueEventTeams)[sizeof(struct LeagueSavedTeams) - 1], 0x83);
    ClearSaveData();
    Save_ResetSaveCounters();
}

TEST("Wayfarer link save persists the coupled league team tail")
{
    u8 *tail;
    u8 status;

    ASSUME(gPokemonStoragePtr != NULL);
    PrepareOriginFlashFixture();
    tail = (u8 *)&gPokemonStoragePtr->leagueEventTeams;
    tail[sizeof(struct LeagueSavedTeams) - 1] = 0x5A;
    HandleSavingData(SAVE_NORMAL);
    tail[sizeof(struct LeagueSavedTeams) - 1] = 0xC3;
    HandleSavingData(SAVE_LINK);
    memset(&gPokemonStoragePtr->leagueEventTeams, 0, sizeof(gPokemonStoragePtr->leagueEventTeams));
    ClearSav1();
    ClearSav2();
    ClearSav3();
    status = LoadGameSave(SAVE_NORMAL);
    EXPECT_EQ(status, SAVE_STATUS_OK);
    EXPECT_EQ(((u8 *)&gPokemonStoragePtr->leagueEventTeams)[sizeof(struct LeagueSavedTeams) - 1], 0xC3);
    ClearSaveData();
    Save_ResetSaveCounters();
}

TEST("Wayfarer interrupted mixed-counter slot loads complete previous event image")
{
    u8 *tail;
    u8 status;
    u16 physicalSector;
    u32 firstCounter;
    bool32 changed;

    AllocTestBuffers();
    ASSUME(gPokemonStoragePtr != NULL);
    PrepareOriginFlashFixture();
    tail = (u8 *)&gPokemonStoragePtr->leagueEventTeams;
    tail[sizeof(struct LeagueSavedTeams) - 1] = 0x31;
    gSaveBlock3Ptr->wayfarerCoast.flags[0] = 0x42;
    HandleSavingData(SAVE_NORMAL);
    firstCounter = gSaveCounter;
    tail[sizeof(struct LeagueSavedTeams) - 1] = 0xA7;
    gSaveBlock3Ptr->wayfarerCoast.flags[0] = 0xB8;
    HandleSavingData(SAVE_NORMAL);

    physicalSector = (SECTOR_ID_PKMN_STORAGE_END + gLastWrittenSector) % NUM_SECTORS_PER_SLOT;
    physicalSector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);
    ReadFlash(physicalSector, 0, (u8 *)&sWayfarerTestSector, SECTOR_SIZE);
    changed = sWayfarerTestSector.id == SECTOR_ID_PKMN_STORAGE_END
           && sWayfarerTestSector.counter == gSaveCounter;
    sWayfarerTestSector.counter = firstCounter;
    if (ProgramFlashSectorAndVerify(physicalSector, (u8 *)&sWayfarerTestSector) != 0)
        changed = FALSE;
    memset(&gPokemonStoragePtr->leagueEventTeams, 0, sizeof(gPokemonStoragePtr->leagueEventTeams));
    ClearSav1();
    ClearSav2();
    ClearSav3();
    status = LoadGameSave(SAVE_NORMAL);
    EXPECT(changed);
    EXPECT_EQ(status, SAVE_STATUS_ERROR);
    EXPECT_EQ(gSaveBlock3Ptr->wayfarerCoast.flags[0], 0x42);
    EXPECT_EQ(((u8 *)&gPokemonStoragePtr->leagueEventTeams)[sizeof(struct LeagueSavedTeams) - 1], 0x31);
    ClearSaveData();
    Save_ResetSaveCounters();
    FreeTestBuffers();
}

TEST("Wayfarer corrupted event sidecar falls back to previous complete slot")
{
    u32 eventChecksumOffset = offsetof(struct SaveBlock3, leagueEvent)
                            + offsetof(struct LeagueEventState, stateChecksum);
    u16 sectorId = eventChecksumOffset / SAVE_BLOCK_3_CHUNK_SIZE;
    u16 chunkOffset = eventChecksumOffset % SAVE_BLOCK_3_CHUNK_SIZE;
    u16 physicalSector;
    u8 status;
    bool32 changed;

    AllocTestBuffers();
    ASSUME(gPokemonStoragePtr != NULL);
    PrepareOriginFlashFixture();
    gSaveBlock3Ptr->wayfarerCoast.flags[0] = 0x29;
    HandleSavingData(SAVE_NORMAL);
    gSaveBlock3Ptr->wayfarerCoast.flags[0] = 0xDA;
    HandleSavingData(SAVE_NORMAL);

    physicalSector = (sectorId + gLastWrittenSector) % NUM_SECTORS_PER_SLOT;
    physicalSector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);
    ReadFlash(physicalSector, 0, (u8 *)&sWayfarerTestSector, SECTOR_SIZE);
    changed = sWayfarerTestSector.id == sectorId;
    sWayfarerTestSector.saveBlock3Chunk[chunkOffset] ^= 1;
    if (ProgramFlashSectorAndVerify(physicalSector, (u8 *)&sWayfarerTestSector) != 0)
        changed = FALSE;
    ClearSav1();
    ClearSav2();
    ClearSav3();
    status = LoadGameSave(SAVE_NORMAL);
    EXPECT(changed);
    EXPECT_EQ(status, SAVE_STATUS_ERROR);
    EXPECT_EQ(gSaveBlock3Ptr->wayfarerCoast.flags[0], 0x29);
    ClearSaveData();
    Save_ResetSaveCounters();
    FreeTestBuffers();
}
#endif

TEST("Wayfarer all four appearances round trip through flash away from home")
{
    u32 index;
    ASSUME(gPokemonStoragePtr != NULL);
    for (index = 0; index < APPEARANCE_COUNT; index++)
    {
        u8 id = WayfarerGetAppearanceIdByIndex(index);
        u8 loadStatus;
        bool8 written;
        PrepareOriginFlashFixture();
        gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
        gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation = HEAL_LOCATION_OLIVINE_CITY_HNS;
        gSaveBlock3Ptr->wayfarerHoenn.playerAppearanceId = id;
        gSaveBlock2Ptr->playerGender = WayfarerGetAppearanceProfile(id)->gender;
        gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_PALLET_TOWN_HNS);
        gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_PALLET_TOWN_HNS);
        WayfarerUpdateHnsRegionContextForMap(MAP_GROUP(MAP_PALLET_TOWN_HNS), MAP_NUM(MAP_PALLET_TOWN_HNS));
        HandleSavingData(SAVE_NORMAL);
        written = gDamagedSaveSectors == 0;
        ClearSav1();
        ClearSav2();
        ClearSav3();
        WayfarerResetPendingAppearance();
        loadStatus = LoadGameSave(SAVE_NORMAL);
        ClearSaveData();
        Save_ResetSaveCounters();
        EXPECT(written);
        EXPECT_EQ(loadStatus, SAVE_STATUS_OK);
        EXPECT_EQ(WayfarerGetPlayerAppearanceId(), id);
        EXPECT_EQ(gSaveBlock2Ptr->playerGender, (id - 1) % 2);
        EXPECT_EQ(WayfarerGetSavedCurrentRegion(), REGION_KANTO);
        EXPECT_EQ(WayfarerGetConfirmedPendingAppearance(), APPEARANCE_NONE);
        EXPECT(WayfarerPersistentStateIsValid());
    }
}

TEST("Wayfarer save loader rejects prerelease version nine without migration")
{
    u8 loadStatus;
    u16 visibleStatus;
    bool8 flashWritten;

    ASSUME(gPokemonStoragePtr != NULL);
    PrepareOriginFlashFixture();
    gSaveBlock1Ptr->saveVersion = 9;
    HandleSavingData(SAVE_NORMAL);
    flashWritten = gDamagedSaveSectors == 0;

    ClearSav1();
    ClearSav2();
    ClearSav3();
    gSaveFileStatus = SAVE_STATUS_OK;
    loadStatus = LoadGameSave(SAVE_NORMAL);
    visibleStatus = gSaveFileStatus;

    ClearSaveData();
    Save_ResetSaveCounters();
    EXPECT(flashWritten);
    EXPECT_EQ(loadStatus, SAVE_STATUS_CORRUPT);
    EXPECT_EQ(visibleStatus, SAVE_STATUS_CORRUPT);
}

TEST("Wayfarer save loader rejects unknown current-version origin without repairing story state")
{
    u8 loadStatus;
    u16 visibleStatus;
    bool8 unchanged;
    bool8 flashWritten;

    AllocTestBuffers();
    ASSUME(gPokemonStoragePtr != NULL);
    PrepareOriginFlashFixture();
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = 0xFFFF;
    gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation = HEAL_LOCATION_OLIVINE_CITY_HNS;
    gSaveBlock3Ptr->wayfarerHoenn.initialized = TRUE;
    gSaveBlock3Ptr->wayfarerHoenn.visitedRegions = (1 << REGION_JOHTO) | (1 << REGION_HOENN);
    VarSet(VAR_HOENN_STARTER_CHOICE, HOENN_STARTER_CHOICE_MUDKIP);
    FlagSet(FLAG_HOENN_STARTER_RECEIVED);
    VarSet(VAR_NEWBARKTOWN_LABSTATE, 6);
    memcpy(sWayfarerExpectedSaveBlock3, gSaveBlock3Ptr, sizeof(*gSaveBlock3Ptr));
    HandleSavingData(SAVE_NORMAL);
    flashWritten = gDamagedSaveSectors == 0;

    ClearSav1();
    ClearSav2();
    ClearSav3();
    gSaveFileStatus = SAVE_STATUS_OK;
    loadStatus = LoadGameSave(SAVE_NORMAL);
    visibleStatus = gSaveFileStatus;
    unchanged = memcmp(sWayfarerExpectedSaveBlock3, gSaveBlock3Ptr, sizeof(*gSaveBlock3Ptr)) == 0
        && VarGet(VAR_NEWBARKTOWN_LABSTATE) == 6;

    ClearSaveData();
    Save_ResetSaveCounters();
    EXPECT(flashWritten);
    EXPECT_EQ(loadStatus, SAVE_STATUS_CORRUPT);
    EXPECT_EQ(visibleStatus, SAVE_STATUS_CORRUPT);
    EXPECT(unchanged);
    FreeTestBuffers();
}

#define SAVED_CUSTOM_ORIGIN 0x7FFD
#define SAVED_CUSTOM_MILESTONE VAR_UNUSED_HNS_0x40FD
static u8 SavedCustomRecovery(void) { return HEAL_LOCATION_OLIVINE_CITY_HNS; }
static void SavedCustomInitialize(void) { VarSet(SAVED_CUSTOM_MILESTONE, 1); }
static bool8 SavedCustomTravel(void) { return VarGet(SAVED_CUSTOM_MILESTONE) == 9; }
static const struct WayfarerOriginProfile sSavedCustomOrigin =
{
    .id = SAVED_CUSTOM_ORIGIN,
    .entryRegion = REGION_JOHTO,
    .mapGroup = MAP_GROUP(MAP_OLIVINE_CITY_HNS), .mapNum = MAP_NUM(MAP_OLIVINE_CITY_HNS),
    .warpId = WARP_ID_NONE, .x = 20, .y = 20,
    .scenePolicies = {ORIGIN_SCENE_VISITOR, ORIGIN_SCENE_VISITOR, ORIGIN_SCENE_VISITOR, ORIGIN_SCENE_VISITOR},
    .initialRecovery = SavedCustomRecovery, .initialize = SavedCustomInitialize,
    .openingCallback = FieldCB_WarpExitFadeFromBlack,
    .slateportTicket = SavedCustomTravel,
};

TEST("Wayfarer save loader resumes a registered custom origin without reapplying its initialization")
{
    u8 loadStatus;
    u16 visibleStatus;
    bool8 unchanged;
    bool8 travel;
    bool8 flashWritten;

    AllocTestBuffers();
    ASSUME(gPokemonStoragePtr != NULL);
    PrepareOriginFlashFixture();
    // This case exercises first-time registration; the shared flash fixture
    // otherwise carries a valid origin for reload tests.
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NONE;
    EXPECT(Test_WayfarerRegisterOriginProfile(&sSavedCustomOrigin));
    EXPECT(WayfarerInitializeOrigin(SAVED_CUSTOM_ORIGIN));
    WarpIntoMap();
    EXPECT_EQ(VarGet(SAVED_CUSTOM_MILESTONE), 1);
    VarSet(SAVED_CUSTOM_MILESTONE, 9);
    memcpy(sWayfarerExpectedSaveBlock3, gSaveBlock3Ptr, sizeof(*gSaveBlock3Ptr));
    HandleSavingData(SAVE_NORMAL);
    flashWritten = gDamagedSaveSectors == 0;

    ClearSav1();
    ClearSav2();
    ClearSav3();
    loadStatus = LoadGameSave(SAVE_NORMAL);
    visibleStatus = gSaveFileStatus;
    unchanged = memcmp(sWayfarerExpectedSaveBlock3, gSaveBlock3Ptr, sizeof(*gSaveBlock3Ptr)) == 0
        && WayfarerGetStartingOriginId() == SAVED_CUSTOM_ORIGIN
        && VarGet(SAVED_CUSTOM_MILESTONE) == 9
        && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_OLIVINE_CITY_HNS)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_OLIVINE_CITY_HNS)
        && gSaveBlock1Ptr->location.x == 20 && gSaveBlock1Ptr->location.y == 20;
    travel = WayfarerCanReceiveSlateportTicket();

    ClearSaveData();
    Save_ResetSaveCounters();
    Test_WayfarerRegisterOriginProfile(NULL);
    EXPECT(flashWritten);
    EXPECT_EQ(loadStatus, SAVE_STATUS_OK);
    EXPECT_EQ(visibleStatus, SAVE_STATUS_OK);
    EXPECT(unchanged);
    EXPECT(travel);
    EXPECT_EQ(VarGet(VAR_SSAQUA_STATE), 0);
    EXPECT(!FlagGet(FLAG_HOENN_STARTER_RECEIVED));
    EXPECT(!FlagGet(FLAG_JOHTO_STARTER_RECEIVED));
    FreeTestBuffers();
}

TEST("Wayfarer Hoenn persistent state stays under one KiB")
{
    EXPECT_LT(sizeof(gSaveBlock3Ptr->wayfarerHoenn), 1024);
    EXPECT_LE(sizeof(struct SaveBlock3), 1624);
}

TEST("Wayfarer friendship state rides in SaveBlock3 and an impossible first-win or number-shown bit invalidates the save")
{
    // 38 scores, then first-win, number-shown and introduced bits (5 bytes each) and 11 story-beat bits (2 bytes), padded to a word.
    EXPECT_EQ(sizeof(gSaveBlock3Ptr->notableFriendship), 56);
    WayfarerInitPersistentState();
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
    gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation = HEAL_LOCATION_NEW_BARK_TOWN_HNS;
    gSaveBlock3Ptr->wayfarerHoenn.initialized = TRUE;
    EXPECT(WayfarerPersistentStateIsValid());
    gSaveBlock3Ptr->notableFriendship.firstWin[0] = 1;
    EXPECT(!WayfarerPersistentStateIsValid());
    gSaveBlock3Ptr->notableFriendship.score[0] = 10;
    EXPECT(WayfarerPersistentStateIsValid());
    // The handover's line was shown only to a trainer at Friend or above.
    gSaveBlock3Ptr->notableFriendship.numberShown[0] = 1;
    EXPECT(!WayfarerPersistentStateIsValid());
    gSaveBlock3Ptr->notableFriendship.score[0] = 20;
    EXPECT(WayfarerPersistentStateIsValid());
}

static u16 MusicAt(u16 mapId)
{
    struct WarpData warp = {.mapGroup = MAP_GROUP(mapId), .mapNum = MAP_NUM(mapId), .warpId = WARP_ID_NONE};

    return GetLocationMusic(&warp);
}

#define HOENN_WEATHER_CTRL_FLAG HOENN_FLAG_ID(0x88A)

TEST("Wayfarer Hoenn's storm music follows the crisis and stays on Hoenn's own routes")
{
    struct WarpData sameNumberElsewhere = {.mapGroup = 0, .mapNum = MAP_NUM(MAP_LILYCOVE_CITY), .warpId = WARP_ID_NONE};

    WayfarerInitPersistentState();
    FlagClear(HOENN_WEATHER_CTRL_FLAG);
    VarSet(HOENN_VAR_ID(VAR_SOOTOPOLIS_CITY_STATE), 0);
    EXPECT_EQ(MusicAt(MAP_LILYCOVE_CITY), MUS_LILYCOVE);

    FlagSet(HOENN_WEATHER_CTRL_FLAG);
    EXPECT_EQ(MusicAt(MAP_LILYCOVE_CITY), MUS_ABNORMAL_WEATHER);
    EXPECT_EQ(MusicAt(MAP_ROUTE124), MUS_ABNORMAL_WEATHER);
    EXPECT_NE(GetLocationMusic(&sameNumberElsewhere), MUS_ABNORMAL_WEATHER);

    // The storm reaches the far western routes once the Sky Pillar is open.
    EXPECT_NE(MusicAt(MAP_ROUTE129), MUS_ABNORMAL_WEATHER);
    VarSet(HOENN_VAR_ID(VAR_SOOTOPOLIS_CITY_STATE), 4);
    EXPECT_EQ(MusicAt(MAP_ROUTE129), MUS_ABNORMAL_WEATHER);

    FlagClear(HOENN_WEATHER_CTRL_FLAG);
    EXPECT_EQ(MusicAt(MAP_LILYCOVE_CITY), MUS_LILYCOVE);
    VarSet(HOENN_VAR_ID(VAR_SOOTOPOLIS_CITY_STATE), 0);
}

TEST("Wayfarer Sootopolis falls silent only for Rayquaza's arrival")
{
    WayfarerInitPersistentState();
    FlagClear(HOENN_WEATHER_CTRL_FLAG);
    VarSet(HOENN_VAR_ID(VAR_SKY_PILLAR_STATE), 0);
    EXPECT_EQ(MusicAt(MAP_SOOTOPOLIS_CITY), MUS_SOOTOPOLIS);
    VarSet(HOENN_VAR_ID(VAR_SKY_PILLAR_STATE), 1);
    EXPECT_EQ(MusicAt(MAP_SOOTOPOLIS_CITY), MUS_NONE);
    VarSet(HOENN_VAR_ID(VAR_SKY_PILLAR_STATE), 2);
    EXPECT_EQ(MusicAt(MAP_SOOTOPOLIS_CITY), MUS_SOOTOPOLIS);
    VarSet(HOENN_VAR_ID(VAR_SKY_PILLAR_STATE), 0);
}

TEST("Wayfarer the Space Center's invasion theme follows Mossdeep, not Kanto's Clefairy Doll")
{
    u16 calm = MusicAt(MAP_MOSSDEEP_CITY_SPACE_CENTER_1F);

    WayfarerInitPersistentState();
    VarSet(HOENN_VAR_ID(VAR_MOSSDEEP_CITY_STATE), 0);
    VarSet(VAR_CLEFAIRY_DOLL_STATE, 1);
    EXPECT_EQ(MusicAt(MAP_MOSSDEEP_CITY_SPACE_CENTER_1F), calm);
    VarSet(VAR_CLEFAIRY_DOLL_STATE, 0);

    VarSet(HOENN_VAR_ID(VAR_MOSSDEEP_CITY_STATE), 1);
    EXPECT_EQ(MusicAt(MAP_MOSSDEEP_CITY_SPACE_CENTER_1F), MUS_ENCOUNTER_MAGMA);
    EXPECT_EQ(MusicAt(MAP_MOSSDEEP_CITY_SPACE_CENTER_2F), MUS_ENCOUNTER_MAGMA);
    VarSet(HOENN_VAR_ID(VAR_MOSSDEEP_CITY_STATE), 3);
    EXPECT_EQ(MusicAt(MAP_MOSSDEEP_CITY_SPACE_CENTER_1F), calm);
    VarSet(HOENN_VAR_ID(VAR_MOSSDEEP_CITY_STATE), 0);
}

TEST("Wayfarer the Weather Institute's tense theme ends with the occupation")
{
    WayfarerInitPersistentState();
    VarSet(HOENN_VAR_ID(VAR_WEATHER_INSTITUTE_STATE), 0);
    EXPECT_EQ(MusicAt(MAP_ROUTE119_WEATHER_INSTITUTE_1F), MUS_MT_CHIMNEY);
    EXPECT_EQ(MusicAt(MAP_ROUTE119_WEATHER_INSTITUTE_2F), MUS_MT_CHIMNEY);
    VarSet(HOENN_VAR_ID(VAR_WEATHER_INSTITUTE_STATE), 1);
    EXPECT_NE(MusicAt(MAP_ROUTE119_WEATHER_INSTITUTE_1F), MUS_MT_CHIMNEY);
    VarSet(HOENN_VAR_ID(VAR_WEATHER_INSTITUTE_STATE), 0);
}

#endif
