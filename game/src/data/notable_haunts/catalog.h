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

const struct NotableHaunt gNotableHaunts[NOTABLE_HAUNT_COUNT] =
{
    [NOTABLE_HAUNT_ROUTE_1 - 1] =
    {
        .name = sHauntName_Route1,
        .maps = sHauntMaps_Route1,
        .doneLine = sHauntDone_Route1,
        .themeMask = (1 << TYPE_NORMAL) | (1 << TYPE_FLYING),
        .stand = {MAP_ROUTE1_HNS, 26, 34},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_Route1),
    },
    [NOTABLE_HAUNT_VIRIDIAN_CITY - 1] =
    {
        .name = sHauntName_ViridianCity,
        .maps = sHauntMaps_ViridianCity,
        .themeMask = (1 << TYPE_GROUND),
        .stand = {MAP_VIRIDIAN_CITY_HNS, 22, 28},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_RockTunnel),
        .wrongExitCount = ARRAY_COUNT(sHauntWrongExits_RockTunnel),
    },
    [NOTABLE_HAUNT_POWER_PLANT - 1] =
    {
        .name = sHauntName_PowerPlant,
        .maps = sHauntMaps_PowerPlant,
        .themeMask = (1 << TYPE_ELECTRIC),
        .stand = {MAP_POWER_PLANT, 8, 36},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_PowerPlant),
    },
    [NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE - 1] =
    {
        .name = sHauntName_LavenderSoulHouse,
        .maps = sHauntMaps_LavenderSoulHouse,
        .themeMask = (1 << TYPE_GHOST),
        .stand = {MAP_LAVENDER_TOWN_SOUL_HOUSE_HNS, 14, 9},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_CeladonGameCorner),
    },
    [NOTABLE_HAUNT_CELADON_ROOFTOP - 1] =
    {
        .name = sHauntName_CeladonRooftop,
        .maps = sHauntMaps_CeladonRooftop,
        .doneLine = sHauntDone_CeladonRooftop,
        .themeMask = (1 << TYPE_GRASS),
        .stand = {MAP_CELADON_CITY_DEPARTMENT_STORE_ROOF_DAY_HNS, 9, 8},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_CeladonRooftop),
    },
    [NOTABLE_HAUNT_FIGHTING_DOJO - 1] =
    {
        .name = sHauntName_FightingDojo,
        .maps = sHauntMaps_FightingDojo,
        .themeMask = (1 << TYPE_FIGHTING),
        .stand = {MAP_SAFFRON_CITY_FIGHTING_DOJO_HNS, 12, 10},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_FightingDojo),
    },
    [NOTABLE_HAUNT_DOJO_BACK_ROOM - 1] =
    {
        .name = sHauntName_DojoBackRoom,
        .maps = sHauntMaps_DojoBackRoom,
        .themeMask = (1 << TYPE_PSYCHIC),
        .stand = {MAP_SAFFRON_CITY_FIGHTING_DOJO_VIP_HNS, 5, 37},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_DiglettsCave),
        .wrongExitCount = ARRAY_COUNT(sHauntWrongExits_DiglettsCave),
    },
    [NOTABLE_HAUNT_SAFARI_ZONE - 1] =
    {
        .name = sHauntName_SafariZone,
        .maps = sHauntMaps_SafariZone,
        .themeMask = (1 << TYPE_NORMAL) | (1 << TYPE_POISON),
        .stand = {MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE_HNS, 8, 8},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_SafariZone),
    },
    [NOTABLE_HAUNT_SEAFOAM_ISLANDS - 1] =
    {
        .name = sHauntName_SeafoamIslands,
        .maps = sHauntMaps_SeafoamIslands,
        .themeMask = (1 << TYPE_ICE) | (1 << TYPE_WATER),
        .stand = {MAP_SEAFOAM_ISLANDS_1F, 8, 18},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_SeafoamIslands),
    },
    [NOTABLE_HAUNT_CINNABAR_SHORE - 1] =
    {
        .name = sHauntName_CinnabarShore,
        .maps = sHauntMaps_CinnabarShore,
        .themeMask = (1 << TYPE_FIRE),
        .stand = {MAP_CINNABAR_ISLAND, 16, 14},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_VictoryRoad),
        .wrongExitCount = ARRAY_COUNT(sHauntWrongExits_VictoryRoad),
    },
    [NOTABLE_HAUNT_CERULEAN_CAVE - 1] =
    {
        .name = sHauntName_CeruleanCave,
        .maps = sHauntMaps_CeruleanCave,
        .themeMask = (1 << TYPE_PSYCHIC),
        .stand = {MAP_CERULEAN_CAVE_1F_HNS, 36, 21},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_CeruleanCave),
    },
    [NOTABLE_HAUNT_INDIGO_PLATEAU - 1] =
    {
        .name = sHauntName_IndigoPlateau,
        .maps = sHauntMaps_IndigoPlateau,
        .themeMask = 0,
        .stand = {MAP_INDIGO_PLATEAU_POKEMON_CENTER_HNS, 24, 14},
        .buddy = {MAP_UNDEFINED, 0, 0},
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
        .mapCount = ARRAY_COUNT(sHauntMaps_IndigoPlateau),
    },
};
