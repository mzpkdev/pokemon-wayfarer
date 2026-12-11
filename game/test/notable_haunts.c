#include "global.h"
#include "event_data.h"
#include "notable_haunts.h"
#include "trainer_rating.h"
#include "wayfarer_daily_slots.h"
#include "wayfarer_persistence.h"
#include "test/test.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/pokemon.h"
#include "constants/species.h"

#if IS_WAYFARER

// The haunt catalog and the haunts' saved state (the notable-haunts roadmap spec: "Haunts", "Saved state",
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

TEST("The Kanto haunt catalog is numbered in catalog order and tagged")
{
    u32 i;
    const struct NotableHaunt *haunt;

    EXPECT_EQ(NOTABLE_HAUNT_COUNT, 21);
    for (i = 1; i <= NOTABLE_HAUNT_COUNT; i++)
    {
        haunt = NotableHaunt_Get(i);
        EXPECT(haunt != NULL);
        EXPECT_EQ((u32)haunt->number, i);
        EXPECT_EQ((u32)haunt->region, HAUNT_REGION_KANTO);
        EXPECT_EQ((u32)haunt->capacity, 1);
        EXPECT(haunt->name != NULL);
        EXPECT(haunt->mapCount >= 1);
        EXPECT(haunt->activities != 0);
        EXPECT(haunt->quest >= HAUNT_QUEST_WALK_WITH_ME && haunt->quest <= HAUNT_QUEST_HANDICAP);
    }
    EXPECT(NotableHaunt_Get(0) == NULL);
    EXPECT(NotableHaunt_Get(NOTABLE_HAUNT_COUNT + 1) == NULL);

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

TEST("Load validation clears the quest in progress, and a swap's experience flag")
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
    EXPECT(NotableHaunts_OnLoad());
    EXPECT(!FlagGet(FLAG_DISABLE_EXP_GAIN));
    EXPECT_EQ((u32)Haunts()->questInProgress.kind, HAUNT_IN_PROGRESS_NONE);
}

TEST("Load validation prunes what the catalog and the registry no longer hold")
{
    struct NotableHauntSlot *slot;

    ResetHaunts();
    // A haunt number past the catalog frees its slot.
    slot = Place(0, NOTABLE_HAUNT_COUNT + 1, NOTABLE_TRAINER_BROCK);
    slot->claimed = TRUE;
    // A character past the registry leaves the haunt empty.
    slot = Place(1, NOTABLE_HAUNT_ROUTE_1, NOTABLE_HAUNT_TRAINER_COUNT + 1);
    slot->claimed = TRUE;
    // Bits the haunt's quest doesn't use are cleared.
    slot = Place(2, NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_MISTY);
    slot->search = HAUNT_SEARCH_SEARCHING;
    slot->asked = TRUE;
    slot->owed = TRUE;
    // Padding past the last trainer is cleared.
    Haunts()->eggOutstanding[sizeof(Haunts()->eggOutstanding) - 1] = 0xC0;
    Haunts()->handicapAttempted[sizeof(Haunts()->handicapAttempted) - 1] = 0x80;
    // A parcel to Tate & Liza, who are never placed, is settled.
    Haunts()->courier.active = TRUE;
    Haunts()->courier.sender = NOTABLE_TRAINER_BROCK;
    Haunts()->courier.recipient = NOTABLE_TRAINER_TATE_LIZA;
    Haunts()->courier.trail = TRUE;

    EXPECT(!NotableHaunts_IsValid());
    EXPECT(NotableHaunts_OnLoad());
    EXPECT_EQ((u32)Haunts()->slots[0].haunt, 0);
    EXPECT_EQ((u32)Haunts()->slots[0].claimed, 0);
    EXPECT_EQ((u32)Haunts()->slots[1].haunt, NOTABLE_HAUNT_ROUTE_1);
    EXPECT_EQ((u32)Haunts()->slots[1].characterId, 0);
    EXPECT_EQ((u32)Haunts()->slots[1].claimed, 0);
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

TEST("Load validation refuses a duplicated haunt or placed character")
{
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK);
    Place(5, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_MISTY);
    EXPECT(!NotableHaunts_OnLoad());

    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK);
    Place(5, NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_BROCK);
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

#endif // IS_WAYFARER
