#include "global.h"
#include "event_data.h"
#include "heal_location.h"
#include "malloc.h"
#include "mom_savings.h"
#include "new_game.h"
#include "overworld.h"
#include "pokenav.h"
#include "string_util.h"
#include "wayfarer_appearance.h"
#include "wayfarer_kanto_opening.h"
#include "wayfarer_origin.h"
#include "wayfarer_persistence.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/heal_locations.h"
#include "constants/map_types.h"
#include "constants/maps.h"

#if IS_WAYFARER

// Home and equipment parity across the three origins (#257): Mom's handoff, the home professor's
// phone entry, home recovery and the first-Gym whiteout line.

static void StartOrigin(u16 origin)
{
    EXPECT(WayfarerConfirmPendingOrigin(origin));
    EXPECT(WayfarerConfirmPendingAppearance(APPEARANCE_GOLD));
    NewGameInitData();
    EXPECT_EQ(WayfarerGetStartingOriginId(), origin);
}

static bool32 NameIs(const u8 *name, const u8 *expected)
{
    return name != NULL && StringCompare(name, expected) == 0;
}

static bool32 TextContains(const u8 *text, const u8 *needle)
{
    u32 length = StringLength(needle);

    for (; *text != EOS; text++)
    {
        if (StringCompareN(text, needle, length) == 0)
            return TRUE;
    }
    return FALSE;
}

TEST("Kanto Mom grants the Pokegear and Running Shoes once, and the save stays valid")
{
    StartOrigin(ORIGIN_PALLET);
    EXPECT(WayfarerKanto_NeedsHomeEquipment());
    EXPECT(!FlagGet(FLAG_SYS_B_DASH));
    EXPECT(!FlagGet(FLAG_SYS_POKENAV_GET));
    EXPECT(!FlagGet(FLAG_HAS_MATCH_CALL));

    WayfarerKanto_GrantHomeEquipment();
    EXPECT(!WayfarerKanto_NeedsHomeEquipment());
    EXPECT(FlagGet(FLAG_SYS_B_DASH));
    EXPECT(FlagGet(FLAG_RECEIVED_RUNNING_SHOES));
    EXPECT(FlagGet(FLAG_SYS_POKENAV_GET));
    EXPECT(FlagGet(FLAG_HAS_MATCH_CALL));
    // The receipt sits outside the opening's phases, so any phase stays valid with it.
    EXPECT_EQ(WayfarerKanto_GetPhase(), PALLET_OPENING_HOME);
    EXPECT(WayfarerPersistentStateIsValid());
    EXPECT(WayfarerKanto_TryStageInterception());
    EXPECT(WayfarerPersistentStateIsValid());
}

TEST("Only a Kanto origin waits for the Pallet Mom handoff")
{
    u16 origin;

    for (origin = ORIGIN_NEW_BARK; origin <= ORIGIN_LITTLEROOT; origin++)
    {
        StartOrigin(origin);
        EXPECT(!WayfarerKanto_NeedsHomeEquipment());
        WayfarerKanto_GrantHomeEquipment();
        EXPECT(!FlagGet(FLAG_SYS_B_DASH));
        EXPECT(!FlagGet(FLAG_SYS_POKENAV_GET));
        EXPECT_EQ(gSaveBlock3Ptr->wayfarerPalletOpening.receipts, 0);
        EXPECT(WayfarerPersistentStateIsValid());
    }
}

TEST("The home professor phone entry follows the origin")
{
    static const u8 sOak[] = _("PROF. OAK");
    static const u8 sElm[] = _("PROF. ELM");
    static const u8 sBirch[] = _("PROF. BIRCH");
    static const struct { u16 origin; const u8 *name; u16 townGroup, townNum; } sHomes[] = {
        { ORIGIN_NEW_BARK, sElm, MAP_GROUP(MAP_NEW_BARK_TOWN_HNS), MAP_NUM(MAP_NEW_BARK_TOWN_HNS) },
        { ORIGIN_LITTLEROOT, sBirch, MAP_GROUP(MAP_LITTLEROOT_TOWN), MAP_NUM(MAP_LITTLEROOT_TOWN) },
        { ORIGIN_PALLET, sOak, MAP_GROUP(MAP_PALLET_TOWN_HNS), MAP_NUM(MAP_PALLET_TOWN_HNS) },
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sHomes); i++)
    {
        const u8 *desc = NULL, *name = NULL;
        u8 group = 0xFF, num = 0xFF;

        StartOrigin(sHomes[i].origin);
        EXPECT(!MatchCall_GetEnabled(MC_HEADER_PROF_BIRCH));
        WayfarerRegisterHomeProfessor();
        EXPECT(MatchCall_GetEnabled(MC_HEADER_PROF_BIRCH));
        MatchCall_GetNameAndDesc(MC_HEADER_PROF_BIRCH, &desc, &name);
        EXPECT(NameIs(name, sHomes[i].name));
        EXPECT(NameIs(WayfarerGetHomeProfessorName(), sHomes[i].name));
        EXPECT(WayfarerGetHomeTownMap(&group, &num));
        EXPECT_EQ(group, sHomes[i].townGroup);
        EXPECT_EQ(num, sHomes[i].townNum);
        // Mom is always on the list, whatever the home.
        EXPECT(MatchCall_GetEnabled(MC_HEADER_MOM));
    }
}

TEST("Mom's phone line follows the origin")
{
    static const u8 sKantoLine[] = _("PALLET TOWN");
    static const u8 sHoennLine[] = _("captivated");
    static const u8 sJohtoLine[] = _("RUNNING SHOES");
    u8 *buffer = AllocZeroed(1000);

    StartOrigin(ORIGIN_PALLET);
    MatchCall_GetMessage(MC_HEADER_MOM, buffer);
    EXPECT(TextContains(buffer, sKantoLine));

    StartOrigin(ORIGIN_LITTLEROOT);
    MatchCall_GetMessage(MC_HEADER_MOM, buffer);
    EXPECT(TextContains(buffer, sHoennLine));

    StartOrigin(ORIGIN_NEW_BARK);
    MatchCall_GetMessage(MC_HEADER_MOM, buffer);
    EXPECT(TextContains(buffer, sJohtoLine));
    Free(buffer);
}

TEST("The whiteout Potions advice ends at the origin's own first Gym")
{
    StartOrigin(ORIGIN_NEW_BARK);
    EXPECT(!WayfarerHasDefeatedOriginFirstGym());
    FlagSet(FLAG_DEFEATED_PEWTER_GYM);
    EXPECT(!WayfarerHasDefeatedOriginFirstGym());
    FlagSet(FLAG_DEFEATED_VIOLET_GYM);
    EXPECT(WayfarerHasDefeatedOriginFirstGym());

    StartOrigin(ORIGIN_PALLET);
    EXPECT(!WayfarerHasDefeatedOriginFirstGym());
    FlagSet(FLAG_DEFEATED_VIOLET_GYM);
    EXPECT(!WayfarerHasDefeatedOriginFirstGym());
    FlagSet(FLAG_DEFEATED_PEWTER_GYM);
    EXPECT(WayfarerHasDefeatedOriginFirstGym());

    StartOrigin(ORIGIN_LITTLEROOT);
    EXPECT(!WayfarerHasDefeatedOriginFirstGym());
    FlagSet(FLAG_DEFEATED_VIOLET_GYM);
    EXPECT(!WayfarerHasDefeatedOriginFirstGym());
    FlagSet(WAYFARER_HOENN_RUSTBORO_GYM_FLAG);
    EXPECT(WayfarerHasDefeatedOriginFirstGym());
}

TEST("Every origin's home counts as home on whiteout, and the Johto and Kanto homes recover in place")
{
    struct WarpData warp;

    // Johto and Kanto recover silently where the heal location is, with no healer cutscene.
    StartOrigin(ORIGIN_NEW_BARK);
    SetLastHealLocationWarp(HEAL_LOCATION_NEW_BARK_TOWN_PLAYERS_HOUSE_2F_HNS);
    EXPECT(IsLastHealLocationPlayerHouse());
    SetWhiteoutRespawnWarpAndHealerNPC(&warp);
    EXPECT_EQ(warp.mapGroup, MAP_GROUP(MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F_HNS));
    EXPECT_EQ(warp.mapNum, MAP_NUM(MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F_HNS));

    StartOrigin(ORIGIN_PALLET);
    SetLastHealLocationWarp(HEAL_LOCATION_PALLET_HOME_WAYFARER);
    EXPECT(IsLastHealLocationPlayerHouse());
    SetWhiteoutRespawnWarpAndHealerNPC(&warp);
    EXPECT_EQ(warp.mapGroup, MAP_GROUP(MAP_PALLET_TOWN_REDS_HOUSE_1F_HNS));
    EXPECT_EQ(warp.mapNum, MAP_NUM(MAP_PALLET_TOWN_REDS_HOUSE_1F_HNS));

    StartOrigin(ORIGIN_LITTLEROOT);
    EXPECT(IsLastHealLocationPlayerHouse());
}

TEST("Mom's gift call waits until the player has a phone")
{
    StartOrigin(ORIGIN_PALLET);
    gMapHeader.mapType = MAP_TYPE_ROUTE;
    gSaveBlock3Ptr->challengeSettings.disableMatchCall = FALSE;
    FlagSet(FLAG_MOM_HAS_GIFT);
    EXPECT(!Mom_TryTriggerGiftCall());
    EXPECT(FlagGet(FLAG_MOM_HAS_GIFT));
    WayfarerKanto_GrantHomeEquipment();
    EXPECT(Mom_TryTriggerGiftCall());
}

#endif
