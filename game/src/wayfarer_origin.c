#include "global.h"
#include "wayfarer_origin.h"
#if IS_WAYFARER
#include "event_data.h"
#include "field_screen_effect.h"
#include "field_special_scene.h"
#include "data/map_group_count.h"
#include "heal_location.h"
#include "map_layout.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokedex.h"
#include "script.h"
#include "starter_choose.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/wayfarer_johto_story.h"
#include "wayfarer_persistence.h"
#include "wayfarer_kanto_opening.h"
#include "constants/heal_locations.h"
#include "constants/maps.h"
#include "constants/pokedex.h"

extern const u8 WayfarerHoennOrigin_EventScript_InitializeBaseline[];

static EWRAM_DATA u16 sCandidateOrigin = ORIGIN_NONE;
static EWRAM_DATA u16 sConfirmedOrigin = ORIGIN_NONE;
#if TESTING
static EWRAM_DATA const struct WayfarerOriginProfile *sTestProfile = NULL;
#endif

static u8 NewBarkRecovery(void) { return HEAL_LOCATION_NEW_BARK_TOWN_PLAYERS_HOUSE_2F_HNS; }
static u8 LittlerootRecovery(void)
{
    return gSaveBlock2Ptr->playerGender == FEMALE
        ? HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
        : HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F;
}
static u8 PalletRecovery(void) { return HEAL_LOCATION_PALLET_HOME_WAYFARER; }
static bool8 LittlerootAqua(void) { return FlagGet(FLAG_HOENN_STARTER_RECEIVED); }
static bool8 NoTicket(void) { return FALSE; }
static void InitializeNewBark(void) { Dex_SetActiveRegion(DEX_REGION_JOHTO); }
// Only the Johto origin plays New Bark's bedroom-clock scene. The HnS-map wall clocks (Johto and
// Kanto Pokemon Centers and a few houses) share Littleroot's clock script and read this HnS flag,
// so the other origins start with it set: those clocks only show the time
// (.product/specs/in-game-clock.md).
static void MarkSharedWallClocksSet(void)
{
    FlagSet(FLAG_SET_WALL_CLOCK);
}

// Only the Johto start has the S.S. Aqua's maiden voyage. For the other starts its granddaughter stays out of
// the Aqua's rooms for good, so the ferry's rooms never show the maiden voyage's story objects.
static void HideMaidenVoyageObjects(void)
{
    FlagSet(FLAG_HIDE_SSAQUA_CAPTAINS_ROOM_GRANDDAUGHTER);
    FlagSet(FLAG_HIDE_SSAQUA_ROOM_SSE_GRANDDAUGHTER);
    FlagSet(FLAG_HIDE_SSAQUA_1F_GRANDPA);
}

static void InitializeLittleroot(void)
{
    Dex_SetActiveRegion(DEX_REGION_HOENN);
    MarkSharedWallClocksSet();
    HideMaidenVoyageObjects();
    VarSet(VAR_NEWBARK_TOWN_STATE, 2);
    VarSet(VAR_NEWBARKTOWN_LABSTATE, 0);
    FlagSet(FLAG_HIDE_LAB_POLICEMAN);
    FlagSet(FLAG_HIDE_SILVER_NEWBARKTOWN);
    RunScriptImmediately(WayfarerHoennOrigin_EventScript_InitializeBaseline);
    WayfarerSetHoennStateInitialized(TRUE);
}
static void InitializePallet(void)
{
    Dex_SetActiveRegion(DEX_REGION_KANTO);
    MarkSharedWallClocksSet();
    HideMaidenVoyageObjects();
    WayfarerKanto_InitializeOpening();
}

static const struct WayfarerOriginProfile sOriginProfiles[] =
{
    {
        .id = ORIGIN_NEW_BARK, .selectionLabel = COMPOUND_STRING("JOHTO"), .entryRegion = REGION_JOHTO,
        .mapGroup = MAP_GROUP(MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F_HNS),
        .mapNum = MAP_NUM(MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F_HNS), .warpId = 1,
        .scenePolicies = {ORIGIN_SCENE_NATIVE, ORIGIN_SCENE_NATIVE, ORIGIN_SCENE_VISITOR, ORIGIN_SCENE_VISITOR},
        .initialRecovery = NewBarkRecovery, .initialize = InitializeNewBark,
        .openingCallback = FieldCB_WarpExitFadeFromBlack,
        .slateportTicket = NoTicket, .maidenVoyage = TRUE,
    },
    {
        .id = ORIGIN_LITTLEROOT, .selectionLabel = COMPOUND_STRING("HOENN"), .entryRegion = REGION_HOENN,
        .mapGroup = MAP_GROUP(MAP_INSIDE_OF_TRUCK), .mapNum = MAP_NUM(MAP_INSIDE_OF_TRUCK),
        .warpId = WARP_ID_NONE, .x = -1, .y = -1,
        .scenePolicies = {ORIGIN_SCENE_VISITOR, ORIGIN_SCENE_VISITOR, ORIGIN_SCENE_NATIVE, ORIGIN_SCENE_NATIVE},
        .initialRecovery = LittlerootRecovery, .initialize = InitializeLittleroot,
        .openingCallback = ExecuteTruckSequence,
        .slateportTicket = LittlerootAqua, .maidenVoyage = FALSE,
    },
    {
        .id = ORIGIN_PALLET, .selectionLabel = COMPOUND_STRING("KANTO"), .entryRegion = REGION_KANTO,
        .mapGroup = MAP_GROUP(MAP_PALLET_TOWN_REDS_HOUSE_2F_HNS),
        .mapNum = MAP_NUM(MAP_PALLET_TOWN_REDS_HOUSE_2F_HNS),
        .warpId = WARP_ID_NONE, .x = 5, .y = 5,
        .scenePolicies = {ORIGIN_SCENE_VISITOR, ORIGIN_SCENE_VISITOR, ORIGIN_SCENE_VISITOR, ORIGIN_SCENE_VISITOR},
        .initialRecovery = PalletRecovery, .initialize = InitializePallet,
        .openingCallback = FieldCB_WarpExitFadeFromBlack,
        .slateportTicket = NoTicket, .maidenVoyage = FALSE,
    },
};

const struct WayfarerOriginProfile *WayfarerGetOriginProfile(u16 id)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sOriginProfiles); i++)
        if (sOriginProfiles[i].id == id)
            return &sOriginProfiles[i];
#if TESTING
    if (sTestProfile != NULL && sTestProfile->id == id)
        return sTestProfile;
#endif
    return NULL;
}

static bool8 IsProfileValid(const struct WayfarerOriginProfile *profile)
{
    u32 i;
    const struct MapHeader *map;
    s16 x, y;
    if (profile == NULL || profile->id == ORIGIN_NONE || profile->initialRecovery == NULL
     || profile->initialize == NULL || profile->openingCallback == NULL || profile->slateportTicket == NULL
     || GetHealLocation(profile->initialRecovery()) == NULL
     || (profile->entryRegion != REGION_JOHTO && profile->entryRegion != REGION_HOENN && profile->entryRegion != REGION_KANTO)
     || profile->mapGroup < 0 || profile->mapGroup >= MAP_GROUPS_COUNT
     || profile->mapNum < 0 || profile->mapNum >= MAP_GROUP_COUNT[profile->mapGroup]
     || WayfarerGetRegionForMap(profile->mapGroup, profile->mapNum) != profile->entryRegion)
        return FALSE;
    map = Overworld_GetMapHeaderByGroupAndId(profile->mapGroup, profile->mapNum);
    if (map == NULL || map->mapLayout == NULL || map->events == NULL)
        return FALSE;
    if (profile->warpId != WARP_ID_NONE)
    {
        if (profile->warpId < 0 || profile->warpId >= map->events->warpCount)
            return FALSE;
        x = map->events->warps[profile->warpId].x;
        y = map->events->warps[profile->warpId].y;
    }
    else if (profile->x == -1 && profile->y == -1)
    {
        x = map->mapLayout->width / 2;
        y = map->mapLayout->height / 2;
    }
    else
    {
        if (profile->x > 127 || profile->y > 127)
            return FALSE;
        x = profile->x;
        y = profile->y;
    }
    if (x < 0 || y < 0 || x >= map->mapLayout->width || y >= map->mapLayout->height)
        return FALSE;
    {
        u16 tile;
        enum MapLayoutLoadError layoutError = MapLayoutReadTile(map->mapLayout, x, y, &tile);
        if (layoutError != MAP_LAYOUT_LOAD_OK)
        {
            AbortMapLayoutLoad(layoutError, profile->mapGroup, profile->mapNum,
                               map->mapLayoutId);
            return FALSE;
        }
        if (UNPACK_COLLISION(tile) != 0)
            return FALSE;
    }
    for (i = 0; i < ORIGIN_SCENES_COUNT; i++)
        if (profile->scenePolicies[i] > ORIGIN_SCENE_AUTHORED
         || (profile->scenePolicies[i] == ORIGIN_SCENE_AUTHORED && profile->authoredScene == NULL))
            return FALSE;
    return TRUE;
}

void WayfarerResetPendingOrigin(void)
{
    sCandidateOrigin = ORIGIN_NEW_BARK;
    sConfirmedOrigin = ORIGIN_NONE;
}
bool8 WayfarerSetPendingOriginCandidate(u16 id)
{
    sConfirmedOrigin = ORIGIN_NONE;
    if (!IsProfileValid(WayfarerGetOriginProfile(id)))
        return FALSE;
    sCandidateOrigin = id;
    return TRUE;
}
u16 WayfarerGetPendingOriginCandidate(void) { return sCandidateOrigin; }
bool8 WayfarerConfirmPendingOrigin(u16 id)
{
    sConfirmedOrigin = ORIGIN_NONE;
    if (!WayfarerSetPendingOriginCandidate(id))
        return FALSE;
    sConfirmedOrigin = id;
    return TRUE;
}
u16 WayfarerGetConfirmedPendingOrigin(void) { return sConfirmedOrigin; }
u16 WayfarerGetStartingOriginId(void) { return gSaveBlock3Ptr->wayfarerHoenn.startingOriginId; }
// Special: Johto story beats that only the New Bark origin sees read this.
u16 WayfarerIsJohtoOrigin(void) { return WayfarerGetStartingOriginId() == ORIGIN_NEW_BARK; }
// Special: Brendan's and May's rivalry, like Blue's and Silver's, belongs to this origin alone.
u16 WayfarerIsHoennOrigin(void) { return WayfarerGetStartingOriginId() == ORIGIN_LITTLEROOT; }

// Special: the starter slot (0 Grass, 1 Fire, 2 Water in every region) of the player's own origin,
// or ORIGIN_STARTER_SLOT_NONE before it is chosen. Content that follows "your starter" reads this
// instead of the Johto starter variable, which only the Johto origin writes.
u16 WayfarerGetOriginStarterSlot(void)
{
    u16 slot = ORIGIN_STARTER_SLOT_NONE;

    switch (WayfarerGetStartingOriginId())
    {
    case ORIGIN_NEW_BARK:
        if (FlagGet(FLAG_JOHTO_STARTER_CHOICE_COMMITTED))
            slot = VarGet(VAR_STARTER_MON);
        break;
    case ORIGIN_LITTLEROOT:
        slot = VarGet(VAR_HOENN_STARTER_CHOICE);
        break;
    case ORIGIN_PALLET:
        slot = WayfarerKanto_GetStarterSlot();
        break;
    }
    return slot < ORIGIN_STARTER_SLOT_NONE ? slot : ORIGIN_STARTER_SLOT_NONE;
}

// The species of the player's origin starter. Before it is chosen, the lead party member stands in
// (credits), and a Pikachu if there is no party.
u16 WayfarerGetOriginStarterSpecies(void)
{
    u16 slot = WayfarerGetOriginStarterSlot();

    if (slot == ORIGIN_STARTER_SLOT_NONE)
        return gPlayerPartyCount != 0 ? GetMonData(&gPlayerParty[0], MON_DATA_SPECIES) : SPECIES_PIKACHU;
    switch (WayfarerGetStartingOriginId())
    {
    case ORIGIN_NEW_BARK:
        return GetJohtoStarterPokemon(slot);
    case ORIGIN_PALLET:
        return GetKantoStarterPokemon(slot);
    }
    return GetStarterPokemon(slot);
}

bool8 WayfarerInitializeOrigin(u16 id)
{
    const struct WayfarerOriginProfile *profile = WayfarerGetOriginProfile(id);
    if (WayfarerGetStartingOriginId() != ORIGIN_NONE || !IsProfileValid(profile))
        return FALSE;
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = id;
    profile->initialize();
    gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation = profile->initialRecovery();
    SetLastHealLocationWarp(gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation);
    gSaveBlock3Ptr->wayfarerHoenn.visitedRegions = 1 << profile->entryRegion;
    WayfarerSetSavedCurrentRegion(profile->entryRegion);
    SetWarpDestination(profile->mapGroup, profile->mapNum, profile->warpId, profile->x, profile->y);
    sConfirmedOrigin = ORIGIN_NONE;
    return TRUE;
}
u8 WayfarerGetOriginScenePolicy(u8 scene)
{
    const struct WayfarerOriginProfile *profile = WayfarerGetOriginProfile(WayfarerGetStartingOriginId());
    if (profile == NULL || scene >= ORIGIN_SCENES_COUNT)
        return ORIGIN_SCENE_AUTHORED;
    return profile->scenePolicies[scene];
}
void WayfarerEnterOriginOpening(void)
{
    const struct WayfarerOriginProfile *profile = WayfarerGetOriginProfile(WayfarerGetStartingOriginId());
    if (profile != NULL)
        profile->openingCallback();
}
u16 WayfarerDispatchOriginScene(void)
{
    u8 scene = gSpecialVar_0x8004;
    u8 policy = WayfarerGetOriginScenePolicy(scene);
    const struct WayfarerOriginProfile *profile = WayfarerGetOriginProfile(WayfarerGetStartingOriginId());
    if (policy == ORIGIN_SCENE_AUTHORED && profile != NULL && profile->authoredScene != NULL)
    {
        const u8 *script = profile->authoredScene(scene);
        if (script != NULL)
            ScriptContext_SetupScript(script);
    }
    return policy;
}
u16 WayfarerUsesNativeJohtoHousehold(void) { return WayfarerGetOriginScenePolicy(ORIGIN_SCENE_JOHTO_HOUSEHOLD) == ORIGIN_SCENE_NATIVE; }
u16 WayfarerUsesNativeHoennHousehold(void) { return WayfarerGetOriginScenePolicy(ORIGIN_SCENE_HOENN_HOUSEHOLD) == ORIGIN_SCENE_NATIVE; }
u16 WayfarerUsesNativeJohtoOpening(void) { return WayfarerGetOriginScenePolicy(ORIGIN_SCENE_JOHTO_PROFESSOR) == ORIGIN_SCENE_NATIVE; }
u16 WayfarerUsesNativeHoennOpening(void) { return WayfarerGetOriginScenePolicy(ORIGIN_SCENE_HOENN_RESCUE) == ORIGIN_SCENE_NATIVE; }
u16 WayfarerCanReceiveSlateportTicket(void)
{
    const struct WayfarerOriginProfile *profile = WayfarerGetOriginProfile(WayfarerGetStartingOriginId());
    return profile != NULL && profile->slateportTicket();
}
u16 WayfarerCanUseAquaMaidenVoyage(void)
{
    const struct WayfarerOriginProfile *profile = WayfarerGetOriginProfile(WayfarerGetStartingOriginId());
    return profile != NULL && profile->maidenVoyage;
}
void WayfarerGrantSharedEquipment(void)
{
    FlagSet(FLAG_SYS_POKENAV_GET);
    FlagSet(FLAG_HAS_MATCH_CALL);
    FlagSet(FLAG_RECEIVED_POKENAV);
    FlagSet(FLAG_ADDED_MATCH_CALL_TO_POKENAV);
}
void WayfarerGrantRunningShoes(void)
{
    FlagSet(FLAG_SYS_B_DASH);
    FlagSet(FLAG_RECEIVED_RUNNING_SHOES);
}
// The player's own home town and professor (Pallet/Oak, New Bark/Elm, Littleroot/Birch). Mom's and
// the professor's phone entries, the whiteout-at-home line and the professor's rating call read these.
bool8 WayfarerGetHomeTownMap(u8 *mapGroup, u8 *mapNum)
{
    switch (WayfarerGetStartingOriginId())
    {
    case ORIGIN_NEW_BARK:
        *mapGroup = MAP_GROUP(MAP_NEW_BARK_TOWN_HNS);
        *mapNum = MAP_NUM(MAP_NEW_BARK_TOWN_HNS);
        return TRUE;
    case ORIGIN_LITTLEROOT:
        *mapGroup = MAP_GROUP(MAP_LITTLEROOT_TOWN);
        *mapNum = MAP_NUM(MAP_LITTLEROOT_TOWN);
        return TRUE;
    case ORIGIN_PALLET:
        *mapGroup = MAP_GROUP(MAP_PALLET_TOWN_HNS);
        *mapNum = MAP_NUM(MAP_PALLET_TOWN_HNS);
        return TRUE;
    }
    return FALSE;
}

static const u8 sHomeProfessorName_Oak[] = _("PROF. OAK");
static const u8 sHomeProfessorName_Elm[] = _("PROF. ELM");
static const u8 sHomeProfessorName_Birch[] = _("PROF. BIRCH");

const u8 *WayfarerGetHomeProfessorName(void)
{
    switch (WayfarerGetStartingOriginId())
    {
    case ORIGIN_LITTLEROOT:
        return sHomeProfessorName_Birch;
    case ORIGIN_PALLET:
        return sHomeProfessorName_Oak;
    }
    return sHomeProfessorName_Elm;
}

// Special: the home professor's phone entry. One HnS flag holds it for every origin; Hoenn's
// scripts call this rather than setflag, which would write the Hoenn bank's copy.
void WayfarerRegisterHomeProfessor(void)
{
    FlagSet(FLAG_ENABLE_PROF_BIRCH_MATCH_CALL);
}

// Special: whether the player has beaten their own region's first Gym (Falkner, Brock or Roxanne).
// The Pokemon Center whiteout line stops suggesting Potions after it.
u16 WayfarerHasDefeatedOriginFirstGym(void)
{
    switch (WayfarerGetStartingOriginId())
    {
    case ORIGIN_NEW_BARK:
        return FlagGet(FLAG_DEFEATED_VIOLET_GYM);
    case ORIGIN_LITTLEROOT:
        return FlagGet(WAYFARER_HOENN_RUSTBORO_GYM_FLAG);
    case ORIGIN_PALLET:
        return FlagGet(FLAG_DEFEATED_PEWTER_GYM);
    }
    return FALSE;
}
u16 WayfarerHasSharedPokedex(void) { return FlagGet(FLAG_SYS_POKEDEX_GET); }
void WayfarerGrantSharedPokedex(void) { FlagSet(FLAG_SYS_POKEDEX_GET); }
u8 WayfarerGetInitialRecoveryDestination(void)
{
    const struct WayfarerOriginProfile *profile = WayfarerGetOriginProfile(WayfarerGetStartingOriginId());
    return profile == NULL ? HEAL_LOCATION_NONE : profile->initialRecovery();
}
bool8 WayfarerReplaceRecoveryDestination(u8 healLocationId)
{
    if (GetHealLocation(healLocationId) == NULL)
        return FALSE;
    SetLastHealLocationWarp(healLocationId);
    gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation = healLocationId;
    return TRUE;
}
bool8 WayfarerEnsureRecoveryDestination(void)
{
    u8 fallback;
    if (GetHealLocationIndexByWarpData(&gSaveBlock1Ptr->lastHealLocation) != HEAL_LOCATION_NONE)
        return TRUE;
    fallback = gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation;
    if (GetHealLocation(fallback) == NULL)
        fallback = WayfarerGetInitialRecoveryDestination();
    if (GetHealLocation(fallback) == NULL)
        return FALSE;
    SetLastHealLocationWarp(fallback);
    return TRUE;
}
#if TESTING
bool8 Test_WayfarerRegisterOriginProfile(const struct WayfarerOriginProfile *profile)
{
    if (profile == NULL)
    {
        sTestProfile = NULL;
        return TRUE;
    }
    if (profile->id <= ORIGIN_PALLET || !IsProfileValid(profile))
        return FALSE;
    sTestProfile = profile;
    return TRUE;
}
#endif
#endif
