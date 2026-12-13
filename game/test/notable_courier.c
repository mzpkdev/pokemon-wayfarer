#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "follower_npc.h"
#include "item.h"
#include "league_events.h"
#include "league_selection.h"
#include "notable_courier.h"
#include "notable_friendship.h"
#include "notable_haunt_talk.h"
#include "notable_haunts.h"
#include "notable_trainers.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "text.h"
#include "wayfarer_daily_slots.h"
#include "wayfarer_walkers.h"
#include "wayfarer_world.h"
#include "wayfarer_world_data.h"
#include "wayfarer_world_sim.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/battle_partner.h"
#include "constants/characters.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/notable_haunt_talk.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"

#if IS_WAYFARER

// Notable haunts spec, Courier: giving the parcel, away lines, refreshing the trail, delivery, and limits.

#define MESSAGE_LINE_PIXELS 208

// The world simulation hides a Gym's leader object while they are pinned elsewhere; a test sets that flag itself.
extern const u8 MossdeepCity_Gym_EventScript_TateAndLiza[];
extern const u8 MauvilleCity_EventScript_Wattson[];

static void ShowGymObject(u8 characterId, bool32 shown)
{
    const struct WayfarerWorldTrainer *trainer = &gWayfarerWorldTrainers[WorldSim_SlotForCharacter(characterId)];
    u16 map = WorldSim_NodeMap(trainer->gymNode);
    u16 flag = GetObjectEventFlagIdByLocalIdAndMap(trainer->leaderLocalId, map & 0xFF, map >> 8);

    if (shown)
        FlagClear(flag);
    else
        FlagSet(flag);
}

static void ResetCourier(u32 worldProgress)
{
    NotableHaunts_Reset();
    ClearBag();
    memset(&gSaveBlock3Ptr->NPCfollower, 0, sizeof(gSaveBlock3Ptr->NPCfollower));
    gSaveBlock3Ptr->leagueEvent.invitationState = 0;
    ShowGymObject(NOTABLE_TRAINER_MISTY, TRUE);
    gDailySlotsDebugWorldProgress = worldProgress;
    gDailySlotsDebugFlags |= DAILY_DEBUG_WORLD_PROGRESS;
}

static void EndCourier(void)
{
    ShowGymObject(NOTABLE_TRAINER_MISTY, TRUE);
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
    memset(&gSaveBlock3Ptr->NPCfollower, 0, sizeof(gSaveBlock3Ptr->NPCfollower));
    gSaveBlock3Ptr->leagueEvent.invitationState = 0;
}

static void Place(u32 i, u8 haunt, u8 characterId)
{
    struct NotableHauntSlot *slot = &gSaveBlock3Ptr->notableHaunts.slots[i];

    memset(slot, 0, sizeof(*slot));
    slot->haunt = haunt;
    slot->characterId = characterId;
}

// The trainer walking with the player (the Notable interactions walk), as test/notable_haunts.c sets it.
static void WalkWith(u8 characterId)
{
    memset(&gSaveBlock3Ptr->NPCfollower, 0, sizeof(gSaveBlock3Ptr->NPCfollower));
    SetFollowerNPCData(FNPC_DATA_IN_PROGRESS, TRUE);
    SetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER, PARTNER_NOTABLE);
    SetFollowerNPCData(FNPC_DATA_GFX_ID, gWayfarerWorldTrainers[WorldSim_SlotForCharacter(characterId)].graphicsId);
}

static void AcceptLineup(enum LeagueId league, u8 characterId)
{
    gSaveBlock3Ptr->leagueEvent.invitationState = LEAGUE_INVITATION_ACCEPTED;
    gSaveBlock3Ptr->leagueEvent.eventId = 1;
    gSaveBlock3Ptr->leagueEvent.acceptedLeague = league;
    memset(&gPokemonStoragePtr->leagueEventTeams.lineup, 0, sizeof(gPokemonStoragePtr->leagueEventTeams.lineup));
    gPokemonStoragePtr->leagueEventTeams.lineup[2].characterId = characterId;
}

static bool32 Contains(const u8 *text, const u8 *part)
{
    u32 n = StringLength(part);
    for (; *text != EOS; text++)
    {
        if (StringCompareN(text, part, n) == 0)
            return TRUE;
    }
    return FALSE;
}

// Every line of an expanded message fits the field message box, and every box holds at most two lines.
static bool32 FitsMessageBoxes(const u8 *text)
{
    u8 line[128];
    u32 length = 0, lines = 1;

    for (;; text++)
    {
        if (*text == CHAR_NEWLINE || *text == CHAR_PROMPT_SCROLL || *text == CHAR_PROMPT_CLEAR || *text == EOS)
        {
            line[length] = EOS;
            if (GetStringWidth(FONT_NORMAL, line, 0) > MESSAGE_LINE_PIXELS)
                return FALSE;
            if (*text == EOS)
                return TRUE;
            if (*text == CHAR_NEWLINE && ++lines > 2)
                return FALSE;
            if (*text == CHAR_PROMPT_CLEAR)
                lines = 1;
            length = 0;
            continue;
        }
        if (length >= ARRAY_COUNT(line) - 1)
            return FALSE;
        line[length++] = *text;
    }
}

static bool8 Give(u8 sender, u8 haunt)
{
    gSpecialVar_0x8004 = sender;
    gSpecialVar_0x8005 = haunt;
    return NotableCourier_Give();
}

// Brock at Viridian City (a Courier haunt) sends to Misty at Cerulean Cape, his only Kanto neighbour.
static void GiveBrockToMisty(void)
{
    Place(0, NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK);
    Place(1, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY);
    ShowGymObject(NOTABLE_TRAINER_MISTY, FALSE);
    EXPECT(Give(NOTABLE_TRAINER_BROCK, NOTABLE_HAUNT_VIRIDIAN_CITY));
}

TEST("Courier: the PARCEL is its own key item, apart from Oak's")
{
    EXPECT_NE(ITEM_COURIER_PARCEL, ITEM_OAKS_PARCEL);
    EXPECT_EQ(GetItemPocket(ITEM_COURIER_PARCEL), POCKET_KEY_ITEMS);
    EXPECT_NE(GetItemImportance(ITEM_COURIER_PARCEL), 0);
    EXPECT_EQ(GetItemPrice(ITEM_COURIER_PARCEL), 0);
    // The saved first-time item flags keep their size.
    EXPECT_EQ(ITEM_FLAGS_COUNT, 113);
}

TEST("Courier: YES gives the PARCEL and saves the parcel, its trail already told")
{
    ResetCourier(20);
    GiveBrockToMisty();
    EXPECT(CheckBagHasItem(ITEM_COURIER_PARCEL, 1));
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_COURIER_PARCEL), 1);
    EXPECT(!CheckBagHasItem(ITEM_OAKS_PARCEL, 1));
    EXPECT(NotableHaunts_IsCourierActive());
    EXPECT_EQ(NotableHaunts_GetCourierSender(), NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(NotableHaunts_GetCourierRecipient(), NOTABLE_TRAINER_MISTY);
    EXPECT(NotableHaunts_IsCourierTrailSaid());
    // The claim is set with the parcel, so this placement gives no second one.
    EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_VIRIDIAN_CITY));
    // The giving meeting never retells the trail; the recipient is due a delivery; anyone else, nothing.
    EXPECT_EQ(GetNotableCourierFollowUp(NOTABLE_TRAINER_BROCK), COURIER_FOLLOWUP_NONE);
    EXPECT_EQ(GetNotableCourierFollowUp(NOTABLE_TRAINER_MISTY), COURIER_FOLLOWUP_DELIVERY);
    EXPECT_EQ(GetNotableCourierFollowUp(NOTABLE_TRAINER_ERIKA), COURIER_FOLLOWUP_NONE);
    // One parcel at a time.
    EXPECT(!Give(NOTABLE_TRAINER_BROCK, NOTABLE_HAUNT_VIRIDIAN_CITY));
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_COURIER_PARCEL), 1);
    EndCourier();
}

TEST("Courier: with no one to name, or no room in Key Items, nothing is given")
{
    u16 item;

    ResetCourier(20);
    Place(0, NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK);
    EXPECT(!Give(NOTABLE_TRAINER_BROCK, NOTABLE_HAUNT_VIRIDIAN_CITY));
    EXPECT(!NotableHaunts_IsCourierActive());
    EXPECT(!CheckBagHasItem(ITEM_COURIER_PARCEL, 1));

    Place(1, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY);
    for (item = ITEM_NONE + 1; item < ITEMS_COUNT && CheckBagHasSpace(ITEM_COURIER_PARCEL, 1); item++)
    {
        if (item != ITEM_COURIER_PARCEL && GetItemPocket(item) == POCKET_KEY_ITEMS)
            AddBagItem(item, 1);
    }
    EXPECT(!CheckBagHasSpace(ITEM_COURIER_PARCEL, 1));
    EXPECT(!Give(NOTABLE_TRAINER_BROCK, NOTABLE_HAUNT_VIRIDIAN_CITY));
    EXPECT(!NotableHaunts_IsCourierActive());
    EndCourier();
}

TEST("Courier: the trail names the recipient's haunt once, until a recompute moves them")
{
    ResetCourier(20);
    GiveBrockToMisty();
    // Placement clears the trail bit when the sender's or the recipient's haunt changes.
    gSaveBlock3Ptr->notableHaunts.courier.trail = FALSE;
    EXPECT_EQ(GetNotableCourierFollowUp(NOTABLE_TRAINER_BROCK), COURIER_FOLLOWUP_TRAIL);
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT(NotableCourier_BufferTrail());
    EXPECT(Contains(gStringVar4, NotableHaunt_TrainerName(NOTABLE_TRAINER_MISTY)));
    EXPECT(Contains(gStringVar4, NotableHaunt_Get(NOTABLE_HAUNT_CERULEAN_CAPE)->name));
    EXPECT(NotableHaunts_IsCourierTrailSaid());
    EXPECT_EQ(GetNotableCourierFollowUp(NOTABLE_TRAINER_BROCK), COURIER_FOLLOWUP_NONE);
    // Only the sender tells it.
    gSpecialVar_0x8004 = NOTABLE_TRAINER_MISTY;
    EXPECT(!NotableCourier_BufferTrail());
    EndCourier();
}

TEST("Courier: an unplaced recipient is named by their Gym's town, or by why they are away")
{
    ResetCourier(20);
    GiveBrockToMisty();

    // Misty leaves her haunt and is back in her Gym: the trail names her town.
    Place(1, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_NONE);
    ShowGymObject(NOTABLE_TRAINER_MISTY, TRUE);
    EXPECT(NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_MISTY));
    EXPECT(BufferNotableCourierTrail(NOTABLE_TRAINER_BROCK));
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("CERULEAN CITY")));

    // A recipient with no Gym: in the accepted lineup, walking with the player, or nowhere known.
    gSaveBlock3Ptr->notableHaunts.courier.recipient = NOTABLE_TRAINER_LANCE;
    AcceptLineup(LEAGUE_ID_HOENN, NOTABLE_TRAINER_LANCE);
    EXPECT(BufferNotableCourierTrail(NOTABLE_TRAINER_BROCK));
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("HOENN LEAGUE")));
    AcceptLineup(LEAGUE_ID_MASTERS, NOTABLE_TRAINER_LANCE);
    EXPECT(BufferNotableCourierTrail(NOTABLE_TRAINER_BROCK));
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("SEVII ISLANDS")));
    gSaveBlock3Ptr->leagueEvent.invitationState = 0;

    WalkWith(NOTABLE_TRAINER_LANCE);
    EXPECT(BufferNotableCourierTrail(NOTABLE_TRAINER_BROCK));
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("travelling with you!")));
    memset(&gSaveBlock3Ptr->NPCfollower, 0, sizeof(gSaveBlock3Ptr->NPCfollower));

    EXPECT(BufferNotableCourierTrail(NOTABLE_TRAINER_BROCK));
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("Nobody")));
    EXPECT(Contains(gStringVar4, NotableHaunt_TrainerName(NOTABLE_TRAINER_LANCE)));
    EndCourier();
}

TEST("Courier: Blue, unplaced, is named by Viridian City once he holds its Gym, and by nobody before")
{
    u8 slot = WorldSim_SlotForCharacter(NOTABLE_TRAINER_BLUE);
    struct WayfarerWorldRecord *record = &WayfarerWorld_GetState()->records[slot];
    bool8 seated = record->seated;

    ASSUME(slot < WORLD_SIM_TRAINER_COUNT);
    ResetCourier(20);
    GiveBrockToMisty();
    gSaveBlock3Ptr->notableHaunts.courier.recipient = NOTABLE_TRAINER_BLUE;
    // Giovanni still leads, or Blue not yet seated: no Gym of his, so nobody knows where he is.
    record->seated = FALSE;
    EXPECT(!NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_BLUE));
    EXPECT(BufferNotableCourierTrail(NOTABLE_TRAINER_BROCK));
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("Nobody")));
    // Seated: his Gym's town, as for any Gym Leader.
    record->seated = TRUE;
    EXPECT(NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_BLUE));
    EXPECT(BufferNotableCourierTrail(NOTABLE_TRAINER_BROCK));
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("VIRIDIAN CITY")));
    EXPECT(Contains(gStringVar4, NotableHaunt_TrainerName(NOTABLE_TRAINER_BLUE)));
    record->seated = seated;
    EndCourier();
}

TEST("Courier: the away lines go first: a Gym leader with the player or at the league isn't named by their town")
{
    ResetCourier(20);
    GiveBrockToMisty();
    // Placed at a haunt with her Gym's object still showing, the partner and league lines still win.
    ShowGymObject(NOTABLE_TRAINER_MISTY, TRUE);
    EXPECT(NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_MISTY));

    WalkWith(NOTABLE_TRAINER_MISTY);
    EXPECT(BufferNotableCourierTrail(NOTABLE_TRAINER_BROCK));
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("travelling with you!")));
    EXPECT(!Contains(gStringVar4, COMPOUND_STRING("CERULEAN")));
    memset(&gSaveBlock3Ptr->NPCfollower, 0, sizeof(gSaveBlock3Ptr->NPCfollower));

    AcceptLineup(LEAGUE_ID_INDIGO, NOTABLE_TRAINER_MISTY);
    EXPECT(BufferNotableCourierTrail(NOTABLE_TRAINER_BROCK));
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("off at the")));
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("INDIGO LEAGUE")));
    EXPECT(!Contains(gStringVar4, COMPOUND_STRING("CERULEAN")));
    gSaveBlock3Ptr->leagueEvent.invitationState = 0;

    // Then her Gym's town while its object shows, and her haunt once it doesn't.
    EXPECT(BufferNotableCourierTrail(NOTABLE_TRAINER_BROCK));
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("CERULEAN CITY")));
    ShowGymObject(NOTABLE_TRAINER_MISTY, FALSE);
    EXPECT(BufferNotableCourierTrail(NOTABLE_TRAINER_BROCK));
    EXPECT(Contains(gStringVar4, NotableHaunt_Get(NOTABLE_HAUNT_CERULEAN_CAPE)->name));
    EndCourier();
}

TEST("Courier: the haunt is checked: a wrong or claimed haunt gives nothing")
{
    ResetCourier(20);
    Place(0, NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK);
    Place(1, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY);
    // Brock isn't at Cerulean Cape.
    EXPECT(!Give(NOTABLE_TRAINER_BROCK, NOTABLE_HAUNT_CERULEAN_CAPE));
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_VIRIDIAN_CITY);
    EXPECT(!Give(NOTABLE_TRAINER_BROCK, NOTABLE_HAUNT_VIRIDIAN_CITY));
    EXPECT(!NotableHaunts_IsCourierActive());
    EXPECT(!CheckBagHasItem(ITEM_COURIER_PARCEL, 1));
    EndCourier();
}

TEST("Courier: the recipient's delivery names the sender; settling removes the PARCEL and pays the sender +10")
{
    u8 brock, misty;

    ResetCourier(20);
    GiveBrockToMisty();
    brock = NotableFriendship_GetScore(NOTABLE_TRAINER_BROCK);
    misty = NotableFriendship_GetScore(NOTABLE_TRAINER_MISTY);

    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT(!NotableCourier_BufferDelivery());
    gSpecialVar_0x8004 = NOTABLE_TRAINER_MISTY;
    EXPECT(NotableCourier_BufferDelivery());
    EXPECT(Contains(gStringVar4, NotableHaunt_TrainerName(NOTABLE_TRAINER_BROCK)));

    NotableCourier_Settle();
    EXPECT(!NotableHaunts_IsCourierActive());
    EXPECT(!CheckBagHasItem(ITEM_COURIER_PARCEL, 1));
    EXPECT_EQ(NotableFriendship_GetScore(NOTABLE_TRAINER_BROCK), brock + 10);
    // The recipient's +10 and reward come from the reward script, not from settling.
    EXPECT_EQ(NotableFriendship_GetScore(NOTABLE_TRAINER_MISTY), misty);
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_BROCK), 0);
    EXPECT_EQ(GetNotableCourierFollowUp(NOTABLE_TRAINER_MISTY), COURIER_FOLLOWUP_NONE);
    // One parcel per placement: the settled haunt stays claimed and gives no other.
    EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_VIRIDIAN_CITY));
    EXPECT(!Give(NOTABLE_TRAINER_BROCK, NOTABLE_HAUNT_VIRIDIAN_CITY));
    EXPECT(!NotableHaunts_IsCourierActive());
    EXPECT(!CheckBagHasItem(ITEM_COURIER_PARCEL, 1));
    // A new placement there clears the claim, and may give another.
    Place(0, NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK);
    EXPECT(Give(NOTABLE_TRAINER_BROCK, NOTABLE_HAUNT_VIRIDIAN_CITY));
    EndCourier();
}

TEST("Courier: a reward with no haunt pays the recipient and claims no haunt")
{
    u8 misty;

    ResetCourier(100);
    GiveBrockToMisty();
    misty = NotableFriendship_GetScore(NOTABLE_TRAINER_MISTY);
    VarSet(VAR_HAUNT_CHARACTER, NOTABLE_TRAINER_MISTY);
    VarSet(VAR_HAUNT_NUMBER, 0);
    NotableHaunt_ClaimReward();
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_MISTY), 1);
    EXPECT_EQ(NotableFriendship_GetScore(NOTABLE_TRAINER_MISTY), misty + 10);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_CERULEAN_CAPE));
    // The sender's haunt was claimed when the parcel was given, not by this reward.
    EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_VIRIDIAN_CITY));

    // With a haunt, the placed trainer is paid and the haunt is claimed, as before.
    VarSet(VAR_HAUNT_CHARACTER, NOTABLE_TRAINER_MISTY);
    VarSet(VAR_HAUNT_NUMBER, NOTABLE_HAUNT_CERULEAN_CAPE);
    NotableHaunt_ClaimReward();
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_MISTY), 2);
    EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_CERULEAN_CAPE));
    EndCourier();
}

TEST("Courier: on load the Bag follows the courier state")
{
    ResetCourier(20);
    GiveBrockToMisty();
    // An active parcel whose PARCEL went missing gets it back.
    RemoveBagItem(ITEM_COURIER_PARCEL, 1);
    EXPECT(NotableHaunts_OnLoad());
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_COURIER_PARCEL), 1);
    // A PARCEL with no active parcel is removed.
    NotableHaunts_ClearCourier();
    EXPECT(NotableHaunts_OnLoad());
    EXPECT(!CheckBagHasItem(ITEM_COURIER_PARCEL, 1));
    // A parcel whose sender can't be placed is settled, its PARCEL removed and nothing paid.
    GiveBrockToMisty();
    gSaveBlock3Ptr->notableHaunts.courier.sender = NOTABLE_TRAINER_TATE_LIZA;
    EXPECT(NotableHaunts_OnLoad());
    EXPECT(!NotableHaunts_IsCourierActive());
    EXPECT(!CheckBagHasItem(ITEM_COURIER_PARCEL, 1));
    EndCourier();
}

TEST("Courier: on load a PARCEL that can't come back to a full Key Items pocket settles the parcel unpaid")
{
    u16 item;
    u8 brock, misty;

    ResetCourier(20);
    GiveBrockToMisty();
    brock = NotableFriendship_GetScore(NOTABLE_TRAINER_BROCK);
    misty = NotableFriendship_GetScore(NOTABLE_TRAINER_MISTY);
    RemoveBagItem(ITEM_COURIER_PARCEL, 1);
    for (item = ITEM_NONE + 1; item < ITEMS_COUNT && CheckBagHasSpace(ITEM_COURIER_PARCEL, 1); item++)
    {
        if (item != ITEM_COURIER_PARCEL && GetItemPocket(item) == POCKET_KEY_ITEMS)
            AddBagItem(item, 1);
    }
    EXPECT(!CheckBagHasSpace(ITEM_COURIER_PARCEL, 1));
    EXPECT(NotableHaunts_OnLoad());
    EXPECT(!NotableHaunts_IsCourierActive());
    EXPECT(!CheckBagHasItem(ITEM_COURIER_PARCEL, 1));
    EXPECT_EQ(NotableFriendship_GetScore(NOTABLE_TRAINER_BROCK), brock);
    EXPECT_EQ(NotableFriendship_GetScore(NOTABLE_TRAINER_MISTY), misty);
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_MISTY), 0);
    EndCourier();
}

TEST("Courier: every trail and delivery line fits the message box")
{
    u32 sender, recipient, haunt, longest = 0, width = 0;

    ResetCourier(20);
    for (haunt = 1; NotableHaunt_Get(haunt) != NULL; haunt++)
    {
        u32 w = GetStringWidth(FONT_NORMAL, NotableHaunt_Get(haunt)->name, 0);
        if (w > width)
        {
            width = w;
            longest = haunt;
        }
    }
    for (recipient = 1; recipient <= NOTABLE_TRAINER_COUNT; recipient++)
    {
        sender = recipient == NOTABLE_TRAINER_BROCK ? NOTABLE_TRAINER_MISTY : NOTABLE_TRAINER_BROCK;
        NotableHaunts_ClearCourier();
        EXPECT(NotableHaunts_StartCourier(sender, recipient));
        Place(0, longest, recipient);
        EXPECT(BufferNotableCourierTrail(sender));
        EXPECT(FitsMessageBoxes(gStringVar4));
        Place(0, longest, NOTABLE_TRAINER_NONE);
        EXPECT(BufferNotableCourierTrail(sender));
        EXPECT(FitsMessageBoxes(gStringVar4));
        AcceptLineup(LEAGUE_ID_INDIGO, recipient);
        EXPECT(BufferNotableCourierTrail(sender));
        EXPECT(FitsMessageBoxes(gStringVar4));
        gSaveBlock3Ptr->leagueEvent.invitationState = 0;
        // The recipient's delivery, naming each sender in turn.
        gSpecialVar_0x8004 = recipient;
        EXPECT(NotableCourier_BufferDelivery());
        EXPECT(FitsMessageBoxes(gStringVar4));
    }
    EndCourier();
}

TEST("Courier: the specials run from a script")
{
    ResetCourier(20);
    Place(0, NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK);
    Place(1, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY);
    RUN_OVERWORLD_SCRIPT(
        setvar VAR_0x8004, NOTABLE_TRAINER_BROCK;
        setvar VAR_0x8005, NOTABLE_HAUNT_VIRIDIAN_CITY;
        specialvar VAR_RESULT, NotableCourier_Give;
    );
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    RUN_OVERWORLD_SCRIPT(
        setvar VAR_0x8004, NOTABLE_TRAINER_MISTY;
        specialvar VAR_RESULT, NotableCourier_FollowUp;
    );
    EXPECT_EQ(gSpecialVar_Result, COURIER_FOLLOWUP_DELIVERY);
    RUN_OVERWORLD_SCRIPT(
        setvar VAR_0x8004, NOTABLE_TRAINER_MISTY;
        specialvar VAR_RESULT, NotableCourier_BufferDelivery;
        special NotableCourier_Settle;
        specialvar VAR_RESULT, NotableCourier_FollowUp;
    );
    EXPECT_EQ(gSpecialVar_Result, COURIER_FOLLOWUP_NONE);
    EXPECT(!CheckBagHasItem(ITEM_COURIER_PARCEL, 1));
    EndCourier();
}

// A Gym Leader's own object on their Gym's map, as the overworld would have it loaded, and that object's own script.
// Stands the player on a map with one of its objects (by local id) spawned in object; returns the object's script.
static const u8 *StandAtObject(u16 map, u8 localId, struct ObjectEvent *object)
{
    const struct MapEvents *events = Overworld_GetMapHeaderByGroupAndId(map >> 8, map & 0xFF)->events;
    u32 i;

    gSaveBlock1Ptr->location.mapGroup = map >> 8;
    gSaveBlock1Ptr->location.mapNum = map & 0xFF;
    memset(object, 0, sizeof(*object));
    object->active = TRUE;
    object->localId = localId;
    for (i = 0; i < events->objectEventCount; i++)
    {
        if (events->objectEvents[i].localId == localId)
            return events->objectEvents[i].script;
    }
    return NULL;
}

// The leader's own Gym object: the world record's, or a face-only leader's first.
static const u8 *StandInGym(u8 characterId, struct ObjectEvent *object)
{
    const struct WayfarerWorldTrainer *trainer;
    const struct NotableHauntGymObject *gym;

    if (NotableHaunts_IsFaceOnlyLeader(characterId))
    {
        gym = &gNotableHauntFaceOnlyGyms[NotableHaunts_GetTrainerHometown(characterId)];
        return StandAtObject(gym->map, gym->localIds[0], object);
    }
    trainer = &gWayfarerWorldTrainers[WorldSim_SlotForCharacter(characterId)];
    return StandAtObject(WorldSim_NodeMap(trainer->gymNode), trainer->leaderLocalId, object);
}

// A parcel for Misty, out while she's home in her Gym as the game would have it: not placed, her Gym object shown,
// already introduced, her next reward (MYSTIC WATER) with room in the Bag.
static const u8 *MistyHomeWithParcel(struct ObjectEvent *object)
{
    GiveBrockToMisty();
    Place(1, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_NONE);
    ShowGymObject(NOTABLE_TRAINER_MISTY, TRUE);
    NotableFriendship_MarkIntroduced(NOTABLE_TRAINER_MISTY);
    return StandInGym(NOTABLE_TRAINER_MISTY, object);
}

static void FillPocketOf(u16 wanted)
{
    u16 item;

    for (item = ITEM_NONE + 1; item < ITEMS_COUNT && CheckBagHasSpace(wanted, 1); item++)
    {
        if (item != wanted && GetItemPocket(item) == GetItemPocket(wanted))
            AddBagItem(item, 1);
    }
}

TEST("Courier at a Gym: the recipient's own Gym object delivers first, then runs the Gym's own script")
{
    struct WarpData location = gSaveBlock1Ptr->location;
    struct ObjectEvent misty;
    const u8 *gymScript;
    u8 brockScore, mistyScore;

    ResetCourier(20);
    gymScript = StandInGym(NOTABLE_TRAINER_MISTY, &misty);
    EXPECT(gymScript != NULL);
    // No parcel: the Gym runs as ever.
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == gymScript);

    gymScript = MistyHomeWithParcel(&misty);
    EXPECT(NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_MISTY));
    EXPECT(IsNotableCourierGymObject(&misty));
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == NotableCourier_EventScript_GymDelivery);
    // The delivery script's specials: the recipient talks, with no haunt.
    gSpecialVar_0x8004 = NOTABLE_TRAINER_NONE;
    gSpecialVar_0x8005 = NOTABLE_HAUNT_VIRIDIAN_CITY;
    NotableCourier_PrepareGymDelivery();
    EXPECT_EQ(gSpecialVar_0x8004, NOTABLE_TRAINER_MISTY);
    EXPECT_EQ(gSpecialVar_0x8005, 0);
    EXPECT(NotableCourier_BufferDelivery());
    EXPECT(Contains(gStringVar4, NotableHaunt_TrainerName(NOTABLE_TRAINER_BROCK)));

    // The reward with no haunt, then settling: +10 each side, the PARCEL gone, no haunt claimed for it.
    brockScore = NotableFriendship_GetScore(NOTABLE_TRAINER_BROCK);
    mistyScore = NotableFriendship_GetScore(NOTABLE_TRAINER_MISTY);
    VarSet(VAR_HAUNT_CHARACTER, NOTABLE_TRAINER_MISTY);
    VarSet(VAR_HAUNT_NUMBER, 0);
    NotableHaunt_ClaimReward();
    NotableCourier_Settle();
    EXPECT_EQ(NotableFriendship_GetScore(NOTABLE_TRAINER_BROCK), brockScore + 10);
    EXPECT_EQ(NotableFriendship_GetScore(NOTABLE_TRAINER_MISTY), mistyScore + 10);
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_MISTY), 1);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_CERULEAN_CAPE));
    EXPECT(!CheckBagHasItem(ITEM_COURIER_PARCEL, 1));

    // Settled: the same talk reaches the Gym's own script, her battle while she's unbeaten.
    EXPECT(!IsNotableCourierGymObject(&misty));
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == gymScript);
    gSaveBlock1Ptr->location = location;
    EndCourier();
}

TEST("Courier at a Gym: a reward that can't be given now leaves the Gym to its own script, the parcel still out")
{
    struct WarpData location = gSaveBlock1Ptr->location;
    struct ObjectEvent misty;
    const u8 *gymScript;
    u16 item;

    ResetCourier(20);
    gymScript = MistyHomeWithParcel(&misty);
    EXPECT_EQ(NotableHaunt_NextReward(NOTABLE_TRAINER_MISTY, 20, &item), HAUNT_REWARD_ITEM);
    EXPECT_EQ(item, ITEM_MYSTIC_WATER);
    EXPECT(CanGiveNotableRewardNow(NOTABLE_TRAINER_MISTY));
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == NotableCourier_EventScript_GymDelivery);

    // Its pocket full: the Gym runs, its battle and TM reachable, and the parcel waits.
    FillPocketOf(ITEM_MYSTIC_WATER);
    EXPECT(!CanGiveNotableRewardNow(NOTABLE_TRAINER_MISTY));
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == gymScript);
    EXPECT(NotableHaunts_IsCourierActive());
    // Room again: the next talk delivers.
    ClearBag();
    AddBagItem(ITEM_COURIER_PARCEL, 1);
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == NotableCourier_EventScript_GymDelivery);

    // A lesson (her third entry, from world progress 40) with no POKéMON able to learn it: the Gym runs.
    ResetCourier(40);
    gymScript = MistyHomeWithParcel(&misty);
    NotableHaunts_SetRewardCounter(NOTABLE_TRAINER_MISTY, 2);
    EXPECT_EQ(NotableHaunt_NextReward(NOTABLE_TRAINER_MISTY, 40, &item), HAUNT_REWARD_LESSON);
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    EXPECT(!CanGiveNotableRewardNow(NOTABLE_TRAINER_MISTY));
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == gymScript);
    EXPECT(NotableHaunts_IsCourierActive());
    gSaveBlock1Ptr->location = location;
    EndCourier();
}

TEST("Courier at a Gym: a delivery that waited lets the next talk run the Gym once, then delivers again")
{
    struct WarpData location = gSaveBlock1Ptr->location;
    struct ObjectEvent misty;
    const u8 *gymScript;

    ResetCourier(20);
    gymScript = MistyHomeWithParcel(&misty);
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == NotableCourier_EventScript_GymDelivery);
    // The delivery waited (a lesson cancelled): the Gym's own script runs once, its battle reachable.
    NotableCourier_SetGymWaited();
    EXPECT(NotableHaunts_HasCourierGymWaited());
    EXPECT(NotableHaunts_OnLoad());
    EXPECT(NotableHaunts_HasCourierGymWaited());
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == gymScript);
    EXPECT(!NotableHaunts_HasCourierGymWaited());
    EXPECT(NotableHaunts_IsCourierActive());
    // Then the delivery again; settling clears the bit with the rest of the parcel.
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == NotableCourier_EventScript_GymDelivery);
    NotableCourier_SetGymWaited();
    NotableCourier_Settle();
    EXPECT(!NotableHaunts_HasCourierGymWaited());
    EXPECT(!gSaveBlock3Ptr->notableHaunts.courier.gymWaited);
    // With no parcel out, the bit can't be set.
    NotableCourier_SetGymWaited();
    EXPECT(!gSaveBlock3Ptr->notableHaunts.courier.gymWaited);
    gSaveBlock1Ptr->location = location;
    EndCourier();
}

TEST("Courier at a Gym: at a first meeting the Gym's own script runs, keeping its introduction")
{
    struct WarpData location = gSaveBlock1Ptr->location;
    struct ObjectEvent misty;
    const u8 *gymScript;

    ResetCourier(20);
    gymScript = MistyHomeWithParcel(&misty);
    NotableFriendship_Reset();
    EXPECT(!NotableFriendship_IsIntroduced(NOTABLE_TRAINER_MISTY));
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == gymScript);
    // Once the Gym has introduced her, the next talk delivers.
    NotableFriendship_MarkIntroduced(NOTABLE_TRAINER_MISTY);
    EXPECT(NotableCourier_GymObjectScript(&misty, gymScript) == NotableCourier_EventScript_GymDelivery);
    gSaveBlock1Ptr->location = location;
    EndCourier();
}

TEST("Courier at a Gym: only the recipient's own object, visible, on their own Gym's map, delivers")
{
    struct WarpData location = gSaveBlock1Ptr->location;
    struct ObjectEvent object;
    const u8 *gymScript;
    u8 mistyLocalId;

    ResetCourier(20);
    MistyHomeWithParcel(&object);
    EXPECT(IsNotableCourierGymObject(&object));
    // The sender's own Gym object keeps its script.
    gymScript = StandInGym(NOTABLE_TRAINER_BROCK, &object);
    EXPECT(NotableCourier_GymObjectScript(&object, gymScript) == gymScript);
    // Misty's object id on Brock's Gym map isn't her.
    mistyLocalId = gWayfarerWorldTrainers[WorldSim_SlotForCharacter(NOTABLE_TRAINER_MISTY)].leaderLocalId;
    object.localId = mistyLocalId;
    EXPECT(!IsNotableCourierGymObject(&object));
    // On her map: another object, or hers invisible, isn't her either.
    StandInGym(NOTABLE_TRAINER_MISTY, &object);
    EXPECT(IsNotableCourierGymObject(&object));
    object.localId = mistyLocalId + 1;
    EXPECT(!IsNotableCourierGymObject(&object));
    object.localId = mistyLocalId;
    object.invisible = TRUE;
    EXPECT(!IsNotableCourierGymObject(&object));
    gSaveBlock1Ptr->location = location;
    EndCourier();
}

TEST("Courier at a Gym: Giovanni's Viridian Gym object delivers a parcel for him")
{
    struct WarpData location = gSaveBlock1Ptr->location;
    struct ObjectEvent giovanni;
    const u8 *gymScript;

    ResetCourier(20);
    EXPECT(NotableHaunts_StartCourier(NOTABLE_TRAINER_BROCK, NOTABLE_TRAINER_GIOVANNI));
    NotableFriendship_MarkIntroduced(NOTABLE_TRAINER_GIOVANNI);
    gymScript = StandInGym(NOTABLE_TRAINER_GIOVANNI, &giovanni);
    EXPECT(gymScript != NULL);
    EXPECT(NotableCourier_GymObjectScript(&giovanni, gymScript) == NotableCourier_EventScript_GymDelivery);
    NotableHaunts_ClearCourier();
    EXPECT(NotableCourier_GymObjectScript(&giovanni, gymScript) == gymScript);
    gSaveBlock1Ptr->location = location;
    EndCourier();
}

TEST("Courier at a Gym: every Gym Leader takes a parcel at their own Gym, in every region, face-only or not")
{
    struct WarpData location = gSaveBlock1Ptr->location;
    struct ObjectEvent leader;
    const u8 *gymScript;
    u64 faceOnly = 0;
    u32 regions = 0;
    u8 id;

    for (id = 1; id <= NOTABLE_TRAINER_COUNT; id++)
    {
        u8 sender = id == NOTABLE_TRAINER_BROCK ? NOTABLE_TRAINER_MISTY : NOTABLE_TRAINER_BROCK;

        if (NotableHaunts_GetTrainerHometown(id) == HAUNT_HOMETOWN_NONE)
            continue;
        if (NotableHaunts_IsFaceOnlyLeader(id))
            faceOnly |= 1ull << (id - 1);
        ResetCourier(20);
        gymScript = StandInGym(id, &leader);
        EXPECT(gymScript != NULL);
        EXPECT(NotableHaunts_StartCourier(sender, id));
        NotableFriendship_MarkIntroduced(id);
        EXPECT(CanGiveNotableRewardNow(id));
        EXPECT(NotableCourier_GymObjectScript(&leader, gymScript) == NotableCourier_EventScript_GymDelivery);
        // Another object of the same Gym (not a twin's) doesn't deliver.
        leader.localId = leader.localId == 2 ? 3 : 2;
        EXPECT(NotableCourier_GymObjectScript(&leader, gymScript) == gymScript);
        leader.localId = 0;
        gymScript = StandInGym(id, &leader);
        NotableHaunts_ClearCourier();
        EXPECT(NotableCourier_GymObjectScript(&leader, gymScript) == gymScript);
        regions |= 1 << GetNotableTrainerById(id)->homeRegion;
        gSaveBlock1Ptr->location = location;
        EndCourier();
    }
    EXPECT_EQ(regions, (1 << NOTABLE_REGION_KANTO) | (1 << NOTABLE_REGION_JOHTO) | (1 << NOTABLE_REGION_HOENN));
    // The face-only Hoenn leaders have no world record: their Gym objects come from the generated table.
    EXPECT_EQ(faceOnly, (1ull << (NOTABLE_TRAINER_ROXANNE - 1)) | (1ull << (NOTABLE_TRAINER_BRAWLY - 1))
                      | (1ull << (NOTABLE_TRAINER_WATTSON - 1)) | (1ull << (NOTABLE_TRAINER_FLANNERY - 1))
                      | (1ull << (NOTABLE_TRAINER_WINONA - 1)) | (1ull << (NOTABLE_TRAINER_TATE_LIZA - 1)));
}

TEST("Courier at a Gym: Tate & Liza's parcel is delivered by either twin's object at the Mossdeep Gym")
{
    struct WarpData location = gSaveBlock1Ptr->location;
    const struct NotableHauntGymObject *gym = &gNotableHauntFaceOnlyGyms[HAUNT_HOMETOWN_MOSSDEEP];
    struct ObjectEvent twin;
    const u8 *script;
    u32 i;

    ResetCourier(20);
    EXPECT(NotableHaunts_StartCourier(NOTABLE_TRAINER_NORMAN, NOTABLE_TRAINER_TATE_LIZA));
    NotableFriendship_MarkIntroduced(NOTABLE_TRAINER_TATE_LIZA);
    EXPECT_EQ(gym->map, MAP_MOSSDEEP_CITY_GYM);
    for (i = 0; i < ARRAY_COUNT(gym->localIds); i++)
    {
        EXPECT(gym->localIds[i] != 0);
        script = StandAtObject(gym->map, gym->localIds[i], &twin);
        EXPECT(script == MossdeepCity_Gym_EventScript_TateAndLiza);
        EXPECT(NotableCourier_GymObjectScript(&twin, script) == NotableCourier_EventScript_GymDelivery);
    }
    // Tate & Liza are never placed, so they never send one.
    NotableHaunts_ClearCourier();
    EXPECT(!NotableHaunts_StartCourier(NOTABLE_TRAINER_TATE_LIZA, NOTABLE_TRAINER_NORMAN));
    gSaveBlock1Ptr->location = location;
    EndCourier();
}

TEST("Courier at home: a face-only leader is at home whenever their Gym object is shown; Wattson not while he's outside")
{
    u16 flag = GetObjectEventFlagIdByLocalIdAndMap(gNotableHauntFaceOnlyGyms[HAUNT_HOMETOWN_MAUVILLE].localIds[0],
                                                   MAP_NUM(MAP_MAUVILLE_CITY_GYM), MAP_GROUP(MAP_MAUVILLE_CITY_GYM));
    bool32 hidden = FlagGet(flag);

    // His Gym object's hide flag (FLAG_HIDE_MAUVILLE_GYM_WATTSON, under Wayfarer's Hoenn ids).
    EXPECT(flag != 0);
    EXPECT(WayfarerWalkers_IsLeaderAtHome(NOTABLE_TRAINER_ROXANNE));
    EXPECT(WayfarerWalkers_IsLeaderAtHome(NOTABLE_TRAINER_TATE_LIZA));
    FlagClear(flag);
    EXPECT(WayfarerWalkers_IsLeaderAtHome(NOTABLE_TRAINER_WATTSON));
    EXPECT(NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_WATTSON));
    // Out in Mauville with his New Mauville request: his Gym object is hidden, and he isn't home.
    FlagSet(flag);
    EXPECT(!WayfarerWalkers_IsLeaderAtHome(NOTABLE_TRAINER_WATTSON));
    EXPECT(!NotableHaunts_IsGymObjectShown(NOTABLE_TRAINER_WATTSON));
    if (!hidden)
        FlagClear(flag);
    // A traveller away from Hoenn, with the ticket, may send a parcel home to any of them.
    EXPECT(!NotableHaunts_IsFaceOnlyLeader(NOTABLE_TRAINER_NORMAN));
    EXPECT(!NotableHaunts_IsFaceOnlyLeader(NOTABLE_TRAINER_BLUE));
}

TEST("Courier at home: the home Gyms name only a leader the player has met")
{
    ResetCourier(20);
    NotableFriendship_Reset();
    AddBagItem(ITEM_SS_TICKET, 1);
    // Norman, away from Hoenn at a Kanto haunt, with nobody else placed: only Hoenn's home Gyms could take his
    // parcel, and the player has met none of their leaders.
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_NORMAN);
    EXPECT(WayfarerWalkers_IsLeaderAtHome(NOTABLE_TRAINER_ROXANNE));
    EXPECT_EQ(NotableHaunt_CourierRecipient(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_NORMAN), NOTABLE_TRAINER_NONE);
    // Once Roxanne has introduced herself, her Gym takes it.
    NotableFriendship_MarkIntroduced(NOTABLE_TRAINER_ROXANNE);
    EXPECT_EQ(NotableHaunt_CourierRecipient(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_NORMAN), NOTABLE_TRAINER_ROXANNE);
    NotableFriendship_Reset();
    EndCourier();
}

TEST("Courier at Mauville: Wattson's own object out in the city delivers his parcel during his New Mauville request")
{
    struct WarpData location = gSaveBlock1Ptr->location;
    const struct NotableHauntGymObject *gym = &gNotableHauntFaceOnlyGyms[HAUNT_HOMETOWN_MAUVILLE];
    struct ObjectEvent wattson;
    const u8 *script;

    ResetCourier(20);
    EXPECT(NotableHaunts_StartCourier(NOTABLE_TRAINER_NORMAN, NOTABLE_TRAINER_WATTSON));
    NotableFriendship_MarkIntroduced(NOTABLE_TRAINER_WATTSON);
    EXPECT_EQ(gym->townMap, MAP_MAUVILLE_CITY);
    script = StandAtObject(gym->townMap, gym->townLocalId, &wattson);
    EXPECT(script == MauvilleCity_EventScript_Wattson);
    EXPECT(NotableCourier_GymObjectScript(&wattson, script) == NotableCourier_EventScript_GymDelivery);
    // Another of the city's objects doesn't.
    wattson.localId = gym->townLocalId + 1;
    EXPECT(NotableCourier_GymObjectScript(&wattson, script) == script);
    // Only Wattson has one: no other face-only leader stands in their town.
    EXPECT_EQ(gNotableHauntFaceOnlyGyms[HAUNT_HOMETOWN_RUSTBORO].townLocalId, 0);
    EXPECT_EQ(gNotableHauntFaceOnlyGyms[HAUNT_HOMETOWN_MOSSDEEP].townLocalId, 0);
    gSaveBlock1Ptr->location = location;
    EndCourier();
}

#endif // IS_WAYFARER
