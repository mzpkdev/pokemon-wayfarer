// TV world news: the legendary stirrings table (Wayfarer only).
// Spec: .product/specs/tv-world-news.md#legendary-stirrings.

#include "global.h"
#include "wayfarer_tv_world_legendaries.h"

#if IS_WAYFARER
#include "event_data.h"
#include "item.h"
#include "wayfarer_persistence.h"
#include "wayfarer_sevii_ferry.h"
#include "wayfarer_sevii_story.h"
#include "wayfarer_swarms.h"
#include "constants/items.h"
#include "constants/map_groups.h"
#include "constants/wayfarer_persistence.h"

// Only live Wayfarer encounters: retired map copies (the FRLG caves, Navel Rock, the _HNS event islands) also
// start legendary battles and are left out. Hoenn-source flags and vars go through the Hoenn bank.

// ---------- Kanto ----------

static bool8 IsMewtwoAvailable(void)      { return WayfarerCeruleanCave_IsMewtwoEligible(); }
static bool8 IsMewtwoSettled(void)        { return FlagGet(FLAG_HIDE_MEWTWO); }
static bool8 IsArticunoAvailable(void)    { return WayfarerCoast_IsArticunoEligible(); }
static bool8 IsArticunoSettled(void)      { return FlagGet(FLAG_WAYFARER_FOUGHT_ARTICUNO); }
static bool8 IsZapdosAvailable(void)      { return WayfarerPowerPlant_IsZapdosEligible(); }
static bool8 IsZapdosSettled(void)        { return FlagGet(FLAG_WAYFARER_POWER_PLANT_ZAPDOS_RESOLVED); }
// 6: the Route 25 entrance trigger; 7: waiting there. Hidden from 8, once met.
static bool8 IsSuicuneAvailable(void)     { return VarGet(VAR_SUICUNE_ENCOUNTERS) >= 6 && !FlagGet(FLAG_HIDE_ROUTE25_SUICUNE); }
// Out at night (FLAG_NIGHT_POKEMON clear), or summoned and still there.
static bool8 IsJirachiAvailable(void)
{
    return !FlagGet(FLAG_NIGHT_POKEMON) || (FlagGet(FLAG_SUMMONED_MTMOON_JIRACHI) && !FlagGet(FLAG_HIDE_MTMOON_JIRACHI));
}
static bool8 IsJirachiSettled(void)       { return FlagGet(FLAG_CAUGHT_JIRACHI); }
static bool8 IsDeoxysAvailable(void)      { return WayfarerCanSailToBirthIsland(); }
static bool8 IsDeoxysSettled(void)        { return FlagGet(FLAG_BATTLED_DEOXYS) || FlagGet(FLAG_DEFEATED_DEOXYS); }

// ---------- Sevii ----------

static bool8 IsSeviiMoltresAvailable(void) { return WayfarerSevii_IsMoltresEligible(); }
static bool8 IsSeviiMoltresSettled(void)   { return FlagGet(FLAG_WAYFARER_SEVII_MOLTRES_RESOLVED); }

// ---------- Johto ----------

// 2: the ceremony, 3: a retry, 4: after the story.
static bool8 IsLugiaAvailable(void)       { return VarGet(VAR_COMPLETED_LUGIA) >= 2; }
static bool8 IsLugiaSettled(void)         { return FlagGet(FLAG_CAUGHT_LUGIA); }
static bool8 IsHoOhAvailable(void)        { return VarGet(VAR_COMPLETED_HO_OH) >= 2; }
static bool8 IsHoOhSettled(void)          { return FlagGet(FLAG_CAUGHT_HO_OH); }
// The shrine with the GS Ball, or the second Celebi from state 10.
static bool8 IsCelebiAvailable(void)
{
    u16 state = VarGet(VAR_AZALEA_TOWN_STATE);

    return (state == 9 && CheckBagHasItem(ITEM_GS_BALL, 1)) || state >= 10;
}
static bool8 IsCelebiSettled(void)        { return FlagGet(FLAG_CAUGHT_CELEBI); }
static bool8 IsSilverMoltresAvailable(void) { return WayfarerMtSilver_IsMoltresEligible(); }
static bool8 IsSilverMoltresSettled(void) { return FlagGet(FLAG_HIDE_MOLTRES); }
static bool8 IsEmbeddedRayquazaSettled(void) { return FlagGet(FLAG_HIDE_RAYQUAZA); }

// ---------- Hoenn ----------

static bool8 IsRegirockAvailable(void)    { return FlagGet(WAYFARER_HOENN_REGIROCK_DONE_FLAG) && CheckBagHasItem(ITEM_GO_GOGGLES, 1); }
static bool8 IsRegirockSettled(void)      { return FlagGet(HOENN_FLAG_ID(0x1BB)); }
static bool8 IsRegiceAvailable(void)      { return FlagGet(WAYFARER_HOENN_REGICE_DONE_FLAG); }
static bool8 IsRegiceSettled(void)        { return FlagGet(HOENN_FLAG_ID(0x1BC)); }
static bool8 IsRegisteelAvailable(void)   { return FlagGet(WAYFARER_HOENN_REGISTEEL_DONE_FLAG); }
static bool8 IsRegisteelSettled(void)     { return FlagGet(HOENN_FLAG_ID(0x1BD)); }
static bool8 IsGroudonSettled(void)       { return FlagGet(HOENN_FLAG_ID(0x1BF)); }
static bool8 IsKyogreSettled(void)        { return FlagGet(HOENN_FLAG_ID(0x1BE)); }
static bool8 IsSkyRayquazaAvailable(void) { return WayfarerHoenn_IsLateLegendaryReady() && CheckBagHasItem(ITEM_MACH_BIKE, 1); }
static bool8 IsSkyRayquazaSettled(void)   { return FlagGet(HOENN_FLAG_ID(0x1C0)); }
static bool8 IsLatiAvailable(void)        { return CheckBagHasItem(ITEM_EON_TICKET, 1); }
static bool8 IsLatiSettled(void)          { return FlagGet(HOENN_FLAG_ID(0x1C9)) || FlagGet(HOENN_FLAG_ID(0x1C8)); }
static bool8 IsMewAvailable(void)         { return CheckBagHasItem(ITEM_OLD_SEA_MAP, 1); }
static bool8 IsMewSettled(void)           { return FlagGet(HOENN_FLAG_ID(0x1CA)) || FlagGet(HOENN_FLAG_ID(0x1C7)); }

// The abnormal weather's spot (VAR_ABNORMAL_WEATHER_LOCATION): 1-8 Groudon's, 9-16 Kyogre's, two per route.
static bool8 IsWeatherAt(u8 first)
{
    u16 location;

    if (!WayfarerHoenn_IsLateLegendaryReady())
        return FALSE;
    location = VarGet(HOENN_VAR_ID(VAR_ABNORMAL_WEATHER_LOCATION));
    return location == first || location == first + 1;
}
static bool8 IsWeatherRoute114(void) { return IsWeatherAt(1); }
static bool8 IsWeatherRoute115(void) { return IsWeatherAt(3); }
static bool8 IsWeatherRoute116(void) { return IsWeatherAt(5); }
static bool8 IsWeatherRoute118(void) { return IsWeatherAt(7); }
static bool8 IsWeatherRoute105(void) { return IsWeatherAt(9); }
static bool8 IsWeatherRoute125(void) { return IsWeatherAt(11); }
static bool8 IsWeatherRoute127(void) { return IsWeatherAt(13); }
static bool8 IsWeatherRoute129(void) { return IsWeatherAt(15); }

// ---------- Sinjoh ----------

static bool8 IsArceusAvailable(void)      { return VarGet(VAR_SINJOH_STORYLINE) >= 11 && !FlagGet(FLAG_HIDE_SINJOHRUINS_ARCEUSROOM_ARCEUS); }
static bool8 IsSinjohRegirockAvailable(void)  { return VarGet(VAR_PLATECOUNTER) >= 3 && !FlagGet(FLAG_HIDE_SINJOHRUINS_REGIROCK); }
static bool8 IsSinjohRegiceAvailable(void)    { return VarGet(VAR_PLATECOUNTER) >= 6 && !FlagGet(FLAG_HIDE_SINJOHRUINS_REGICE); }
static bool8 IsSinjohRegisteelAvailable(void) { return VarGet(VAR_PLATECOUNTER) >= 9 && !FlagGet(FLAG_HIDE_SINJOHRUINS_REGISTEEL); }
static bool8 IsRegielekiAvailable(void)   { return VarGet(VAR_PLATECOUNTER) >= 12 && !FlagGet(FLAG_HIDE_SINJOHRUINS_REGIELEKI); }
static bool8 IsRegidragoAvailable(void)   { return VarGet(VAR_PLATECOUNTER) >= 15 && !FlagGet(FLAG_HIDE_SINJOHRUINS_REGIDRAGO); }
static bool8 IsRegigigasAvailable(void)   { return VarGet(VAR_REGIS_SCANNED) >= 5 && !FlagGet(FLAG_HIDE_SINJOHRUINS_REGIGIGAS); }

// ---------- Alola ----------

// After Samson Oak, a Tapu waits at its shrine until it is hidden for good; a flyover brings it back. Its battled
// flag is also set by a drive-off, so it is no settled check.
static bool8 IsTapuKokoAvailable(void) { return FlagGet(FLAG_DEFEATED_SAMSON_OAK) && (!FlagGet(FLAG_HIDE_TAPU_KOKO) || FlagGet(FLAG_FLYOVER_TAPU_KOKO)); }
static bool8 IsTapuLeleAvailable(void) { return FlagGet(FLAG_DEFEATED_SAMSON_OAK) && (!FlagGet(FLAG_HIDE_TAPU_LELE) || FlagGet(FLAG_FLYOVER_TAPU_LELE)); }
static bool8 IsTapuBuluAvailable(void) { return FlagGet(FLAG_DEFEATED_SAMSON_OAK) && (!FlagGet(FLAG_HIDE_TAPU_BULU) || FlagGet(FLAG_FLYOVER_TAPU_BULU)); }
static bool8 IsTapuFiniAvailable(void) { return FlagGet(FLAG_DEFEATED_SAMSON_OAK) && (!FlagGet(FLAG_HIDE_TAPU_FINI) || FlagGet(FLAG_FLYOVER_TAPU_FINI)); }

static bool8 Always(void) { return TRUE; }

#define PLACE(map) MAP_GROUP(map), MAP_NUM(map)
#define WAY(moves, gate) { moves, gate }

const struct TvLegendaryStirring gTvLegendaryStirrings[] =
{
    // Kanto. Deoxys is Kanto's: its Seagallop trip leaves from Vermilion, and its map is in no region.
    { WILD_SWARM_REGION_KANTO, PLACE(MAP_CERULEAN_CAVE_B2F_HNS), WAY(WAY_SURF | WAY_ROCK_SMASH, TV_GATE_CERULEAN_CAVE), FLAG_REST_MEWTWO, IsMewtwoAvailable, IsMewtwoSettled },
    { WILD_SWARM_REGION_KANTO, PLACE(MAP_SEAFOAM_ISLANDS_B4F), WAY(WAY_SURF | WAY_STRENGTH, TV_GATE_NONE), FLAG_REST_ARTICUNO, IsArticunoAvailable, IsArticunoSettled },
    { WILD_SWARM_REGION_KANTO, PLACE(MAP_POWER_PLANT), WAY(WAY_SURF, TV_GATE_NONE), FLAG_REST_ZAPDOS, IsZapdosAvailable, IsZapdosSettled },
    { WILD_SWARM_REGION_KANTO, PLACE(MAP_ROUTE25_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_SUICUNE, IsSuicuneAvailable, NULL },
    { WILD_SWARM_REGION_KANTO, PLACE(MAP_MT_MOON_OUTSIDE_HNS), WAY(WAY_SURF, TV_GATE_NONE), FLAG_REST_JIRACHI, IsJirachiAvailable, IsJirachiSettled },
    { WILD_SWARM_REGION_KANTO, PLACE(MAP_BIRTH_ISLAND_EXTERIOR_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_DEOXYS_HNS, IsDeoxysAvailable, IsDeoxysSettled },
    // Sevii
    { WILD_SWARM_REGION_SEVII, PLACE(MAP_MT_EMBER_SUMMIT), WAY(WAY_SURF | WAY_STRENGTH, TV_GATE_NONE), FLAG_REST_MOLTRES, IsSeviiMoltresAvailable, IsSeviiMoltresSettled },
    // Johto
    { WILD_SWARM_REGION_JOHTO, PLACE(MAP_WHIRL_ISLANDS_LUGIA_CHAMBER_HNS), WAY(WAY_SURF | WAY_WHIRLPOOL, TV_GATE_NONE), FLAG_REST_LUGIA, IsLugiaAvailable, IsLugiaSettled },
    { WILD_SWARM_REGION_JOHTO, PLACE(MAP_TIN_TOWER_ROOF_DAY_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_HOOH, IsHoOhAvailable, IsHoOhSettled },
    { WILD_SWARM_REGION_JOHTO, PLACE(MAP_ILEX_FOREST_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_CELEBI, IsCelebiAvailable, IsCelebiSettled },
    { WILD_SWARM_REGION_JOHTO, PLACE(MAP_MT_SILVER_1F_MOLTRES_ROOM_HNS), WAY(WAY_SURF | WAY_WATERFALL, TV_GATE_NONE), FLAG_REST_MOLTRES_HNS, IsSilverMoltresAvailable, IsSilverMoltresSettled },
    { WILD_SWARM_REGION_JOHTO, PLACE(MAP_EMBEDDED_TOWER_HNS), WAY(WAY_SURF, TV_GATE_NONE), FLAG_REST_RAYQUAZA_HNS, Always, IsEmbeddedRayquazaSettled },
    // Hoenn. Groudon and Kyogre have one entry per weather route, each reporting that route.
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_DESERT_RUINS), WAY(0, TV_GATE_NONE), FLAG_REST_REGIROCK_HOENN, IsRegirockAvailable, IsRegirockSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_ISLAND_CAVE), WAY(WAY_SURF, TV_GATE_NONE), FLAG_REST_REGICE_HOENN, IsRegiceAvailable, IsRegiceSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_ANCIENT_TOMB), WAY(WAY_SURF, TV_GATE_NONE), FLAG_REST_REGISTEEL_HOENN, IsRegisteelAvailable, IsRegisteelSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_ROUTE114), WAY(WAY_SURF | WAY_WATERFALL, TV_GATE_NONE), FLAG_REST_GROUDON_HOENN, IsWeatherRoute114, IsGroudonSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_ROUTE115), WAY(WAY_SURF, TV_GATE_NONE), FLAG_REST_GROUDON_HOENN, IsWeatherRoute115, IsGroudonSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_ROUTE116), WAY(0, TV_GATE_NONE), FLAG_REST_GROUDON_HOENN, IsWeatherRoute116, IsGroudonSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_ROUTE118), WAY(WAY_SURF, TV_GATE_NONE), FLAG_REST_GROUDON_HOENN, IsWeatherRoute118, IsGroudonSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_ROUTE105), WAY(WAY_SURF | WAY_DIVE, TV_GATE_NONE), FLAG_REST_KYOGRE_HOENN, IsWeatherRoute105, IsKyogreSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_ROUTE125), WAY(WAY_SURF | WAY_DIVE, TV_GATE_NONE), FLAG_REST_KYOGRE_HOENN, IsWeatherRoute125, IsKyogreSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_ROUTE127), WAY(WAY_SURF | WAY_DIVE, TV_GATE_NONE), FLAG_REST_KYOGRE_HOENN, IsWeatherRoute127, IsKyogreSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_ROUTE129), WAY(WAY_SURF | WAY_DIVE, TV_GATE_NONE), FLAG_REST_KYOGRE_HOENN, IsWeatherRoute129, IsKyogreSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_SKY_PILLAR_TOP), WAY(WAY_SURF, TV_GATE_NONE), FLAG_REST_RAYQUAZA_HOENN, IsSkyRayquazaAvailable, IsSkyRayquazaSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_SOUTHERN_ISLAND_INTERIOR), WAY(0, TV_GATE_NONE), FLAG_REST_LATI_HOENN, IsLatiAvailable, IsLatiSettled },
    { WILD_SWARM_REGION_HOENN, PLACE(MAP_FARAWAY_ISLAND_INTERIOR), WAY(0, TV_GATE_NONE), FLAG_REST_MEW_HOENN, IsMewAvailable, IsMewSettled },
    // Sinjoh
    { WILD_SWARM_REGION_SINJOH, PLACE(MAP_SINJOH_RUINS_ARCEUS_ROOM_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_ARCEUS, IsArceusAvailable, NULL },
    { WILD_SWARM_REGION_SINJOH, PLACE(MAP_SINJOH_RUINS_REGIROCK_ROOM_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_REGIROCK_HNS, IsSinjohRegirockAvailable, NULL },
    { WILD_SWARM_REGION_SINJOH, PLACE(MAP_SINJOH_RUINS_REGICE_ROOM_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_REGICE_HNS, IsSinjohRegiceAvailable, NULL },
    { WILD_SWARM_REGION_SINJOH, PLACE(MAP_SINJOH_RUINS_REGISTEEL_ROOM_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_REGISTEEL_HNS, IsSinjohRegisteelAvailable, NULL },
    { WILD_SWARM_REGION_SINJOH, PLACE(MAP_SINJOH_RUINS_REGIELEKI_ROOM_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_REGIELEKI, IsRegielekiAvailable, NULL },
    { WILD_SWARM_REGION_SINJOH, PLACE(MAP_SINJOH_RUINS_REGIDRACO_ROOM_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_REGIDRAGO, IsRegidragoAvailable, NULL },
    { WILD_SWARM_REGION_SINJOH, PLACE(MAP_SINJOH_RUINS_REGIGIGAS_ROOM_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_REGIGIGAS, IsRegigigasAvailable, NULL },
    // Alola
    { WILD_SWARM_REGION_ALOLA, PLACE(MAP_MELEMELE_ISLE_HNS), WAY(0, TV_GATE_NONE), FLAG_REST_TAPU_KOKO, IsTapuKokoAvailable, NULL },
    { WILD_SWARM_REGION_ALOLA, PLACE(MAP_AKALA_ISLE_HNS), WAY(WAY_SURF, TV_GATE_NONE), FLAG_REST_TAPU_LELE, IsTapuLeleAvailable, NULL },
    { WILD_SWARM_REGION_ALOLA, PLACE(MAP_ULA_ULA_FOREST_HNS), WAY(WAY_SURF, TV_GATE_NONE), FLAG_REST_TAPU_BULU, IsTapuBuluAvailable, NULL },
    { WILD_SWARM_REGION_ALOLA, PLACE(MAP_PONI_ISLE_HNS), WAY(WAY_SURF, TV_GATE_NONE), FLAG_REST_TAPU_FINI, IsTapuFiniAvailable, NULL },
};

const u8 gTvLegendaryStirringCount = ARRAY_COUNT(gTvLegendaryStirrings);
#endif // IS_WAYFARER
