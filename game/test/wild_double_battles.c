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

// Wild double battles spec: one ordinary wild encounter in ten is a
// double when two party Pokémon can fight, and never in a battle with its own rules.

static u32 CountDoubles(void)
{
    u32 seed, doubles = 0;

    for (seed = 0; seed < 1000; seed++)
    {
        SeedRng(seed);
        doubles += TryDoDoubleWildBattle();
    }
    return doubles;
}

#define ONE_TYPE_OFF 31 // src/challenge_menu.c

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

TEST("Wild doubles: about one ordinary encounter in ten, with two Pokémon that can fight")
{
    struct WarpData location = gSaveBlock1Ptr->location;
    u32 doubles;

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE30_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE30_HNS);
    GiveParty(2);
    doubles = CountDoubles();
    EXPECT_GT(doubles, 60);
    EXPECT_LT(doubles, 140);

    GiveParty(1);
    EXPECT_EQ(CountDoubles(), 0);

    gSaveBlock1Ptr->location = location;
    ZeroPlayerPartyMons();
    CalculatePlayerPartyCount();
}

TEST("Wild doubles: never in the Bug-Catching Contest or with Pokémon Tower's unseen ghosts")
{
    struct WarpData location = gSaveBlock1Ptr->location;

    GiveParty(2);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE30_HNS);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE30_HNS);
    FlagSet(FLAG_SYS_BUG_CONTEST_MODE);
    EXPECT_EQ(CountDoubles(), 0);
    FlagClear(FLAG_SYS_BUG_CONTEST_MODE);

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_POKEMON_TOWER_3F);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_POKEMON_TOWER_3F);
    RemoveBagItem(ITEM_SILPH_SCOPE, 1);
    EXPECT_EQ(CountDoubles(), 0);

    gSaveBlock1Ptr->location = location;
    ZeroPlayerPartyMons();
    CalculatePlayerPartyCount();
}

#endif
