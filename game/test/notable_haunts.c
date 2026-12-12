#include "global.h"
#include "event_data.h"
#include "notable_haunts.h"
#include "notable_haunt_talk.h"
#include "notable_handicap_battle.h"
#include "notable_trainers.h"
#include "trainer_rating.h"
#include "wayfarer_daily_slots.h"
#include "event_object_movement.h"
#include "follower_npc.h"
#include "load_save.h"
#include "save.h"
#include "gba/flash_internal.h"
#include "constants/heal_locations.h"
#include "constants/wayfarer_origin.h"
#include "notable_phone.h"
#include "constants/battle_partner.h"
#include "pokemon_storage_system.h"
#include "wayfarer_persistence.h"
#include "wayfarer_world.h"
#include "wayfarer_world_data.h"
#include "wayfarer_world_sim.h"
#include "constants/regions.h"
#include "constants/wayfarer_world.h"
#include "test/test.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/pokemon.h"
#include "constants/species.h"

#if IS_WAYFARER

// The haunt catalog and the haunts' saved state (the notable-haunts spec: "Haunts", "Saved state",
// "Load validation", "Test hooks and budgets").

static struct NotableHauntState *Haunts(void)
{
    return &gSaveBlock3Ptr->notableHaunts;
}

static void ResetHaunts(void)
{
    NotableHaunts_Reset();
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
}

// A placement in slot i: the haunt and its trainer.
static struct NotableHauntSlot *Place(u32 i, u8 haunt, u8 characterId)
{
    struct NotableHauntSlot *slot = &Haunts()->slots[i];

    memset(slot, 0, sizeof(*slot));
    slot->haunt = haunt;
    slot->characterId = characterId;
    return slot;
}

TEST("The haunt catalog is numbered in catalog order, Kanto's, Johto's, Hoenn's, then the islands', and tagged")
{
    u32 i;
    const struct NotableHaunt *haunt;

    EXPECT_EQ(NOTABLE_HAUNT_COUNT, 67);
    for (i = 1; i <= NOTABLE_HAUNT_COUNT; i++)
    {
        haunt = NotableHaunt_Get(i);
        EXPECT(haunt != NULL);
        EXPECT_EQ((u32)haunt->number, i);
        EXPECT_EQ((u32)haunt->region, i <= NOTABLE_HAUNT_LEAGUE_PLAZA     ? HAUNT_REGION_KANTO
                                    : i <= NOTABLE_HAUNT_MT_SILVER        ? HAUNT_REGION_JOHTO
                                    : i <= NOTABLE_HAUNT_BATTLE_FRONTIER  ? HAUNT_REGION_HOENN
                                    : i <= NOTABLE_HAUNT_TANOBY_RUINS     ? HAUNT_REGION_SEVII
                                                                          : HAUNT_REGION_ALOLA);
        EXPECT_EQ((u32)haunt->capacity, 1);
        EXPECT(haunt->name != NULL);
        EXPECT(haunt->mapCount >= 1);
        EXPECT(haunt->activities != 0);
        EXPECT(haunt->quest >= HAUNT_QUEST_WALK_WITH_ME && haunt->quest <= HAUNT_QUEST_HANDICAP);
    }
    EXPECT(NotableHaunt_Get(0) == NULL);
    EXPECT(NotableHaunt_Get(NOTABLE_HAUNT_COUNT + 1) == NULL);

    // Kanto's Handicap haunt: remote and elite, so the aloof trainers far enough ahead can reach it.
    haunt = NotableHaunt_Get(NOTABLE_HAUNT_LEAGUE_PLAZA);
    EXPECT_EQ((u32)haunt->quest, HAUNT_QUEST_HANDICAP);
    EXPECT_EQ((u32)haunt->eliteTR, 80);
    EXPECT_EQ((u32)haunt->setting, HAUNT_SETTING_REMOTE);
    EXPECT_EQ((u32)haunt->themeMask, (1u << TYPE_DRAGON) | (1u << TYPE_WATER));
    EXPECT_EQ((u32)haunt->activities, HAUNT_ACTIVITY_TRAIN | HAUNT_ACTIVITY_SIGHTSEE);
    EXPECT_EQ((u32)haunt->stand.map, MAP_ROUTE23_HNS);
    EXPECT_EQ((u32)haunt->stand.x, 6);
    EXPECT_EQ((u32)haunt->stand.y, 10);

    haunt = NotableHaunt_Get(NOTABLE_HAUNT_CERULEAN_CAPE);
    EXPECT_EQ((u32)haunt->quest, HAUNT_QUEST_LOST_SOMETHING);
    EXPECT_EQ((u32)haunt->lostSpotCount, 3);
    EXPECT_EQ((u32)haunt->lostSpots[1].tile.map, MAP_ROUTE25_HNS);
    EXPECT_EQ((u32)haunt->lostSpots[1].tile.x, 102);
    EXPECT_EQ((u32)haunt->lostSpots[1].tile.y, 22);
    EXPECT_EQ((u32)haunt->themeMask, 1u << TYPE_WATER);
    EXPECT_EQ((u32)haunt->hometown, HAUNT_HOMETOWN_CERULEAN);
    EXPECT_EQ((u32)haunt->setting, HAUNT_SETTING_REMOTE);
    EXPECT_EQ((u32)haunt->activities, HAUNT_ACTIVITY_RELAX | HAUNT_ACTIVITY_SIGHTSEE);

    haunt = NotableHaunt_Get(NOTABLE_HAUNT_DIGLETTS_CAVE);
    EXPECT_EQ((u32)haunt->quest, HAUNT_QUEST_WALK_WITH_ME);
    EXPECT(!haunt->bySea);
    EXPECT_EQ((u32)haunt->exit->tile.map, MAP_DIGLETTS_CAVE_ENTRANCE_SOUTH_HNS);
    EXPECT_EQ((u32)haunt->wrongExitCount, 1);
    EXPECT_EQ((u32)haunt->wrongExits[0].tile.map, MAP_DIGLETTS_CAVE_ENTRANCE_NORTH_HNS);

    haunt = NotableHaunt_Get(NOTABLE_HAUNT_VERMILION_HARBOUR);
    EXPECT(haunt->bySea);
    EXPECT(haunt->exit == NULL);
    EXPECT_EQ((u32)haunt->wrongExits[0].edge, HAUNT_EDGE_NORTH);

    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_VIRIDIAN_FOREST)->questArg, SPECIES_PIKACHU);
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_ROUTE_1)->questArg, HAUNT_ITEM_KIND_HEALING);
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_CELADON_ROOFTOP)->questArg, HAUNT_ITEM_KIND_DRINK);
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_INDIGO_PLATEAU)->themeMask, 0);
    EXPECT(NotableHaunt_Get(NOTABLE_HAUNT_CELADON_GAME_CORNER)->lossLine != NULL);
    EXPECT(NotableHaunt_Get(NOTABLE_HAUNT_SEAFOAM_ISLANDS)->lossLine == NULL);

    // Johto's: its elite haunt, its walks, and the quests the drafts changed.
    EXPECT_EQ(NOTABLE_HAUNT_CHERRYGROVE_CITY, NOTABLE_HAUNT_LEAGUE_PLAZA + 1);
    haunt = NotableHaunt_Get(NOTABLE_HAUNT_MT_SILVER);
    EXPECT_EQ((u32)haunt->quest, HAUNT_QUEST_ONE_ON_ONE);
    EXPECT_EQ((u32)haunt->eliteTR, 120);
    EXPECT_EQ((u32)haunt->setting, HAUNT_SETTING_REMOTE);
    EXPECT_EQ((u32)haunt->themeMask, (1u << TYPE_ICE) | (1u << TYPE_DARK) | (1u << TYPE_DRAGON));

    haunt = NotableHaunt_Get(NOTABLE_HAUNT_UNION_CAVE);
    EXPECT_EQ((u32)haunt->quest, HAUNT_QUEST_WALK_WITH_ME);
    EXPECT(!haunt->bySea);
    EXPECT_EQ((u32)haunt->exit->tile.map, MAP_UNION_CAVE_1F_HNS);
    EXPECT_EQ((u32)haunt->exit->tile.x, 32);
    EXPECT_EQ((u32)haunt->exit->tile.y, 45);
    EXPECT_EQ((u32)haunt->wrongExitCount, 3);

    haunt = NotableHaunt_Get(NOTABLE_HAUNT_OLIVINE_HARBOUR);
    EXPECT(haunt->bySea);
    EXPECT(haunt->exit == NULL);
    EXPECT_EQ((u32)haunt->hometown, HAUNT_HOMETOWN_OLIVINE);
    EXPECT_EQ((u32)haunt->wrongExits[0].edge, HAUNT_EDGE_NORTH);

    haunt = NotableHaunt_Get(NOTABLE_HAUNT_TOHJO_FALLS);
    EXPECT_EQ((u32)haunt->stand.map, MAP_TOHJO_FALLS_CAVERN_HNS);
    EXPECT_EQ((u32)haunt->stand.x, 64);
    EXPECT_EQ((u32)haunt->stand.y, 22);

    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_ILEX_FOREST)->questArg, SPECIES_PICHU);
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_MOOMOO_FARM)->questArg, HAUNT_ITEM_KIND_BERRY);
    EXPECT_EQ((u32)NotableHaunt_Get(NOTABLE_HAUNT_SPROUT_TOWER)->quest, HAUNT_QUEST_HANDICAP);
    EXPECT_EQ((u32)NotableHaunt_Get(NOTABLE_HAUNT_NATIONAL_PARK)->quest, HAUNT_QUEST_WANTED);
    EXPECT_EQ((u32)NotableHaunt_Get(NOTABLE_HAUNT_GOLDENROD_GAME_CORNER)->hometown, HAUNT_HOMETOWN_GOLDENROD);

    // Hoenn's: its two elite haunts, its walks, and the quests the audit changed.
    EXPECT_EQ(NOTABLE_HAUNT_OLDALE_TOWN, NOTABLE_HAUNT_MT_SILVER + 1);
    haunt = NotableHaunt_Get(NOTABLE_HAUNT_HOENN_VICTORY_ROAD);
    EXPECT_EQ((u32)haunt->quest, HAUNT_QUEST_ONE_ON_ONE);
    EXPECT_EQ((u32)haunt->eliteTR, 80);
    EXPECT_EQ((u32)haunt->themeMask, (1u << TYPE_FIGHTING) | (1u << TYPE_DRAGON) | (1u << TYPE_STEEL));
    haunt = NotableHaunt_Get(NOTABLE_HAUNT_BATTLE_FRONTIER);
    EXPECT_EQ((u32)haunt->quest, HAUNT_QUEST_SWAP_BATTLE);
    EXPECT_EQ((u32)haunt->eliteTR, 80);
    EXPECT_EQ((u32)haunt->setting, HAUNT_SETTING_PUBLIC);

    haunt = NotableHaunt_Get(NOTABLE_HAUNT_FIERY_PATH);
    EXPECT(!haunt->bySea);
    EXPECT_EQ((u32)haunt->exit->tile.map, MAP_FIERY_PATH);
    EXPECT_EQ((u32)haunt->exit->tile.y, 4);
    EXPECT_EQ((u32)haunt->wrongExitCount, 1);

    haunt = NotableHaunt_Get(NOTABLE_HAUNT_LILYCOVE_HARBOUR);
    EXPECT(haunt->bySea);
    EXPECT(haunt->exit == NULL);
    EXPECT_EQ((u32)haunt->wrongExitCount, 2);

    // Shoal Cave's high tide is a layout of the low-tide room, so the haunt lists that one map.
    haunt = NotableHaunt_Get(NOTABLE_HAUNT_SHOAL_CAVE);
    EXPECT_EQ((u32)haunt->mapCount, 1);
    EXPECT_EQ((u32)haunt->maps[0], MAP_SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM);
    // The Safari Zone's trainer stands in the Route 121 entrance; Wanted reads the zone's tables.
    haunt = NotableHaunt_Get(NOTABLE_HAUNT_HOENN_SAFARI_ZONE);
    EXPECT_EQ((u32)haunt->quest, HAUNT_QUEST_WANTED);
    EXPECT_EQ((u32)haunt->stand.map, MAP_ROUTE121_SAFARI_ZONE_ENTRANCE);
    EXPECT_EQ((u32)haunt->mapCount, 2);

    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_PETALBURG_WOODS)->questArg, SPECIES_WURMPLE);
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_GRANITE_CAVE)->questArg, SPECIES_MAWILE);
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_LAVARIDGE_HOT_SPRINGS)->questArg, HAUNT_ITEM_KIND_DRINK);
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_FORTREE_CITY)->questArg, HAUNT_ITEM_KIND_BERRY);
    EXPECT_EQ((u32)NotableHaunt_Get(NOTABLE_HAUNT_FORTREE_CITY)->hometown, HAUNT_HOMETOWN_FORTREE);
    EXPECT_EQ((u32)NotableHaunt_Get(NOTABLE_HAUNT_TRAINER_HILL)->quest, HAUNT_QUEST_HANDICAP);
    EXPECT_EQ((u32)NotableHaunt_Get(NOTABLE_HAUNT_MAUVILLE_GAME_CORNER)->lostSpotCount, 3);

    // The islands': six Sevii haunts, then two in Alola, none elite; the catches are slots that never evolve.
    EXPECT_EQ(NOTABLE_HAUNT_EMBER_SPA, NOTABLE_HAUNT_BATTLE_FRONTIER + 1);
    EXPECT_EQ(NOTABLE_HAUNT_AKALA_FOREST, NOTABLE_HAUNT_COUNT);
    for (i = NOTABLE_HAUNT_EMBER_SPA; i <= NOTABLE_HAUNT_AKALA_FOREST; i++)
        EXPECT_EQ((u32)NotableHaunt_Get(i)->eliteTR, 0);
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_CAPE_BRINK)->questArg, SPECIES_MORPEKO);
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_AKALA_FOREST)->questArg, SPECIES_ORICORIO_POM_POM);
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_MELEMELE_BEACH)->questArg, HAUNT_ITEM_KIND_DRINK);
    EXPECT_EQ((u32)NotableHaunt_Get(NOTABLE_HAUNT_TREASURE_BEACH)->lostSpotCount, 3);
    EXPECT_EQ((u32)NotableHaunt_Get(NOTABLE_HAUNT_TRAINER_TOWER)->quest, HAUNT_QUEST_COURIER);
    EXPECT_EQ((u32)NotableHaunt_Get(NOTABLE_HAUNT_TRAINER_TOWER)->stand.map, MAP_SEVEN_ISLAND_TRAINER_TOWER);
}

TEST("An elite haunt is active only from its gate TR")
{
    const struct NotableHaunt *victoryRoad = NotableHaunt_Get(NOTABLE_HAUNT_VICTORY_ROAD);
    const struct NotableHaunt *route1 = NotableHaunt_Get(NOTABLE_HAUNT_ROUTE_1);

    EXPECT_EQ((u32)victoryRoad->eliteTR, 80);
    EXPECT(!NotableHaunt_IsActive(victoryRoad, 79));
    EXPECT(NotableHaunt_IsActive(victoryRoad, 80));
    EXPECT(NotableHaunt_IsActive(route1, 0));
    EXPECT(!NotableHaunt_IsActive(NULL, 200));
    // Johto's gate is its own.
    EXPECT(!NotableHaunt_IsActive(NotableHaunt_Get(NOTABLE_HAUNT_MT_SILVER), 119));
    EXPECT(NotableHaunt_IsActive(NotableHaunt_Get(NOTABLE_HAUNT_MT_SILVER), 120));
    // Hoenn's two share Kanto's.
    EXPECT(!NotableHaunt_IsActive(NotableHaunt_Get(NOTABLE_HAUNT_HOENN_VICTORY_ROAD), 79));
    EXPECT(NotableHaunt_IsActive(NotableHaunt_Get(NOTABLE_HAUNT_BATTLE_FRONTIER), 80));
}

TEST("The haunt state packs into 105 bytes of SaveBlock3")
{
    struct NotableHauntSlot slot = {0};

    EXPECT_EQ(sizeof(struct NotableHauntState), 105);
    EXPECT_EQ(sizeof(struct NotableHauntSlot), 3);
    // Every field reaches its full width without spilling into the next.
    slot.haunt = 127;
    slot.characterId = 63;
    slot.search = HAUNT_SEARCH_FOUND;
    EXPECT_EQ((u32)slot.haunt, 127);
    EXPECT_EQ((u32)slot.characterId, 63);
    EXPECT_EQ((u32)slot.search, HAUNT_SEARCH_FOUND);
    EXPECT_EQ((u32)slot.claimed, 0);
    EXPECT_EQ((u32)slot.asked, 0);
}

TEST("New Game saves every open slot free and every counter and bit clear")
{
    u32 i;
    const u8 *bytes = (const u8 *)Haunts();

    memset(Haunts(), 0xA5, sizeof(*Haunts()));
    WayfarerInitPersistentState();
    for (i = 0; i < sizeof(*Haunts()); i++)
        EXPECT_EQ(bytes[i], 0);
    EXPECT(NotableHaunts_IsValid());
}

TEST("Reward counters, eggs and handicap bits keep each trainer's own value")
{
    u8 characterId;

    ResetHaunts();
    for (characterId = 1; characterId <= NOTABLE_HAUNT_TRAINER_COUNT; characterId++)
    {
        NotableHaunts_SetRewardCounter(characterId, characterId % 16);
        NotableHaunts_SetEggsGiven(characterId, 15 - characterId % 16);
    }
    for (characterId = 1; characterId <= NOTABLE_HAUNT_TRAINER_COUNT; characterId++)
    {
        EXPECT_EQ(NotableHaunts_GetRewardCounter(characterId), characterId % 16);
        EXPECT_EQ(NotableHaunts_GetEggsGiven(characterId), 15 - characterId % 16);
    }
    NotableHaunts_SetRewardCounter(NOTABLE_TRAINER_BROCK, 99);
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_BROCK), NOTABLE_HAUNT_COUNTER_MAX);
    // Out of range ids are never written.
    NotableHaunts_SetRewardCounter(0, 5);
    NotableHaunts_SetRewardCounter(NOTABLE_HAUNT_TRAINER_COUNT + 1, 5);
    EXPECT_EQ(NotableHaunts_GetRewardCounter(0), 0);
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_HAUNT_TRAINER_COUNT + 1), 0);

    ResetHaunts();
    NotableHaunts_SetEggsGiven(NOTABLE_TRAINER_MISTY, 1);
    NotableHaunts_SetEggOutstanding(NOTABLE_TRAINER_MISTY, TRUE);
    EXPECT(NotableHaunts_IsEggOutstanding(NOTABLE_TRAINER_MISTY));
    EXPECT(!NotableHaunts_IsEggOutstanding(NOTABLE_TRAINER_BROCK));
    NotableHaunts_RecordHandicap(NOTABLE_TRAINER_BRUNO, FALSE);
    NotableHaunts_RecordHandicap(NOTABLE_TRAINER_DRAKE, TRUE);
    EXPECT(NotableHaunts_HandicapAttempted(NOTABLE_TRAINER_BRUNO));
    EXPECT(!NotableHaunts_HandicapBeaten(NOTABLE_TRAINER_BRUNO));
    EXPECT(NotableHaunts_HandicapAttempted(NOTABLE_TRAINER_DRAKE));
    EXPECT(NotableHaunts_HandicapBeaten(NOTABLE_TRAINER_DRAKE));
    EXPECT(NotableHaunts_IsValid());
}

TEST("Load validation accepts placements with their per-placement bits")
{
    struct NotableHauntSlot *slot;

    ResetHaunts();
    slot = Place(0, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY);
    slot->search = HAUNT_SEARCH_FOUND;
    slot = Place(1, NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_ERIKA);
    slot->asked = TRUE;
    slot = Place(2, NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLAINE);
    slot->owed = TRUE;
    slot->followUp = TRUE;
    slot = Place(3, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_NONE);   // open today, nobody fits
    slot->claimed = TRUE;
    Place(15, NOTABLE_HAUNT_INDIGO_PLATEAU, NOTABLE_TRAINER_BLUE);
    Haunts()->courier.active = TRUE;
    Haunts()->courier.sender = NOTABLE_TRAINER_BROCK;
    Haunts()->courier.recipient = NOTABLE_TRAINER_FALKNER;
    Haunts()->courier.trail = TRUE;
    EXPECT(NotableHaunts_OnLoad());
    EXPECT_EQ((u32)Haunts()->slots[0].search, HAUNT_SEARCH_FOUND);
    EXPECT(Haunts()->slots[1].asked);
    EXPECT(Haunts()->slots[2].owed);
    EXPECT(Haunts()->courier.active);
}

TEST("Load validation clears the quest in progress, and a swap's or a handicap's flags")
{
    ResetHaunts();
    Haunts()->questInProgress.haunt = NOTABLE_HAUNT_DIGLETTS_CAVE;
    Haunts()->questInProgress.kind = HAUNT_IN_PROGRESS_WALK;
    EXPECT(NotableHaunts_IsValid());
    EXPECT(NotableHaunts_OnLoad());
    EXPECT_EQ((u32)Haunts()->questInProgress.haunt, 0);
    EXPECT_EQ((u32)Haunts()->questInProgress.kind, HAUNT_IN_PROGRESS_NONE);

    Haunts()->questInProgress.haunt = NOTABLE_HAUNT_FIGHTING_DOJO;
    Haunts()->questInProgress.kind = HAUNT_IN_PROGRESS_SWAP_BATTLE;
    FlagSet(FLAG_DISABLE_EXP_GAIN);
    FlagSet(FLAG_NO_WHITEOUT);
    EXPECT(NotableHaunts_OnLoad());
    EXPECT(!FlagGet(FLAG_DISABLE_EXP_GAIN));
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    EXPECT_EQ((u32)Haunts()->questInProgress.kind, HAUNT_IN_PROGRESS_NONE);

    // A Handicap battle sets only the whiteout flag, and its attempt stays unspent.
    Haunts()->questInProgress.haunt = NOTABLE_HAUNT_FIGHTING_DOJO;
    Haunts()->questInProgress.kind = HAUNT_IN_PROGRESS_HANDICAP;
    EXPECT(NotableHaunts_IsValid());
    FlagSet(FLAG_DISABLE_EXP_GAIN);
    FlagSet(FLAG_NO_WHITEOUT);
    EXPECT(NotableHaunts_OnLoad());
    EXPECT(FlagGet(FLAG_DISABLE_EXP_GAIN));
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    EXPECT_EQ((u32)Haunts()->questInProgress.kind, HAUNT_IN_PROGRESS_NONE);
    EXPECT(!NotableHaunts_HandicapAttempted(NOTABLE_TRAINER_BROCK));
    FlagClear(FLAG_DISABLE_EXP_GAIN);
}

TEST("Load validation prunes what the catalog and the registry no longer hold")
{
    struct NotableHauntSlot *slot;

    ResetHaunts();
    // A haunt number past the catalog frees its slot.
    slot = Place(0, NOTABLE_HAUNT_COUNT + 1, NOTABLE_TRAINER_BROCK);
    slot->claimed = TRUE;
    // Bits the haunt's quest doesn't use are cleared.
    slot = Place(2, NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_MISTY);
    slot->search = HAUNT_SEARCH_SEARCHING;
    slot->asked = TRUE;
    slot->owed = TRUE;
    // Padding past the last trainer is cleared.
    Haunts()->eggOutstanding[sizeof(Haunts()->eggOutstanding) - 1] = 0xC0;
    Haunts()->handicapAttempted[sizeof(Haunts()->handicapAttempted) - 1] = 0x80;
    // A parcel from Tate & Liza, who are never placed, is settled.
    Haunts()->courier.active = TRUE;
    Haunts()->courier.sender = NOTABLE_TRAINER_TATE_LIZA;
    Haunts()->courier.recipient = NOTABLE_TRAINER_BROCK;
    Haunts()->courier.trail = TRUE;

    EXPECT(!NotableHaunts_IsValid());
    EXPECT(NotableHaunts_OnLoad());
    EXPECT_EQ((u32)Haunts()->slots[0].haunt, 0);
    EXPECT_EQ((u32)Haunts()->slots[0].claimed, 0);
    EXPECT_EQ((u32)Haunts()->slots[2].characterId, NOTABLE_TRAINER_MISTY);
    EXPECT_EQ((u32)Haunts()->slots[2].search, HAUNT_SEARCH_NONE);
    EXPECT(!Haunts()->slots[2].asked);
    EXPECT(!Haunts()->slots[2].owed);
    EXPECT_EQ((u32)Haunts()->eggOutstanding[sizeof(Haunts()->eggOutstanding) - 1], 0);
    EXPECT_EQ((u32)Haunts()->handicapAttempted[sizeof(Haunts()->handicapAttempted) - 1], 0);
    EXPECT(!Haunts()->courier.active);
    EXPECT_EQ((u32)Haunts()->courier.sender, 0);
    EXPECT_EQ((u32)Haunts()->courier.trail, 0);
}

TEST("Load validation refuses a duplicated haunt, a duplicated or unknown placed character")
{
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK);
    Place(5, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_MISTY);
    EXPECT(!NotableHaunts_OnLoad());

    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK);
    Place(5, NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_BROCK);
    EXPECT(!NotableHaunts_OnLoad());

    // A placement naming a character outside the registry.
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_HAUNT_TRAINER_COUNT + 1);
    EXPECT(!NotableHaunts_OnLoad());

    // Two empty haunts are fine.
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_NONE);
    Place(5, NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_NONE);
    EXPECT(NotableHaunts_OnLoad());
}

TEST("Load validation refuses per-placement bits where they can't be")
{
    struct NotableHauntSlot *slot;

    // A free slot is all zero.
    ResetHaunts();
    Haunts()->slots[0].followUp = TRUE;
    EXPECT(!NotableHaunts_OnLoad());

    // Never the unused fourth search value.
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY)->search = 3;
    EXPECT(!NotableHaunts_OnLoad());

    // No search at an empty haunt, nor with the claim bit set.
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_NONE)->search = HAUNT_SEARCH_SEARCHING;
    EXPECT(!NotableHaunts_OnLoad());
    ResetHaunts();
    slot = Place(0, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY);
    slot->search = HAUNT_SEARCH_FOUND;
    slot->claimed = TRUE;
    EXPECT(!NotableHaunts_OnLoad());

    // No asked bit with the claim bit set.
    ResetHaunts();
    slot = Place(0, NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_ERIKA);
    slot->asked = TRUE;
    slot->claimed = TRUE;
    EXPECT(!NotableHaunts_OnLoad());

    // An owed bit never at an empty haunt.
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_NONE)->owed = TRUE;
    EXPECT(!NotableHaunts_OnLoad());

    // A follow-up bit never at an empty haunt.
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_NONE)->followUp = TRUE;
    EXPECT(!NotableHaunts_OnLoad());
}

TEST("Load validation checks the per-trainer bits and the courier state")
{
    // A beaten bit needs the attempted bit.
    ResetHaunts();
    Haunts()->handicapBeaten[0] = 1;
    EXPECT(!NotableHaunts_OnLoad());

    // An outstanding egg needs a count.
    ResetHaunts();
    NotableHaunts_SetEggOutstanding(NOTABLE_TRAINER_MISTY, TRUE);
    EXPECT(!NotableHaunts_OnLoad());
    NotableHaunts_SetEggsGiven(NOTABLE_TRAINER_MISTY, 1);
    EXPECT(NotableHaunts_OnLoad());

    // An active parcel goes between two different trainers.
    ResetHaunts();
    Haunts()->courier.active = TRUE;
    Haunts()->courier.sender = NOTABLE_TRAINER_BROCK;
    Haunts()->courier.recipient = NOTABLE_TRAINER_BROCK;
    EXPECT(!NotableHaunts_OnLoad());

    // An inactive courier state is all zero.
    ResetHaunts();
    Haunts()->courier.trail = TRUE;
    EXPECT(!NotableHaunts_OnLoad());
    ResetHaunts();
    Haunts()->courier.recipient = NOTABLE_TRAINER_MISTY;
    EXPECT(!NotableHaunts_OnLoad());
}

TEST("World progress reads the player's TR unless the test hook pins it")
{
    ResetHaunts();
    SetTrainerRating(30);
    EXPECT_EQ(NotableHaunts_GetWorldProgress(), GetTrainerRating());
    gDailySlotsDebugWorldProgress = 120;
    gDailySlotsDebugFlags |= DAILY_DEBUG_WORLD_PROGRESS;
    EXPECT_EQ(NotableHaunts_GetWorldProgress(), 120);
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
    EXPECT_EQ(NotableHaunts_GetWorldProgress(), GetTrainerRating());
}

TEST("Placement: the saved placement answers who holds which open haunt")
{
    u8 open[NOTABLE_HAUNT_OPEN_SLOTS];

    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_JANINE);
    Place(1, NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_BUGSY);
    Place(2, NOTABLE_HAUNT_MT_MOON_OUTSIDE, 0);
    EXPECT_EQ(NotableHaunts_GetOpenHaunts(open), 3);
    EXPECT_EQ(open[0], NOTABLE_HAUNT_ROUTE_1);
    EXPECT_EQ(open[2], NOTABLE_HAUNT_MT_MOON_OUTSIDE);
    EXPECT(NotableHaunts_IsOpen(NOTABLE_HAUNT_MT_MOON_OUTSIDE));
    EXPECT(!NotableHaunts_IsOpen(NOTABLE_HAUNT_VIRIDIAN_CITY));
    EXPECT(!NotableHaunts_IsOpen(0));
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_ROUTE_1), NOTABLE_TRAINER_JANINE);
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_MT_MOON_OUTSIDE), 0);
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_VIRIDIAN_CITY), 0);
    EXPECT_EQ(NotableHaunts_GetCharacterHaunt(NOTABLE_TRAINER_BUGSY), NOTABLE_HAUNT_VIRIDIAN_FOREST);
    EXPECT_EQ(NotableHaunts_GetCharacterHaunt(NOTABLE_TRAINER_BROCK), 0);
    EXPECT_EQ(NotableHaunts_GetCharacterHaunt(0), 0);
    EXPECT_EQ(NotableHaunts_GetOpenHauntOnMap(MAP_ROUTE1_HNS), NOTABLE_HAUNT_ROUTE_1);
    EXPECT_EQ(NotableHaunts_GetOpenHauntOnMap(MAP_VIRIDIAN_CITY_HNS), 0);
}

TEST("Placement: per-placement bits follow their quest, and a closed or empty haunt keeps none")
{
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_BROCK);     // Lost something
    Place(1, NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_BUGSY);     // Catch me one
    Place(2, NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE);       // Trade
    Place(3, NOTABLE_HAUNT_ROUTE_1, 0);                                 // empty today

    NotableHaunts_SetSearch(NOTABLE_HAUNT_MT_MOON_OUTSIDE, HAUNT_SEARCH_SEARCHING);
    EXPECT_EQ(NotableHaunts_GetSearch(NOTABLE_HAUNT_MT_MOON_OUTSIDE), HAUNT_SEARCH_SEARCHING);
    NotableHaunts_SetSearch(NOTABLE_HAUNT_VIRIDIAN_FOREST, HAUNT_SEARCH_SEARCHING);
    EXPECT_EQ(NotableHaunts_GetSearch(NOTABLE_HAUNT_VIRIDIAN_FOREST), HAUNT_SEARCH_NONE);
    NotableHaunts_SetAsked(NOTABLE_HAUNT_VIRIDIAN_FOREST, TRUE);
    EXPECT(NotableHaunts_IsAsked(NOTABLE_HAUNT_VIRIDIAN_FOREST));
    NotableHaunts_SetOwed(NOTABLE_HAUNT_CINNABAR_SHORE, TRUE);
    EXPECT(NotableHaunts_IsOwed(NOTABLE_HAUNT_CINNABAR_SHORE));
    NotableHaunts_SetOwed(NOTABLE_HAUNT_MT_MOON_OUTSIDE, TRUE);
    EXPECT(!NotableHaunts_IsOwed(NOTABLE_HAUNT_MT_MOON_OUTSIDE));
    NotableHaunts_SetFollowUp(NOTABLE_HAUNT_ROUTE_1, TRUE);
    EXPECT(!NotableHaunts_IsFollowUp(NOTABLE_HAUNT_ROUTE_1));
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_ROUTE_1);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROUTE_1));
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_VIRIDIAN_CITY);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_VIRIDIAN_CITY));

    // Claiming ends a search and an ask, and nothing restarts them on this placement.
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_MT_MOON_OUTSIDE);
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_VIRIDIAN_FOREST);
    EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_MT_MOON_OUTSIDE));
    EXPECT_EQ(NotableHaunts_GetSearch(NOTABLE_HAUNT_MT_MOON_OUTSIDE), HAUNT_SEARCH_NONE);
    EXPECT(!NotableHaunts_IsAsked(NOTABLE_HAUNT_VIRIDIAN_FOREST));
    NotableHaunts_SetSearch(NOTABLE_HAUNT_MT_MOON_OUTSIDE, HAUNT_SEARCH_SEARCHING);
    EXPECT_EQ(NotableHaunts_GetSearch(NOTABLE_HAUNT_MT_MOON_OUTSIDE), HAUNT_SEARCH_NONE);
    EXPECT(NotableHaunts_IsValid());
}

// --- Placement against the worked examples ----------------------------------------------------------------------

// Kanto's badges in story order, as the worked examples count them.
static const u8 sKantoBadgeOrder[] =
{
    NOTABLE_TRAINER_BROCK, NOTABLE_TRAINER_MISTY, NOTABLE_TRAINER_LT_SURGE, NOTABLE_TRAINER_ERIKA,
    NOTABLE_TRAINER_JANINE, NOTABLE_TRAINER_SABRINA, NOTABLE_TRAINER_BLAINE, NOTABLE_TRAINER_GIOVANNI,
};

static u16 BadgeFlag(u8 characterId)
{
    const struct NotableHauntBadge *badge = &gNotableHauntHometownBadges[NotableHaunts_GetTrainerHometown(characterId)];

    return (badge->region == REGION_JOHTO ? FLAG_BADGE01_GET : FLAG_BADGE09_GET) + badge->index;
}

static u16 GymObjectFlag(u8 slot)
{
    const struct WayfarerWorldTrainer *trainer = &gWayfarerWorldTrainers[slot];
    u16 map = WorldSim_NodeMap(trainer->gymNode);

    return GetObjectEventFlagIdByLocalIdAndMap(trainer->leaderLocalId, map & 0xFF, map >> 8);
}

// Giovanni's finale prerequisites met (his Viridian Gym copy shows) or not (as on a new save).
static void SetGiovanniAtGym(bool8 atGym)
{
    if (atGym)
    {
        FlagSet(FLAG_SILPH_LIBERATED_HNS);
        FlagSet(FLAG_CELADON_ROCKET_HIDEOUT_SILPH_SCOPE_RECEIVED_HNS);
    }
    else
    {
        FlagClear(FLAG_SILPH_LIBERATED_HNS);
        FlagClear(FLAG_CELADON_ROCKET_HIDEOUT_SILPH_SCOPE_RECEIVED_HNS);
    }
    FlagClear(FLAG_VIRIDIAN_GIOVANNI_DEPARTED_HNS);
}

// A save at a badge count of the worked examples: Kanto's first badges won in story order, and Giovanni's Gym
// object hidden until his finale (as on a new save).
static void SetKantoBadges(u32 count)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sKantoBadgeOrder); i++)
    {
        if (i < count)
            FlagSet(BadgeFlag(sKantoBadgeOrder[i]));
        else
            FlagClear(BadgeFlag(sKantoBadgeOrder[i]));
    }
    SetGiovanniAtGym(FALSE);
}

// Johto's and Hoenn's badges in story order: with Kanto's, the Johto worked examples' "N badges", N in each
// region's order at once.
static const u8 sJohtoBadgeOrder[] =
{
    NOTABLE_TRAINER_FALKNER, NOTABLE_TRAINER_BUGSY, NOTABLE_TRAINER_WHITNEY, NOTABLE_TRAINER_MORTY,
    NOTABLE_TRAINER_CHUCK, NOTABLE_TRAINER_JASMINE, NOTABLE_TRAINER_PRYCE, NOTABLE_TRAINER_CLAIR,
};

static const u8 sHoennBadgeOrder[] =
{
    NOTABLE_TRAINER_ROXANNE, NOTABLE_TRAINER_BRAWLY, NOTABLE_TRAINER_WATTSON, NOTABLE_TRAINER_FLANNERY,
    NOTABLE_TRAINER_NORMAN, NOTABLE_TRAINER_WINONA, NOTABLE_TRAINER_TATE_LIZA, NOTABLE_TRAINER_JUAN,
};

static void SetBadge(u8 characterId, bool8 held)
{
    const struct NotableHauntBadge *badge = &gNotableHauntHometownBadges[NotableHaunts_GetTrainerHometown(characterId)];

    SetBadgeStateForRegion(badge->region, badge->index, held);
}

// A save at a Johto worked example's badge count: the first `count` badges of each region, the Radio Tower quiz
// solved, Jasmine back at her Gym, and Giovanni's Gym object hidden (as for Kanto's).
static void SetBadgesInEachRegion(u32 count)
{
    u32 i;

    SetKantoBadges(count > 8 ? 8 : count);
    for (i = 0; i < 8; i++)
    {
        SetBadge(sJohtoBadgeOrder[i], i < count);
        SetBadge(sHoennBadgeOrder[i], i < count);
    }
    FlagSet(FLAG_ENABLE_RADIO);
    FlagClear(FLAG_HIDE_OLIVINE_CITY_GYM_JASMINE);
}

// How many of the placement's open haunts lie in [first, last].
static u32 OpenBetween(const struct NotableHauntPlacement *placement, u8 first, u8 last)
{
    u32 i, n = 0;

    for (i = 0; i < placement->count; i++)
        n += placement->haunt[i] >= first && placement->haunt[i] <= last;
    return n;
}

static u32 WorldProgressAt(u32 badges)
{
    return badges <= 8 ? badges * 10 : 80 + (badges - 8) * 5;
}

// Today's placement as computed, at a haunt: its trainer, 0 when open and empty, or 0xFF when closed.
static u8 HeldAt(const struct NotableHauntPlacement *placement, u8 haunt)
{
    u32 i;

    for (i = 0; i < placement->count; i++)
    {
        if (placement->haunt[i] == haunt)
            return placement->characterId[i];
    }
    return 0xFF;
}

#define CLOSED 0xFF

struct HauntScene
{
    u16 day;
    u8 badges;
    u8 haunt;
    u8 characterId;
};

// The scenes the Kanto worked examples quote: the day, the badges, and who holds the haunt (tools/notable_haunts/
// test_placement.py checks the same scenes, and their weights, against the host mirror).
static const struct HauntScene sHauntScenes[] =
{
    // A new save's first open day for Route 1 (Giovanni's Gym copy hidden: he may stand next door to it).
    {4, 0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BUGSY},
    {4, 0, NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_GIOVANNI},
    {10, 2, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_JANINE},
    {11, 2, NOTABLE_HAUNT_ROUTE_1, CLOSED},
    {11, 2, NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_BUGSY},
    {11, 2, NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK},
    {12, 2, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_JANINE},
    {22, 5, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_DRAKE},
    {6, 1, NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_MISTY},
    {6, 1, NOTABLE_HAUNT_SAFARI_ZONE, NOTABLE_TRAINER_BROCK},
    {6, 1, NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_GIOVANNI},
    {21, 3, NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK},
    {21, 3, NOTABLE_HAUNT_VERMILION_HARBOUR, NOTABLE_TRAINER_MISTY},
    {21, 3, NOTABLE_HAUNT_CELADON_GAME_CORNER, NOTABLE_TRAINER_BLAINE},
    {22, 3, NOTABLE_HAUNT_VERMILION_HARBOUR, NOTABLE_TRAINER_LT_SURGE},
    {23, 3, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY},
    {23, 3, NOTABLE_HAUNT_CELADON_ROOFTOP, NOTABLE_TRAINER_BROCK},
    {36, 5, NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_DRAKE},
    {8, 2, NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_GIOVANNI},
    {26, 2, NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_BROCK},
    {7, 2, NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BRAWLY},
    {8, 5, NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BRUNO},
    {37, 3, NOTABLE_HAUNT_POWER_PLANT, NOTABLE_TRAINER_LT_SURGE},
    {38, 3, NOTABLE_HAUNT_POWER_PLANT, CLOSED},
    {39, 3, NOTABLE_HAUNT_POWER_PLANT, CLOSED},
    {40, 3, NOTABLE_HAUNT_POWER_PLANT, NOTABLE_TRAINER_LT_SURGE},
    {37, 3, NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_ERIKA},
    {43, 3, NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_ERIKA},
    {47, 3, NOTABLE_HAUNT_SAFARI_ZONE, NOTABLE_TRAINER_ERIKA},
    {49, 3, NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_JANINE},
    {13, 3, NOTABLE_HAUNT_VERMILION_HARBOUR, NOTABLE_TRAINER_LT_SURGE},
    {4, 1, NOTABLE_HAUNT_CELADON_ROOFTOP, NOTABLE_TRAINER_BROCK},
    {16, 4, NOTABLE_HAUNT_CELADON_ROOFTOP, NOTABLE_TRAINER_ERIKA},
    {9, 1, NOTABLE_HAUNT_FIGHTING_DOJO, NOTABLE_TRAINER_BRAWLY},
    {50, 4, NOTABLE_HAUNT_FIGHTING_DOJO, NOTABLE_TRAINER_BRUNO},
    {7, 8, NOTABLE_HAUNT_DOJO_BACK_ROOM, NOTABLE_TRAINER_SABRINA},
    {25, 8, NOTABLE_HAUNT_DOJO_BACK_ROOM, NOTABLE_TRAINER_WILL},
    {46, 4, NOTABLE_HAUNT_SAFARI_ZONE, NOTABLE_TRAINER_ERIKA},
    {54, 5, NOTABLE_HAUNT_SAFARI_ZONE, NOTABLE_TRAINER_JANINE},
    {5, 5, NOTABLE_HAUNT_SEAFOAM_ISLANDS, NOTABLE_TRAINER_LORELEI},
    {30, 5, NOTABLE_HAUNT_SEAFOAM_ISLANDS, NOTABLE_TRAINER_DRAKE},
    {9, 5, NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE},
    {26, 6, NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE},
    {57, 8, NOTABLE_HAUNT_VICTORY_ROAD, NOTABLE_TRAINER_BRAWLY},
    {70, 8, NOTABLE_HAUNT_VICTORY_ROAD, NOTABLE_TRAINER_BRUNO},
    {13, 12, NOTABLE_HAUNT_CERULEAN_CAVE, NOTABLE_TRAINER_SABRINA},
    {23, 12, NOTABLE_HAUNT_CERULEAN_CAVE, NOTABLE_TRAINER_STEVEN},
    {8, 8, NOTABLE_HAUNT_INDIGO_PLATEAU, NOTABLE_TRAINER_MISTY},
    {36, 8, NOTABLE_HAUNT_INDIGO_PLATEAU, NOTABLE_TRAINER_BLUE},
    {36, 8, NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_BROCK},
    {5, 8, NOTABLE_HAUNT_LEAGUE_PLAZA, NOTABLE_TRAINER_STEVEN},
    {7, 8, NOTABLE_HAUNT_LEAGUE_PLAZA, CLOSED},
    {12, 12, NOTABLE_HAUNT_LEAGUE_PLAZA, NOTABLE_TRAINER_WALLACE},
    {5, 18, NOTABLE_HAUNT_LEAGUE_PLAZA, NOTABLE_TRAINER_LANCE},
    {6, 18, NOTABLE_HAUNT_LEAGUE_PLAZA, NOTABLE_TRAINER_WALLACE},
    {5, 21, NOTABLE_HAUNT_LEAGUE_PLAZA, NOTABLE_TRAINER_LANCE},
};

TEST("Placement reproduces the Kanto worked examples' scenes")
{
    struct NotableHauntPlacement placement;
    u32 i;

    ResetHaunts();
    for (i = 0; i < ARRAY_COUNT(sHauntScenes); i++)
    {
        const struct HauntScene *scene = &sHauntScenes[i];

        SetKantoBadges(scene->badges > 8 ? 8 : scene->badges);
        NotableHaunts_ComputePlacement(scene->day, WorldProgressAt(scene->badges), &placement);
        EXPECT_EQ(HeldAt(&placement, scene->haunt), scene->characterId);
    }
}

// The scenes the Johto worked examples quote, at their badges in each region's order at once (NOTABLE_TRAINER_NONE
// for a haunt open with no one); test_placement.py's JOHTO_SCENES checks the same, with their weights.
static const struct HauntScene sJohtoHauntScenes[] =
{
    {43, 1, NOTABLE_HAUNT_CHERRYGROVE_CITY, NOTABLE_TRAINER_WHITNEY},
    {43, 1, NOTABLE_HAUNT_TRAINER_SCHOOL, NOTABLE_TRAINER_FALKNER},
    {213, 4, NOTABLE_HAUNT_CHERRYGROVE_CITY, NOTABLE_TRAINER_WHITNEY},
    {213, 4, NOTABLE_HAUNT_OLIVINE_CAFE, NOTABLE_TRAINER_MISTY},
    {45, 1, NOTABLE_HAUNT_TRAINER_SCHOOL, NOTABLE_TRAINER_FALKNER},
    {148, 2, NOTABLE_HAUNT_TRAINER_SCHOOL, NOTABLE_TRAINER_BLUE},
    {296, 8, NOTABLE_HAUNT_TRAINER_SCHOOL, NOTABLE_TRAINER_WILL},
    {11, 0, NOTABLE_HAUNT_SPROUT_TOWER, NOTABLE_TRAINER_DRAKE},
    {18, 1, NOTABLE_HAUNT_SPROUT_TOWER, NOTABLE_TRAINER_DRAKE},
    {26, 2, NOTABLE_HAUNT_SPROUT_TOWER, NOTABLE_TRAINER_NONE},
    {18, 0, NOTABLE_HAUNT_UNION_CAVE, NOTABLE_TRAINER_JASMINE},
    {77, 2, NOTABLE_HAUNT_UNION_CAVE, NOTABLE_TRAINER_CHUCK},
    {128, 5, NOTABLE_HAUNT_UNION_CAVE, NOTABLE_TRAINER_DRAKE},
    {38, 1, NOTABLE_HAUNT_RUINS_OF_ALPH, NOTABLE_TRAINER_BLUE},
    {47, 3, NOTABLE_HAUNT_RUINS_OF_ALPH, NOTABLE_TRAINER_MISTY},
    {61, 8, NOTABLE_HAUNT_RUINS_OF_ALPH, NOTABLE_TRAINER_WILL},
    {44, 1, NOTABLE_HAUNT_ILEX_FOREST, NOTABLE_TRAINER_MORTY},
    {44, 2, NOTABLE_HAUNT_ILEX_FOREST, NOTABLE_TRAINER_BUGSY},
    {71, 2, NOTABLE_HAUNT_ILEX_FOREST, NOTABLE_TRAINER_BUGSY},
    {48, 5, NOTABLE_HAUNT_ILEX_FOREST, NOTABLE_TRAINER_KOGA},
    {5, 1, NOTABLE_HAUNT_ROUTE34_DAYCARE, NOTABLE_TRAINER_FALKNER},
    {22, 2, NOTABLE_HAUNT_ROUTE34_DAYCARE, NOTABLE_TRAINER_FALKNER},
    {37, 3, NOTABLE_HAUNT_ROUTE34_DAYCARE, NOTABLE_TRAINER_WHITNEY},
    {44, 3, NOTABLE_HAUNT_ROUTE34_DAYCARE, NOTABLE_TRAINER_WHITNEY},
    {25, 2, NOTABLE_HAUNT_GOLDENROD_GAME_CORNER, NOTABLE_TRAINER_NONE},
    {27, 2, NOTABLE_HAUNT_GOLDENROD_GAME_CORNER, NOTABLE_TRAINER_FALKNER},
    {41, 3, NOTABLE_HAUNT_GOLDENROD_GAME_CORNER, NOTABLE_TRAINER_WHITNEY},
    {5, 1, NOTABLE_HAUNT_NATIONAL_PARK, NOTABLE_TRAINER_WHITNEY},
    {17, 3, NOTABLE_HAUNT_NATIONAL_PARK, NOTABLE_TRAINER_BUGSY},
    {28, 3, NOTABLE_HAUNT_NATIONAL_PARK, NOTABLE_TRAINER_WHITNEY},
    {24, 2, NOTABLE_HAUNT_BURNED_TOWER, NOTABLE_TRAINER_BROCK},
    {25, 2, NOTABLE_HAUNT_BURNED_TOWER, CLOSED},
    {30, 2, NOTABLE_HAUNT_BURNED_TOWER, NOTABLE_TRAINER_BLUE},
    {37, 4, NOTABLE_HAUNT_BURNED_TOWER, NOTABLE_TRAINER_MORTY},
    {38, 4, NOTABLE_HAUNT_BURNED_TOWER, CLOSED},
    {12, 1, NOTABLE_HAUNT_MOOMOO_FARM, NOTABLE_TRAINER_FALKNER},
    {16, 1, NOTABLE_HAUNT_MOOMOO_FARM, NOTABLE_TRAINER_WHITNEY},
    {51, 4, NOTABLE_HAUNT_MOOMOO_FARM, NOTABLE_TRAINER_PRYCE},
    {7, 0, NOTABLE_HAUNT_OLIVINE_HARBOUR, NOTABLE_TRAINER_FALKNER},
    {32, 2, NOTABLE_HAUNT_OLIVINE_HARBOUR, NOTABLE_TRAINER_CHUCK},
    {56, 6, NOTABLE_HAUNT_OLIVINE_HARBOUR, NOTABLE_TRAINER_JASMINE},
    {8, 2, NOTABLE_HAUNT_OLIVINE_CAFE, NOTABLE_TRAINER_CHUCK},
    {130, 6, NOTABLE_HAUNT_OLIVINE_CAFE, NOTABLE_TRAINER_JASMINE},
    {19, 0, NOTABLE_HAUNT_OLIVINE_CAFE, NOTABLE_TRAINER_WHITNEY},
    {11, 3, NOTABLE_HAUNT_CIANWOOD_SHORE, NOTABLE_TRAINER_BRAWLY},
    {7, 6, NOTABLE_HAUNT_CIANWOOD_SHORE, NOTABLE_TRAINER_CHUCK},
    {40, 3, NOTABLE_HAUNT_JOHTO_SAFARI_ZONE, NOTABLE_TRAINER_FALKNER},
    {43, 8, NOTABLE_HAUNT_JOHTO_SAFARI_ZONE, NOTABLE_TRAINER_PRYCE},
    {21, 2, NOTABLE_HAUNT_MT_MORTAR, NOTABLE_TRAINER_GIOVANNI},
    {23, 8, NOTABLE_HAUNT_MT_MORTAR, NOTABLE_TRAINER_BRUNO},
    {4, 4, NOTABLE_HAUNT_LAKE_OF_RAGE, NOTABLE_TRAINER_MISTY},
    {41, 11, NOTABLE_HAUNT_LAKE_OF_RAGE, NOTABLE_TRAINER_DRAKE},
    {12, 2, NOTABLE_HAUNT_TOHJO_FALLS, NOTABLE_TRAINER_CHUCK},
    {58, 2, NOTABLE_HAUNT_TOHJO_FALLS, NOTABLE_TRAINER_BROCK},
    {107, 8, NOTABLE_HAUNT_TOHJO_FALLS, NOTABLE_TRAINER_WILL},
    {11, 16, NOTABLE_HAUNT_MT_SILVER, NOTABLE_TRAINER_CLAIR},
    {139, 16, NOTABLE_HAUNT_MT_SILVER, NOTABLE_TRAINER_KAREN},
    {40, 15, NOTABLE_HAUNT_MT_SILVER, CLOSED},
};

TEST("Placement reproduces the Johto worked examples' scenes")
{
    struct NotableHauntPlacement placement;
    u32 i;

    ResetHaunts();
    for (i = 0; i < ARRAY_COUNT(sJohtoHauntScenes); i++)
    {
        const struct HauntScene *scene = &sJohtoHauntScenes[i];

        SetBadgesInEachRegion(scene->badges);
        NotableHaunts_ComputePlacement(scene->day, WorldProgressAt(scene->badges), &placement);
        EXPECT_EQ(HeldAt(&placement, scene->haunt), scene->characterId);
    }
}

// The scenes the Hoenn worked examples quote, as the Johto ones, by a player who didn't grow up in Norman's household
// and whose New Mauville request isn't standing; test_placement.py's HOENN_SCENES checks the same, with their weights.
static const struct HauntScene sHoennHauntScenes[] =
{
    {24, 0, NOTABLE_HAUNT_OLDALE_TOWN, NOTABLE_TRAINER_NORMAN},
    {24, 0, NOTABLE_HAUNT_SLATEPORT_MARKET, NOTABLE_TRAINER_WINONA},
    {58, 0, NOTABLE_HAUNT_OLDALE_TOWN, NOTABLE_TRAINER_BUGSY},
    {5, 1, NOTABLE_HAUNT_PETALBURG_WOODS, NOTABLE_TRAINER_BUGSY},
    {20, 2, NOTABLE_HAUNT_PETALBURG_WOODS, NOTABLE_TRAINER_ROXANNE},
    {5, 0, NOTABLE_HAUNT_PETALBURG_WOODS, NOTABLE_TRAINER_NONE},
    {45, 0, NOTABLE_HAUNT_RUSTBORO_SCHOOL, NOTABLE_TRAINER_BROCK},
    {7, 1, NOTABLE_HAUNT_RUSTBORO_SCHOOL, NOTABLE_TRAINER_ROXANNE},
    {45, 2, NOTABLE_HAUNT_RUSTBORO_SCHOOL, NOTABLE_TRAINER_WATTSON},
    {28, 0, NOTABLE_HAUNT_GRANITE_CAVE, NOTABLE_TRAINER_ROXANNE},
    {39, 2, NOTABLE_HAUNT_GRANITE_CAVE, NOTABLE_TRAINER_BRAWLY},
    {45, 5, NOTABLE_HAUNT_GRANITE_CAVE, NOTABLE_TRAINER_BRUNO},
    {16, 0, NOTABLE_HAUNT_SEASHORE_HOUSE, NOTABLE_TRAINER_NORMAN},
    {6, 2, NOTABLE_HAUNT_SEASHORE_HOUSE, NOTABLE_TRAINER_ROXANNE},
    {53, 6, NOTABLE_HAUNT_SEASHORE_HOUSE, NOTABLE_TRAINER_SIDNEY},
    {24, 1, NOTABLE_HAUNT_SLATEPORT_MARKET, NOTABLE_TRAINER_FLANNERY},
    {4, 6, NOTABLE_HAUNT_SLATEPORT_MARKET, NOTABLE_TRAINER_WINONA},
    {27, 2, NOTABLE_HAUNT_SLATEPORT_MARKET, NOTABLE_TRAINER_MISTY},
    {11, 1, NOTABLE_HAUNT_MAUVILLE_GAME_CORNER, NOTABLE_TRAINER_FLANNERY},
    {15, 2, NOTABLE_HAUNT_MAUVILLE_GAME_CORNER, NOTABLE_TRAINER_WINONA},
    {11, 3, NOTABLE_HAUNT_MAUVILLE_GAME_CORNER, NOTABLE_TRAINER_WATTSON},
    {18, 0, NOTABLE_HAUNT_ROUTE117_DAYCARE, NOTABLE_TRAINER_ROXANNE},
    {62, 2, NOTABLE_HAUNT_ROUTE117_DAYCARE, NOTABLE_TRAINER_ROXANNE},
    {35, 3, NOTABLE_HAUNT_ROUTE117_DAYCARE, NOTABLE_TRAINER_WATTSON},
    {37, 0, NOTABLE_HAUNT_TRAINER_HILL, NOTABLE_TRAINER_BRUNO},
    {31, 1, NOTABLE_HAUNT_TRAINER_HILL, NOTABLE_TRAINER_DRAKE},
    {62, 2, NOTABLE_HAUNT_TRAINER_HILL, NOTABLE_TRAINER_NONE},
    {57, 1, NOTABLE_HAUNT_FIERY_PATH, NOTABLE_TRAINER_NORMAN},
    {19, 2, NOTABLE_HAUNT_FIERY_PATH, NOTABLE_TRAINER_BLUE},
    {33, 4, NOTABLE_HAUNT_FIERY_PATH, NOTABLE_TRAINER_FLANNERY},
    {13, 0, NOTABLE_HAUNT_LAVARIDGE_HOT_SPRINGS, NOTABLE_TRAINER_ROXANNE},
    {28, 2, NOTABLE_HAUNT_LAVARIDGE_HOT_SPRINGS, NOTABLE_TRAINER_BLUE},
    {22, 4, NOTABLE_HAUNT_LAVARIDGE_HOT_SPRINGS, NOTABLE_TRAINER_FLANNERY},
    {37, 0, NOTABLE_HAUNT_FORTREE_CITY, NOTABLE_TRAINER_ROXANNE},
    {11, 5, NOTABLE_HAUNT_FORTREE_CITY, NOTABLE_TRAINER_DRAKE},
    {37, 6, NOTABLE_HAUNT_FORTREE_CITY, NOTABLE_TRAINER_WINONA},
    {36, 3, NOTABLE_HAUNT_MT_PYRE, NOTABLE_TRAINER_JUAN},
    {18, 4, NOTABLE_HAUNT_MT_PYRE, NOTABLE_TRAINER_PHOEBE},
    {324, 5, NOTABLE_HAUNT_MT_PYRE, NOTABLE_TRAINER_BLUE},
    {14, 3, NOTABLE_HAUNT_HOENN_SAFARI_ZONE, NOTABLE_TRAINER_NORMAN},
    {31, 4, NOTABLE_HAUNT_HOENN_SAFARI_ZONE, NOTABLE_TRAINER_NORMAN},
    {60, 5, NOTABLE_HAUNT_HOENN_SAFARI_ZONE, NOTABLE_TRAINER_DRAKE},
    {15, 2, NOTABLE_HAUNT_LILYCOVE_HARBOUR, NOTABLE_TRAINER_JUAN},
    {25, 3, NOTABLE_HAUNT_LILYCOVE_HARBOUR, NOTABLE_TRAINER_WINONA},
    {146, 6, NOTABLE_HAUNT_LILYCOVE_HARBOUR, NOTABLE_TRAINER_MISTY},
    {47, 2, NOTABLE_HAUNT_SHOAL_CAVE, NOTABLE_TRAINER_JUAN},
    {38, 4, NOTABLE_HAUNT_SHOAL_CAVE, NOTABLE_TRAINER_NORMAN},
    {29, 8, NOTABLE_HAUNT_SHOAL_CAVE, NOTABLE_TRAINER_SIDNEY},
    {40, 7, NOTABLE_HAUNT_HOENN_VICTORY_ROAD, CLOSED},
    {51, 8, NOTABLE_HAUNT_HOENN_VICTORY_ROAD, NOTABLE_TRAINER_BUGSY},
    {330, 12, NOTABLE_HAUNT_HOENN_VICTORY_ROAD, NOTABLE_TRAINER_STEVEN},
    {63, 7, NOTABLE_HAUNT_BATTLE_FRONTIER, CLOSED},
    {96, 8, NOTABLE_HAUNT_BATTLE_FRONTIER, NOTABLE_TRAINER_NORMAN},
    {111, 16, NOTABLE_HAUNT_BATTLE_FRONTIER, NOTABLE_TRAINER_SIDNEY},
};

TEST("Placement reproduces the Hoenn worked examples' scenes")
{
    struct NotableHauntPlacement placement;
    u8 origin = gSaveBlock3Ptr->wayfarerHoenn.startingOriginId;
    u32 i;

    ResetHaunts();
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
    FlagClear(WAYFARER_HOENN_TM_SHOCK_WAVE_FLAG);
    for (i = 0; i < ARRAY_COUNT(sHoennHauntScenes); i++)
    {
        const struct HauntScene *scene = &sHoennHauntScenes[i];

        SetBadgesInEachRegion(scene->badges);
        NotableHaunts_ComputePlacement(scene->day, WorldProgressAt(scene->badges), &placement);
        EXPECT_EQ(HeldAt(&placement, scene->haunt), scene->characterId);
    }
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = origin;
    FlagClear(FLAG_ENABLE_RADIO);
}

// The scenes the Sevii and Alola worked examples quote, as the Hoenn ones: badges in every region at once, by a player
// who didn't grow up in Norman's household (any origin but his, here New Bark) and whose New Mauville request isn't
// standing; test_placement.py's ISLAND_SCENES checks the same, with their weights.
static const struct HauntScene sIslandHauntScenes[] =
{
    {3, 2, NOTABLE_HAUNT_EMBER_SPA, NOTABLE_TRAINER_BLAINE},
    {12, 3, NOTABLE_HAUNT_EMBER_SPA, NOTABLE_TRAINER_BLAINE},
    {235, 4, NOTABLE_HAUNT_EMBER_SPA, NOTABLE_TRAINER_MISTY},
    {7, 2, NOTABLE_HAUNT_TREASURE_BEACH, NOTABLE_TRAINER_GIOVANNI},
    {38, 5, NOTABLE_HAUNT_TREASURE_BEACH, NOTABLE_TRAINER_LORELEI},
    {46, 5, NOTABLE_HAUNT_TREASURE_BEACH, NOTABLE_TRAINER_DRAKE},
    {7, 0, NOTABLE_HAUNT_CAPE_BRINK, NOTABLE_TRAINER_ERIKA},
    {6, 4, NOTABLE_HAUNT_CAPE_BRINK, NOTABLE_TRAINER_LT_SURGE},
    {9, 6, NOTABLE_HAUNT_CAPE_BRINK, NOTABLE_TRAINER_GIOVANNI},
    {8, 1, NOTABLE_HAUNT_RESORT_GORGEOUS, NOTABLE_TRAINER_LT_SURGE},
    {8, 5, NOTABLE_HAUNT_RESORT_GORGEOUS, NOTABLE_TRAINER_LORELEI},
    {11, 6, NOTABLE_HAUNT_RESORT_GORGEOUS, NOTABLE_TRAINER_LORELEI},
    {11, 2, NOTABLE_HAUNT_TRAINER_TOWER, NOTABLE_TRAINER_GIOVANNI},
    {63, 1, NOTABLE_HAUNT_TRAINER_TOWER, NOTABLE_TRAINER_BRAWLY},
    {92, 5, NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK},
    {92, 5, NOTABLE_HAUNT_TRAINER_TOWER, NOTABLE_TRAINER_LORELEI},
    {13, 2, NOTABLE_HAUNT_TANOBY_RUINS, NOTABLE_TRAINER_BLUE},
    {51, 6, NOTABLE_HAUNT_TANOBY_RUINS, NOTABLE_TRAINER_WILL},
    {22, 0, NOTABLE_HAUNT_TANOBY_RUINS, NOTABLE_TRAINER_NONE},
    {78, 1, NOTABLE_HAUNT_MELEMELE_BEACH, NOTABLE_TRAINER_BRAWLY},
    {15, 5, NOTABLE_HAUNT_MELEMELE_BEACH, NOTABLE_TRAINER_GIOVANNI},
    {21, 1, NOTABLE_HAUNT_MELEMELE_BEACH, NOTABLE_TRAINER_NONE},
    {4, 1, NOTABLE_HAUNT_AKALA_FOREST, NOTABLE_TRAINER_BUGSY},
    {17, 5, NOTABLE_HAUNT_AKALA_FOREST, NOTABLE_TRAINER_DRAKE},
    {9, 0, NOTABLE_HAUNT_AKALA_FOREST, NOTABLE_TRAINER_NONE},
};

TEST("Placement reproduces the Sevii and Alola worked examples' scenes")
{
    struct NotableHauntPlacement placement;
    const struct NotableHaunt *tower;
    u8 origin = gSaveBlock3Ptr->wayfarerHoenn.startingOriginId;
    u32 i;

    ResetHaunts();
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
    FlagClear(WAYFARER_HOENN_TM_SHOCK_WAVE_FLAG);
    for (i = 0; i < ARRAY_COUNT(sIslandHauntScenes); i++)
    {
        const struct HauntScene *scene = &sIslandHauntScenes[i];

        SetBadgesInEachRegion(scene->badges);
        NotableHaunts_ComputePlacement(scene->day, WorldProgressAt(scene->badges), &placement);
        EXPECT_EQ(HeldAt(&placement, scene->haunt), scene->characterId);
    }
    // Trainer Tower's Scene 2, Brawly's parcel, on the ROM's own placement (test_placement.py's COURIER_SCENES checks
    // every Courier scene): Norman at Oldale Town with the Ticket; without it, Janine, from the fallback list.
    SetBadgesInEachRegion(1);
    NotableHaunts_ComputePlacement(63, WorldProgressAt(1), &placement);
    EXPECT_EQ(HeldAt(&placement, NOTABLE_HAUNT_TRAINER_TOWER), NOTABLE_TRAINER_BRAWLY);
    tower = NotableHaunt_Get(NOTABLE_HAUNT_TRAINER_TOWER);
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_BRAWLY, tower, &placement, WorldProgressAt(1), TRUE, 0),
              NOTABLE_TRAINER_NORMAN);
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_BRAWLY, tower, &placement, WorldProgressAt(1), FALSE, 0),
              NOTABLE_TRAINER_JANINE);
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = origin;
    FlagClear(FLAG_ENABLE_RADIO);
}

TEST("Placement opens one haunt in six in each region, and nothing on day 1")
{
    struct NotableHauntPlacement placement;
    u32 day;
    u8 open[12] = {0};

    ResetHaunts();
    SetKantoBadges(0);
    NotableHaunts_ComputePlacement(1, 160, &placement);
    EXPECT_EQ(placement.count, 0);
    NotableHaunts_ComputePlacement(2, 0, &placement);
    EXPECT_EQ(placement.count, 11);
    EXPECT_EQ(OpenBetween(&placement, 1, NOTABLE_HAUNT_LEAGUE_PLAZA), 3);                       // 3 of Kanto's 17 below TR 80
    EXPECT_EQ(OpenBetween(&placement, NOTABLE_HAUNT_CHERRYGROVE_CITY, NOTABLE_HAUNT_MT_SILVER), 3); // 3 of Johto's 18
    EXPECT_EQ(OpenBetween(&placement, NOTABLE_HAUNT_OLDALE_TOWN, NOTABLE_HAUNT_BATTLE_FRONTIER), 3); // 3 of Hoenn's 16
    EXPECT_EQ(OpenBetween(&placement, NOTABLE_HAUNT_EMBER_SPA, NOTABLE_HAUNT_AKALA_FOREST), 2);     // 2 of the islands' 8
    NotableHaunts_ComputePlacement(2, 80, &placement);
    EXPECT_EQ(OpenBetween(&placement, 1, NOTABLE_HAUNT_LEAGUE_PLAZA), 4);                       // 4 of 22 from 80
    EXPECT_EQ(OpenBetween(&placement, NOTABLE_HAUNT_CHERRYGROVE_CITY, NOTABLE_HAUNT_MT_SILVER), 3);
    EXPECT_EQ(OpenBetween(&placement, NOTABLE_HAUNT_OLDALE_TOWN, NOTABLE_HAUNT_BATTLE_FRONTIER), 3); // 3 of 18 from 80
    EXPECT_EQ(OpenBetween(&placement, NOTABLE_HAUNT_EMBER_SPA, NOTABLE_HAUNT_AKALA_FOREST), 2);     // no elite haunt there
    NotableHaunts_ComputePlacement(2, 120, &placement);
    EXPECT_EQ(OpenBetween(&placement, NOTABLE_HAUNT_CHERRYGROVE_CITY, NOTABLE_HAUNT_MT_SILVER), 4); // 4 of 19 from 120
    // Route 1's first open days.
    for (day = 1; day <= 12; day++)
    {
        NotableHaunts_ComputePlacement(day, 0, &placement);
        open[day - 1] = HeldAt(&placement, NOTABLE_HAUNT_ROUTE_1) != CLOSED;
    }
    for (day = 1; day <= 12; day++)
        EXPECT_EQ(open[day - 1], day == 4 || day == 5 || day == 10 || day == 12);
}

TEST("Placement keeps an unbeaten leader off the haunts next door to their Gym")
{
    struct NotableHauntPlacement placement;
    u32 day, found = 0;

    // Brock never holds Diglett's Cave (off Route 2, which meets Pewter) before his badge, and does after it.
    ResetHaunts();
    for (day = 2; day <= 600; day++)
    {
        SetKantoBadges(0);
        NotableHaunts_ComputePlacement(day, 10, &placement);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_DIGLETTS_CAVE), NOTABLE_TRAINER_BROCK);
        SetKantoBadges(1);
        NotableHaunts_ComputePlacement(day, 10, &placement);
        found += HeldAt(&placement, NOTABLE_HAUNT_DIGLETTS_CAVE) == NOTABLE_TRAINER_BROCK;
    }
    EXPECT(found > 0);
    EXPECT_EQ(NotableHaunts_GetTrainerHometown(NOTABLE_TRAINER_BROCK), HAUNT_HOMETOWN_PEWTER);
    EXPECT_EQ(NotableHaunts_GetTrainerHometown(NOTABLE_TRAINER_LANCE), HAUNT_HOMETOWN_NONE);
    EXPECT(NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_BROCK));
    EXPECT(!NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_GIOVANNI));
    EXPECT(!NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_LANCE));
}

TEST("Placement reads Giovanni's Gym copy from the story, not the Gym's temp flag")
{
    struct NotableHauntPlacement placement;
    u32 slot;

    ResetHaunts();
    SetKantoBadges(0);
    // The temp flag that hides him in the Gym belongs to whatever map is loaded: it says nothing here.
    FlagClear(FLAG_TEMP_2);
    EXPECT(!NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_GIOVANNI));
    NotableHaunts_ComputePlacement(4, 0, &placement);
    EXPECT_EQ(HeldAt(&placement, NOTABLE_HAUNT_ROUTE_1), NOTABLE_TRAINER_BUGSY);
    // Once his finale's prerequisites are met he is in the Gym, so not next door to it before his badge: the
    // draw on Route 1 changes (Janine, as the pool loses him).
    SetGiovanniAtGym(TRUE);
    EXPECT(NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_GIOVANNI));
    NotableHaunts_ComputePlacement(4, 0, &placement);
    EXPECT_EQ(HeldAt(&placement, NOTABLE_HAUNT_ROUTE_1), NOTABLE_TRAINER_JANINE);
    SetGiovanniAtGym(FALSE);
    // No other Gym Leader's object hides behind a temp flag (Whitney's follows her Radio Tower outing).
    for (slot = 0; slot < WORLD_SIM_TRAINER_COUNT; slot++)
    {
        const struct WayfarerWorldTrainer *trainer = &gWayfarerWorldTrainers[slot];

        if (trainer->leaderLocalId == 0 || trainer->gymNode == WORLD_NODE_NONE
         || trainer->characterId == NOTABLE_TRAINER_GIOVANNI || trainer->characterId == NOTABLE_TRAINER_WHITNEY)
            continue;
        EXPECT(GymObjectFlag(slot) == 0 || GymObjectFlag(slot) > TEMP_FLAGS_END);
    }
}

TEST("Placement never seats Giovanni in Viridian City, nor Misty on her date's route")
{
    struct NotableHauntPlacement placement;
    u32 day;

    ResetHaunts();
    SetKantoBadges(8);
    FlagSet(FLAG_HIDE_CERULEAN_GYM_TRAINERS);
    for (day = 2; day <= 600; day++)
    {
        NotableHaunts_ComputePlacement(day, 80, &placement);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_VIRIDIAN_CITY), NOTABLE_TRAINER_GIOVANNI);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_CERULEAN_CAPE), NOTABLE_TRAINER_MISTY);
    }
    FlagClear(FLAG_HIDE_CERULEAN_GYM_TRAINERS);
}

TEST("Placement keeps Bugsy out of Ilex Forest until his badge")
{
    struct NotableHauntPlacement placement;
    u32 day, found = 0;

    ResetHaunts();
    for (day = 2; day <= 300; day++)
    {
        // A new save: in reach and scoring 5 there, he would hold it on 17 of these days without the rule.
        SetBadgesInEachRegion(0);
        NotableHaunts_ComputePlacement(day, 0, &placement);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_ILEX_FOREST), NOTABLE_TRAINER_BUGSY);
        SetBadgesInEachRegion(1);
        NotableHaunts_ComputePlacement(day, 10, &placement);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_ILEX_FOREST), NOTABLE_TRAINER_BUGSY);
        SetBadgesInEachRegion(2);
        NotableHaunts_ComputePlacement(day, 20, &placement);
        found += HeldAt(&placement, NOTABLE_HAUNT_ILEX_FOREST) == NOTABLE_TRAINER_BUGSY;
    }
    EXPECT(found > 0);
    FlagClear(FLAG_ENABLE_RADIO);
}

TEST("Placement keeps Whitney off Goldenrod's haunts until the Radio Tower quiz is solved")
{
    struct NotableHauntPlacement placement;
    u32 day, found = 0;

    ResetHaunts();
    SetBadgesInEachRegion(3);
    for (day = 2; day <= 300; day++)
    {
        FlagClear(FLAG_ENABLE_RADIO);
        NotableHaunts_ComputePlacement(day, 30, &placement);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_GOLDENROD_GAME_CORNER), NOTABLE_TRAINER_WHITNEY);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_ROUTE34_DAYCARE), NOTABLE_TRAINER_WHITNEY);
        FlagSet(FLAG_ENABLE_RADIO);
        NotableHaunts_ComputePlacement(day, 30, &placement);
        found += HeldAt(&placement, NOTABLE_HAUNT_GOLDENROD_GAME_CORNER) == NOTABLE_TRAINER_WHITNEY;
    }
    EXPECT(found > 0);
    FlagClear(FLAG_ENABLE_RADIO);
}

TEST("Placement keeps Jasmine off Olivine's haunts while she tends AMPHY, and Giovanni away from Tohjo Falls")
{
    struct NotableHauntPlacement placement;
    u32 day, found = 0;

    ResetHaunts();
    SetBadgesInEachRegion(8);
    for (day = 2; day <= 300; day++)
    {
        FlagSet(FLAG_HIDE_OLIVINE_CITY_GYM_JASMINE);
        NotableHaunts_ComputePlacement(day, 80, &placement);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_OLIVINE_CAFE), NOTABLE_TRAINER_JASMINE);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_OLIVINE_HARBOUR), NOTABLE_TRAINER_JASMINE);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_MOOMOO_FARM), NOTABLE_TRAINER_JASMINE);
        FlagClear(FLAG_HIDE_OLIVINE_CITY_GYM_JASMINE);
        NotableHaunts_ComputePlacement(day, 80, &placement);
        found += HeldAt(&placement, NOTABLE_HAUNT_OLIVINE_CAFE) == NOTABLE_TRAINER_JASMINE;
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_TOHJO_FALLS), NOTABLE_TRAINER_GIOVANNI);
    }
    EXPECT(found > 0);
    FlagClear(FLAG_ENABLE_RADIO);
}

// Whether any haunt in today's placement is held by the trainer.
static bool8 HeldAnywhere(const struct NotableHauntPlacement *placement, u8 characterId)
{
    u32 i;

    for (i = 0; i < placement->count; i++)
    {
        if (placement->characterId[i] == characterId)
            return TRUE;
    }
    return FALSE;
}

TEST("Placement keeps Norman away for a player raised in his household")
{
    struct NotableHauntPlacement placement;
    u8 origin = gSaveBlock3Ptr->wayfarerHoenn.startingOriginId;
    u32 day, found = 0;

    ResetHaunts();
    SetBadgesInEachRegion(8);
    for (day = 2; day <= 300; day++)
    {
        gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_LITTLEROOT;
        NotableHaunts_ComputePlacement(day, 80, &placement);
        EXPECT(!HeldAnywhere(&placement, NOTABLE_TRAINER_NORMAN));
        gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
        NotableHaunts_ComputePlacement(day, 80, &placement);
        found += HeldAnywhere(&placement, NOTABLE_TRAINER_NORMAN);
    }
    EXPECT(found > 0);
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = origin;
    FlagClear(FLAG_ENABLE_RADIO);
}

TEST("Placement keeps Wattson off Mauville's haunts while the New Mauville request stands")
{
    struct NotableHauntPlacement placement;
    u32 day, found = 0;

    ResetHaunts();
    SetBadgesInEachRegion(3);
    for (day = 2; day <= 300; day++)
    {
        FlagSet(WAYFARER_HOENN_TM_SHOCK_WAVE_FLAG);
        FlagClear(WAYFARER_HOENN_TM_THUNDERBOLT_FLAG);
        NotableHaunts_ComputePlacement(day, 30, &placement);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_MAUVILLE_GAME_CORNER), NOTABLE_TRAINER_WATTSON);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_ROUTE117_DAYCARE), NOTABLE_TRAINER_WATTSON);
        EXPECT_NE(HeldAt(&placement, NOTABLE_HAUNT_TRAINER_HILL), NOTABLE_TRAINER_WATTSON);
        FlagSet(WAYFARER_HOENN_TM_THUNDERBOLT_FLAG);
        NotableHaunts_ComputePlacement(day, 30, &placement);
        found += HeldAt(&placement, NOTABLE_HAUNT_MAUVILLE_GAME_CORNER) == NOTABLE_TRAINER_WATTSON;
    }
    EXPECT(found > 0);
    FlagClear(WAYFARER_HOENN_TM_SHOCK_WAVE_FLAG);
    FlagClear(WAYFARER_HOENN_TM_THUNDERBOLT_FLAG);
    FlagClear(FLAG_ENABLE_RADIO);
}

static void StampDay(u16 day)
{
    gPokemonStoragePtr->dailySlots.stampDay = day;
}

static void SetWorldProgress(u32 badges)
{
    SetKantoBadges(badges);
    gDailySlotsDebugWorldProgress = WorldProgressAt(badges);
    gDailySlotsDebugFlags |= DAILY_DEBUG_WORLD_PROGRESS;
}

TEST("Placement seats league-scaled Lance at the League plaza, and his Handicap gate is open there")
{
    struct NotableHauntPlacement placement;
    const struct NotableTrainer *lance = GetNotableTrainerById(NOTABLE_TRAINER_LANCE);
    u32 worldProgress = WorldProgressAt(18);
    u32 tr;

    ResetHaunts();
    SetWorldProgress(18);
    EXPECT_EQ(NotableHaunts_GetWorldProgress(), worldProgress);
    NotableHaunts_ComputePlacement(5, worldProgress, &placement);
    EXPECT_EQ(HeldAt(&placement, NOTABLE_HAUNT_LEAGUE_PLAZA), NOTABLE_TRAINER_LANCE);
    // His haunt TR sits in the Handicap band placement drew him from, so the gate the talk checks is open.
    tr = NotableHaunts_GetTrainerRatingAt(lance, worldProgress);
    EXPECT_GE(tr, worldProgress + HANDICAP_MARGIN);
    EXPECT_LE(tr, worldProgress + HANDICAP_BAND);
    EXPECT_EQ(NotableHaunts_GetTrainerRating(lance), tr);
    EXPECT(NotableHandicap_IsGateOpen(NOTABLE_TRAINER_LANCE));
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
    ResetHaunts();
}

struct PlazaAce
{
    u8 characterId;
    u8 badges;
    u16 species;
    u8 level;
};

// The aces the League plaza's worked example quotes: each host's slot 1, resolved at the haunt TR the gate compares.
static const struct PlazaAce sPlazaAces[] =
{
    {NOTABLE_TRAINER_STEVEN, 8, SPECIES_METAGROSS, 52},
    {NOTABLE_TRAINER_WALLACE, 12, SPECIES_MILOTIC, 67},
    {NOTABLE_TRAINER_LANCE, 18, SPECIES_DRAGONITE, 75},
};

TEST("The League plaza's hosts field the aces its worked example quotes")
{
    struct NotableTrainerSnapshot snapshot;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sPlazaAces); i++)
    {
        const struct NotableTrainer *trainer = GetNotableTrainerById(sPlazaAces[i].characterId);
        u32 worldProgress = WorldProgressAt(sPlazaAces[i].badges);

        EXPECT(ResolveNotableTrainerSnapshot(trainer, worldProgress, FALSE, &snapshot));
        EXPECT_EQ(snapshot.trainerTR, NotableHaunts_GetTrainerRatingAt(trainer, worldProgress));
        EXPECT_EQ(snapshot.members[0].species, sPlazaAces[i].species);
        EXPECT_EQ(snapshot.members[0].lvl, sPlazaAces[i].level);
    }
}

TEST("Placement saves today's placement, and a placement that goes on keeps its claim")
{
    struct NotableHauntCourier *courier = &Haunts()->courier;

    ResetHaunts();
    SetWorldProgress(3);
    // Day 21: Brock at Viridian City, Misty at the harbour, Blaine at the Game Corner.
    StampDay(21);
    NotableHaunts_UpdatePlacement();
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_VIRIDIAN_CITY), NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_VERMILION_HARBOUR), NOTABLE_TRAINER_MISTY);
    EXPECT_EQ(NotableHaunts_GetCharacterHaunt(NOTABLE_TRAINER_BLAINE), NOTABLE_HAUNT_CELADON_GAME_CORNER);
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_VIRIDIAN_CITY);
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_CELADON_GAME_CORNER);
    // Brock's parcel for Misty, its trail refreshed.
    courier->active = TRUE;
    courier->sender = NOTABLE_TRAINER_BROCK;
    courier->recipient = NOTABLE_TRAINER_MISTY;
    courier->trail = TRUE;
    EXPECT(NotableHaunts_IsValid());

    // Day 22: Brock holds Viridian again (the claim stays); the harbour changed (the trail clears); the Game
    // Corner closed.
    StampDay(22);
    NotableHaunts_UpdatePlacement();
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_VIRIDIAN_CITY), NOTABLE_TRAINER_BROCK);
    EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_VIRIDIAN_CITY));
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_VERMILION_HARBOUR), NOTABLE_TRAINER_LT_SURGE);
    EXPECT(!NotableHaunts_IsOpen(NOTABLE_HAUNT_CELADON_GAME_CORNER));
    EXPECT(courier->active);
    EXPECT(!courier->trail);
    courier->trail = TRUE;

    // Day 23: Viridian closes; Brock moves to the rooftop, a new placement with nothing claimed.
    StampDay(23);
    NotableHaunts_UpdatePlacement();
    EXPECT(!NotableHaunts_IsOpen(NOTABLE_HAUNT_VIRIDIAN_CITY));
    EXPECT_EQ(NotableHaunts_GetCharacterHaunt(NOTABLE_TRAINER_BROCK), NOTABLE_HAUNT_CELADON_ROOFTOP);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_CELADON_ROOFTOP));
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_CERULEAN_CAPE), NOTABLE_TRAINER_MISTY);
    EXPECT(!courier->trail);
    EXPECT(NotableHaunts_IsValid());

    // Day 21 again, closed and reopened: a new placement, its claim clear.
    StampDay(21);
    NotableHaunts_UpdatePlacement();
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_VIRIDIAN_CITY));
    ResetHaunts();
}

TEST("Placement waits while a walk is in progress")
{
    ResetHaunts();
    SetWorldProgress(3);
    StampDay(21);
    NotableHaunts_UpdatePlacement();
    Haunts()->questInProgress.haunt = NOTABLE_HAUNT_VIRIDIAN_CITY;
    Haunts()->questInProgress.kind = HAUNT_IN_PROGRESS_WALK;
    StampDay(23);
    NotableHaunts_UpdatePlacement();
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_VIRIDIAN_CITY), NOTABLE_TRAINER_BROCK);
    Haunts()->questInProgress.kind = HAUNT_IN_PROGRESS_NONE;
    Haunts()->questInProgress.haunt = 0;
    NotableHaunts_UpdatePlacement();
    EXPECT(!NotableHaunts_IsOpen(NOTABLE_HAUNT_VIRIDIAN_CITY));
    ResetHaunts();
}

TEST("Placement pins a placed world trainer, and the phone finds them at the haunt")
{
    struct WayfarerWorldContext ctx;
    struct NotablePhoneLocation location;
    u8 slot = WorldSim_SlotForCharacter(NOTABLE_TRAINER_BROCK);
    u16 node;

    ResetHaunts();
    SetWorldProgress(3);
    StampDay(21);
    NotableHaunts_UpdatePlacement();
    WayfarerWorld_BuildContext(&ctx);
    EXPECT_EQ(ctx.derived[slot], WORLD_STATE_PINNED);
    node = ctx.pinnedNode[slot];
    EXPECT(node < gWayfarerWorldNodeCount);
    EXPECT_EQ(WorldSim_NodeMap(node), MAP_VIRIDIAN_CITY_HNS);
    // Entering Pinned puts the record on the haunt's map, no longer bound where it was heading (whatever an
    // earlier test left in the record: it starts at home, on its way somewhere).
    WayfarerWorld_GetState()->records[slot].state = WORLD_STATE_DWELLING;
    WayfarerWorld_GetState()->records[slot].node = gWayfarerWorldTrainers[slot].homeNode;
    WayfarerWorld_GetState()->records[slot].destKind = WORLD_DEST_SPOT;
    WayfarerWorld_GetState()->records[slot].destId = 1;
    WorldSim_ApplyDerived(WayfarerWorld_GetState(), &ctx, NULL, NULL);
    EXPECT_EQ((u32)WayfarerWorld_GetState()->records[slot].destKind, WORLD_DEST_NONE);
    EXPECT_EQ((u32)WayfarerWorld_GetState()->records[slot].state, WORLD_STATE_PINNED);
    EXPECT_EQ((u32)WayfarerWorld_GetState()->records[slot].node, node);
    // Pinned again (still or once more): still at the haunt, still heading nowhere.
    WayfarerWorld_GetState()->records[slot].destKind = WORLD_DEST_SPOT;
    WayfarerWorld_GetState()->records[slot].destId = 1;
    WorldSim_ApplyDerived(WayfarerWorld_GetState(), &ctx, NULL, NULL);
    EXPECT_EQ((u32)WayfarerWorld_GetState()->records[slot].destKind, WORLD_DEST_NONE);
    EXPECT_EQ((u32)WayfarerWorld_GetState()->records[slot].node, node);
    NotablePhone_GetLocation(NOTABLE_TRAINER_BROCK, &location);
    EXPECT_EQ(location.where, NOTABLE_WHERE_AROUND);
    EXPECT_EQ(location.mapGroup, MAP_VIRIDIAN_CITY_HNS >> 8);
    EXPECT_EQ(location.mapNum, MAP_VIRIDIAN_CITY_HNS & 0xFF);
    // A trainer at no haunt is not pinned.
    EXPECT_NE(ctx.derived[WorldSim_SlotForCharacter(NOTABLE_TRAINER_SABRINA)], WORLD_STATE_PINNED);
    ResetHaunts();
}

// The trainer walking with the player (the Notable interactions walk).
static void WalkWith(u8 characterId)
{
    memset(&gSaveBlock3Ptr->NPCfollower, 0, sizeof(gSaveBlock3Ptr->NPCfollower));
    if (characterId == 0)
        return;
    SetFollowerNPCData(FNPC_DATA_IN_PROGRESS, TRUE);
    SetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER, PARTNER_NOTABLE);
    SetFollowerNPCData(FNPC_DATA_GFX_ID, gWayfarerWorldTrainers[WorldSim_SlotForCharacter(characterId)].graphicsId);
}

TEST("Placement never places the trainer walking with the player, and the phone has them with the player")
{
    struct NotablePhoneLocation location;

    ResetHaunts();
    SetWorldProgress(3);
    StampDay(21);
    WalkWith(NOTABLE_TRAINER_BROCK);
    NotableHaunts_UpdatePlacement();
    EXPECT_EQ(NotableHaunts_GetCharacterHaunt(NOTABLE_TRAINER_BROCK), 0);
    EXPECT_NE(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_VIRIDIAN_CITY), NOTABLE_TRAINER_BROCK);
    NotablePhone_GetLocation(NOTABLE_TRAINER_BROCK, &location);
    EXPECT_EQ(location.where, NOTABLE_WHERE_PARTNER);
    // The walk over, he is back at the haunt the day gives him.
    WalkWith(0);
    NotableHaunts_UpdatePlacement();
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_VIRIDIAN_CITY), NOTABLE_TRAINER_BROCK);
    ResetHaunts();
}

// Reports what placement costs on a map load, in scanlines (1,232 cycles; 228 a frame): a load that changes none of
// its inputs reuses the saved placement; a recompute (a new day, a badge, an event) works it out, here with
// Kanto's 4 open haunts, Johto's 3, Hoenn's 3 and the islands' 2, and with every open slot filled (16).
#define TICKS_TO_SCANLINES(ticks) ((ticks) * 64 / 1232)

TEST("Placement cost on a map load")
{
    struct NotableHauntPlacement placement;
    struct Benchmark unchanged, update, open12, open16;

    ResetHaunts();
    SetWorldProgress(8);
    StampDay(36);
    BENCHMARK(&update) { NotableHaunts_UpdatePlacement(); }
    BENCHMARK(&unchanged) { NotableHaunts_UpdatePlacement(); }
    BENCHMARK(&open12) { NotableHaunts_ComputePlacement(36, 80, &placement); }
    EXPECT_EQ(placement.count, 12);
    BENCHMARK(&open16) { NotableHaunts_ComputePlacementOpening(36, 80, NOTABLE_HAUNT_OPEN_SLOTS, &placement); }
    EXPECT_EQ(placement.count, NOTABLE_HAUNT_OPEN_SLOTS);
    Test_MgbaPrintf("placement cost: unchanged load %d, update (new day) %d, compute (12 open) %d, compute (16 open) %d scanlines",
                    TICKS_TO_SCANLINES(unchanged.ticks), TICKS_TO_SCANLINES(update.ticks),
                    TICKS_TO_SCANLINES(open12.ticks), TICKS_TO_SCANLINES(open16.ticks));
    EXPECT_LT(TICKS_TO_SCANLINES(unchanged.ticks), 23);   // a tenth of a frame
    ResetHaunts();
}

TEST("Placement recomputes when an input changes, and reuses the saved placement when none did")
{
    ResetHaunts();
    SetWorldProgress(3);
    StampDay(21);
    NotableHaunts_UpdatePlacement();
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_VIRIDIAN_CITY), NOTABLE_TRAINER_BROCK);
    // Nothing changed: a hand edit of the saved placement stands.
    Haunts()->slots[0].characterId = NOTABLE_TRAINER_LANCE;
    NotableHaunts_UpdatePlacement();
    EXPECT_EQ((u32)Haunts()->slots[0].characterId, NOTABLE_TRAINER_LANCE);
    // A badge changes the inputs; so does the walk partner; load validation always recomputes.
    FlagSet(BadgeFlag(NOTABLE_TRAINER_ERIKA));
    NotableHaunts_UpdatePlacement();
    EXPECT_NE((u32)Haunts()->slots[0].characterId, NOTABLE_TRAINER_LANCE);
    FlagClear(BadgeFlag(NOTABLE_TRAINER_ERIKA));
    NotableHaunts_UpdatePlacement();
    Haunts()->slots[0].characterId = NOTABLE_TRAINER_LANCE;
    WalkWith(NOTABLE_TRAINER_LT_SURGE);
    NotableHaunts_UpdatePlacement();
    EXPECT_NE((u32)Haunts()->slots[0].characterId, NOTABLE_TRAINER_LANCE);
    WalkWith(0);
    NotableHaunts_UpdatePlacement();
    Haunts()->slots[0].characterId = NOTABLE_TRAINER_LANCE;
    NotableHaunts_RecomputePlacement();
    EXPECT_NE((u32)Haunts()->slots[0].characterId, NOTABLE_TRAINER_LANCE);
    EXPECT(NotableHaunts_IsValid());
    ResetHaunts();
}

TEST("Placement: a save with today's stamp loads, and the placement and its claim go on")
{
    u8 loadStatus;
    u32 i, stamped = 0;

    CheckForFlashMemory();
    if (gFlashMemoryPresent != TRUE)
    {
        gFlashMemoryPresent = TRUE;
        InitFlashTimer();
    }
    ClearSaveData();
    Save_ResetSaveCounters();
    gSaveBlock1Ptr->saveVersionMagic = SAVE_VERSION_MAGIC;
    gSaveBlock1Ptr->saveVersion = SAVE_VERSION;
    WayfarerInitPersistentState();
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
    gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation = HEAL_LOCATION_NEW_BARK_TOWN_HNS;
    WayfarerWorld_InitNewGame();
    ResetHaunts();
    SetWorldProgress(3);
    StampDay(21);
    NotableHaunts_UpdatePlacement();
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_VIRIDIAN_CITY);
    for (i = 0; i < NOTABLE_HAUNT_OPEN_SLOTS; i++)
        stamped |= Haunts()->slots[i].stamp;
    EXPECT_NE(stamped, 0);
    HandleSavingData(SAVE_NORMAL);
    ClearSav1();
    ClearSav2();
    ClearSav3();
    loadStatus = LoadGameSave(SAVE_NORMAL);
    ClearSaveData();
    Save_ResetSaveCounters();
    EXPECT_EQ(loadStatus, SAVE_STATUS_OK);
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_VIRIDIAN_CITY), NOTABLE_TRAINER_BROCK);
    EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_VIRIDIAN_CITY));
    // The stamp in a free slot is padding, and still must be zero.
    Haunts()->slots[NOTABLE_HAUNT_OPEN_SLOTS - 1].stamp = 1;
    EXPECT(!NotableHaunts_IsValid());
    ResetHaunts();
}

#endif // IS_WAYFARER
