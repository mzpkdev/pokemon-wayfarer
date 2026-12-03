#include "global.h"
#include "event_data.h"
#include "field_specials.h"
#include "malloc.h"
#include "pokenav.h"
#include "string_util.h"
#include "strings.h"
#include "test/test.h"
#include "constants/map_types.h"
#include "constants/wayfarer_persistence.h"

#if IS_WAYFARER

// HOENN's Space Center scene arms the rival's Rayquaza call (Emerald's FLAG_DEFEATED_MAGMA_SPACE_CENTER),
// and the call counts its steps in HOENN's bank. It rings 250 steps later in a town or on a route, only for
// a player who has the rival's number (FLAG_ENABLE_RIVAL_MATCH_CALL) and a Pokégear phone.
#define CALL_FLAG          HOENN_FLAG_ID(0x075)
#define CALL_STEP_COUNTER  HOENN_VAR_ID(0x40F6)
#define RIVAL_REGISTERED   HOENN_FLAG_ID(0x0FD)

static bool32 RingsWithin(u32 steps)
{
    u32 step;

    for (step = 0; step < steps; step++)
    {
        if (ShouldDoRivalRayquazaCall())
            return TRUE;
    }
    return FALSE;
}

TEST("The rival's Rayquaza call rings 250 steps after HOENN's Space Center")
{
    u32 step;
    struct MapHeader header = gMapHeader;

    gMapHeader.mapType = MAP_TYPE_ROUTE;
    FlagSet(FLAG_HAS_MATCH_CALL);
    FlagSet(RIVAL_REGISTERED);
    FlagSet(CALL_FLAG);
    VarSet(CALL_STEP_COUNTER, 0);
    for (step = 1; step < 250; step++)
        EXPECT(!ShouldDoRivalRayquazaCall());
    EXPECT(ShouldDoRivalRayquazaCall());

    // Indoors it waits.
    gMapHeader.mapType = MAP_TYPE_INDOOR;
    EXPECT(!ShouldDoRivalRayquazaCall());
    gMapHeader = header;
}

TEST("The rival's Rayquaza call needs the rival's number and the phone")
{
    struct MapHeader header = gMapHeader;

    gMapHeader.mapType = MAP_TYPE_CITY;
    FlagSet(CALL_FLAG);

    // A visitor never met the rival, so never got the number.
    FlagSet(FLAG_HAS_MATCH_CALL);
    FlagClear(RIVAL_REGISTERED);
    VarSet(CALL_STEP_COUNTER, 0);
    EXPECT(!RingsWithin(400));

    FlagSet(RIVAL_REGISTERED);
    FlagClear(FLAG_HAS_MATCH_CALL);
    VarSet(CALL_STEP_COUNTER, 0);
    EXPECT(!RingsWithin(400));

    FlagSet(FLAG_HAS_MATCH_CALL);
    EXPECT(RingsWithin(250));
    gMapHeader = header;
}

TEST("The rival's Rayquaza call reads HOENN's flag, not the engine's")
{
    struct MapHeader header = gMapHeader;

    gMapHeader.mapType = MAP_TYPE_ROUTE;
    FlagSet(FLAG_HAS_MATCH_CALL);
    FlagSet(RIVAL_REGISTERED);
    FlagClear(CALL_FLAG);
    VarSet(CALL_STEP_COUNTER, 0);
    EXPECT(!RingsWithin(400));

    // The call script clears HOENN's flag once it has played, so it rings once.
    FlagSet(CALL_FLAG);
    EXPECT(RingsWithin(250));
    FlagClear(CALL_FLAG);
    EXPECT(!RingsWithin(400));
    gMapHeader = header;
}

// The rival who calls is on the Pokégear: MAY or BRENDAN is listed once HOENN's rival scenes give the number, and
// their calls follow HOENN's story through Emerald's flags in HOENN's bank.
static bool32 RivalSays(u32 header, const u8 *text)
{
    u8 *call = Alloc(1000);
    u8 *expected = Alloc(1000);
    bool32 same;

    MatchCall_GetMessage(header, call);
    StringExpandPlaceholders(expected, text);
    same = StringCompare(call, expected) == 0;
    Free(call);
    Free(expected);
    return same;
}

TEST("The rival is on the Pokégear once HOENN gives their number")
{
    u8 gender = gSaveBlock2Ptr->playerGender;

    gSaveBlock2Ptr->playerGender = MALE;
    FlagClear(RIVAL_REGISTERED);
    EXPECT(!MatchCall_GetEnabled(MC_HEADER_MAY));
    FlagSet(RIVAL_REGISTERED);
    EXPECT(MatchCall_GetEnabled(MC_HEADER_MAY));
    EXPECT(!MatchCall_GetEnabled(MC_HEADER_BRENDAN));

    gSaveBlock2Ptr->playerGender = FEMALE;
    EXPECT(MatchCall_GetEnabled(MC_HEADER_BRENDAN));
    EXPECT(!MatchCall_GetEnabled(MC_HEADER_MAY));
    gSaveBlock2Ptr->playerGender = gender;
}

TEST("The rival's calls follow HOENN's story")
{
    u8 gender = gSaveBlock2Ptr->playerGender;

    // The calls name the player, so give them a name: a fresh test save's is not terminated.
    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("WAY"));
    gSaveBlock2Ptr->playerGender = MALE;
    FlagSet(RIVAL_REGISTERED);
    EXPECT(RivalSays(MC_HEADER_MAY, MatchCall_Text_May1));
    FlagSet(HOENN_FLAG_ID(0x4F1)); // Dewford Gym
    EXPECT(RivalSays(MC_HEADER_MAY, MatchCall_Text_May2));
    FlagSet(HOENN_FLAG_ID(0x4F7)); // Sootopolis Gym
    EXPECT(RivalSays(MC_HEADER_MAY, MatchCall_Text_May14));
    FlagSet(HOENN_FLAG_ID(0x864)); // HOENN's League
    EXPECT(RivalSays(MC_HEADER_MAY, MatchCall_Text_May15));

    gSaveBlock2Ptr->playerGender = FEMALE;
    EXPECT(RivalSays(MC_HEADER_BRENDAN, MatchCall_Text_Brendan15));
    gSaveBlock2Ptr->playerGender = gender;
}

#endif // IS_WAYFARER

