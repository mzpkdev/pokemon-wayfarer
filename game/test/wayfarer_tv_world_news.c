#include "global.h"
#include "event_data.h"
#include "fake_rtc.h"
#include "malloc.h"
#include "notable_trainers.h"
#include "wayfarer_origin.h"
#include "item.h"
#include "notable_haunt_talk.h"
#include "notable_haunts.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "region_map.h"
#include "string_util.h"
#include "text.h"
#include "trainer_rating.h"
#include "wayfarer_daily_slots.h"
#include "wayfarer_ferry.h"
#include "wayfarer_persistence.h"
#include "wayfarer_sevii_story.h"
#include "wayfarer_swarms.h"
#include "wayfarer_tv_world_legendaries.h"
#include "wayfarer_tv_world_news.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/tv.h"
#include "constants/wayfarer_ferry.h"

#if IS_WAYFARER

// TV world news (.product/specs/tv-world-news.md).

#define TEST_SEED           0x5EEDF00D
#define MESSAGE_LINE_PIXELS 208
#define LEAGUE_CLEAR_HOENN  (1 << 4)    // league_circuit.c's CIRCUIT_CLEAR_HOENN

static void PinDay(u32 day)
{
    gDailySlotsDebugFlags = DAILY_DEBUG_DAY | DAILY_DEBUG_SEED;
    gDailySlotsDebugDay = day;
    gPokemonStoragePtr->dailySlots.stampDay = day;
    gDailySlotsDebugSeed = TEST_SEED;
}

static void StandAt(u32 mapGroup, u32 mapNum)
{
    gSaveBlock1Ptr->location.mapGroup = mapGroup;
    gSaveBlock1Ptr->location.mapNum = mapNum;
}

// A save with nothing done: no badges, no League, no ship in service, no party, a seeded snapshot.
static void ResetWorld(void)
{
    struct WayfarerVoyage none = {0};

    WayfarerInitPersistentState();
    ClearBag();
    ZeroPlayerPartyMons();
    gPlayerPartyCount = 0;
    Test_Ferry_SetVoyage(&none);
    FlagClear(FLAG_WAYFARER_SS_ANNE_CAPTAIN_REWARDED);
    VarSet(VAR_SSAQUA_STATE, 0);
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_PALLET;
    FakeRtc_ManuallySetTime(1, 12, 0, 0);
    PinDay(100);
    TvWorldNews_InitNewGame();
    TvWorldNews_OnMapLoad();
}

// Leaves nothing behind for later tests: no party, no pinned day, an empty record.
static void LeaveWorld(void)
{
    ZeroPlayerPartyMons();
    gPlayerPartyCount = 0;
    gDailySlotsDebugFlags = 0;
    gDailySlotsDebugDay = 0;
    gDailySlotsDebugSeed = 0;
    gPokemonStoragePtr->dailySlots.stampDay = 0;
    TvWorldNews_InitNewGame();
    FakeRtc_Reset();
}

static void GivePartyMonMove(u16 move)
{
    CreateMon(&gPlayerParty[0], SPECIES_LAPRAS, 30, 0, OTID_STRUCT_PRESET(0));
    SetMonMoveSlot(&gPlayerParty[0], move, 0);
    gPlayerPartyCount = 1;
}

static u16 FindStirring(u16 restFlag)
{
    u16 i;

    for (i = 0; i < gTvLegendaryStirringCount; i++)
    {
        if (gTvLegendaryStirrings[i].restFlag == restFlag)
            return i;
    }
    return TV_NO_SUBJECT;
}

TEST("TV world news: a new game or a save from before takes the snapshot and reports nothing done earlier")
{
    struct TvWorldNewsRecord *record = &gPokemonStoragePtr->tvWorldNews;
    u32 region;

    ResetWorld();
    // A save from before the feature: whatever those bytes held, and a badge already won.
    memset(record, 0x37, sizeof(*record));
    FlagSet(FLAG_BADGE01_GET);
    TvWorldNews_OnMapLoad();
    EXPECT_EQ(record->seeded, TV_RECORD_SEEDED);
    EXPECT_EQ(record->deedKind, TV_DEED_NONE);
    EXPECT(record->badges[1] & 1);
    for (region = 0; region <= WILD_SWARM_REGION_COUNT; region++)
        EXPECT_NE(TvWorldNews_GetStory(region), TV_STORY_BADGE);
    LeaveWorld();
}

TEST("TV world news: a new badge leads every TV in every region for two days, then stops")
{
    struct TvWorldNewsRecord *record = &gPokemonStoragePtr->tvWorldNews;
    u32 region;

    ResetWorld();
    FlagSet(FLAG_BADGE02_GET); // Johto's second: the Hive Badge
    TvWorldNews_OnMapLoad();
    EXPECT_EQ(record->deedKind, TV_DEED_BADGE);
    EXPECT_EQ(record->deedRegion, 1);
    EXPECT_EQ(record->deedDetail, 1);
    for (region = 0; region <= WILD_SWARM_REGION_COUNT; region++)
        EXPECT_EQ(TvWorldNews_GetStory(region), TV_STORY_BADGE);
    StandAt(MAP_GROUP(MAP_LILYCOVE_CITY), MAP_NUM(MAP_LILYCOVE_CITY));
    EXPECT_EQ(TvWorldNews_BufferStory(), TV_STORY_BADGE);
    EXPECT_EQ(StringCompare(gStringVar1, COMPOUND_STRING("JOHTO")), 0);
    EXPECT_EQ(StringCompare(gStringVar2, COMPOUND_STRING("HIVE BADGE")), 0);
    // A map load on the same badges records nothing new.
    TvWorldNews_OnMapLoad();
    EXPECT_EQ(record->deedDay, 100);
    PinDay(101);
    EXPECT_EQ(TvWorldNews_GetStory(WILD_SWARM_REGION_KANTO), TV_STORY_BADGE);
    PinDay(102);
    EXPECT_NE(TvWorldNews_GetStory(WILD_SWARM_REGION_KANTO), TV_STORY_BADGE);
    LeaveWorld();
}

TEST("TV world news: a League win is the newest deed and names its League")
{
    ResetWorld();
    FlagSet(FLAG_BADGE01_GET);
    gSaveBlock3Ptr->wayfarerHoenn.leagueFlags |= LEAGUE_CLEAR_HOENN;
    TvWorldNews_OnMapLoad();
    EXPECT_EQ(gPokemonStoragePtr->tvWorldNews.deedKind, TV_DEED_LEAGUE);
    EXPECT_EQ(TvWorldNews_BufferStory(), TV_STORY_LEAGUE);
    EXPECT_EQ(StringCompare(gStringVar1, COMPOUND_STRING("HOENN LEAGUE")), 0);
    LeaveWorld();
}

TEST("TV world news: a harbor report names only sailings still to come, with the ship the berth will offer")
{
    u16 subject;

    ResetWorld();
    EXPECT(AddBagItem(ITEM_SS_TICKET, 1));
    FlagSet(FLAG_WAYFARER_SS_ANNE_CAPTAIN_REWARDED);
    // After 20:00 only Hoenn's night sailings are left.
    FakeRtc_ManuallySetTime(1, 21, 0, 0);
    subject = TvWorldNews_PickSubject(TV_KIND_HARBOR, WILD_SWARM_REGION_HOENN);
    EXPECT_NE(subject, TV_NO_SUBJECT);
    EXPECT_EQ(subject % 2, 1);
    // With Slateport's berth closed, only Lilycove's sailings are left.
    FakeRtc_ManuallySetTime(1, 12, 0, 0);
    VarSet(HOENN_VAR_ID(0x40A0), 1); // VAR_SLATEPORT_HARBOR_STATE
    subject = TvWorldNews_PickSubject(TV_KIND_HARBOR, WILD_SWARM_REGION_HOENN);
    EXPECT_EQ(subject / 2, FERRY_PORT_LILYCOVE);
    VarSet(HOENN_VAR_ID(0x40A0), 0);
    // The Anne's pending first departure takes Vermilion's day sailing too, bound for One Island.
    {
        struct WayfarerVoyage voyage = {0};

        voyage.annePending = TRUE;
        Test_Ferry_SetVoyage(&voyage);
    }
    StandAt(MAP_GROUP(MAP_VERMILION_CITY_HNS), MAP_NUM(MAP_VERMILION_CITY_HNS));
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_HARBOR, WILD_SWARM_REGION_KANTO) / 2, FERRY_PORT_VERMILION);
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_SIGHTING, WILD_SWARM_REGION_KANTO), TV_NO_SUBJECT);
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_STIRRING, WILD_SWARM_REGION_KANTO), TV_NO_SUBJECT);
    EXPECT_NE(TvWorldNews_BufferStory(), TV_STORY_NONE);
    EXPECT_EQ(StringCompare(gStringVar1, COMPOUND_STRING("S.S. ANNE")), 0);
    EXPECT_EQ(StringCompare(gStringVar2, Ferry_GetPortName(FERRY_PORT_VERMILION)), 0);
    EXPECT_EQ(StringCompare(gStringVar3, Ferry_GetPortName(FERRY_PORT_ONE_ISLAND)), 0);
    LeaveWorld();
}

TEST("TV world news: a ship not yet in service is never reported")
{
    ResetWorld();
    // Before the captain's reward the Anne doesn't sail, so One Island and Melemele have no sailing.
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_HARBOR, WILD_SWARM_REGION_ALOLA), TV_NO_SUBJECT);
    LeaveWorld();
}

TEST("TV world news: a legendary is rumoured only while it waits, not resting and not settled")
{
    u16 hoOh;

    ResetWorld();
    hoOh = FindStirring(FLAG_REST_HOOH);
    ASSUME(hoOh != TV_NO_SUBJECT);
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_STIRRING, WILD_SWARM_REGION_JOHTO), TV_NO_SUBJECT);
    VarSet(VAR_COMPLETED_HO_OH, 2);
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_STIRRING, WILD_SWARM_REGION_JOHTO), hoOh);
    // Another region's TV never hears it.
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_STIRRING, WILD_SWARM_REGION_KANTO), TV_NO_SUBJECT);
    FlagSet(FLAG_REST_HOOH);
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_STIRRING, WILD_SWARM_REGION_JOHTO), TV_NO_SUBJECT);
    FlagClear(FLAG_REST_HOOH);
    FlagSet(FLAG_CAUGHT_HO_OH);
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_STIRRING, WILD_SWARM_REGION_JOHTO), TV_NO_SUBJECT);
    FlagClear(FLAG_CAUGHT_HO_OH);
    VarSet(VAR_COMPLETED_HO_OH, 0);
    LeaveWorld();
}

TEST("TV world news: a place is named only once the player can get there")
{
    u16 rayquaza;

    ResetWorld();
    rayquaza = FindStirring(FLAG_REST_RAYQUAZA_HNS);
    ASSUME(rayquaza != TV_NO_SUBJECT);
    // The Embedded Tower waits past Surf.
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_STIRRING, WILD_SWARM_REGION_JOHTO), TV_NO_SUBJECT);
    GivePartyMonMove(MOVE_SURF);
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_STIRRING, WILD_SWARM_REGION_JOHTO), rayquaza);
    LeaveWorld();
}

TEST("TV world news: Mt. Silver is named only once Oak has sent its guard away")
{
    u16 moltres;

    ResetWorld();
    moltres = FindStirring(FLAG_REST_MOLTRES_HNS);
    ASSUME(moltres != TV_NO_SUBJECT);
    FlagSet(FLAG_HIDE_RAYQUAZA); // the Embedded Tower is settled, so Moltres is Johto's only candidate
    SetTrainerRating(WAYFARER_BIRD_CAPTURE_TR);
    GivePartyMonMove(MOVE_SURF);
    SetMonMoveSlot(&gPlayerParty[0], MOVE_WATERFALL, 1);
    // Surf and Waterfall are ready, but the Reception Gate's guard still blocks Route 28.
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_STIRRING, WILD_SWARM_REGION_JOHTO), TV_NO_SUBJECT);
    FlagSet(FLAG_INDIGOJUNCTION_HIDE_SILVER_GUARD);
    EXPECT_EQ(TvWorldNews_PickSubject(TV_KIND_STIRRING, WILD_SWARM_REGION_JOHTO), moltres);
    SetTrainerRating(0);
    LeaveWorld();
}

TEST("TV world news: the day's story stays put while other subjects come and go")
{
    u32 day, changed = 0, checked = 0;

    ResetWorld();
    EXPECT(AddBagItem(ITEM_SS_TICKET, 1));
    for (day = 100; day < 160; day++)
    {
        u16 before, after;

        PinDay(day);
        VarSet(HOENN_VAR_ID(0x40A0), 0);
        before = TvWorldNews_PickSubject(TV_KIND_HARBOR, WILD_SWARM_REGION_HOENN);
        if (before == TV_NO_SUBJECT || before / 2 == FERRY_PORT_SLATEPORT)
            continue;
        // Closing Slateport's berth takes two subjects away; Lilycove's story must not move.
        VarSet(HOENN_VAR_ID(0x40A0), 1);
        after = TvWorldNews_PickSubject(TV_KIND_HARBOR, WILD_SWARM_REGION_HOENN);
        checked++;
        changed += before != after;
    }
    VarSet(HOENN_VAR_ID(0x40A0), 0);
    EXPECT_GT(checked, 0);
    EXPECT_EQ(changed, 0);
    LeaveWorld();
}

static u32 CountWideLines(const u8 *const *lines, u32 count)
{
    u8 *line = Alloc(0x200);
    u32 i, wide = 0;

    for (i = 0; i < count; i++)
    {
        StringExpandPlaceholders(line, lines[i]);
        wide += GetStringWidth(FONT_NORMAL, line, 0) > MESSAGE_LINE_PIXELS;
    }
    Free(line);
    return wide;
}

TEST("TV world news: every story's lines fit the message box with every name it can show")
{
    const u8 *const trainerLines[] = { COMPOUND_STRING("Trainer sightings! {STR_VAR_1}"), COMPOUND_STRING("{STR_VAR_2} today.") };
    const u8 *const legendaryLines[] = { COMPOUND_STRING("echoing from {STR_VAR_1}…") };
    const u8 *const harborLines[] = { COMPOUND_STRING("Harbor report! The {STR_VAR_1}"), COMPOUND_STRING("calls at {STR_VAR_2} tonight,"), COMPOUND_STRING("bound for {STR_VAR_3}.") };
    const u8 *const risingLines[] = { COMPOUND_STRING("Big news from the {STR_VAR_1}!"), COMPOUND_STRING("A young trainer named {PLAYER}"), COMPOUND_STRING("has won the {STR_VAR_2}!") };
    static const u8 widestName[] = _("WWWWWWW");
    const u8 *const badges[] =
    {
        COMPOUND_STRING("BOULDER BADGE"), COMPOUND_STRING("CASCADE BADGE"), COMPOUND_STRING("THUNDER BADGE"),
        COMPOUND_STRING("RAINBOW BADGE"), COMPOUND_STRING("SOUL BADGE"), COMPOUND_STRING("MARSH BADGE"),
        COMPOUND_STRING("VOLCANO BADGE"), COMPOUND_STRING("EARTH BADGE"), COMPOUND_STRING("ZEPHYR BADGE"),
        COMPOUND_STRING("HIVE BADGE"), COMPOUND_STRING("PLAIN BADGE"), COMPOUND_STRING("FOG BADGE"),
        COMPOUND_STRING("STORM BADGE"), COMPOUND_STRING("MINERAL BADGE"), COMPOUND_STRING("GLACIER BADGE"),
        COMPOUND_STRING("RISING BADGE"), COMPOUND_STRING("STONE BADGE"), COMPOUND_STRING("KNUCKLE BADGE"),
        COMPOUND_STRING("DYNAMO BADGE"), COMPOUND_STRING("HEAT BADGE"), COMPOUND_STRING("BALANCE BADGE"),
        COMPOUND_STRING("FEATHER BADGE"), COMPOUND_STRING("MIND BADGE"), COMPOUND_STRING("RAIN BADGE"),
    };
    u32 wide = 0, i, ship, port, badge;

    ResetWorld();
    StringCopy(gSaveBlock2Ptr->playerName, widestName);
    for (i = 1; i <= NOTABLE_TRAINER_COUNT; i++)
    {
        StringCopy(gStringVar1, NotableHaunt_TrainerName(i));
        StringCopy(gStringVar2, NotableHaunt_Get(1)->name);
        wide += CountWideLines(trainerLines, 1);
    }
    for (i = 1; i <= NOTABLE_HAUNT_COUNT; i++)
    {
        StringCopy(gStringVar2, NotableHaunt_Get(i)->name);
        wide += CountWideLines(trainerLines + 1, 1);
    }
    for (i = 0; i < gTvLegendaryStirringCount; i++)
    {
        WayfarerGetPlaceNameOfMap(gStringVar1, gTvLegendaryStirrings[i].mapGroup, gTvLegendaryStirrings[i].mapNum);
        wide += CountWideLines(legendaryLines, ARRAY_COUNT(legendaryLines));
    }
    for (ship = FERRY_SHIP_AQUA; ship <= FERRY_SHIP_TIDAL; ship++)
    {
        for (port = 0; port < FERRY_PORT_COUNT; port++)
        {
            StringCopy(gStringVar1, Ferry_GetShipName(ship));
            StringCopy(gStringVar2, Ferry_GetPortName(port));
            StringCopy(gStringVar3, Ferry_GetPortName(port));
            wide += CountWideLines(harborLines, ARRAY_COUNT(harborLines));
        }
    }
    // Every badge and League name goes through both openings; the League one is the wider.
    for (i = 0; i < 3; i++)
    {
        const u8 *const names[] = { COMPOUND_STRING("INDIGO PLATEAU"), COMPOUND_STRING("SEVII MASTERS"), COMPOUND_STRING("HOENN LEAGUE") };

        StringCopy(gStringVar1, names[i]);
        for (badge = 0; badge < ARRAY_COUNT(badges); badge++)
        {
            StringCopy(gStringVar2, badges[badge]);
            wide += CountWideLines(risingLines, ARRAY_COUNT(risingLines));
        }
    }
    EXPECT_EQ(wide, 0);
    LeaveWorld();
}

#endif // IS_WAYFARER
