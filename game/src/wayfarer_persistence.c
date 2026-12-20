#include "global.h"
#include "league_circuit.h"
#include "league_events.h"
#include "config/league_circuit.h"
#include "event_data.h"
#include "heal_location.h"
#include "notable_friendship.h"
#include "notable_haunts.h"
#include "notable_trade.h"
#include "map_layout.h"
#include "overworld.h"
#include "regions.h"
#include "script.h"
#include "trainer_tower.h"
#include "wayfarer_persistence.h"
#include "wayfarer_sevii_state.h"
#include "wayfarer_origin.h"
#include "wayfarer_ferry.h"
#include "wayfarer_kanto_opening.h"
#include "wayfarer_appearance.h"
#include "wayfarer_sevii_story.h"
#include "trainer_rating.h"
#include "constants/heal_locations.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/items.h"
#if IS_WAYFARER
#include "data/map_group_count.h"
#include "data/wayfarer_map_sources.h"
#endif

#define HOENN_LEAGUE_GAME_CLEAR (1 << 0)
#define HOENN_LEAGUE_CHAMPION   (1 << 1)

#if IS_WAYFARER
extern const u8 WayfarerHoennEntry_EventScript_InitializeBaseline[];
extern const u8 WayfarerHoennVisitor_EventScript_InitializeArrival[];

static bool8 IsWayfarerCoreRegion(enum Region region)
{
    return region == REGION_JOHTO || region == REGION_KANTO || region == REGION_HOENN;
}

static bool8 IsWayfarerStoredRegion(enum Region region)
{
    return IsWayfarerCoreRegion(region);
}
#endif

#if !IS_WAYFARER
static bool8 IsStandaloneProductRegion(enum Region region)
{
#if IS_HNS
    return region == REGION_JOHTO || region == REGION_KANTO;
#elif IS_FRLG
    return region == REGION_KANTO;
#else
    return region == REGION_HOENN;
#endif
}
#endif

#if IS_WAYFARER
static bool8 IsWayfarerMapHoennSource(s16 mapGroup, s16 mapNum)
{
    u16 sourceIndex;

    if (mapGroup < 0 || mapGroup >= MAP_GROUPS_COUNT
     || mapNum < 0 || mapNum >= MAP_GROUP_COUNT[mapGroup])
        return FALSE;

    sourceIndex = sWayfarerMapSourceOffsets[mapGroup] + mapNum;
    return (sWayfarerHoennMapSourceBits[sourceIndex / 8] >> (sourceIndex & 7)) & 1;
}

static enum Region GetWayfarerExplicitMapRegion(s16 mapGroup, s16 mapNum)
{
    u16 sourceIndex;

    if (mapGroup < 0 || mapGroup >= MAP_GROUPS_COUNT
     || mapNum < 0 || mapNum >= MAP_GROUP_COUNT[mapGroup])
        return REGION_NONE;

    sourceIndex = sWayfarerMapSourceOffsets[mapGroup] + mapNum;
    return (sWayfarerMapRegionNibbles[sourceIndex / 2] >> ((sourceIndex & 1) * 4)) & 0xF;
}

static enum Region GetHnsMapRegionOrFallback(s16 mapGroup, s16 mapNum, enum Region fallback)
{
    const struct MapHeader *mapHeader;
    enum Region explicitRegion;
    enum Region sectionRegion;

    if (fallback != REGION_KANTO)
        fallback = REGION_JOHTO;

    if (mapGroup < 0 || mapGroup >= MAP_GROUPS_COUNT
     || mapNum < 0 || mapNum >= MAP_GROUP_COUNT[mapGroup])
        return fallback;

    if (IsWayfarerMapHoennSource(mapGroup, mapNum))
        return REGION_HOENN;

    explicitRegion = GetWayfarerExplicitMapRegion(mapGroup, mapNum);
    if (explicitRegion > REGION_NONE && explicitRegion < REGIONS_COUNT)
        return explicitRegion;

    mapHeader = Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum);
    if (mapHeader == NULL)
        return fallback;

    sectionRegion = GetRegionForSectionId(mapHeader->regionMapSectionId);
    if (sectionRegion == REGION_JOHTO || sectionRegion == REGION_KANTO)
        return sectionRegion;

    // HNS has special areas whose visual map sections originated in Emerald,
    // including its Battle Frontier. Preserve the last HNS core region for
    // those maps, but never infer Hoenn from their presentation metadata.
    return fallback;
}

static enum Region GetRegionFromSavedMap(void)
{
    enum Region region = GetHnsMapRegionOrFallback(gSaveBlock1Ptr->location.mapGroup,
                                                   gSaveBlock1Ptr->location.mapNum,
                                                   REGION_JOHTO);

    return IsWayfarerStoredRegion(region) ? region : REGION_JOHTO;
}

static enum Region GetSavedHnsRegionContext(void)
{
    return gSaveBlock3Ptr->wayfarerHoenn.hnsRegionContext == REGION_KANTO
        ? REGION_KANTO
        : REGION_JOHTO;
}

static void SetHoennLeagueFlag(u8 mask, bool8 value)
{
    if (value)
        gSaveBlock3Ptr->wayfarerHoenn.leagueFlags |= mask;
    else
        gSaveBlock3Ptr->wayfarerHoenn.leagueFlags &= ~mask;
}
#endif

void WayfarerInitPersistentState(void)
{
#if IS_WAYFARER
    ConsumeLeagueRunLoadRecovery();
#if WAYFARER_LEAGUE_EVENTS
    ResetLeagueCircuitTransientState();
    InitLeagueEventState();
#endif
    memset(&gSaveBlock3Ptr->wayfarerHoenn, 0, sizeof(gSaveBlock3Ptr->wayfarerHoenn));
    gSaveBlock3Ptr->wayfarerHoenn.magic = WAYFARER_HOENN_STATE_MAGIC;
    gSaveBlock3Ptr->wayfarerHoenn.playerAppearanceId = APPEARANCE_GOLD;
    gSaveBlock2Ptr->playerGender = MALE;
    gSaveBlock3Ptr->wayfarerHoenn.currentRegion = REGION_JOHTO;
    gSaveBlock3Ptr->wayfarerHoenn.hnsRegionContext = REGION_JOHTO;
    gSaveBlock3Ptr->wayfarerHoenn.visitedRegions = 0;
    VarSet(VAR_HOENN_STARTER_CHOICE, HOENN_STARTER_CHOICE_NONE);
    FlagSet(HOENN_FLAG_ID(WAYFARER_HOENN_HIDE_ROUTE_103_RIVAL_FLAG));
    WayfarerSeviiInitPersistentState();
    WayfarerKanto_InitializeOpening();
    memset(&gSaveBlock3Ptr->wayfarerCoast, 0, sizeof(gSaveBlock3Ptr->wayfarerCoast));
    gSaveBlock3Ptr->wayfarerCoast.magic = WAYFARER_COAST_STATE_MAGIC;
    gSaveBlock3Ptr->wayfarerTowerTrainerDefeats = 0;
    NotableFriendship_Reset();
    NotableHaunts_Reset();
    NotableTrade_ResetRecords();
    FlagSet(FLAG_WAYFARER_SS_ANNE_HIDE_BLUE);
#endif
}

void WayfarerSeviiInitPersistentState(void)
{
#if IS_WAYFARER
    WayfarerTrainerTowerResetTransientState();
    memset(&gSaveBlock3Ptr->wayfarerSevii, 0, sizeof(gSaveBlock3Ptr->wayfarerSevii));
    gSaveBlock3Ptr->wayfarerSevii.magic = WAYFARER_SEVII_STATE_MAGIC;
    VarSet(VAR_WAYFARER_SEVII_HERACROSS_SIZE_RECORD, WAYFARER_SEVII_HERACROSS_DEFAULT_SIZE_RECORD);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_RETURNED_LOSTELLE);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_RETURNED_SELPHY);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_DOTTED_HOLE_SCIENTIST);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_LOCAL_ROCKETS);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_COMBATANTS);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_GIDEON);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_RUBY_GUARDS);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_RIVALS);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_THREE_ISLAND_BIKERS);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_ADMIN_1);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_GRUNT_47);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_GRUNT_48);
    FlagSet(FLAG_WAYFARER_SEVII_HIDE_WAREHOUSE_ADMIN_2);
#endif
}

#if IS_WAYFARER
static bool8 IsWayfarerSeviiTowerPrize(u16 item)
{
    return item == ITEM_NONE
        || item == ITEM_UP_GRADE
        || item == ITEM_DRAGON_SCALE
        || item == ITEM_METAL_COAT
        || item == ITEM_KINGS_ROCK;
}
#endif

bool8 WayfarerSeviiPersistentStateIsValid(void)
{
#if IS_WAYFARER
    const struct WayfarerSeviiTrainerTowerRecords *records = &gSaveBlock3Ptr->wayfarerSevii.trainerTower;
    u32 i;

    if (gSaveBlock3Ptr->wayfarerSevii.magic != WAYFARER_SEVII_STATE_MAGIC
     || records->reserved != 0
     || records->completedMask & ~((1 << NUM_TOWER_CHALLENGE_TYPES) - 1)
     || !IsWayfarerSeviiTowerPrize(records->pendingPrize))
        return FALSE;

    for (i = 0; i < NUM_TOWER_CHALLENGE_TYPES; i++)
    {
        bool8 completed = (records->completedMask >> i) & 1;
        if ((completed && (records->bestTime[i] == 0 || records->bestTime[i] > TRAINER_TOWER_MAX_TIME))
         || (!completed && records->bestTime[i] != 0))
            return FALSE;
    }
    return TRUE;
#else
    return TRUE;
#endif
}

struct WayfarerSeviiTrainerTowerRecords *WayfarerSevii_GetTrainerTowerRecords(void)
{
#if IS_WAYFARER
    return &gSaveBlock3Ptr->wayfarerSevii.trainerTower;
#else
    return NULL;
#endif
}

bool32 WayfarerSeviiTrainerDefeatGet(u16 slot)
{
#if IS_WAYFARER
    if (slot >= WAYFARER_SEVII_TRAINER_COUNT)
        return FALSE;
    return (gSaveBlock3Ptr->wayfarerSevii.trainerFlags[slot / 8] >> (slot & 7)) & 1;
#else
    return FALSE;
#endif
}

void WayfarerSeviiTrainerDefeatSet(u16 slot)
{
#if IS_WAYFARER
    if (slot >= WAYFARER_SEVII_TRAINER_COUNT)
        return;
    gSaveBlock3Ptr->wayfarerSevii.trainerFlags[slot / 8] |= 1 << (slot & 7);
#endif
}

void WayfarerSeviiTrainerDefeatClear(u16 slot)
{
#if IS_WAYFARER
    if (slot >= WAYFARER_SEVII_TRAINER_COUNT)
        return;
    gSaveBlock3Ptr->wayfarerSevii.trainerFlags[slot / 8] &= ~(1 << (slot & 7));
#endif
}

u8 WayfarerSeviiRematchStageGet(u8 family)
{
#if IS_WAYFARER
    if (family >= WAYFARER_SEVII_REMATCH_FAMILY_COUNT)
        return 0;
    return (gSaveBlock3Ptr->wayfarerSevii.rematchStages[family / 4] >> ((family & 3) * 2)) & 3;
#else
    return 0;
#endif
}

void WayfarerSeviiRematchStageSet(u8 family, u8 stage)
{
#if IS_WAYFARER
    u8 shift;
    u8 mask;

    if (family >= WAYFARER_SEVII_REMATCH_FAMILY_COUNT)
        return;
    shift = (family & 3) * 2;
    mask = 3 << shift;
    gSaveBlock3Ptr->wayfarerSevii.rematchStages[family / 4]
        = (gSaveBlock3Ptr->wayfarerSevii.rematchStages[family / 4] & ~mask) | ((stage & 3) << shift);
#endif
}

bool8 WayfarerSeviiRematchPendingGet(u8 family)
{
#if IS_WAYFARER
    if (family >= WAYFARER_SEVII_REMATCH_FAMILY_COUNT)
        return FALSE;
    return (gSaveBlock3Ptr->wayfarerSevii.rematchPending[family / 8] >> (family & 7)) & 1;
#else
    return FALSE;
#endif
}

void WayfarerSeviiRematchPendingSet(u8 family, bool8 pending)
{
#if IS_WAYFARER
    if (family >= WAYFARER_SEVII_REMATCH_FAMILY_COUNT)
        return;
    if (pending)
        gSaveBlock3Ptr->wayfarerSevii.rematchPending[family / 8] |= 1 << (family & 7);
    else
        gSaveBlock3Ptr->wayfarerSevii.rematchPending[family / 8] &= ~(1 << (family & 7));
#endif
}

void WayfarerSeviiRematchClearAllPending(void)
{
#if IS_WAYFARER
    memset(gSaveBlock3Ptr->wayfarerSevii.rematchPending, 0, sizeof(gSaveBlock3Ptr->wayfarerSevii.rematchPending));
#endif
}

#if IS_WAYFARER
static bool8 IsPalletOpeningStateValid(void)
{
    const struct WayfarerPalletOpeningState *state = &gSaveBlock3Ptr->wayfarerPalletOpening;
    // Mom's equipment handoff is independent of the opening's phases: any phase may hold it.
    const u16 receipts = state->receipts & ~PALLET_RECEIPT_HOME_EQUIPMENT;
    u16 expected = 0;

    if (WayfarerGetStartingOriginId() != ORIGIN_PALLET)
        return state->phase == PALLET_OPENING_HOME
            && state->starterSlot == KANTO_STARTER_SLOT_NONE && state->receipts == 0;
    if (state->phase > PALLET_OPENING_COMPLETE || state->starterSlot > KANTO_STARTER_SLOT_NONE)
        return FALSE;
    if (state->phase < PALLET_OPENING_LAB_STARTER_CHOICE)
        return state->starterSlot == KANTO_STARTER_SLOT_NONE && receipts == 0;
    if (state->phase == PALLET_OPENING_LAB_STARTER_CHOICE)
        return receipts == 0;
    if (state->starterSlot == KANTO_STARTER_SLOT_NONE)
        return FALSE;
    expected |= PALLET_RECEIPT_STARTER;
    if (state->phase >= PALLET_OPENING_FIRST_BLUE_BATTLE_RESOLVED)
        expected |= PALLET_RECEIPT_FIRST_BATTLE;
    if (state->phase >= PALLET_OPENING_PARCEL_RECEIVED)
        expected |= PALLET_RECEIPT_PARCEL_RECEIVED;
    if (state->phase >= PALLET_OPENING_PARCEL_ACCEPTED)
    {
        expected |= PALLET_RECEIPT_PARCEL_ACCEPTED;
        if (receipts & PALLET_RECEIPT_BLUE_ARRIVED)
            expected |= PALLET_RECEIPT_BLUE_ARRIVED;
    }
    if (state->phase >= PALLET_OPENING_POKEDEX_HANDOFF_COMPLETE)
        expected |= PALLET_RECEIPT_BLUE_ARRIVED | PALLET_RECEIPT_POKEDEX;
    if (state->phase >= PALLET_OPENING_POKE_BALLS_RECEIVED)
    {
        expected |= PALLET_RECEIPT_POKE_BALLS;
        if (receipts & PALLET_RECEIPT_PRESENTATION_DONE)
            expected |= PALLET_RECEIPT_PRESENTATION_DONE;
    }
    if (state->phase == PALLET_OPENING_COMPLETE)
        expected |= PALLET_RECEIPT_PRESENTATION_DONE | PALLET_RECEIPT_COMPLETE;
    return receipts == expected;
}
#endif

bool8 WayfarerPersistentStateIsValid(void)
{
#if IS_WAYFARER
    return WayfarerGetPlayerAppearanceId() != APPEARANCE_NONE
        && gSaveBlock3Ptr->wayfarerHoenn.magic == WAYFARER_HOENN_STATE_MAGIC
        && WayfarerSeviiPersistentStateIsValid()
        && gSaveBlock3Ptr->wayfarerCoast.magic == WAYFARER_COAST_STATE_MAGIC
        && WayfarerGetOriginProfile(WayfarerGetStartingOriginId()) != NULL
        && IsPalletOpeningStateValid()
        && NotableFriendship_IsValid()
        && GetHealLocation(gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation) != NULL
        && gSaveBlock3Ptr->wayfarerHoenn.initialized <= TRUE
        && (!WayfarerUsesNativeHoennOpening() || gSaveBlock3Ptr->wayfarerHoenn.initialized == TRUE);
#else
    return TRUE;
#endif
}

void WayfarerValidatePersistentState(void)
{
#if IS_WAYFARER
    enum Region savedMapRegion = GetRegionFromSavedMap();
    enum Region explicitMapRegion = GetWayfarerExplicitMapRegion(gSaveBlock1Ptr->location.mapGroup,
                                                                 gSaveBlock1Ptr->location.mapNum);

    if (!WayfarerPersistentStateIsValid())
        return;

    // Explicit map provenance is authoritative on load. HNS auxiliary maps
    // retain their saved Kanto/Johto context.
    if (IsWayfarerStoredRegion(explicitMapRegion)
     || !IsWayfarerStoredRegion(gSaveBlock3Ptr->wayfarerHoenn.currentRegion))
        gSaveBlock3Ptr->wayfarerHoenn.currentRegion = savedMapRegion;
    else if (explicitMapRegion != REGION_NONE)
        gSaveBlock3Ptr->wayfarerHoenn.currentRegion = GetSavedHnsRegionContext();

    if (gSaveBlock3Ptr->wayfarerHoenn.hnsRegionContext != REGION_KANTO
     && gSaveBlock3Ptr->wayfarerHoenn.hnsRegionContext != REGION_JOHTO)
    {
        if (savedMapRegion == REGION_KANTO || savedMapRegion == REGION_JOHTO)
            gSaveBlock3Ptr->wayfarerHoenn.hnsRegionContext = savedMapRegion;
        else if (gSaveBlock3Ptr->wayfarerHoenn.currentRegion == REGION_KANTO)
            gSaveBlock3Ptr->wayfarerHoenn.hnsRegionContext = REGION_KANTO;
        else
            gSaveBlock3Ptr->wayfarerHoenn.hnsRegionContext = REGION_JOHTO;
    }

    gSaveBlock3Ptr->wayfarerHoenn.visitedRegions &=
        (1 << REGION_JOHTO) | (1 << REGION_KANTO) | (1 << REGION_HOENN);
    gSaveBlock3Ptr->wayfarerHoenn.visitedRegions |=
        1 << gSaveBlock3Ptr->wayfarerHoenn.currentRegion;
    LeagueRunValidateSavedLocation();
#endif
}

bool8 WayfarerHoennStateIsInitialized(void)
{
#if IS_WAYFARER
    return gSaveBlock3Ptr->wayfarerHoenn.initialized == TRUE;
#else
    return TRUE;
#endif
}

void WayfarerSetHoennStateInitialized(bool8 initialized)
{
#if IS_WAYFARER
    gSaveBlock3Ptr->wayfarerHoenn.initialized = initialized ? TRUE : FALSE;
#endif
}

enum Region WayfarerGetSavedCurrentRegion(void)
{
#if IS_WAYFARER
    enum Region region = gSaveBlock3Ptr->wayfarerHoenn.currentRegion;
    return IsWayfarerStoredRegion(region) ? region : REGION_JOHTO;
#else
    return GetCurrentRegion();
#endif
}

void WayfarerSetSavedCurrentRegion(enum Region region)
{
#if IS_WAYFARER
    if (!IsWayfarerStoredRegion(region))
        return;
    gSaveBlock3Ptr->wayfarerHoenn.currentRegion = region;
    if (region == REGION_KANTO || region == REGION_JOHTO)
        gSaveBlock3Ptr->wayfarerHoenn.hnsRegionContext = region;
    gSaveBlock3Ptr->wayfarerHoenn.visitedRegions |= 1 << region;
    SetRegionVisitedState(region, TRUE);
#endif
}

#if IS_WAYFARER
enum Region WayfarerGetRegionForMap(s16 mapGroup, s16 mapNum)
{
    if (IsWayfarerMastersCircuitMap(mapGroup, mapNum))
        return REGION_KANTO;
    return GetHnsMapRegionOrFallback(mapGroup, mapNum, GetSavedHnsRegionContext());
}

enum Region WayfarerGetCurrentMapRegion(void)
{
    return WayfarerGetRegionForMap(gSaveBlock1Ptr->location.mapGroup,
                                  gSaveBlock1Ptr->location.mapNum);
}

void WayfarerUpdateHnsRegionContextForMap(s16 mapGroup, s16 mapNum)
{
    enum Region explicitRegion;

    if (mapGroup < 0 || mapGroup >= MAP_GROUPS_COUNT
     || mapNum < 0 || mapNum >= MAP_GROUP_COUNT[mapGroup])
        return;

    // Aboard a ferry the ship maps keep their own fixed regions (Aqua Johto, Anne Kanto, Tidal Hoenn-source):
    // loading one neither changes the saved current region nor marks one visited. Going ashore sets the
    // region through the port's normal map load (.product/specs/ss-ferries.md#region-and-saves).
    if (Ferry_IsAboard() && Ferry_IsShipMap(mapGroup, mapNum))
        return;

    if (IsWayfarerMastersCircuitMap(mapGroup, mapNum))
    {
        WayfarerSetSavedCurrentRegion(REGION_KANTO);
        return;
    }

    if (IsWayfarerMapHoennSource(mapGroup, mapNum))
    {
        WayfarerSetSavedCurrentRegion(REGION_HOENN);
        return;
    }

    explicitRegion = GetWayfarerExplicitMapRegion(mapGroup, mapNum);
    if (explicitRegion == REGION_JOHTO || explicitRegion == REGION_KANTO)
        WayfarerSetSavedCurrentRegion(explicitRegion);
}

bool8 WayfarerIsMapHoennSource(s16 mapGroup, s16 mapNum)
{
    return IsWayfarerMapHoennSource(mapGroup, mapNum);
}

u16 WayfarerDecorationFlag(u8 index)
{
    return (WayfarerIsCurrentMapHoennSource() ? WAYFARER_HOENN_DECORATION_1_FLAG : FLAG_DECORATION_1) + index;
}

bool8 WayfarerIsCurrentMapHoennSource(void)
{
    return IsWayfarerMapHoennSource(gSaveBlock1Ptr->location.mapGroup,
                                   gSaveBlock1Ptr->location.mapNum);
}

enum WayfarerDiveMapContext WayfarerGetDiveMapContext(s16 mapGroup, s16 mapNum)
{
    if (mapGroup < 0 || mapGroup >= MAP_GROUPS_COUNT
     || mapNum < 0 || mapNum >= MAP_GROUP_COUNT[mapGroup])
        return WAYFARER_DIVE_MAP_UNKNOWN;

    if (IsWayfarerMapHoennSource(mapGroup, mapNum))
        return WAYFARER_DIVE_MAP_HOENN;

    return WAYFARER_DIVE_MAP_HNS;
}

bool8 WayfarerIsDiveAuthorizedForMap(s16 mapGroup, s16 mapNum)
{
    switch (WayfarerGetDiveMapContext(mapGroup, mapNum))
    {
    case WAYFARER_DIVE_MAP_HNS:
        return FlagGet(FLAG_BADGE07_GET);
    case WAYFARER_DIVE_MAP_HOENN:
        return FlagGet(WAYFARER_HOENN_DIVE_AUTHORIZATION_FLAG);
    default:
        return FALSE;
    }
}

bool8 WayfarerIsDiveAuthorizedForCurrentMap(void)
{
    return WayfarerIsDiveAuthorizedForMap(gSaveBlock1Ptr->location.mapGroup,
                                          gSaveBlock1Ptr->location.mapNum);
}

u16 WayfarerGetCurrentRegionForScript(void)
{
    return WayfarerGetCurrentMapRegion();
}

u16 WayfarerShouldWhiteOutToLavaridge(void)
{
    return WayfarerGetCurrentMapRegion() == REGION_HOENN
        && FlagGet(HOENN_FLAG_ID(WAYFARER_HOENN_WHITEOUT_TO_LAVARIDGE_FLAG));
}

// A tile on a Hoenn-source map the player can stand on. Boarding the Tidal only needs this much of its
// entry tile; going ashore also checks the tile's elevation, coordinate events and heal location.
static bool8 IsWayfarerHoennTileStandable(s16 mapGroup, s16 mapNum, s16 x, s16 y, u16 *metatile)
{
    const struct MapHeader *mapHeader;
    const struct MapLayout *mapLayout;
    enum MapLayoutLoadError layoutError;

    if (!IsWayfarerMapHoennSource(mapGroup, mapNum))
        return FALSE;

    mapHeader = Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum);
    if (mapHeader == NULL || mapHeader->mapLayout == NULL || mapHeader->events == NULL)
        return FALSE;

    mapLayout = mapHeader->mapLayout;
    if (x < 0 || y < 0 || x >= mapLayout->width || y >= mapLayout->height)
        return FALSE;

    layoutError = MapLayoutReadTile(mapLayout, x, y, metatile);
    if (layoutError != MAP_LAYOUT_LOAD_OK)
    {
        AbortMapLayoutLoad(layoutError, mapGroup, mapNum, mapHeader->mapLayoutId);
        return FALSE;
    }
    return UNPACK_COLLISION(*metatile) == 0;
}

static bool8 IsWayfarerHoennEntryDestinationValid(s16 mapGroup, s16 mapNum, s16 x, s16 y,
                                                  u8 healLocationId)
{
    const struct MapEvents *events;
    const struct HealLocation *healLocation;
    u32 i;
    u16 metatile;

    if (!IsWayfarerHoennTileStandable(mapGroup, mapNum, x, y, &metatile)
     || UNPACK_ELEVATION(metatile) != ELEVATION_DEFAULT)
        return FALSE;

    events = Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->events;
    for (i = 0; i < events->coordEventCount; i++)
    {
        if (events->coordEvents[i].x == x && events->coordEvents[i].y == y)
            return FALSE;
    }

    healLocation = GetHealLocation(healLocationId);
    if (healLocation == NULL
     || WayfarerGetRegionForMap(healLocation->mapGroup, healLocation->mapNum) != REGION_HOENN)
        return FALSE;

    return TRUE;
}

// Hoenn's one-time baseline: Emerald's pre-campaign object visibility, the starter choice and the marker.
// It sets neither the saved region nor the respawn, so it can run when the player merely boards a ship
// whose maps are Hoenn-source.
static void InitializeWayfarerHoennBaseline(void)
{
    if (WayfarerHoennStateIsInitialized())
        return;

    // This script is assembled inside the fixed Hoenn source boundary.
    // It establishes only Emerald's pre-campaign object visibility and
    // deliberately does not initialize the shared HNS berry state.
    RunScriptImmediately(WayfarerHoennEntry_EventScript_InitializeBaseline);
    RunScriptImmediately(WayfarerHoennVisitor_EventScript_InitializeArrival);
    VarSet(VAR_HOENN_STARTER_CHOICE, HOENN_STARTER_CHOICE_NONE);
    FlagClear(FLAG_HOENN_STARTER_RECEIVED);

    // The marker is the commit point. No operation that can fail may be
    // added after this write.
    WayfarerSetHoennStateInitialized(TRUE);
}

// Initializing Hoenn's state, before the first warp onto any Hoenn-source map (boarding the Tidal, or going
// ashore at Slateport or Lilycove). A refusal changes nothing.
bool8 WayfarerInitializeHoennState(s16 mapGroup, s16 mapNum, s16 x, s16 y)
{
    u16 metatile;

    if (!IsWayfarerHoennTileStandable(mapGroup, mapNum, x, y, &metatile))
        return FALSE;
    InitializeWayfarerHoennBaseline();
    return TRUE;
}

// Arriving in Hoenn: validates the tile and heal location, initializes the state if this is the first time,
// then sets the saved region to Hoenn and the respawn. A refusal changes nothing.
bool8 WayfarerPrepareHoennEntry(s16 mapGroup, s16 mapNum, s16 x, s16 y, u8 healLocationId)
{
    if (!IsWayfarerHoennEntryDestinationValid(mapGroup, mapNum, x, y, healLocationId))
        return FALSE;

    InitializeWayfarerHoennBaseline();
    SetRegionVisitedState(REGION_HOENN, TRUE);
    WayfarerSetSavedCurrentRegion(REGION_HOENN);
    SetLastHealLocationWarp(healLocationId);
    return TRUE;
}
#endif

static u16 GetFieldMoveFlagForCurrentSource(u16 flagId)
{
#if IS_WAYFARER
    if (WayfarerIsCurrentMapHoennSource())
    {
        if (flagId == FLAG_SYS_USE_FLASH)
            return HOENN_FLAG_ID(WAYFARER_HOENN_USE_FLASH_FLAG);
        if (flagId == FLAG_SYS_USE_STRENGTH)
            return HOENN_FLAG_ID(WAYFARER_HOENN_USE_STRENGTH_FLAG);
    }
#endif
    return flagId;
}

bool8 WayfarerFieldMoveFlagGet(u16 flagId)
{
    return FlagGet(GetFieldMoveFlagForCurrentSource(flagId));
}

void WayfarerFieldMoveFlagSet(u16 flagId)
{
    FlagSet(GetFieldMoveFlagForCurrentSource(flagId));
}

void WayfarerFieldMoveFlagClear(u16 flagId)
{
    FlagClear(flagId);
#if IS_WAYFARER
    if (flagId == FLAG_SYS_USE_FLASH)
        FlagClear(HOENN_FLAG_ID(WAYFARER_HOENN_USE_FLASH_FLAG));
    else if (flagId == FLAG_SYS_USE_STRENGTH)
        FlagClear(HOENN_FLAG_ID(WAYFARER_HOENN_USE_STRENGTH_FLAG));
#endif
}

bool8 GetBadgeStateForRegion(enum Region region, u8 badgeIndex)
{
    if (badgeIndex >= WAYFARER_HOENN_BADGE_COUNT)
        return FALSE;

#if IS_WAYFARER
    if (region == REGION_HOENN)
        return (gSaveBlock3Ptr->wayfarerHoenn.badges >> badgeIndex) & 1;
#endif

#if IS_HNS
    if (region == REGION_JOHTO)
        return FlagGet(FLAG_BADGE01_GET + badgeIndex);
    if (region == REGION_KANTO)
        return FlagGet(FLAG_BADGE09_GET + badgeIndex);
#elif IS_FRLG
    if (region == REGION_KANTO)
        return FlagGet(FLAG_BADGE01_GET + badgeIndex);
#else
    if (region == REGION_HOENN)
        return FlagGet(FLAG_BADGE01_GET + badgeIndex);
#endif
    return FALSE;
}

void SetBadgeStateForRegion(enum Region region, u8 badgeIndex, bool8 value)
{
    u16 flagId;

    if (badgeIndex >= WAYFARER_HOENN_BADGE_COUNT)
        return;

#if IS_WAYFARER
    if (region == REGION_HOENN)
    {
        if (value)
            gSaveBlock3Ptr->wayfarerHoenn.badges |= 1 << badgeIndex;
        else
            gSaveBlock3Ptr->wayfarerHoenn.badges &= ~(1 << badgeIndex);
        return;
    }
#endif

#if IS_HNS
    if (region == REGION_JOHTO)
        flagId = FLAG_BADGE01_GET + badgeIndex;
    else if (region == REGION_KANTO)
        flagId = FLAG_BADGE09_GET + badgeIndex;
    else
        return;
#elif IS_FRLG
    if (region != REGION_KANTO)
        return;
    flagId = FLAG_BADGE01_GET + badgeIndex;
#else
    if (region != REGION_HOENN)
        return;
    flagId = FLAG_BADGE01_GET + badgeIndex;
#endif

    if (value)
        FlagSet(flagId);
    else
        FlagClear(flagId);
}

#if IS_WAYFARER
u16 WayfarerCoast_IsArticunoEligible(void)
{
    return !FlagGet(FLAG_WAYFARER_FOUGHT_ARTICUNO)
        && !FlagGet(FLAG_REST_ARTICUNO)
        && GetTrainerRating() >= WAYFARER_BIRD_CAPTURE_TR;
}

u16 WayfarerPowerPlant_IsZapdosEligible(void)
{
    return !FlagGet(FLAG_WAYFARER_POWER_PLANT_ZAPDOS_RESOLVED)
        && !FlagGet(FLAG_REST_ZAPDOS)
        && GetTrainerRating() >= WAYFARER_BIRD_CAPTURE_TR;
}

// Johto's Mt. Silver Moltres waits for the same threshold as its Mt. Ember twin and the other birds. Its
// object uses FLAG_HIDE_MOLTRES during rest and after capture, so the threshold is its only gate.
u16 WayfarerMtSilver_IsMoltresEligible(void)
{
    return GetTrainerRating() >= WAYFARER_BIRD_CAPTURE_TR;
}

// Mewtwo keeps HnS's Cerulean Cave guard, who leaves after a Kanto League clear, and adds the legendary
// threshold on top, as the Kanto independent story beats PRD decides.
u16 WayfarerCeruleanCave_IsMewtwoEligible(void)
{
    return GetTrainerRating() >= WAYFARER_LEGENDARY_TR;
}

// Rayquaza at Sky Pillar and the Weather Institute's abnormal-weather reports, which alone open
// Terra and Marine Cave: the crisis resolved, plus the legendary threshold. No Hall of Fame counts.
u16 WayfarerHoenn_IsLateLegendaryReady(void)
{
    return VarGet(WAYFARER_HOENN_SKY_PILLAR_STATE_VAR) >= 2
        && GetTrainerRating() >= WAYFARER_LEGENDARY_TR;
}

// Team Aqua may name Mt. Pyre only while it leads somewhere: Team Magma's move on the summit
// follows Mt. Chimney, and once the orbs are taken the plan is over.
u16 WayfarerHoenn_IsMtPyreLead(void)
{
    return FlagGet(WAYFARER_HOENN_MT_CHIMNEY_DONE_FLAG)
        && !FlagGet(WAYFARER_HOENN_MT_PYRE_ORB_FLAG);
}

void WayfarerGrantKantoBadge15(void)
{
    if (GetBadgeStateForRegion(REGION_KANTO, 6))
        return;

    SetBadgeStateForRegion(REGION_KANTO, 6, TRUE);
    VarSet(VAR_NUM_BADGES, VarGet(VAR_NUM_BADGES) + 1);
    GetTrainerRating();
}
#endif

u8 GetBadgeCountForRegion(enum Region region)
{
    u8 count = 0;
    u8 i;

    for (i = 0; i < WAYFARER_HOENN_BADGE_COUNT; i++)
    {
        if (GetBadgeStateForRegion(region, i))
            count++;
    }
    return count;
}

#if IS_WAYFARER
u16 WayfarerGetKantoBadgeCountForScript(void)
{
    return GetBadgeCountForRegion(REGION_KANTO);
}

u16 WayfarerGetHoennBadgeCountForScript(void)
{
    return GetBadgeCountForRegion(REGION_HOENN);
}

// The Blend Master waits for the champion of the region he is in, so Hoenn's
// Lilycove Blend Master does not depend on the Johto League.
u16 WayfarerIsCurrentRegionChampionForScript(void)
{
    return GetChampionStateForRegion(GetCurrentRegion());
}
#endif

bool8 GetChampionStateForRegion(enum Region region)
{
#if IS_WAYFARER
    if (region == REGION_HOENN)
        return (gSaveBlock3Ptr->wayfarerHoenn.leagueFlags & HOENN_LEAGUE_CHAMPION) != 0;
#endif

#if IS_HNS
    if (region == REGION_JOHTO)
        return FlagGet(FLAG_IS_CHAMPION);
    if (region == REGION_KANTO)
        return FlagGet(FLAG_IS_KANTO_CHAMPION);
#elif IS_FRLG
    if (region == REGION_KANTO)
        return FlagGet(FLAG_IS_CHAMPION);
#else
    if (region == REGION_HOENN)
        return FlagGet(FLAG_IS_CHAMPION);
#endif
    return FALSE;
}

void SetChampionStateForRegion(enum Region region, bool8 value)
{
    u16 flagId;

#if IS_WAYFARER
    if (region == REGION_HOENN)
    {
        SetHoennLeagueFlag(HOENN_LEAGUE_CHAMPION, value);
        return;
    }
#endif

#if IS_HNS
    if (region == REGION_JOHTO)
        flagId = FLAG_IS_CHAMPION;
    else if (region == REGION_KANTO)
        flagId = FLAG_IS_KANTO_CHAMPION;
    else
        return;
#elif IS_FRLG
    if (region != REGION_KANTO)
        return;
    flagId = FLAG_IS_CHAMPION;
#else
    if (region != REGION_HOENN)
        return;
    flagId = FLAG_IS_CHAMPION;
#endif

    if (value)
        FlagSet(flagId);
    else
        FlagClear(flagId);
}

bool8 GetGameClearStateForRegion(enum Region region)
{
#if IS_WAYFARER
    if (region == REGION_HOENN)
        return (gSaveBlock3Ptr->wayfarerHoenn.leagueFlags & HOENN_LEAGUE_GAME_CLEAR) != 0;
    if (region == REGION_JOHTO)
        return FlagGet(FLAG_IS_CHAMPION);
    if (region == REGION_KANTO)
        return FlagGet(FLAG_IS_KANTO_CHAMPION);
    return FALSE;
#else
    if (IsStandaloneProductRegion(region))
        return FlagGet(FLAG_SYS_GAME_CLEAR);
    return FALSE;
#endif
}

bool8 IsHoennGameClear(void)
{
#if IS_WAYFARER
    return GetGameClearStateForRegion(REGION_HOENN);
#else
    return FlagGet(FLAG_SYS_GAME_CLEAR);
#endif
}

// Any League's clear. The engine's FLAG_SYS_GAME_CLEAR follows Johto and Kanto (and stays a floor for any path
// that sets it directly), but misses HOENN's own clear, which lives in HOENN's league state.
bool8 HasAnyRegionGameClear(void)
{
#if IS_WAYFARER
    return FlagGet(FLAG_SYS_GAME_CLEAR)
        || GetGameClearStateForRegion(REGION_KANTO)
        || GetGameClearStateForRegion(REGION_JOHTO)
        || GetGameClearStateForRegion(REGION_HOENN);
#else
    return FlagGet(FLAG_SYS_GAME_CLEAR);
#endif
}

// The PC's menu (ScriptMenu_CreatePCMultichoice) lists HALL OF FAME on this, so pc.inc must branch on it
// too: its own FLAG_SYS_GAME_CLEAR resolves to HOENN's clear on HOENN maps and the engine's elsewhere.
u16 HasAnyRegionGameClearForScript(void)
{
    return HasAnyRegionGameClear();
}

void SetGameClearStateForRegion(enum Region region, bool8 value)
{
#if IS_WAYFARER
    if (region == REGION_HOENN)
    {
        SetHoennLeagueFlag(HOENN_LEAGUE_GAME_CLEAR, value);
        SetChampionStateForRegion(region, value);
        return;
    }
    if (region == REGION_JOHTO)
    {
        SetChampionStateForRegion(region, value);
        if (value)
            FlagSet(FLAG_SYS_GAME_CLEAR);
        return;
    }
    if (region == REGION_KANTO)
    {
        SetChampionStateForRegion(region, value);
        if (value)
            FlagSet(FLAG_SYS_GAME_CLEAR);
        return;
    }
#else
    if (IsStandaloneProductRegion(region))
    {
        if (value)
            FlagSet(FLAG_SYS_GAME_CLEAR);
        else
            FlagClear(FLAG_SYS_GAME_CLEAR);
    }
#endif
}

bool8 GetRegionVisitedState(enum Region region)
{
#if IS_WAYFARER
    if (region == REGION_JOHTO)
        return (gSaveBlock3Ptr->wayfarerHoenn.visitedRegions >> REGION_JOHTO) & 1;
    if (region == REGION_KANTO)
        return FlagGet(FLAG_VISITED_KANTO);
    if (region == REGION_HOENN)
        return (gSaveBlock3Ptr->wayfarerHoenn.visitedRegions >> REGION_HOENN) & 1;
    return FALSE;
#elif IS_HNS
    if (region == REGION_JOHTO)
        return TRUE;
    if (region == REGION_KANTO)
        return FlagGet(FLAG_VISITED_KANTO);
    return FALSE;
#elif IS_FRLG
    return region == REGION_KANTO;
#else
    return region == REGION_HOENN;
#endif
}

void SetRegionVisitedState(enum Region region, bool8 value)
{
#if IS_WAYFARER
    if (region == REGION_KANTO)
    {
        if (value)
            FlagSet(FLAG_VISITED_KANTO);
        else
            FlagClear(FLAG_VISITED_KANTO);
    }
    else if (region == REGION_HOENN || region == REGION_JOHTO)
    {
        if (value)
            gSaveBlock3Ptr->wayfarerHoenn.visitedRegions |= 1 << region;
        else
            gSaveBlock3Ptr->wayfarerHoenn.visitedRegions &= ~(1 << region);
    }
#elif IS_HNS
    if (region == REGION_KANTO)
    {
        if (value)
            FlagSet(FLAG_VISITED_KANTO);
        else
            FlagClear(FLAG_VISITED_KANTO);
    }
#endif
}

bool8 GetLocationVisitedStateForRegion(enum Region region, u16 flagId)
{
#if IS_WAYFARER
    if (IS_HOENN_FLAG_ID(flagId) && region != REGION_HOENN)
        return FALSE;
    if (region == REGION_HOENN)
    {
        u16 sourceId;
        if (!IS_HOENN_FLAG_ID(flagId))
            return FALSE;
        sourceId = HOENN_FLAG_SOURCE_ID(flagId);
        if (sourceId < WAYFARER_HOENN_VISITED_FLAG_START
         || sourceId >= WAYFARER_HOENN_VISITED_FLAG_START + WAYFARER_HOENN_VISITED_COUNT)
            return FALSE;
        return FlagGet(flagId);
    }
#endif
    return flagId != 0 && FlagGet(flagId);
}

void SetLocationVisitedStateForRegion(enum Region region, u16 flagId, bool8 value)
{
#if IS_WAYFARER
    if (IS_HOENN_FLAG_ID(flagId) && region != REGION_HOENN)
        return;
    if (region == REGION_HOENN)
    {
        u16 sourceId;
        if (!IS_HOENN_FLAG_ID(flagId))
            return;
        sourceId = HOENN_FLAG_SOURCE_ID(flagId);
        if (sourceId < WAYFARER_HOENN_VISITED_FLAG_START
         || sourceId >= WAYFARER_HOENN_VISITED_FLAG_START + WAYFARER_HOENN_VISITED_COUNT)
            return;
        if (value)
            SetRegionVisitedState(region, TRUE);
    }
#endif

    if (flagId == 0)
        return;
    if (value)
        FlagSet(flagId);
    else
        FlagClear(flagId);
}

bool8 WayfarerHoennTrainerFlagGet(u16 mappedTrainerId)
{
#if IS_WAYFARER
    u16 sourceTrainerId;
    if (mappedTrainerId <= WAYFARER_HOENN_TRAINER_OFFSET
     || mappedTrainerId >= WAYFARER_HOENN_TRAINER_OFFSET + WAYFARER_HOENN_TRAINERS_COUNT)
        return FALSE;
    sourceTrainerId = mappedTrainerId - WAYFARER_HOENN_TRAINER_OFFSET;
    return (gSaveBlock3Ptr->wayfarerHoenn.trainerFlags[sourceTrainerId / 8] >> (sourceTrainerId & 7)) & 1;
#else
    (void)mappedTrainerId;
    return FALSE;
#endif
}

void WayfarerHoennTrainerFlagSet(u16 mappedTrainerId)
{
#if IS_WAYFARER
    u16 sourceTrainerId;
    if (mappedTrainerId <= WAYFARER_HOENN_TRAINER_OFFSET
     || mappedTrainerId >= WAYFARER_HOENN_TRAINER_OFFSET + WAYFARER_HOENN_TRAINERS_COUNT)
        return;
    sourceTrainerId = mappedTrainerId - WAYFARER_HOENN_TRAINER_OFFSET;
    gSaveBlock3Ptr->wayfarerHoenn.trainerFlags[sourceTrainerId / 8] |= 1 << (sourceTrainerId & 7);
#else
    (void)mappedTrainerId;
#endif
}

void WayfarerHoennTrainerFlagClear(u16 mappedTrainerId)
{
#if IS_WAYFARER
    u16 sourceTrainerId;
    if (mappedTrainerId <= WAYFARER_HOENN_TRAINER_OFFSET
     || mappedTrainerId >= WAYFARER_HOENN_TRAINER_OFFSET + WAYFARER_HOENN_TRAINERS_COUNT)
        return;
    sourceTrainerId = mappedTrainerId - WAYFARER_HOENN_TRAINER_OFFSET;
    gSaveBlock3Ptr->wayfarerHoenn.trainerFlags[sourceTrainerId / 8] &= ~(1 << (sourceTrainerId & 7));
#else
    (void)mappedTrainerId;
#endif
}

bool8 WayfarerHasTrendySayings(void)
{
#if IS_WAYFARER
    return FlagGet(WAYFARER_HOENN_SYS_FLAG(0x6));
#else
    return FlagGet(FLAG_UNLOCKED_TRENDY_SAYINGS);
#endif
}

bool8 WayfarerTvHasStarted(void)
{
#if IS_WAYFARER
    return FlagGet(WAYFARER_HOENN_SYS_FLAG(0x32));
#else
    return FlagGet(FLAG_SYS_TV_START);
#endif
}

bool8 WayfarerHasFrontierPass(void)
{
#if IS_WAYFARER
    return FlagGet(WAYFARER_HOENN_SYS_FLAG(0x72)) || FlagGet(FLAG_SYS_FRONTIER_PASS);
#else
    return FlagGet(FLAG_SYS_FRONTIER_PASS);
#endif
}

bool8 WayfarerPcHasCreatorName(void)
{
#if IS_WAYFARER
    // One network, one name (POKéMON STORAGE) in every region: meeting BILL or LANETTE never renames it.
    return FALSE;
#else
    return FlagGet(FLAG_SYS_PC_LANETTE);
#endif
}

// The TVs of every region share Hoenn's watch flag.
#if IS_WAYFARER
#define TV_WATCH_FLAG WAYFARER_HOENN_SYS_FLAG(0x31)
#else
#define TV_WATCH_FLAG FLAG_SYS_TV_WATCH
#endif

bool8 WayfarerTvWatched(void)
{
    return FlagGet(TV_WATCH_FLAG);
}

void WayfarerTvWatchSet(bool8 set)
{
    if (set)
        FlagSet(TV_WATCH_FLAG);
    else
        FlagClear(TV_WATCH_FLAG);
}
