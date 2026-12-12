// Generated from game/tools/notable_haunts/catalog.json. Do not edit by hand.
// {STR_VAR_3} is the trainer's ace, set by the talk code before the line prints.

static const u8 sHauntName_Route1[] = _("ROUTE 1");
static const u16 sHauntMaps_Route1[] = {MAP_ROUTE1_HNS};
static const u8 sHauntDone_Route1[] = _("Thanks. Training out here is hard on my\nteam.");

static const u8 sHauntName_ViridianCity[] = _("VIRIDIAN CITY");
static const u16 sHauntMaps_ViridianCity[] = {MAP_VIRIDIAN_CITY_HNS};

static const u8 sHauntName_ViridianForest[] = _("VIRIDIAN FOREST");
static const u16 sHauntMaps_ViridianForest[] = {MAP_VIRIDIAN_FOREST_HNS};

static const u8 sHauntName_PewterMuseum[] = _("PEWTER MUSEUM");
static const u16 sHauntMaps_PewterMuseum[] = {MAP_PEWTER_CITY_MUSEUM_1F_HNS};

static const u8 sHauntName_MtMoonOutside[] = _("MT. MOON OUTSIDE");
static const u16 sHauntMaps_MtMoonOutside[] = {MAP_MT_MOON_OUTSIDE_HNS};
static const u8 sHauntDone_MtMoonOutside[] = _("That's it. I must have dropped it taking\nin the view.");
static const u8 sHauntHint0_MtMoonOutside[] = _("by the white rock");
static const u8 sHauntHint1_MtMoonOutside[] = _("by the boulders");
static const struct NotableHauntLostSpot sHauntLostSpots_MtMoonOutside[] =
{
    {{MAP_MT_MOON_OUTSIDE_HNS, 12, 5}, sHauntHint0_MtMoonOutside},
    {{MAP_MT_MOON_OUTSIDE_HNS, 13, 24}, sHauntHint1_MtMoonOutside},
};

static const u8 sHauntName_CeruleanCape[] = _("CERULEAN CAPE");
static const u16 sHauntMaps_CeruleanCape[] = {MAP_ROUTE25_HNS};
static const u8 sHauntDone_CeruleanCape[] = _("That's the one. Good eyes.");
static const u8 sHauntHint0_CeruleanCape[] = _("near the fence");
static const u8 sHauntHint1_CeruleanCape[] = _("by the rocks");
static const u8 sHauntHint2_CeruleanCape[] = _("by the pond");
static const struct NotableHauntLostSpot sHauntLostSpots_CeruleanCape[] =
{
    {{MAP_ROUTE25_HNS, 97, 18}, sHauntHint0_CeruleanCape},
    {{MAP_ROUTE25_HNS, 102, 22}, sHauntHint1_CeruleanCape},
    {{MAP_ROUTE25_HNS, 84, 22}, sHauntHint2_CeruleanCape},
};

static const u8 sHauntName_RockTunnel[] = _("ROCK TUNNEL");
static const u16 sHauntMaps_RockTunnel[] = {MAP_ROCK_TUNNEL_B1F_HNS, MAP_ROCK_TUNNEL_1F_HNS};
static const u8 sHauntDone_RockTunnel[] = _("The exit! That's the LAVENDER side. We\nmade it through.");
static const u8 sHauntProposal_RockTunnel[] = _("Walk it with me, out to the LAVENDER\nside?");
static const struct NotableHauntExit sHauntExit_RockTunnel = {{MAP_ROCK_TUNNEL_B1F_HNS, 18, 37}, HAUNT_EDGE_NONE};
static const struct NotableHauntExit sHauntWrongExits_RockTunnel[] =
{
    {{MAP_ROCK_TUNNEL_B1F_HNS, 17, 2}, HAUNT_EDGE_NONE},
};

static const u8 sHauntName_PowerPlant[] = _("POWER PLANT");
static const u16 sHauntMaps_PowerPlant[] = {MAP_ROUTE10_POWER_PLANT_ENTRANCE_HNS, MAP_POWER_PLANT};

static const u8 sHauntName_LavenderSoulHouse[] = _("LAVENDER SOUL HOUSE");
static const u16 sHauntMaps_LavenderSoulHouse[] = {MAP_LAVENDER_TOWN_SOUL_HOUSE_HNS};

static const u8 sHauntName_VermilionHarbour[] = _("VERMILION HARBOUR");
static const u16 sHauntMaps_VermilionHarbour[] = {MAP_VERMILION_CITY_PORT_OUTSIDE_HNS, MAP_VERMILION_CITY_PORT_INSIDE_HNS};
static const u8 sHauntDone_VermilionHarbour[] = _("Here we are! Thanks for the company. Go\non, have a look around.");
static const u8 sHauntProposal_VermilionHarbour[] = _("I'm catching the next boat out. Come\nalong?");
static const struct NotableHauntExit sHauntWrongExits_VermilionHarbour[] =
{
    {{MAP_VERMILION_CITY_PORT_OUTSIDE_HNS, 0, 0}, HAUNT_EDGE_NORTH},
};

static const u8 sHauntName_CeladonGameCorner[] = _("CELADON GAME CORNER");
static const u16 sHauntMaps_CeladonGameCorner[] = {MAP_CELADON_CITY_GAME_CORNER_HNS};
static const u8 sHauntDone_CeladonGameCorner[] = _("Jackpot! You cleaned out the house.");
static const u8 sHauntLoss_CeladonGameCorner[] = _("The house wins this time. Come back for\na rematch.");
static const u8 sHauntProposal_CeladonGameCorner[] = _("One POKéMON each, winner takes the pot.\nYour best against {STR_VAR_3}?");

static const u8 sHauntName_CeladonRooftop[] = _("CELADON ROOFTOP");
static const u16 sHauntMaps_CeladonRooftop[] = {MAP_CELADON_CITY_DEPARTMENT_STORE_ROOF_DAY_HNS, MAP_CELADON_CITY_DEPARTMENT_STORE_ROOF_NIGHT_HNS};
static const u8 sHauntDone_CeladonRooftop[] = _("Ahh, that hits the spot up here. Thanks!");

static const u8 sHauntName_FightingDojo[] = _("FIGHTING DOJO");
static const u16 sHauntMaps_FightingDojo[] = {MAP_SAFFRON_CITY_FIGHTING_DOJO_HNS};

static const u8 sHauntName_DojoBackRoom[] = _("DOJO BACK ROOM");
static const u16 sHauntMaps_DojoBackRoom[] = {MAP_SAFFRON_CITY_FIGHTING_DOJO_VIP_HNS};

static const u8 sHauntName_DiglettsCave[] = _("DIGLETT'S CAVE");
static const u16 sHauntMaps_DiglettsCave[] = {MAP_DIGLETTS_CAVE_ENTRANCE_NORTH_HNS, MAP_DIGLETTS_CAVE_TUNNEL_HNS, MAP_DIGLETTS_CAVE_ENTRANCE_SOUTH_HNS};
static const u8 sHauntDone_DiglettsCave[] = _("That's the VERMILION side. We made it\nthrough.");
static const u8 sHauntProposal_DiglettsCave[] = _("Walk it with me, out to the VERMILION\nside?");
static const struct NotableHauntExit sHauntExit_DiglettsCave = {{MAP_DIGLETTS_CAVE_ENTRANCE_SOUTH_HNS, 3, 5}, HAUNT_EDGE_NONE};
static const struct NotableHauntExit sHauntWrongExits_DiglettsCave[] =
{
    {{MAP_DIGLETTS_CAVE_ENTRANCE_NORTH_HNS, 3, 5}, HAUNT_EDGE_NONE},
};

static const u8 sHauntName_SafariZone[] = _("SAFARI ZONE");
static const u16 sHauntMaps_SafariZone[] = {MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE_HNS, MAP_FUCHSIA_CITY_SAFARI_ZONE_BEACH_HNS, MAP_FUCHSIA_CITY_SAFARI_ZONE_BRUSH_HNS, MAP_FUCHSIA_CITY_SAFARI_ZONE_CAVE_HNS, MAP_FUCHSIA_CITY_SAFARI_ZONE_MOUNTAIN_HNS};

static const u8 sHauntName_SeafoamIslands[] = _("SEAFOAM ISLANDS");
static const u16 sHauntMaps_SeafoamIslands[] = {MAP_SEAFOAM_ISLANDS_1F};

static const u8 sHauntName_CinnabarShore[] = _("CINNABAR SHORE");
static const u16 sHauntMaps_CinnabarShore[] = {MAP_CINNABAR_ISLAND};

static const u8 sHauntName_VictoryRoad[] = _("VICTORY ROAD");
static const u16 sHauntMaps_VictoryRoad[] = {MAP_VICTORY_ROAD_KANTO_1F_HNS, MAP_VICTORY_ROAD_KANTO_B1F_HNS, MAP_VICTORY_ROAD_KANTO_B2F_HNS};
static const u8 sHauntDone_VictoryRoad[] = _("There's the PLATEAU. We made it\nthrough.");
static const u8 sHauntProposal_VictoryRoad[] = _("Walk it with me, out to the PLATEAU\nside?");
static const struct NotableHauntExit sHauntExit_VictoryRoad = {{MAP_VICTORY_ROAD_KANTO_1F_HNS, 28, 2}, HAUNT_EDGE_NONE};
static const struct NotableHauntExit sHauntWrongExits_VictoryRoad[] =
{
    {{MAP_VICTORY_ROAD_KANTO_B2F_HNS, 30, 47}, HAUNT_EDGE_NONE},
};

static const u8 sHauntName_CeruleanCave[] = _("CERULEAN CAVE");
static const u16 sHauntMaps_CeruleanCave[] = {MAP_CERULEAN_CAVE_1F_HNS, MAP_CERULEAN_CAVE_B1F_HNS, MAP_CERULEAN_CAVE_B2F_HNS};

static const u8 sHauntName_IndigoPlateau[] = _("INDIGO PLATEAU");
static const u16 sHauntMaps_IndigoPlateau[] = {MAP_INDIGO_PLATEAU_POKEMON_CENTER_HNS};

static const u8 sHauntName_LeaguePlaza[] = _("LEAGUE PLAZA");
static const u16 sHauntMaps_LeaguePlaza[] = {MAP_ROUTE23_HNS};

static const u8 sHauntName_CherrygroveCity[] = _("CHERRYGROVE CITY");
static const u16 sHauntMaps_CherrygroveCity[] = {MAP_CHERRYGROVE_CITY_HNS};

static const u8 sHauntName_TrainerSchool[] = _("TRAINER SCHOOL");
static const u16 sHauntMaps_TrainerSchool[] = {MAP_VIOLET_CITY_TRAINER_SCHOOL_HNS};

static const u8 sHauntName_SproutTower[] = _("SPROUT TOWER");
static const u16 sHauntMaps_SproutTower[] = {MAP_SPROUT_TOWER_1F_HNS};

static const u8 sHauntName_RuinsOfAlph[] = _("RUINS OF ALPH");
static const u16 sHauntMaps_RuinsOfAlph[] = {MAP_RUINS_OF_ALPH_OUTSIDE_HNS};

static const u8 sHauntName_UnionCave[] = _("UNION CAVE");
static const u16 sHauntMaps_UnionCave[] = {MAP_UNION_CAVE_1F_HNS};
static const u8 sHauntDone_UnionCave[] = _("That's the AZALEA side. We made it\nthrough.");
static const u8 sHauntProposal_UnionCave[] = _("Walk it with me, out to the AZALEA side?");
static const struct NotableHauntExit sHauntExit_UnionCave = {{MAP_UNION_CAVE_1F_HNS, 32, 45}, HAUNT_EDGE_NONE};
static const struct NotableHauntExit sHauntWrongExits_UnionCave[] =
{
    {{MAP_UNION_CAVE_1F_HNS, 32, 7}, HAUNT_EDGE_NONE},
    {{MAP_UNION_CAVE_1F_HNS, 10, 30}, HAUNT_EDGE_NONE},
    {{MAP_UNION_CAVE_1F_HNS, 6, 47}, HAUNT_EDGE_NONE},
};

static const u8 sHauntName_IlexForest[] = _("ILEX FOREST");
static const u16 sHauntMaps_IlexForest[] = {MAP_ILEX_FOREST_HNS};

static const u8 sHauntName_Route34Daycare[] = _("ROUTE 34 DAY-CARE");
static const u16 sHauntMaps_Route34Daycare[] = {MAP_ROUTE34_DAY_CARE_HNS};

static const u8 sHauntName_GoldenrodGameCorner[] = _("GAME CORNER");
static const u16 sHauntMaps_GoldenrodGameCorner[] = {MAP_GOLDENROD_CITY_GAME_CORNER_HNS};

static const u8 sHauntName_NationalPark[] = _("NATIONAL PARK");
static const u16 sHauntMaps_NationalPark[] = {MAP_NATIONAL_PARK_NORMAL_HNS};

static const u8 sHauntName_BurnedTower[] = _("BURNED TOWER");
static const u16 sHauntMaps_BurnedTower[] = {MAP_BURNED_TOWER_1F_HNS};
static const u8 sHauntDone_BurnedTower[] = _("That's it. I must have dropped it poking\naround the ruins.");
static const u8 sHauntHint0_BurnedTower[] = _("near the west wall");
static const u8 sHauntHint1_BurnedTower[] = _("by the stone statue");
static const u8 sHauntHint2_BurnedTower[] = _("in the east passage");
static const struct NotableHauntLostSpot sHauntLostSpots_BurnedTower[] =
{
    {{MAP_BURNED_TOWER_1F_HNS, 3, 12}, sHauntHint0_BurnedTower},
    {{MAP_BURNED_TOWER_1F_HNS, 19, 21}, sHauntHint1_BurnedTower},
    {{MAP_BURNED_TOWER_1F_HNS, 25, 15}, sHauntHint2_BurnedTower},
};

static const u8 sHauntName_MoomooFarm[] = _("MOOMOO FARM");
static const u16 sHauntMaps_MoomooFarm[] = {MAP_ROUTE39_BARN_HNS};
static const u8 sHauntDone_MoomooFarm[] = _("Thanks. You can never have too many of\nthose on a farm.");

static const u8 sHauntName_OlivineHarbour[] = _("OLIVINE HARBOUR");
static const u16 sHauntMaps_OlivineHarbour[] = {MAP_OLIVINE_CITY_PORT_OUTSIDE_HNS, MAP_OLIVINE_CITY_PORT_INSIDE_HNS};
static const u8 sHauntDone_OlivineHarbour[] = _("Here we are! Thanks for the company. Go\non, have a look around.");
static const u8 sHauntProposal_OlivineHarbour[] = _("I'm catching the next boat out. Come\nalong?");
static const struct NotableHauntExit sHauntWrongExits_OlivineHarbour[] =
{
    {{MAP_OLIVINE_CITY_PORT_OUTSIDE_HNS, 0, 0}, HAUNT_EDGE_NORTH},
};

static const u8 sHauntName_OlivineCafe[] = _("OLIVINE CAFE");
static const u16 sHauntMaps_OlivineCafe[] = {MAP_OLIVINE_CITY_CAFE_HNS};

static const u8 sHauntName_CianwoodShore[] = _("CIANWOOD SHORE");
static const u16 sHauntMaps_CianwoodShore[] = {MAP_CIANWOOD_CITY_HNS};
static const u8 sHauntDone_CianwoodShore[] = _("Thanks. Training by the sea is hard on\nmy team.");

static const u8 sHauntName_JohtoSafariZone[] = _("JOHTO SAFARI ZONE");
static const u16 sHauntMaps_JohtoSafariZone[] = {MAP_SAFARI_ZONE_LOW_LEFT_HNS};

static const u8 sHauntName_MtMortar[] = _("MT. MORTAR");
static const u16 sHauntMaps_MtMortar[] = {MAP_MT_MORTAR_1F_SOUTH_HNS};

static const u8 sHauntName_LakeOfRage[] = _("LAKE OF RAGE");
static const u16 sHauntMaps_LakeOfRage[] = {MAP_LAKE_OF_RAGE_HNS};
static const u8 sHauntDone_LakeOfRage[] = _("That's the one. I must have dropped it\nwatching the water.");
static const u8 sHauntHint0_LakeOfRage[] = _("on the west shore");
static const u8 sHauntHint1_LakeOfRage[] = _("by the lakeside sign");
static const u8 sHauntHint2_LakeOfRage[] = _("near the cottage");
static const struct NotableHauntLostSpot sHauntLostSpots_LakeOfRage[] =
{
    {{MAP_LAKE_OF_RAGE_HNS, 5, 36}, sHauntHint0_LakeOfRage},
    {{MAP_LAKE_OF_RAGE_HNS, 31, 35}, sHauntHint1_LakeOfRage},
    {{MAP_LAKE_OF_RAGE_HNS, 36, 42}, sHauntHint2_LakeOfRage},
};

static const u8 sHauntName_TohjoFalls[] = _("TOHJO FALLS");
static const u16 sHauntMaps_TohjoFalls[] = {MAP_TOHJO_FALLS_CAVERN_HNS};

static const u8 sHauntName_MtSilver[] = _("MT. SILVER");
static const u16 sHauntMaps_MtSilver[] = {MAP_MT_SILVER_OUTSIDE_HNS};

const struct NotableHaunt gNotableHaunts[NOTABLE_HAUNT_COUNT] =
{
    [NOTABLE_HAUNT_ROUTE_1 - 1] =
    {
        .name = sHauntName_Route1,
        .maps = sHauntMaps_Route1,
        .doneLine = sHauntDone_Route1,
        .themeMask = (1 << TYPE_NORMAL) | (1 << TYPE_FLYING),
        .stand = {MAP_ROUTE1_HNS, 26, 34},
        .buddy = {MAP_ROUTE1_HNS, 27, 34},
        .questArg = HAUNT_ITEM_KIND_HEALING,
        .activities = HAUNT_ACTIVITY_TRAIN,
        .number = NOTABLE_HAUNT_ROUTE_1,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_BRING_ME,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_VIRIDIAN),
        .mapCount = ARRAY_COUNT(sHauntMaps_Route1),
    },
    [NOTABLE_HAUNT_VIRIDIAN_CITY - 1] =
    {
        .name = sHauntName_ViridianCity,
        .maps = sHauntMaps_ViridianCity,
        .themeMask = (1 << TYPE_GROUND),
        .stand = {MAP_VIRIDIAN_CITY_HNS, 22, 28},
        .buddy = {MAP_VIRIDIAN_CITY_HNS, 23, 28},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_VIRIDIAN_CITY,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_COURIER,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_VIRIDIAN),
        .mapCount = ARRAY_COUNT(sHauntMaps_ViridianCity),
    },
    [NOTABLE_HAUNT_VIRIDIAN_FOREST - 1] =
    {
        .name = sHauntName_ViridianForest,
        .maps = sHauntMaps_ViridianForest,
        .themeMask = (1 << TYPE_BUG) | (1 << TYPE_GRASS),
        .stand = {MAP_VIRIDIAN_FOREST_HNS, 39, 53},
        .buddy = {MAP_VIRIDIAN_FOREST_HNS, 40, 53},
        .questArg = SPECIES_PIKACHU,
        .activities = HAUNT_ACTIVITY_STUDY | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_VIRIDIAN_FOREST,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_CATCH_ME_ONE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_ViridianForest),
    },
    [NOTABLE_HAUNT_PEWTER_MUSEUM - 1] =
    {
        .name = sHauntName_PewterMuseum,
        .maps = sHauntMaps_PewterMuseum,
        .themeMask = (1 << TYPE_ROCK),
        .stand = {MAP_PEWTER_CITY_MUSEUM_1F_HNS, 7, 4},
        .buddy = {MAP_PEWTER_CITY_MUSEUM_1F_HNS, 8, 4},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_STUDY | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_PEWTER_MUSEUM,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_QUIZ,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_PEWTER,
        .nextDoor = (1 << HAUNT_HOMETOWN_PEWTER),
        .mapCount = ARRAY_COUNT(sHauntMaps_PewterMuseum),
    },
    [NOTABLE_HAUNT_MT_MOON_OUTSIDE - 1] =
    {
        .name = sHauntName_MtMoonOutside,
        .maps = sHauntMaps_MtMoonOutside,
        .lostSpots = sHauntLostSpots_MtMoonOutside,
        .doneLine = sHauntDone_MtMoonOutside,
        .themeMask = (1 << TYPE_ROCK) | (1 << TYPE_FAIRY),
        .stand = {MAP_MT_MOON_OUTSIDE_HNS, 26, 15},
        .buddy = {MAP_MT_MOON_OUTSIDE_HNS, 27, 15},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_MT_MOON_OUTSIDE,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_LOST_SOMETHING,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_MtMoonOutside),
        .lostSpotCount = ARRAY_COUNT(sHauntLostSpots_MtMoonOutside),
    },
    [NOTABLE_HAUNT_CERULEAN_CAPE - 1] =
    {
        .name = sHauntName_CeruleanCape,
        .maps = sHauntMaps_CeruleanCape,
        .lostSpots = sHauntLostSpots_CeruleanCape,
        .doneLine = sHauntDone_CeruleanCape,
        .themeMask = (1 << TYPE_WATER),
        .stand = {MAP_ROUTE25_HNS, 100, 14},
        .buddy = {MAP_ROUTE25_HNS, 99, 14},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_RELAX | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_CERULEAN_CAPE,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_LOST_SOMETHING,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_CERULEAN,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_CeruleanCape),
        .lostSpotCount = ARRAY_COUNT(sHauntLostSpots_CeruleanCape),
    },
    [NOTABLE_HAUNT_ROCK_TUNNEL - 1] =
    {
        .name = sHauntName_RockTunnel,
        .maps = sHauntMaps_RockTunnel,
        .exit = &sHauntExit_RockTunnel,
        .wrongExits = sHauntWrongExits_RockTunnel,
        .proposalLine = sHauntProposal_RockTunnel,
        .doneLine = sHauntDone_RockTunnel,
        .themeMask = (1 << TYPE_ROCK) | (1 << TYPE_FIGHTING),
        .stand = {MAP_ROCK_TUNNEL_B1F_HNS, 19, 3},
        .buddy = {MAP_ROCK_TUNNEL_B1F_HNS, 20, 3},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_TRAIN,
        .number = NOTABLE_HAUNT_ROCK_TUNNEL,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_WALK_WITH_ME,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_RockTunnel),
        .wrongExitCount = ARRAY_COUNT(sHauntWrongExits_RockTunnel),
    },
    [NOTABLE_HAUNT_POWER_PLANT - 1] =
    {
        .name = sHauntName_PowerPlant,
        .maps = sHauntMaps_PowerPlant,
        .themeMask = (1 << TYPE_ELECTRIC),
        .stand = {MAP_POWER_PLANT, 8, 36},
        .buddy = {MAP_POWER_PLANT, 7, 36},
        .questArg = SPECIES_VOLTORB,
        .activities = HAUNT_ACTIVITY_STUDY,
        .number = NOTABLE_HAUNT_POWER_PLANT,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_CATCH_ME_ONE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_PowerPlant),
    },
    [NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE - 1] =
    {
        .name = sHauntName_LavenderSoulHouse,
        .maps = sHauntMaps_LavenderSoulHouse,
        .themeMask = (1 << TYPE_GHOST),
        .stand = {MAP_LAVENDER_TOWN_SOUL_HOUSE_HNS, 14, 9},
        .buddy = {MAP_LAVENDER_TOWN_SOUL_HOUSE_HNS, 13, 9},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_LIE_LOW,
        .number = NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_EGG_SITTING,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_LavenderSoulHouse),
    },
    [NOTABLE_HAUNT_VERMILION_HARBOUR - 1] =
    {
        .name = sHauntName_VermilionHarbour,
        .maps = sHauntMaps_VermilionHarbour,
        .wrongExits = sHauntWrongExits_VermilionHarbour,
        .proposalLine = sHauntProposal_VermilionHarbour,
        .doneLine = sHauntDone_VermilionHarbour,
        .themeMask = (1 << TYPE_WATER) | (1 << TYPE_ELECTRIC),
        .stand = {MAP_VERMILION_CITY_PORT_OUTSIDE_HNS, 16, 8},
        .buddy = {MAP_VERMILION_CITY_PORT_OUTSIDE_HNS, 15, 8},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_VERMILION_HARBOUR,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = TRUE,
        .capacity = 1,
        .quest = HAUNT_QUEST_WALK_WITH_ME,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_VERMILION,
        .nextDoor = (1 << HAUNT_HOMETOWN_VERMILION),
        .mapCount = ARRAY_COUNT(sHauntMaps_VermilionHarbour),
        .wrongExitCount = ARRAY_COUNT(sHauntWrongExits_VermilionHarbour),
    },
    [NOTABLE_HAUNT_CELADON_GAME_CORNER - 1] =
    {
        .name = sHauntName_CeladonGameCorner,
        .maps = sHauntMaps_CeladonGameCorner,
        .proposalLine = sHauntProposal_CeladonGameCorner,
        .doneLine = sHauntDone_CeladonGameCorner,
        .lossLine = sHauntLoss_CeladonGameCorner,
        .themeMask = 0,
        .stand = {MAP_CELADON_CITY_GAME_CORNER_HNS, 12, 11},
        .buddy = {MAP_CELADON_CITY_GAME_CORNER_HNS, 13, 11},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_GAMBLE,
        .number = NOTABLE_HAUNT_CELADON_GAME_CORNER,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_ONE_ON_ONE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_CELADON),
        .mapCount = ARRAY_COUNT(sHauntMaps_CeladonGameCorner),
    },
    [NOTABLE_HAUNT_CELADON_ROOFTOP - 1] =
    {
        .name = sHauntName_CeladonRooftop,
        .maps = sHauntMaps_CeladonRooftop,
        .doneLine = sHauntDone_CeladonRooftop,
        .themeMask = (1 << TYPE_GRASS),
        .stand = {MAP_CELADON_CITY_DEPARTMENT_STORE_ROOF_DAY_HNS, 9, 8},
        .buddy = {MAP_CELADON_CITY_DEPARTMENT_STORE_ROOF_DAY_HNS, 10, 8},
        .questArg = HAUNT_ITEM_KIND_DRINK,
        .activities = HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_CELADON_ROOFTOP,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_BRING_ME,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_CELADON,
        .nextDoor = (1 << HAUNT_HOMETOWN_CELADON),
        .mapCount = ARRAY_COUNT(sHauntMaps_CeladonRooftop),
    },
    [NOTABLE_HAUNT_FIGHTING_DOJO - 1] =
    {
        .name = sHauntName_FightingDojo,
        .maps = sHauntMaps_FightingDojo,
        .themeMask = (1 << TYPE_FIGHTING),
        .stand = {MAP_SAFFRON_CITY_FIGHTING_DOJO_HNS, 12, 10},
        .buddy = {MAP_SAFFRON_CITY_FIGHTING_DOJO_HNS, 13, 10},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_TRAIN,
        .number = NOTABLE_HAUNT_FIGHTING_DOJO,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_SWAP_BATTLE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_SAFFRON,
        .nextDoor = (1 << HAUNT_HOMETOWN_SAFFRON),
        .mapCount = ARRAY_COUNT(sHauntMaps_FightingDojo),
    },
    [NOTABLE_HAUNT_DOJO_BACK_ROOM - 1] =
    {
        .name = sHauntName_DojoBackRoom,
        .maps = sHauntMaps_DojoBackRoom,
        .themeMask = (1 << TYPE_PSYCHIC),
        .stand = {MAP_SAFFRON_CITY_FIGHTING_DOJO_VIP_HNS, 5, 37},
        .buddy = {MAP_SAFFRON_CITY_FIGHTING_DOJO_VIP_HNS, 4, 37},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_STUDY,
        .number = NOTABLE_HAUNT_DOJO_BACK_ROOM,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_QUIZ,
        .eliteTR = 80,
        .hometown = HAUNT_HOMETOWN_SAFFRON,
        .nextDoor = (1 << HAUNT_HOMETOWN_SAFFRON),
        .mapCount = ARRAY_COUNT(sHauntMaps_DojoBackRoom),
    },
    [NOTABLE_HAUNT_DIGLETTS_CAVE - 1] =
    {
        .name = sHauntName_DiglettsCave,
        .maps = sHauntMaps_DiglettsCave,
        .exit = &sHauntExit_DiglettsCave,
        .wrongExits = sHauntWrongExits_DiglettsCave,
        .proposalLine = sHauntProposal_DiglettsCave,
        .doneLine = sHauntDone_DiglettsCave,
        .themeMask = (1 << TYPE_GROUND),
        .stand = {MAP_DIGLETTS_CAVE_ENTRANCE_NORTH_HNS, 2, 3},
        .buddy = {MAP_DIGLETTS_CAVE_ENTRANCE_NORTH_HNS, 3, 3},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_TRAIN | HAUNT_ACTIVITY_LIE_LOW,
        .number = NOTABLE_HAUNT_DIGLETTS_CAVE,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_WALK_WITH_ME,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_VIRIDIAN) | (1 << HAUNT_HOMETOWN_PEWTER) | (1 << HAUNT_HOMETOWN_VERMILION),
        .mapCount = ARRAY_COUNT(sHauntMaps_DiglettsCave),
        .wrongExitCount = ARRAY_COUNT(sHauntWrongExits_DiglettsCave),
    },
    [NOTABLE_HAUNT_SAFARI_ZONE - 1] =
    {
        .name = sHauntName_SafariZone,
        .maps = sHauntMaps_SafariZone,
        .themeMask = (1 << TYPE_NORMAL) | (1 << TYPE_POISON),
        .stand = {MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE_HNS, 8, 8},
        .buddy = {MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE_HNS, 9, 8},
        .questArg = SPECIES_FURFROU,
        .activities = HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_SAFARI_ZONE,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_CATCH_ME_ONE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_FUCHSIA,
        .nextDoor = (1 << HAUNT_HOMETOWN_FUCHSIA),
        .mapCount = ARRAY_COUNT(sHauntMaps_SafariZone),
    },
    [NOTABLE_HAUNT_SEAFOAM_ISLANDS - 1] =
    {
        .name = sHauntName_SeafoamIslands,
        .maps = sHauntMaps_SeafoamIslands,
        .themeMask = (1 << TYPE_ICE) | (1 << TYPE_WATER),
        .stand = {MAP_SEAFOAM_ISLANDS_1F, 8, 18},
        .buddy = {MAP_SEAFOAM_ISLANDS_1F, 9, 18},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_TRAIN,
        .number = NOTABLE_HAUNT_SEAFOAM_ISLANDS,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_ONE_ON_ONE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_CINNABAR),
        .mapCount = ARRAY_COUNT(sHauntMaps_SeafoamIslands),
    },
    [NOTABLE_HAUNT_CINNABAR_SHORE - 1] =
    {
        .name = sHauntName_CinnabarShore,
        .maps = sHauntMaps_CinnabarShore,
        .themeMask = (1 << TYPE_FIRE),
        .stand = {MAP_CINNABAR_ISLAND, 16, 14},
        .buddy = {MAP_CINNABAR_ISLAND, 17, 14},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_RELAX | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_CINNABAR_SHORE,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_TRADE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_CINNABAR,
        .nextDoor = (1 << HAUNT_HOMETOWN_CINNABAR),
        .mapCount = ARRAY_COUNT(sHauntMaps_CinnabarShore),
    },
    [NOTABLE_HAUNT_VICTORY_ROAD - 1] =
    {
        .name = sHauntName_VictoryRoad,
        .maps = sHauntMaps_VictoryRoad,
        .exit = &sHauntExit_VictoryRoad,
        .wrongExits = sHauntWrongExits_VictoryRoad,
        .proposalLine = sHauntProposal_VictoryRoad,
        .doneLine = sHauntDone_VictoryRoad,
        .themeMask = (1 << TYPE_ROCK) | (1 << TYPE_FIGHTING) | (1 << TYPE_DRAGON),
        .stand = {MAP_VICTORY_ROAD_KANTO_B2F_HNS, 31, 45},
        .buddy = {MAP_VICTORY_ROAD_KANTO_B2F_HNS, 30, 45},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_TRAIN,
        .number = NOTABLE_HAUNT_VICTORY_ROAD,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_WALK_WITH_ME,
        .eliteTR = 80,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_VictoryRoad),
        .wrongExitCount = ARRAY_COUNT(sHauntWrongExits_VictoryRoad),
    },
    [NOTABLE_HAUNT_CERULEAN_CAVE - 1] =
    {
        .name = sHauntName_CeruleanCave,
        .maps = sHauntMaps_CeruleanCave,
        .themeMask = (1 << TYPE_PSYCHIC),
        .stand = {MAP_CERULEAN_CAVE_1F_HNS, 36, 21},
        .buddy = {MAP_CERULEAN_CAVE_1F_HNS, 35, 21},
        .questArg = SPECIES_DITTO,
        .activities = HAUNT_ACTIVITY_TRAIN,
        .number = NOTABLE_HAUNT_CERULEAN_CAVE,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_CATCH_ME_ONE,
        .eliteTR = 80,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_CERULEAN),
        .mapCount = ARRAY_COUNT(sHauntMaps_CeruleanCave),
    },
    [NOTABLE_HAUNT_INDIGO_PLATEAU - 1] =
    {
        .name = sHauntName_IndigoPlateau,
        .maps = sHauntMaps_IndigoPlateau,
        .themeMask = 0,
        .stand = {MAP_INDIGO_PLATEAU_POKEMON_CENTER_HNS, 24, 14},
        .buddy = {MAP_INDIGO_PLATEAU_POKEMON_CENTER_HNS, 23, 14},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_RELAX | HAUNT_ACTIVITY_STUDY,
        .number = NOTABLE_HAUNT_INDIGO_PLATEAU,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_QUIZ,
        .eliteTR = 80,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_IndigoPlateau),
    },
    [NOTABLE_HAUNT_LEAGUE_PLAZA - 1] =
    {
        .name = sHauntName_LeaguePlaza,
        .maps = sHauntMaps_LeaguePlaza,
        .themeMask = (1 << TYPE_DRAGON) | (1 << TYPE_WATER),
        .stand = {MAP_ROUTE23_HNS, 6, 10},
        .buddy = {MAP_ROUTE23_HNS, 7, 10},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_TRAIN | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_LEAGUE_PLAZA,
        .region = HAUNT_REGION_KANTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_HANDICAP,
        .eliteTR = 80,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_LeaguePlaza),
    },
    [NOTABLE_HAUNT_CHERRYGROVE_CITY - 1] =
    {
        .name = sHauntName_CherrygroveCity,
        .maps = sHauntMaps_CherrygroveCity,
        .themeMask = 0,
        .stand = {MAP_CHERRYGROVE_CITY_HNS, 35, 10},
        .buddy = {MAP_CHERRYGROVE_CITY_HNS, 36, 10},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_SIGHTSEE | HAUNT_ACTIVITY_RELAX,
        .number = NOTABLE_HAUNT_CHERRYGROVE_CITY,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_COURIER,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_CherrygroveCity),
    },
    [NOTABLE_HAUNT_TRAINER_SCHOOL - 1] =
    {
        .name = sHauntName_TrainerSchool,
        .maps = sHauntMaps_TrainerSchool,
        .themeMask = 0,
        .stand = {MAP_VIOLET_CITY_TRAINER_SCHOOL_HNS, 3, 4},
        .buddy = {MAP_VIOLET_CITY_TRAINER_SCHOOL_HNS, 2, 4},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_STUDY,
        .number = NOTABLE_HAUNT_TRAINER_SCHOOL,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_QUIZ,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_VIOLET,
        .nextDoor = (1 << HAUNT_HOMETOWN_VIOLET),
        .mapCount = ARRAY_COUNT(sHauntMaps_TrainerSchool),
    },
    [NOTABLE_HAUNT_SPROUT_TOWER - 1] =
    {
        .name = sHauntName_SproutTower,
        .maps = sHauntMaps_SproutTower,
        .themeMask = (1 << TYPE_GRASS) | (1 << TYPE_FLYING),
        .stand = {MAP_SPROUT_TOWER_1F_HNS, 7, 12},
        .buddy = {MAP_SPROUT_TOWER_1F_HNS, 8, 12},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_TRAIN,
        .number = NOTABLE_HAUNT_SPROUT_TOWER,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_HANDICAP,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_VIOLET),
        .mapCount = ARRAY_COUNT(sHauntMaps_SproutTower),
    },
    [NOTABLE_HAUNT_RUINS_OF_ALPH - 1] =
    {
        .name = sHauntName_RuinsOfAlph,
        .maps = sHauntMaps_RuinsOfAlph,
        .themeMask = (1 << TYPE_PSYCHIC) | (1 << TYPE_ROCK),
        .stand = {MAP_RUINS_OF_ALPH_OUTSIDE_HNS, 31, 29},
        .buddy = {MAP_RUINS_OF_ALPH_OUTSIDE_HNS, 32, 29},
        .questArg = SPECIES_SMEARGLE,
        .activities = HAUNT_ACTIVITY_STUDY | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_RUINS_OF_ALPH,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_CATCH_ME_ONE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_RuinsOfAlph),
    },
    [NOTABLE_HAUNT_UNION_CAVE - 1] =
    {
        .name = sHauntName_UnionCave,
        .maps = sHauntMaps_UnionCave,
        .exit = &sHauntExit_UnionCave,
        .wrongExits = sHauntWrongExits_UnionCave,
        .proposalLine = sHauntProposal_UnionCave,
        .doneLine = sHauntDone_UnionCave,
        .themeMask = (1 << TYPE_ROCK) | (1 << TYPE_GROUND) | (1 << TYPE_WATER),
        .stand = {MAP_UNION_CAVE_1F_HNS, 32, 13},
        .buddy = {MAP_UNION_CAVE_1F_HNS, 31, 13},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_TRAIN,
        .number = NOTABLE_HAUNT_UNION_CAVE,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_WALK_WITH_ME,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_VIOLET) | (1 << HAUNT_HOMETOWN_AZALEA),
        .mapCount = ARRAY_COUNT(sHauntMaps_UnionCave),
        .wrongExitCount = ARRAY_COUNT(sHauntWrongExits_UnionCave),
    },
    [NOTABLE_HAUNT_ILEX_FOREST - 1] =
    {
        .name = sHauntName_IlexForest,
        .maps = sHauntMaps_IlexForest,
        .themeMask = (1 << TYPE_GRASS) | (1 << TYPE_BUG),
        .stand = {MAP_ILEX_FOREST_HNS, 20, 61},
        .buddy = {MAP_ILEX_FOREST_HNS, 21, 61},
        .questArg = SPECIES_PICHU,
        .activities = HAUNT_ACTIVITY_SIGHTSEE | HAUNT_ACTIVITY_LIE_LOW,
        .number = NOTABLE_HAUNT_ILEX_FOREST,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_CATCH_ME_ONE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_IlexForest),
    },
    [NOTABLE_HAUNT_ROUTE34_DAYCARE - 1] =
    {
        .name = sHauntName_Route34Daycare,
        .maps = sHauntMaps_Route34Daycare,
        .themeMask = 0,
        .stand = {MAP_ROUTE34_DAY_CARE_HNS, 1, 6},
        .buddy = {MAP_ROUTE34_DAY_CARE_HNS, 2, 6},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_RELAX | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_ROUTE34_DAYCARE,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_EGG_SITTING,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_GOLDENROD),
        .mapCount = ARRAY_COUNT(sHauntMaps_Route34Daycare),
    },
    [NOTABLE_HAUNT_GOLDENROD_GAME_CORNER - 1] =
    {
        .name = sHauntName_GoldenrodGameCorner,
        .maps = sHauntMaps_GoldenrodGameCorner,
        .themeMask = 0,
        .stand = {MAP_GOLDENROD_CITY_GAME_CORNER_HNS, 1, 11},
        .buddy = {MAP_GOLDENROD_CITY_GAME_CORNER_HNS, 1, 10},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_GAMBLE | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_GOLDENROD_GAME_CORNER,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_SWAP_BATTLE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_GOLDENROD,
        .nextDoor = (1 << HAUNT_HOMETOWN_GOLDENROD),
        .mapCount = ARRAY_COUNT(sHauntMaps_GoldenrodGameCorner),
    },
    [NOTABLE_HAUNT_NATIONAL_PARK - 1] =
    {
        .name = sHauntName_NationalPark,
        .maps = sHauntMaps_NationalPark,
        .themeMask = (1 << TYPE_BUG) | (1 << TYPE_NORMAL),
        .stand = {MAP_NATIONAL_PARK_NORMAL_HNS, 21, 33},
        .buddy = {MAP_NATIONAL_PARK_NORMAL_HNS, 22, 33},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_RELAX | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_NATIONAL_PARK,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_WANTED,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_NationalPark),
    },
    [NOTABLE_HAUNT_BURNED_TOWER - 1] =
    {
        .name = sHauntName_BurnedTower,
        .maps = sHauntMaps_BurnedTower,
        .lostSpots = sHauntLostSpots_BurnedTower,
        .doneLine = sHauntDone_BurnedTower,
        .themeMask = (1 << TYPE_GHOST) | (1 << TYPE_FIRE),
        .stand = {MAP_BURNED_TOWER_1F_HNS, 23, 8},
        .buddy = {MAP_BURNED_TOWER_1F_HNS, 22, 8},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_LIE_LOW | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_BURNED_TOWER,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_LOST_SOMETHING,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_ECRUTEAK),
        .mapCount = ARRAY_COUNT(sHauntMaps_BurnedTower),
        .lostSpotCount = ARRAY_COUNT(sHauntLostSpots_BurnedTower),
    },
    [NOTABLE_HAUNT_MOOMOO_FARM - 1] =
    {
        .name = sHauntName_MoomooFarm,
        .maps = sHauntMaps_MoomooFarm,
        .doneLine = sHauntDone_MoomooFarm,
        .themeMask = (1 << TYPE_NORMAL),
        .stand = {MAP_ROUTE39_BARN_HNS, 13, 15},
        .buddy = {MAP_ROUTE39_BARN_HNS, 12, 15},
        .questArg = HAUNT_ITEM_KIND_BERRY,
        .activities = HAUNT_ACTIVITY_RELAX,
        .number = NOTABLE_HAUNT_MOOMOO_FARM,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_BRING_ME,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_OLIVINE),
        .mapCount = ARRAY_COUNT(sHauntMaps_MoomooFarm),
    },
    [NOTABLE_HAUNT_OLIVINE_HARBOUR - 1] =
    {
        .name = sHauntName_OlivineHarbour,
        .maps = sHauntMaps_OlivineHarbour,
        .wrongExits = sHauntWrongExits_OlivineHarbour,
        .proposalLine = sHauntProposal_OlivineHarbour,
        .doneLine = sHauntDone_OlivineHarbour,
        .themeMask = (1 << TYPE_WATER),
        .stand = {MAP_OLIVINE_CITY_PORT_OUTSIDE_HNS, 16, 8},
        .buddy = {MAP_OLIVINE_CITY_PORT_OUTSIDE_HNS, 15, 8},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_OLIVINE_HARBOUR,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = TRUE,
        .capacity = 1,
        .quest = HAUNT_QUEST_WALK_WITH_ME,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_OLIVINE,
        .nextDoor = (1 << HAUNT_HOMETOWN_OLIVINE),
        .mapCount = ARRAY_COUNT(sHauntMaps_OlivineHarbour),
        .wrongExitCount = ARRAY_COUNT(sHauntWrongExits_OlivineHarbour),
    },
    [NOTABLE_HAUNT_OLIVINE_CAFE - 1] =
    {
        .name = sHauntName_OlivineCafe,
        .maps = sHauntMaps_OlivineCafe,
        .themeMask = (1 << TYPE_WATER),
        .stand = {MAP_OLIVINE_CITY_CAFE_HNS, 3, 6},
        .buddy = {MAP_OLIVINE_CITY_CAFE_HNS, 4, 6},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_RELAX | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_OLIVINE_CAFE,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_TRADE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_OLIVINE,
        .nextDoor = (1 << HAUNT_HOMETOWN_OLIVINE),
        .mapCount = ARRAY_COUNT(sHauntMaps_OlivineCafe),
    },
    [NOTABLE_HAUNT_CIANWOOD_SHORE - 1] =
    {
        .name = sHauntName_CianwoodShore,
        .maps = sHauntMaps_CianwoodShore,
        .doneLine = sHauntDone_CianwoodShore,
        .themeMask = (1 << TYPE_FIGHTING),
        .stand = {MAP_CIANWOOD_CITY_HNS, 16, 40},
        .buddy = {MAP_CIANWOOD_CITY_HNS, 17, 40},
        .questArg = HAUNT_ITEM_KIND_HEALING,
        .activities = HAUNT_ACTIVITY_TRAIN,
        .number = NOTABLE_HAUNT_CIANWOOD_SHORE,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_BRING_ME,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_CIANWOOD,
        .nextDoor = (1 << HAUNT_HOMETOWN_CIANWOOD),
        .mapCount = ARRAY_COUNT(sHauntMaps_CianwoodShore),
    },
    [NOTABLE_HAUNT_JOHTO_SAFARI_ZONE - 1] =
    {
        .name = sHauntName_JohtoSafariZone,
        .maps = sHauntMaps_JohtoSafariZone,
        .themeMask = (1 << TYPE_NORMAL) | (1 << TYPE_GROUND),
        .stand = {MAP_SAFARI_ZONE_LOW_LEFT_HNS, 30, 16},
        .buddy = {MAP_SAFARI_ZONE_LOW_LEFT_HNS, 31, 16},
        .questArg = SPECIES_DEDENNE,
        .activities = HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_JOHTO_SAFARI_ZONE,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_PUBLIC,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_CATCH_ME_ONE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_JohtoSafariZone),
    },
    [NOTABLE_HAUNT_MT_MORTAR - 1] =
    {
        .name = sHauntName_MtMortar,
        .maps = sHauntMaps_MtMortar,
        .themeMask = (1 << TYPE_FIGHTING) | (1 << TYPE_ROCK),
        .stand = {MAP_MT_MORTAR_1F_SOUTH_HNS, 16, 37},
        .buddy = {MAP_MT_MORTAR_1F_SOUTH_HNS, 17, 37},
        .questArg = SPECIES_TYROGUE,
        .activities = HAUNT_ACTIVITY_TRAIN,
        .number = NOTABLE_HAUNT_MT_MORTAR,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_CATCH_ME_ONE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = (1 << HAUNT_HOMETOWN_ECRUTEAK) | (1 << HAUNT_HOMETOWN_MAHOGANY),
        .mapCount = ARRAY_COUNT(sHauntMaps_MtMortar),
    },
    [NOTABLE_HAUNT_LAKE_OF_RAGE - 1] =
    {
        .name = sHauntName_LakeOfRage,
        .maps = sHauntMaps_LakeOfRage,
        .lostSpots = sHauntLostSpots_LakeOfRage,
        .doneLine = sHauntDone_LakeOfRage,
        .themeMask = (1 << TYPE_WATER) | (1 << TYPE_DRAGON),
        .stand = {MAP_LAKE_OF_RAGE_HNS, 30, 45},
        .buddy = {MAP_LAKE_OF_RAGE_HNS, 31, 45},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_SIGHTSEE | HAUNT_ACTIVITY_RELAX,
        .number = NOTABLE_HAUNT_LAKE_OF_RAGE,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_LOST_SOMETHING,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_LakeOfRage),
        .lostSpotCount = ARRAY_COUNT(sHauntLostSpots_LakeOfRage),
    },
    [NOTABLE_HAUNT_TOHJO_FALLS - 1] =
    {
        .name = sHauntName_TohjoFalls,
        .maps = sHauntMaps_TohjoFalls,
        .themeMask = (1 << TYPE_WATER) | (1 << TYPE_ROCK),
        .stand = {MAP_TOHJO_FALLS_CAVERN_HNS, 64, 22},
        .buddy = {MAP_TOHJO_FALLS_CAVERN_HNS, 65, 22},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_TRAIN | HAUNT_ACTIVITY_SIGHTSEE,
        .number = NOTABLE_HAUNT_TOHJO_FALLS,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_ONE_ON_ONE,
        .eliteTR = 0,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_TohjoFalls),
    },
    [NOTABLE_HAUNT_MT_SILVER - 1] =
    {
        .name = sHauntName_MtSilver,
        .maps = sHauntMaps_MtSilver,
        .themeMask = (1 << TYPE_ICE) | (1 << TYPE_DARK) | (1 << TYPE_DRAGON),
        .stand = {MAP_MT_SILVER_OUTSIDE_HNS, 30, 16},
        .buddy = {MAP_MT_SILVER_OUTSIDE_HNS, 31, 16},
        .questArg = 0,
        .activities = HAUNT_ACTIVITY_TRAIN,
        .number = NOTABLE_HAUNT_MT_SILVER,
        .region = HAUNT_REGION_JOHTO,
        .setting = HAUNT_SETTING_REMOTE,
        .bySea = FALSE,
        .capacity = 1,
        .quest = HAUNT_QUEST_ONE_ON_ONE,
        .eliteTR = 120,
        .hometown = HAUNT_HOMETOWN_NONE,
        .nextDoor = 0,
        .mapCount = ARRAY_COUNT(sHauntMaps_MtSilver),
    },
};

// Each trainer's hometown, by characterId: the city of their badge encounter (Gym Leaders only).
const u8 gNotableHauntTrainerHometowns[NOTABLE_TRAINER_COUNT + 1] =
{
    [NOTABLE_TRAINER_BROCK] = HAUNT_HOMETOWN_PEWTER,
    [NOTABLE_TRAINER_MISTY] = HAUNT_HOMETOWN_CERULEAN,
    [NOTABLE_TRAINER_LT_SURGE] = HAUNT_HOMETOWN_VERMILION,
    [NOTABLE_TRAINER_ERIKA] = HAUNT_HOMETOWN_CELADON,
    [NOTABLE_TRAINER_JANINE] = HAUNT_HOMETOWN_FUCHSIA,
    [NOTABLE_TRAINER_SABRINA] = HAUNT_HOMETOWN_SAFFRON,
    [NOTABLE_TRAINER_BLAINE] = HAUNT_HOMETOWN_CINNABAR,
    [NOTABLE_TRAINER_GIOVANNI] = HAUNT_HOMETOWN_VIRIDIAN,
    [NOTABLE_TRAINER_FALKNER] = HAUNT_HOMETOWN_VIOLET,
    [NOTABLE_TRAINER_BUGSY] = HAUNT_HOMETOWN_AZALEA,
    [NOTABLE_TRAINER_WHITNEY] = HAUNT_HOMETOWN_GOLDENROD,
    [NOTABLE_TRAINER_MORTY] = HAUNT_HOMETOWN_ECRUTEAK,
    [NOTABLE_TRAINER_CHUCK] = HAUNT_HOMETOWN_CIANWOOD,
    [NOTABLE_TRAINER_JASMINE] = HAUNT_HOMETOWN_OLIVINE,
    [NOTABLE_TRAINER_PRYCE] = HAUNT_HOMETOWN_MAHOGANY,
    [NOTABLE_TRAINER_CLAIR] = HAUNT_HOMETOWN_BLACKTHORN,
    [NOTABLE_TRAINER_ROXANNE] = HAUNT_HOMETOWN_RUSTBORO,
    [NOTABLE_TRAINER_BRAWLY] = HAUNT_HOMETOWN_DEWFORD,
    [NOTABLE_TRAINER_WATTSON] = HAUNT_HOMETOWN_MAUVILLE,
    [NOTABLE_TRAINER_FLANNERY] = HAUNT_HOMETOWN_LAVARIDGE,
    [NOTABLE_TRAINER_NORMAN] = HAUNT_HOMETOWN_PETALBURG,
    [NOTABLE_TRAINER_WINONA] = HAUNT_HOMETOWN_FORTREE,
    [NOTABLE_TRAINER_TATE_LIZA] = HAUNT_HOMETOWN_MOSSDEEP,
    [NOTABLE_TRAINER_JUAN] = HAUNT_HOMETOWN_SOOTOPOLIS,
};

// Each hometown's Gym badge.
const struct NotableHauntBadge gNotableHauntHometownBadges[HAUNT_HOMETOWN_COUNT] =
{
    [HAUNT_HOMETOWN_VIRIDIAN] = {REGION_KANTO, 7},
    [HAUNT_HOMETOWN_PEWTER] = {REGION_KANTO, 0},
    [HAUNT_HOMETOWN_CERULEAN] = {REGION_KANTO, 1},
    [HAUNT_HOMETOWN_VERMILION] = {REGION_KANTO, 2},
    [HAUNT_HOMETOWN_CELADON] = {REGION_KANTO, 3},
    [HAUNT_HOMETOWN_FUCHSIA] = {REGION_KANTO, 5},
    [HAUNT_HOMETOWN_SAFFRON] = {REGION_KANTO, 4},
    [HAUNT_HOMETOWN_CINNABAR] = {REGION_KANTO, 6},
    [HAUNT_HOMETOWN_VIOLET] = {REGION_JOHTO, 0},
    [HAUNT_HOMETOWN_AZALEA] = {REGION_JOHTO, 1},
    [HAUNT_HOMETOWN_GOLDENROD] = {REGION_JOHTO, 2},
    [HAUNT_HOMETOWN_ECRUTEAK] = {REGION_JOHTO, 3},
    [HAUNT_HOMETOWN_CIANWOOD] = {REGION_JOHTO, 4},
    [HAUNT_HOMETOWN_OLIVINE] = {REGION_JOHTO, 5},
    [HAUNT_HOMETOWN_MAHOGANY] = {REGION_JOHTO, 6},
    [HAUNT_HOMETOWN_BLACKTHORN] = {REGION_JOHTO, 7},
    [HAUNT_HOMETOWN_RUSTBORO] = {REGION_HOENN, 0},
    [HAUNT_HOMETOWN_DEWFORD] = {REGION_HOENN, 1},
    [HAUNT_HOMETOWN_MAUVILLE] = {REGION_HOENN, 2},
    [HAUNT_HOMETOWN_LAVARIDGE] = {REGION_HOENN, 3},
    [HAUNT_HOMETOWN_PETALBURG] = {REGION_HOENN, 4},
    [HAUNT_HOMETOWN_FORTREE] = {REGION_HOENN, 5},
    [HAUNT_HOMETOWN_MOSSDEEP] = {REGION_HOENN, 6},
    [HAUNT_HOMETOWN_SOOTOPOLIS] = {REGION_HOENN, 7},
};

// The Gym objects of each leader with no world record (a face-only sprite), by hometown: the Gym's map
// and the leader's objects (one for each of twins), then their own object on their home map if they
// have one (Wattson's, out in Mauville); none for a leader the world records.
const struct NotableHauntGymObject gNotableHauntFaceOnlyGyms[HAUNT_HOMETOWN_COUNT] =
{
    [HAUNT_HOMETOWN_RUSTBORO] = {MAP_RUSTBORO_CITY_GYM, {1}},
    [HAUNT_HOMETOWN_DEWFORD] = {MAP_DEWFORD_TOWN_GYM, {1}},
    [HAUNT_HOMETOWN_MAUVILLE] = {MAP_MAUVILLE_CITY_GYM, {1}, MAP_MAUVILLE_CITY, 8},
    [HAUNT_HOMETOWN_LAVARIDGE] = {MAP_LAVARIDGE_TOWN_GYM_1F, {1}},
    [HAUNT_HOMETOWN_FORTREE] = {MAP_FORTREE_CITY_GYM, {1}},
    [HAUNT_HOMETOWN_MOSSDEEP] = {MAP_MOSSDEEP_CITY_GYM, {1, 9}},
};
