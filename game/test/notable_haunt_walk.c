#include "global.h"
#include "challenge_menu.h"
#include "data.h"
#include "event_data.h"
#include "fake_rtc.h"
#include "follower_npc.h"
#include "item.h"
#include "load_save.h"
#include "notable_friendship.h"
#include "notable_haunt_talk.h"
#include "notable_haunt_walk.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "save.h"
#include "wayfarer_daily_slots.h"
#include "wayfarer_ferry.h"
#include "wayfarer_persistence.h"
#include "wayfarer_world.h"
#include "wayfarer_world_data.h"
#include "wayfarer_world_sim.h"
#include "gba/flash_internal.h"
#include "test/test.h"
#include "constants/battle_partner.h"
#include "constants/flags.h"
#include "constants/heal_locations.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/notable_haunt_talk.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/species.h"
#include "constants/vars.h"
#include "constants/wayfarer_ferry.h"
#include "constants/wayfarer_origin.h"

#if IS_WAYFARER

// Haunt walks and Lost something's search (notable haunts spec: "Walk with me", "By sea", "Lost something", Engine
// notes "Follower NPCs", "Load validation" step 1).

static struct NotableHauntState *Haunts(void)
{
    return &gSaveBlock3Ptr->notableHaunts;
}

static void ResetHaunts(void)
{
    NotableHaunts_Reset();
    memset(&gSaveBlock3Ptr->NPCfollower, 0, sizeof(gSaveBlock3Ptr->NPCfollower));
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
}

static void Place(u32 i, u8 haunt, u8 characterId)
{
    struct NotableHauntSlot *slot = &Haunts()->slots[i];

    memset(slot, 0, sizeof(*slot));
    slot->haunt = haunt;
    slot->characterId = characterId;
}

// The engine's NPC follower as a notable partner: the trainer's own walker sprite names them.
static void FollowerIs(u8 characterId)
{
    memset(&gSaveBlock3Ptr->NPCfollower, 0, sizeof(gSaveBlock3Ptr->NPCfollower));
    if (characterId == NOTABLE_TRAINER_NONE)
        return;
    SetFollowerNPCData(FNPC_DATA_IN_PROGRESS, TRUE);
    SetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER, PARTNER_NOTABLE);
    SetFollowerNPCData(FNPC_DATA_GFX_ID, gWayfarerWorldTrainers[WorldSim_SlotForCharacter(characterId)].graphicsId);
    SetFollowerNPCData(FNPC_DATA_FOLLOWER_FLAGS, HAUNT_WALK_FOLLOWER_FLAGS);
}

// A haunt walk in progress, as NotableHaunts_StartWalk leaves it (without the field object).
static void Walking(u8 haunt, u8 characterId)
{
    NotableHaunts_SetQuestInProgress(haunt, HAUNT_IN_PROGRESS_WALK);
    FollowerIs(characterId);
    gSaveBlock3Ptr->NPCfollower.script = NotableHaunt_EventScript_WalkerTalk;
}

static void Party(u16 hp)
{
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_PIKACHU, 20, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);
}

static u32 Accept(u8 haunt, u8 characterId)
{
    gSpecialVar_0x8004 = characterId;
    gSpecialVar_0x8005 = haunt;
    return NotableHaunt_AcceptQuest();
}

TEST("Haunt quests: A walk is offered only where a follower can start: no follower already, and a trainer with walking frames")
{
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK);
    EXPECT(NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK), HAUNT_TALK_PROPOSAL);

    // Someone already walks with the player: the haunt behaves as if completed, with the claim clear.
    FollowerIs(NOTABLE_TRAINER_MISTY);
    EXPECT(!NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK), HAUNT_TALK_QUIRK);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROCK_TUNNEL));
    FollowerIs(NOTABLE_TRAINER_NONE);

    // Another haunt's quest is in progress (a Swap battle parked across its return to the field).
    NotableHaunts_SetQuestInProgress(NOTABLE_HAUNT_MT_MOON_OUTSIDE, HAUNT_IN_PROGRESS_SWAP_BATTLE);
    EXPECT(!NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK));
    NotableHaunts_SetQuestInProgress(0, HAUNT_IN_PROGRESS_NONE);

    // A face-only trainer stands at the haunt but can't walk.
    Place(0, NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_KOGA);
    EXPECT_EQ(WorldSim_SlotForCharacter(NOTABLE_TRAINER_KOGA), 0xFF);
    EXPECT(!NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_KOGA));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_KOGA), HAUNT_TALK_QUIRK);

    // Not a walk haunt, not the placed trainer.
    EXPECT(!NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_BROCK));
    EXPECT(!NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_NONE));
    ResetHaunts();
}

TEST("Haunt quests: A walk is never offered in a One-Type run")
{
    u8 oneType = gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge;

    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = TYPE_ROCK;
    EXPECT(IsOneTypeChallengeActive());
    EXPECT(!NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK));
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = oneType;
    ResetHaunts();
}

TEST("Haunt quests: By sea, the walk is offered only with a ship at the berth and the S.S. Ticket")
{
    bool8 hadTicket = CheckBagHasItem(ITEM_SS_TICKET, 1);

    ResetHaunts();
    Place(0, NOTABLE_HAUNT_VERMILION_HARBOUR, NOTABLE_TRAINER_MISTY);
    if (hadTicket)
        RemoveBagItem(ITEM_SS_TICKET, 1);
    EXPECT(!NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_VERMILION_HARBOUR, NOTABLE_TRAINER_MISTY));
    AddBagItem(ITEM_SS_TICKET, 1);
    EXPECT_EQ(NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_VERMILION_HARBOUR, NOTABLE_TRAINER_MISTY),
              Ferry_GetPortShip(FERRY_PORT_VERMILION) != FERRY_SHIP_NONE);
    if (!hadTicket)
        RemoveBagItem(ITEM_SS_TICKET, 1);
    ResetHaunts();
}

TEST("Haunt quests: By sea, a berth's ship out of service boards no walk: the Aqua during the maiden voyage")
{
    u16 origin = gSaveBlock3Ptr->wayfarerHoenn.startingOriginId, aquaState = VarGet(VAR_SSAQUA_STATE);
    bool8 hadTicket = CheckBagHasItem(ITEM_SS_TICKET, 1);
    u8 hour;

    if (!hadTicket)
        AddBagItem(ITEM_SS_TICKET, 1);
    FakeRtc_ManuallySetTime(1, 12, 0, 0);
    // A Johto start before the maiden voyage: the berth keeps the Aqua in, but its sailor runs the story voyage.
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
    VarSet(VAR_SSAQUA_STATE, 0);
    EXPECT(Ferry_IsMaidenVoyagePending());
    EXPECT_EQ(Ferry_GetPortShip(FERRY_PORT_OLIVINE), FERRY_SHIP_AQUA);
    EXPECT(!NotableHaunt_CanBoardBySea(FERRY_PORT_OLIVINE));
    // Once the voyage is over the Aqua is a ferry like any other, and the walk boards her.
    VarSet(VAR_SSAQUA_STATE, 8);
    EXPECT(!Ferry_IsMaidenVoyagePending());
    EXPECT_EQ(Ferry_GetPortShip(FERRY_PORT_OLIVINE), FERRY_SHIP_AQUA);
    EXPECT(NotableHaunt_CanBoardBySea(FERRY_PORT_OLIVINE));
    // Lilycove, at an hour its table berths the Aqua: none in service while the voyage is pending, so no walk.
    for (hour = 0; hour < 24 && Ferry_ScheduledShip(FERRY_PORT_LILYCOVE, hour) != FERRY_SHIP_AQUA; hour++)
        ;
    EXPECT(hour < 24);
    FakeRtc_ManuallySetTime(1, hour, 0, 0);
    VarSet(VAR_SSAQUA_STATE, 0);
    EXPECT(Ferry_GetPortShip(FERRY_PORT_LILYCOVE) != FERRY_SHIP_AQUA);
    EXPECT(!NotableHaunt_CanBoardBySea(FERRY_PORT_LILYCOVE));
    VarSet(VAR_SSAQUA_STATE, 8);
    EXPECT_EQ(Ferry_GetPortShip(FERRY_PORT_LILYCOVE), FERRY_SHIP_AQUA);
    EXPECT(NotableHaunt_CanBoardBySea(FERRY_PORT_LILYCOVE));
    // No ticket, no port: never.
    RemoveBagItem(ITEM_SS_TICKET, 1);
    EXPECT(!NotableHaunt_CanBoardBySea(FERRY_PORT_OLIVINE));
    EXPECT(!NotableHaunt_CanBoardBySea(FERRY_PORT_NONE));
    if (hadTicket)
        AddBagItem(ITEM_SS_TICKET, 1);
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = origin;
    VarSet(VAR_SSAQUA_STATE, aquaState);
}

TEST("Haunt quests: YES to a walk starts it with an able POKéMON, and is NOT_READY without one")
{
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK);
    Party(0);
    EXPECT_EQ(Accept(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK), HAUNT_ACCEPT_NOT_READY);
    Party(30);
    EXPECT_EQ(Accept(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK), HAUNT_ACCEPT_WALK);
    // Another trainer than the placed one only answers.
    EXPECT_EQ(Accept(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_MISTY), HAUNT_ACCEPT_ANSWERED);
    ResetHaunts();
}

TEST("Haunt quests: A haunt walk's trainer stays at their haunt: no walk partner, but the battle partner")
{
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK);
    Walking(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(NotableHaunts_GetWalkHaunt(), NOTABLE_HAUNT_ROCK_TUNNEL);
    EXPECT_EQ(NotableHaunts_GetWalkCharacter(), NOTABLE_TRAINER_BROCK);
    // Neither the world context, placement nor the phone sees a partner...
    EXPECT_EQ(NotableInteractions_PartnerSlot(), 0xFF);
    // ...but in battle Brock fights beside the player with up to three of his team.
    NotableInteractions_FillPartnerParty();
    EXPECT_GT(NotableInteractions_PartnerTrainer()->partySize, 0);
    EXPECT_LE(NotableInteractions_PartnerTrainer()->partySize, 3);
    // No other walk is offered meanwhile, and the follower's flags leave Fly, Teleport and an Escape Rope blocked.
    Place(1, NOTABLE_HAUNT_VICTORY_ROAD, NOTABLE_TRAINER_MISTY);
    EXPECT(!NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_VICTORY_ROAD, NOTABLE_TRAINER_MISTY));
    EXPECT(!(HAUNT_WALK_FOLLOWER_FLAGS & FOLLOWER_NPC_FLAG_CAN_LEAVE_ROUTE));
    EXPECT(HAUNT_WALK_FOLLOWER_FLAGS & FOLLOWER_NPC_FLAG_CLEAR_ON_WHITE_OUT);
    // The Notable interactions walk's follower is still a partner.
    NotableHaunts_SetQuestInProgress(0, HAUNT_IN_PROGRESS_NONE);
    EXPECT_EQ(NotableInteractions_PartnerSlot(), WorldSim_SlotForCharacter(NOTABLE_TRAINER_BROCK));
    ResetHaunts();
}

TEST("Haunt quests: Rock Tunnel's walk: the south door completes it and the north door is a wrong exit")
{
    const struct NotableHaunt *tunnel = NotableHaunt_Get(NOTABLE_HAUNT_ROCK_TUNNEL);
    const struct NotableHaunt *harbour = NotableHaunt_Get(NOTABLE_HAUNT_VERMILION_HARBOUR);

    EXPECT_EQ(NotableHaunt_WalkExitAt(tunnel, MAP_ROCK_TUNNEL_B1F_HNS, 18, 37, HAUNT_EDGE_NONE), HAUNT_WALK_EXIT_DONE);
    EXPECT_EQ(NotableHaunt_WalkExitAt(tunnel, MAP_ROCK_TUNNEL_B1F_HNS, 17, 2, HAUNT_EDGE_NONE), HAUNT_WALK_EXIT_WRONG);
    // The standing tile, the warps between the floors and another map are no exit.
    EXPECT_EQ(NotableHaunt_WalkExitAt(tunnel, MAP_ROCK_TUNNEL_B1F_HNS, 19, 3, HAUNT_EDGE_NONE), HAUNT_WALK_EXIT_NONE);
    EXPECT_EQ(NotableHaunt_WalkExitAt(tunnel, MAP_ROCK_TUNNEL_1F_HNS, 18, 37, HAUNT_EDGE_NONE), HAUNT_WALK_EXIT_NONE);
    EXPECT_EQ(NotableHaunt_WalkExitAt(tunnel, MAP_ROCK_TUNNEL_B1F_HNS, 0, 0, HAUNT_EDGE_NORTH), HAUNT_WALK_EXIT_NONE);
    // By sea the harbour's north edge is a wrong exit, and there is no exit on land.
    EXPECT_EQ(NotableHaunt_WalkExitAt(harbour, MAP_VERMILION_CITY_PORT_OUTSIDE_HNS, 0, 0, HAUNT_EDGE_NORTH), HAUNT_WALK_EXIT_WRONG);
    EXPECT_EQ(NotableHaunt_WalkExitAt(harbour, MAP_VERMILION_CITY_PORT_OUTSIDE_HNS, 0, 0, HAUNT_EDGE_SOUTH), HAUNT_WALK_EXIT_NONE);
    EXPECT(harbour->exit == NULL);
    // Not a walk.
    EXPECT_EQ(NotableHaunt_WalkExitAt(NotableHaunt_Get(NOTABLE_HAUNT_MT_MOON_OUTSIDE), MAP_ROCK_TUNNEL_B1F_HNS, 18, 37,
                                      HAUNT_EDGE_NONE), HAUNT_WALK_EXIT_NONE);
}

TEST("Haunt quests: By sea: off the ship at the next port completes the walk, at the first asks, and the next cast-off ends it")
{
    u32 walkStop;

    for (walkStop = 0; walkStop < FERRY_LOOP_LENGTH; walkStop++)
    {
        u8 next = (walkStop + 1) % FERRY_LOOP_LENGTH, after = (walkStop + 2) % FERRY_LOOP_LENGTH;

        // Boarded, before cast-off: stepping off is a wrong exit, and the walk goes on.
        EXPECT_EQ(NotableHaunt_SeaExitAt(walkStop, walkStop, FERRY_PHASE_PORT), HAUNT_WALK_EXIT_WRONG);
        EXPECT(NotableHaunt_SeaWalkGoesOn(walkStop, walkStop, FERRY_PHASE_PORT));
        // At sea: nothing to step off to.
        EXPECT_EQ(NotableHaunt_SeaExitAt(walkStop, next, FERRY_PHASE_SEA), HAUNT_WALK_EXIT_NONE);
        EXPECT(NotableHaunt_SeaWalkGoesOn(walkStop, next, FERRY_PHASE_SEA));
        // In at the next port: stepping off completes it.
        EXPECT_EQ(NotableHaunt_SeaExitAt(walkStop, next, FERRY_PHASE_PORT), HAUNT_WALK_EXIT_DONE);
        EXPECT(NotableHaunt_SeaWalkGoesOn(walkStop, next, FERRY_PHASE_PORT));
        // Cast off again with the player aboard: the walk is over.
        EXPECT(!NotableHaunt_SeaWalkGoesOn(walkStop, after, FERRY_PHASE_SEA));
        EXPECT_EQ(NotableHaunt_SeaExitAt(walkStop, after, FERRY_PHASE_PORT), HAUNT_WALK_EXIT_NONE);
    }
    // A ship that doesn't call at the walk's port carries no walk.
    EXPECT(!NotableHaunt_SeaWalkGoesOn(FERRY_LOOP_LENGTH, 0, FERRY_PHASE_PORT));
    EXPECT_EQ(NotableHaunt_SeaExitAt(FERRY_LOOP_LENGTH, 0, FERRY_PHASE_PORT), HAUNT_WALK_EXIT_NONE);
}

// Day 7 at no badges: Brock at Rock Tunnel (the host mirror, game/tools/notable_haunts/placement.py).
static void PlaceDay7(void)
{
    gDailySlotsDebugWorldProgress = 0;
    gDailySlotsDebugFlags |= DAILY_DEBUG_WORLD_PROGRESS;
    gPokemonStoragePtr->dailySlots.stampDay = 7;
    NotableHaunts_UpdatePlacement();
}

TEST("Haunt quests: Any quest in progress holds the placement, and its end lets the next update draw again")
{
    ResetHaunts();
    PlaceDay7();
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_ROCK_TUNNEL), NOTABLE_TRAINER_BROCK);
    NotableHaunts_SetQuestInProgress(NOTABLE_HAUNT_ROCK_TUNNEL, HAUNT_IN_PROGRESS_SWAP_BATTLE);
    gPokemonStoragePtr->dailySlots.stampDay = 8;
    NotableHaunts_UpdatePlacement();
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_ROCK_TUNNEL), NOTABLE_TRAINER_BROCK);
    NotableHaunts_SetQuestInProgress(0, HAUNT_IN_PROGRESS_NONE);
    NotableHaunts_UpdatePlacement();
    EXPECT_NE(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_ROCK_TUNNEL), NOTABLE_TRAINER_BROCK);
    ResetHaunts();
}

TEST("Haunt quests: Giving up or a whiteout ends the walk unpaid, the trainer back at their haunt")
{
    ResetHaunts();
    PlaceDay7();
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_ROCK_TUNNEL), NOTABLE_TRAINER_BROCK);

    // A whiteout: the follower's flag has cleared it; the walk ends.
    Walking(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK);
    NotableHaunts_OnWhiteOut();
    EXPECT(!PlayerHasFollowerNPC());
    EXPECT_EQ(NotableHaunts_GetWalkHaunt(), 0);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROCK_TUNNEL));
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_ROCK_TUNNEL), NOTABLE_TRAINER_BROCK);
    EXPECT(NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK));

    // Giving up (the follower is gone with it).
    Walking(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_NONE);
    NotableHaunts_EndWalk();
    EXPECT_EQ(NotableHaunts_GetWalkHaunt(), 0);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROCK_TUNNEL));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK), HAUNT_TALK_PROPOSAL);

    // A whiteout with no haunt walk leaves the Notable interactions walk's follower alone.
    FollowerIs(NOTABLE_TRAINER_MISTY);
    NotableHaunts_OnWhiteOut();
    EXPECT(PlayerHasFollowerNPC());
    ResetHaunts();
}

TEST("Haunt quests: A walk whose follower the engine dropped is over: unpaid, and an interactions walk is never its walker")
{
    ResetHaunts();
    PlaceDay7();
    Walking(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(NotableHaunts_GetWalkHaunt(), NOTABLE_HAUNT_ROCK_TUNNEL);
    // No free object slot on a warp: the engine clears the follower and the walk goes with it.
    ClearFollowerNPCData();
    EXPECT_EQ(NotableHaunts_GetWalkHaunt(), 0);
    EXPECT_EQ(NotableHaunts_GetWalkCharacter(), NOTABLE_TRAINER_NONE);
    // A Notable interactions walk started before the map loads again is its own partner, not the haunt's walker.
    FollowerIs(NOTABLE_TRAINER_MISTY);
    EXPECT_EQ(NotableHaunts_GetWalkHaunt(), 0);
    EXPECT_EQ(NotableInteractions_PartnerSlot(), WorldSim_SlotForCharacter(NOTABLE_TRAINER_MISTY));
    // The next spawn drops the mark, unpaid: the claim is clear and the walk is offered again.
    NotableHaunts_DropLostWalk();
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_NONE);
    EXPECT(PlayerHasFollowerNPC());
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROCK_TUNNEL));
    FollowerIs(NOTABLE_TRAINER_NONE);
    EXPECT(NotableHaunt_CanOfferWalk(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK));
    // A walk with its follower is left alone.
    Walking(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK);
    NotableHaunts_DropLostWalk();
    EXPECT_EQ(NotableHaunts_GetWalkHaunt(), NOTABLE_HAUNT_ROCK_TUNNEL);
    ResetHaunts();
}

TEST("Haunt quests: A reload ends the walk: load validation removes its follower and keeps the interactions walk's")
{
    ResetHaunts();
    Place(0, NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK);
    Walking(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK);
    EXPECT(NotableHaunts_OnLoad());
    EXPECT(!PlayerHasFollowerNPC());
    EXPECT_EQ(NotableHaunts_GetWalkHaunt(), 0);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROCK_TUNNEL));
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_ROCK_TUNNEL), NOTABLE_TRAINER_BROCK);

    FollowerIs(NOTABLE_TRAINER_MISTY);
    EXPECT(NotableHaunts_OnLoad());
    EXPECT(PlayerHasFollowerNPC());
    ResetHaunts();
}

TEST("Haunt quests: A save made mid-walk loads with the walk ended and the haunt's quest still open")
{
    u8 loadStatus;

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
    PlaceDay7();
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_ROCK_TUNNEL), NOTABLE_TRAINER_BROCK);
    Walking(NOTABLE_HAUNT_ROCK_TUNNEL, NOTABLE_TRAINER_BROCK);
    // The follower's object on the map, which the save keeps with the others.
    gObjectEvents[1].active = TRUE;
    gObjectEvents[1].localId = OBJ_EVENT_ID_NPC_FOLLOWER;
    HandleSavingData(SAVE_NORMAL);
    ClearSav1();
    ClearSav2();
    ClearSav3();
    loadStatus = LoadGameSave(SAVE_NORMAL);
    ClearSaveData();
    Save_ResetSaveCounters();
    EXPECT_EQ(loadStatus, SAVE_STATUS_OK);
    EXPECT(!PlayerHasFollowerNPC());
    EXPECT(!gSaveBlock1Ptr->objectEvents[1].active);
    EXPECT(!gObjectEvents[1].active);
    EXPECT_EQ(NotableHaunts_GetWalkHaunt(), 0);
    EXPECT_EQ(NotableHaunts_GetPlacedCharacter(NOTABLE_HAUNT_ROCK_TUNNEL), NOTABLE_TRAINER_BROCK);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROCK_TUNNEL));
    ResetHaunts();
}

TEST("Haunt quests: Lost something: YES opens the search at the active spot, finding it sets found, and the next talk completes")
{
    const struct NotableHaunt *moon = NotableHaunt_Get(NOTABLE_HAUNT_MT_MOON_OUTSIDE);
    const struct NotableHauntLostSpot *active = NotableHaunt_ActiveLostSpot(moon, NOTABLE_TRAINER_BROCK);
    const struct NotableHauntLostSpot *other = &moon->lostSpots[active == &moon->lostSpots[0] ? 1 : 0];
    s16 xs[NOTABLE_HAUNT_OPEN_SLOTS], ys[NOTABLE_HAUNT_OPEN_SLOTS];
    u8 score;

    ResetHaunts();
    Place(0, NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_BROCK);
    // Nothing is searchable before YES.
    EXPECT_EQ(NotableHaunt_SearchableSpotAt(active->tile.map, active->tile.x, active->tile.y), 0);
    EXPECT_EQ(NotableHaunt_GetSearchableSpots(active->tile.map, xs, ys, NOTABLE_HAUNT_OPEN_SLOTS), 0);
    // NO arms nothing; YES opens the search, and YES again changes nothing.
    EXPECT_EQ(Accept(NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_BROCK), HAUNT_ACCEPT_ANSWERED);
    EXPECT_EQ(NotableHaunts_GetSearch(NOTABLE_HAUNT_MT_MOON_OUTSIDE), HAUNT_SEARCH_SEARCHING);
    EXPECT_EQ(Accept(NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_BROCK), HAUNT_ACCEPT_ANSWERED);
    EXPECT_EQ(NotableHaunts_GetSearch(NOTABLE_HAUNT_MT_MOON_OUTSIDE), HAUNT_SEARCH_SEARCHING);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_BROCK), HAUNT_TALK_PROPOSAL);
    // Only the active spot is searchable, and the Dowsing Machine counts it.
    EXPECT_EQ(NotableHaunt_SearchableSpotAt(active->tile.map, active->tile.x, active->tile.y), NOTABLE_HAUNT_MT_MOON_OUTSIDE);
    EXPECT_EQ(NotableHaunt_SearchableSpotAt(other->tile.map, other->tile.x, other->tile.y), 0);
    EXPECT_EQ(NotableHaunt_GetSearchableSpots(active->tile.map, xs, ys, NOTABLE_HAUNT_OPEN_SLOTS), 1);
    EXPECT_EQ(xs[0], active->tile.x);
    EXPECT_EQ(ys[0], active->tile.y);
    EXPECT_EQ(NotableHaunt_GetSearchableSpots(MAP_ROUTE25_HNS, xs, ys, NOTABLE_HAUNT_OPEN_SLOTS), 0);

    // Found: the spot is spent, and the next talk is the done flow.
    NotableHaunts_SetSearch(NOTABLE_HAUNT_MT_MOON_OUTSIDE, HAUNT_SEARCH_FOUND);
    EXPECT_EQ(NotableHaunt_SearchableSpotAt(active->tile.map, active->tile.x, active->tile.y), 0);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_BROCK), HAUNT_TALK_DONE);
    gSpecialVar_0x8005 = NOTABLE_HAUNT_MT_MOON_OUTSIDE;
    EXPECT(NotableHaunt_BufferDoneLine());

    // The reward given: claim set, search back to none, +10 friendship, then QUIRK.
    score = gSaveBlock3Ptr->notableFriendship.score[NOTABLE_TRAINER_BROCK - 1];
    NotableHaunts_OnQuestCompleted(NOTABLE_HAUNT_MT_MOON_OUTSIDE, FALSE);
    EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_MT_MOON_OUTSIDE));
    EXPECT_EQ(NotableHaunts_GetSearch(NOTABLE_HAUNT_MT_MOON_OUTSIDE), HAUNT_SEARCH_NONE);
    EXPECT_EQ(gSaveBlock3Ptr->notableFriendship.score[NOTABLE_TRAINER_BROCK - 1], score + 10);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_BROCK), HAUNT_TALK_QUIRK);
    EXPECT(NotableHaunts_IsValid());
    ResetHaunts();
}

#endif // IS_WAYFARER
