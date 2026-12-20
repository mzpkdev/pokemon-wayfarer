#include "global.h"
#include "event_data.h"
#include "event_scripts.h"
#include "field_player_avatar.h"
#include "malloc.h"
#include "notable_moves.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "string_util.h"
#include "text.h"
#include "trainer_rating.h"
#include "tv.h"
#include "wayfarer_daily_slots.h"
#include "wayfarer_swarms.h"
#include "wild_encounter.h"
#include "test/test.h"
#include "constants/metatile_behaviors.h"
#include "constants/tv.h"

#if IS_WAYFARER

// Daily swarms and TV news (.product/specs/daily-swarms.md).

#define TEST_SEED           0x5EEDF00D
#define FIRST_DAY           100
#define DAYS                400
#define MESSAGE_LINE_PIXELS 208

struct Snapshot
{
    struct MapHeader header;
    struct WarpData location;
    struct PlayerAvatar avatar;
    struct Pokemon playerParty[PARTY_SIZE];
    struct Pokemon enemyParty[PARTY_SIZE];
    PokeNews pokeNews[POKE_NEWS_COUNT];
    u32 debugDay, debugSeed;
    u16 stampDay;
    u16 repelSteps;
    u16 scriptVar;
    u8 playerPartyCount, enemyPartyCount;
    u8 debugFlags;
    bool8 gameClear;
};

static struct Snapshot *TakeSnapshot(void)
{
    struct Snapshot *snapshot = Alloc(sizeof(*snapshot));

    ASSUME(snapshot != NULL);
    snapshot->header = gMapHeader;
    snapshot->location = gSaveBlock1Ptr->location;
    snapshot->avatar = gPlayerAvatar;
    memcpy(snapshot->playerParty, gPlayerParty, sizeof(snapshot->playerParty));
    memcpy(snapshot->enemyParty, gEnemyParty, sizeof(snapshot->enemyParty));
    memcpy(snapshot->pokeNews, gSaveBlock1Ptr->pokeNews, sizeof(snapshot->pokeNews));
    snapshot->stampDay = gPokemonStoragePtr->dailySlots.stampDay;
    snapshot->debugDay = gDailySlotsDebugDay;
    snapshot->debugSeed = gDailySlotsDebugSeed;
    snapshot->debugFlags = gDailySlotsDebugFlags;
    snapshot->repelSteps = VarGet(VAR_REPEL_STEP_COUNT);
    snapshot->scriptVar = gSpecialVar_0x8004;
    snapshot->playerPartyCount = gPlayerPartyCount;
    snapshot->enemyPartyCount = gEnemyPartyCount;
    snapshot->gameClear = FlagGet(FLAG_SYS_GAME_CLEAR);
    return snapshot;
}

static void RestoreSnapshot(struct Snapshot *snapshot)
{
    SetWildStartInterceptionForTesting(FALSE);
    gMapHeader = snapshot->header;
    gSaveBlock1Ptr->location = snapshot->location;
    gPlayerAvatar = snapshot->avatar;
    memcpy(gPlayerParty, snapshot->playerParty, sizeof(snapshot->playerParty));
    memcpy(gEnemyParty, snapshot->enemyParty, sizeof(snapshot->enemyParty));
    memcpy(gSaveBlock1Ptr->pokeNews, snapshot->pokeNews, sizeof(snapshot->pokeNews));
    gPokemonStoragePtr->dailySlots.stampDay = snapshot->stampDay;
    gDailySlotsDebugDay = snapshot->debugDay;
    gDailySlotsDebugSeed = snapshot->debugSeed;
    gDailySlotsDebugFlags = snapshot->debugFlags;
    VarSet(VAR_REPEL_STEP_COUNT, snapshot->repelSteps);
    gSpecialVar_0x8004 = snapshot->scriptVar;
    gPlayerPartyCount = snapshot->playerPartyCount;
    gEnemyPartyCount = snapshot->enemyPartyCount;
    if (snapshot->gameClear)
        FlagSet(FLAG_SYS_GAME_CLEAR);
    else
        FlagClear(FLAG_SYS_GAME_CLEAR);
    Free(snapshot);
}

// Draws key on the stamped day, which a map load writes.
static void PinDay(u32 day)
{
    gDailySlotsDebugFlags = DAILY_DEBUG_DAY | DAILY_DEBUG_SEED;
    gDailySlotsDebugDay = day;
    gPokemonStoragePtr->dailySlots.stampDay = day;
    gDailySlotsDebugSeed = TEST_SEED;
}

static void EnterMap(u8 mapGroup, u8 mapNum)
{
    gSaveBlock1Ptr->location.mapGroup = mapGroup;
    gSaveBlock1Ptr->location.mapNum = mapNum;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum);
}

// Whether two species are in one evolution line, by stepping the later one down.
static bool32 IsStageOf(u16 species, u16 cap)
{
    u8 level;

    while (cap != SPECIES_NONE)
    {
        if (cap == species)
            return TRUE;
        cap = GetSpeciesStepDownPredecessor(cap, &level);
    }
    return FALSE;
}

TEST("Swarms: every entry is on a map of its own region with grass encounters, and the news can name it")
{
    u32 region, i;
    u32 wrongRegion = 0, noLand = 0, unnamed = 0;

    for (region = 0; region < WILD_SWARM_REGION_COUNT; region++)
    {
        const struct WildSwarmList *list = WildSwarms_GetList(region);

        EXPECT_GT(list->count, 0);
        for (i = 0; i < list->count; i++)
        {
            const struct WildSwarm *swarm = &list->swarms[i];
            u32 headerId = GetWildMonHeaderIdForMap(swarm->mapGroup, swarm->mapNum);

            wrongRegion += WildSwarms_RegionOfMap(swarm->mapGroup, swarm->mapNum) != region;
            noLand += headerId == HEADER_NONE || gWildMonHeaders[headerId].encounterTypes[TIME_DAY].landMonsInfo == NULL;
            unnamed += GetWildSwarmLikelySpecies(swarm) == SPECIES_NONE;
        }
    }
    EXPECT_EQ(wrongRegion, 0);
    EXPECT_EQ(noLand, 0);
    EXPECT_EQ(unnamed, 0);
}

TEST("Swarms: a day's swarms don't change until the next day, and about half the region-days have one")
{
    struct Snapshot *snapshot = TakeSnapshot();
    u32 region, day, changed = 0, unstable = 0, total = 0;
    u32 withSwarm[WILD_SWARM_REGION_COUNT] = { 0 };

    for (region = 0; region < WILD_SWARM_REGION_COUNT; region++)
    {
        const struct WildSwarm *previous = NULL;

        for (day = FIRST_DAY; day < FIRST_DAY + DAYS; day++)
        {
            const struct WildSwarm *swarm;

            PinDay(day);
            swarm = WildSwarms_GetToday(region);
            unstable += swarm != WildSwarms_GetToday(region);
            changed += swarm != previous;
            withSwarm[region] += swarm != NULL;
            previous = swarm;
        }
        total += withSwarm[region];
    }
    RestoreSnapshot(snapshot);
    EXPECT_EQ(unstable, 0);
    EXPECT_GT(changed, DAYS * WILD_SWARM_REGION_COUNT / 2);
    for (region = 0; region < WILD_SWARM_REGION_COUNT; region++)
    {
        EXPECT_GT(withSwarm[region], DAYS * 40 / 100);
        EXPECT_LT(withSwarm[region], DAYS * 60 / 100);
    }
    EXPECT_GT(total, DAYS * WILD_SWARM_REGION_COUNT * 45 / 100);
    EXPECT_LT(total, DAYS * WILD_SWARM_REGION_COUNT * 55 / 100);
}

TEST("Swarms: half the grass encounters on the swarm's map are its species at the place's level, and none on another day")
{
    struct Snapshot *snapshot = TakeSnapshot();
    const struct WildSwarm *swarm = NULL;
    u32 region = 0, day = FIRST_DAY, quietDay, i, starts = 0, swarms = 0, badLevel = 0, quietSwarms = 0, quietStarts = 0;
    u32 level, placeLevel;

    PARAMETRIZE { region = WILD_SWARM_REGION_KANTO; }
    PARAMETRIZE { region = WILD_SWARM_REGION_HOENN; }
    PARAMETRIZE { region = WILD_SWARM_REGION_SEVII; }

    for (; swarm == NULL && day < FIRST_DAY + DAYS; day++)
    {
        PinDay(day);
        swarm = WildSwarms_GetToday(region);
    }
    ASSUME(swarm != NULL);
    EnterMap(swarm->mapGroup, swarm->mapNum);
    EXPECT(WildSwarms_OnMap(swarm->mapGroup, swarm->mapNum) == swarm);
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_PIKACHU, 5, 0, OTID_STRUCT_PRESET(0));
    gPlayerPartyCount = 1;
    gPlayerAvatar.flags = 0;
    VarSet(VAR_REPEL_STEP_COUNT, 0);
    DisableWildEncounters(FALSE);
    SetWildStartInterceptionForTesting(TRUE);
    placeLevel = GetWildEncounterPlaceLevel(GetCurrentMapWildMonHeaderId(), GetTrainerRating());
    SeedRng(7);
    for (i = 0; i < 12000; i++)
    {
        if (!StandardWildEncounter(MB_TALL_GRASS, MB_TALL_GRASS))
            continue;
        starts++;
        if (!IsStageOf(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), swarm->species))
            continue;
        swarms++;
        level = GetMonData(&gEnemyParty[0], MON_DATA_LEVEL);
        badLevel += level != GetWildEncounterClampedLevel(swarm->species, GetCurrentMapWildMonHeaderId(), level)
                 || level > placeLevel + 2 + 25; // a prowler minimum may lift it
    }

    for (quietDay = day; WildSwarms_OnMap(swarm->mapGroup, swarm->mapNum) != NULL && quietDay < FIRST_DAY + DAYS; quietDay++)
        PinDay(quietDay);
    for (i = 0; i < 3000; i++)
    {
        if (!StandardWildEncounter(MB_TALL_GRASS, MB_TALL_GRASS))
            continue;
        quietStarts++;
        quietSwarms += IsStageOf(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), swarm->species);
    }
    RestoreSnapshot(snapshot);

    EXPECT_GT(starts, 200);
    EXPECT_GT(swarms * 100, starts * 40);
    EXPECT_LT(swarms * 100, starts * 60);
    EXPECT_EQ(badLevel, 0);
    EXPECT_GT(quietStarts, 50);
    EXPECT_EQ(quietSwarms, 0);
}

TEST("TV news: it names every swarm of the day once, the player's own region first, and each line fits the box")
{
    struct Snapshot *snapshot = TakeSnapshot();
    u32 day, region, expected, reports, homeFirst = 0, homeDays = 0, mismatches = 0, tooWide = 0;
    u8 *line = Alloc(128);

    EXPECT(line != NULL);
    EnterMap(MAP_GROUP(MAP_ROUTE29_HNS), MAP_NUM(MAP_ROUTE29_HNS));
    for (day = FIRST_DAY; day < FIRST_DAY + DAYS; day++)
    {
        PinDay(day);
        for (region = 0, expected = 0; region < WILD_SWARM_REGION_COUNT; region++)
            expected += WildSwarms_GetToday(region) != NULL;
        gSpecialVar_0x8004 = 0;
        for (reports = 0; WildSwarms_BufferNextReport(); reports++)
        {
            if (reports == 0 && WildSwarms_GetToday(WILD_SWARM_REGION_JOHTO) != NULL)
            {
                homeDays++;
                homeFirst += StringCompare(gStringVar3, COMPOUND_STRING("JOHTO")) == 0;
            }
            StringExpandPlaceholders(line, COMPOUND_STRING("{STR_VAR_1}, {STR_VAR_3}:"));
            tooWide += GetStringWidth(FONT_NORMAL, line, 0) > MESSAGE_LINE_PIXELS;
            StringExpandPlaceholders(line, COMPOUND_STRING("{STR_VAR_2} are swarming today!"));
            tooWide += GetStringWidth(FONT_NORMAL, line, 0) > MESSAGE_LINE_PIXELS;
        }
        mismatches += reports != expected;
    }
    Free(line);
    RestoreSnapshot(snapshot);
    EXPECT_EQ(mismatches, 0);
    EXPECT_GT(homeDays, 0);
    EXPECT_EQ(homeFirst, homeDays);
    EXPECT_EQ(tooWide, 0);
}

TEST("TV news: Hoenn's sales count down and go on air with no League cleared")
{
    struct Snapshot *snapshot = TakeSnapshot();
    u32 state;
    bool32 before, tooEarly, after;

    FlagClear(FLAG_SYS_GAME_CLEAR);
    memset(gSaveBlock1Ptr->pokeNews, 0, sizeof(gSaveBlock1Ptr->pokeNews));
    before = IsAnyPokeNewsOnTheAir();
    gSaveBlock1Ptr->pokeNews[0].kind = POKENEWS_SLATEPORT;
    gSaveBlock1Ptr->pokeNews[0].state = POKENEWS_STATE_INACTIVE;
    gSaveBlock1Ptr->pokeNews[0].dayCountdown = 4;
    UpdateTVShowsPerDay(1);
    tooEarly = IsAnyPokeNewsOnTheAir();
    UpdateTVShowsPerDay(1);
    state = gSaveBlock1Ptr->pokeNews[0].state;
    after = IsAnyPokeNewsOnTheAir();
    RestoreSnapshot(snapshot);
    EXPECT(!before);
    EXPECT(!tooEarly);
    EXPECT_EQ(state, POKENEWS_STATE_UPCOMING);
    EXPECT(after);
}

#endif // IS_WAYFARER
