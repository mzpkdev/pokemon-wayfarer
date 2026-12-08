#include "global.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "random.h"
#include "test/test.h"
#include "wild_encounter.h"
#include "constants/items.h"
#include "constants/maps.h"

#if IS_WAYFARER

// Wild double battles spec: the chance follows the place's reach, or a dungeon's
// difficulty, when two party Pokémon can fight; never in a battle with its own rules.

#define ONE_TYPE_OFF 31 // src/challenge_menu.c

static u32 CountDoubles(void)
{
    u32 seed, doubles = 0;

    for (seed = 0; seed < 1000; seed++)
    {
        SeedRng(seed);
        doubles += TryDoDoubleWildBattle(GetCurrentMapWildMonHeaderId());
    }
    return doubles;
}

static void GiveParty(u32 count)
{
    u32 i;

    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = ONE_TYPE_OFF;
    ZeroPlayerPartyMons();
    for (i = 0; i < count; i++)
    {
        CreateMon(&gPlayerParty[i], SPECIES_PIDGEY, 10, 0, OTID_STRUCT_PLAYER_ID);
        CalculateMonStats(&gPlayerParty[i]);
    }
    CalculatePlayerPartyCount();
}

static void GoTo(u32 mapGroup, u32 mapNum)
{
    gSaveBlock1Ptr->location.mapGroup = mapGroup;
    gSaveBlock1Ptr->location.mapNum = mapNum;
}

#define GO_TO(map) GoTo(MAP_GROUP(map), MAP_NUM(map))

static u32 ChanceAt(u32 mapGroup, u32 mapNum)
{
    GoTo(mapGroup, mapNum);
    return GetWildDoubleBattleChance(GetCurrentMapWildMonHeaderId());
}

#define CHANCE_AT(map) ChanceAt(MAP_GROUP(map), MAP_NUM(map))

TEST("Wild doubles: none on Roads, 10 percent in the Wilds, 20 in the Outlands")
{
    struct WarpData location = gSaveBlock1Ptr->location;
    u32 doubles;

    EXPECT_EQ(CHANCE_AT(MAP_ROUTE30_HNS), 0);
    EXPECT_EQ(CHANCE_AT(MAP_ROUTE9_HNS), 10);
    EXPECT_EQ(CHANCE_AT(MAP_ROUTE28_HNS), 20);

    GiveParty(2);
    GO_TO(MAP_ROUTE30_HNS);
    EXPECT_EQ(CountDoubles(), 0);
    GO_TO(MAP_ROUTE9_HNS);
    doubles = CountDoubles();
    EXPECT_GT(doubles, 60);
    EXPECT_LT(doubles, 140);
    GO_TO(MAP_ROUTE28_HNS);
    doubles = CountDoubles();
    EXPECT_GT(doubles, 150);
    EXPECT_LT(doubles, 250);

    GiveParty(1);
    GO_TO(MAP_ROUTE28_HNS);
    EXPECT_EQ(CountDoubles(), 0);

    gSaveBlock1Ptr->location = location;
    ZeroPlayerPartyMons();
    CalculatePlayerPartyCount();
}

TEST("Wild doubles: a dungeon's chance follows its difficulty, Mild 10 to Brutal 25")
{
    struct WarpData location = gSaveBlock1Ptr->location;

    EXPECT_EQ(CHANCE_AT(MAP_UNION_CAVE_1F_HNS), 10);     // Mild
    EXPECT_EQ(CHANCE_AT(MAP_POKEMON_MANSION_1F), 12);    // Mild to moderate
    EXPECT_EQ(CHANCE_AT(MAP_ICE_PATH_1F_HNS), 15);       // Moderate
    EXPECT_EQ(CHANCE_AT(MAP_TIN_TOWER_5F_HNS), 18);      // Moderate to hard
    EXPECT_EQ(CHANCE_AT(MAP_SEAFLOOR_CAVERN_ENTRANCE), 20); // Hard
    EXPECT_EQ(CHANCE_AT(MAP_CERULEAN_CAVE_B2F_HNS), 25); // Brutal

    gSaveBlock1Ptr->location = location;
}

TEST("Wild doubles: never in a One-Type or Nuzlocke run")
{
    struct WarpData location = gSaveBlock1Ptr->location;

    GiveParty(2);
    GO_TO(MAP_ROUTE28_HNS);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = TYPE_FIRE;
    EXPECT_EQ(CountDoubles(), 0);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = ONE_TYPE_OFF;

    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_START_NUZLOCKE);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = TRUE;
    EXPECT_EQ(CountDoubles(), 0);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = FALSE;
    FlagClear(FLAG_START_NUZLOCKE);
    FlagClear(FLAG_SYS_POKEMON_GET);

    gSaveBlock1Ptr->location = location;
    ZeroPlayerPartyMons();
    CalculatePlayerPartyCount();
}

TEST("Wild doubles: never in the Bug-Catching Contest or with Pokémon Tower's unseen ghosts")
{
    struct WarpData location = gSaveBlock1Ptr->location;

    GiveParty(2);
    GO_TO(MAP_ROUTE28_HNS);
    FlagSet(FLAG_SYS_BUG_CONTEST_MODE);
    EXPECT_EQ(CountDoubles(), 0);
    FlagClear(FLAG_SYS_BUG_CONTEST_MODE);

    GO_TO(MAP_POKEMON_TOWER_3F);
    RemoveBagItem(ITEM_SILPH_SCOPE, 1);
    EXPECT_EQ(CountDoubles(), 0);

    gSaveBlock1Ptr->location = location;
    ZeroPlayerPartyMons();
    CalculatePlayerPartyCount();
}

#endif
