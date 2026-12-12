#include "global.h"
#include "chooseboxmon.h"
#include "event_data.h"
#include "item.h"
#include "league_events.h"
#include "league_selection.h"
#include "notable_courier.h"
#include "notable_friendship.h"
#include "notable_haunt_talk.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "string_util.h"
#include "wayfarer_world_data.h"
#include "wayfarer_world_sim.h"
#include "constants/items.h"
#include "constants/notable_trainers.h"

#if IS_WAYFARER

// The sender's trail (spec "Refreshing the trail") and its away lines (spec "Away lines"). STR_VAR_1 is the
// recipient, STR_VAR_2 the place or the league.
static const u8 sTrail_Place[] = _("Still got my parcel?\pLast I heard, {STR_VAR_1} was\naround {STR_VAR_2}.");
static const u8 sTrail_League[] = _("Still got my parcel?\p{STR_VAR_1}'s off at the\n{STR_VAR_2} right now.");
static const u8 sTrail_Partner[] = _("Still got my parcel?\pLast I heard, {STR_VAR_1} was\ntravelling with you!");
static const u8 sTrail_Nobody[] = _("Still got my parcel?\pNobody's seen {STR_VAR_1}\naround lately.");
static const u8 sDelivery[] = _("A parcel from {STR_VAR_1}?\nFor me? Thank you!");

// Whether the trainer's reward could be given right now, as NotableHaunt_EventScript_Reward would: an item needs room
// in its pocket, a lesson a POKéMON able to learn it; the fallback's money always can.
bool8 CanGiveNotableRewardNow(u8 characterId)
{
    u16 item;

    switch (NotableHaunt_NextReward(characterId, NotableHaunts_GetWorldProgress(), &item))
    {
    case HAUNT_REWARD_ITEM:
        return CheckBagHasSpace(item, 1);
    case HAUNT_REWARD_LESSON:
        return HasHauntLessonPupil(characterId);
    default:
        return TRUE;
    }
}

// The recipient's own Gym object on their Gym's map, matched as the walkers match a leader's own object (a
// face-only leader, with no world record, by their generated Gym objects: either twin's for Tate & Liza, or their own
// object out in their town, Wattson's in Mauville), once they
// have been introduced (a first meeting keeps the Gym's own introduction) and while their reward can be given now
// (else the Gym, its battle and its TM, would be blocked behind a delivery that can't finish).
bool8 IsNotableCourierGymObject(const struct ObjectEvent *object)
{
    const struct WayfarerWorldTrainer *trainer;
    u8 recipient = NotableHaunts_GetCourierRecipient();
    u16 map;
    u8 slot;

    if (recipient == NOTABLE_TRAINER_NONE || object == NULL || !object->active || object->invisible)
        return FALSE;
    map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    if (NotableHaunts_IsFaceOnlyLeader(recipient))
    {
        // Their own object in their town delivers too, so a parcel doesn't wait out Wattson's New Mauville request.
        if (!NotableHaunts_IsFaceOnlyGymObject(recipient, map, object->localId)
         && !NotableHaunts_IsFaceOnlyTownObject(recipient, map, object->localId))
            return FALSE;
    }
    else
    {
        slot = WorldSim_SlotForCharacter(recipient);
        if (slot >= WORLD_SIM_TRAINER_COUNT)
            return FALSE;
        trainer = &gWayfarerWorldTrainers[slot];
        if (trainer->leaderLocalId == 0 || trainer->gymNode == WORLD_NODE_NONE
         || object->localId != trainer->leaderLocalId || WorldSim_NodeMap(trainer->gymNode) != map)
            return FALSE;
    }
    return NotableFriendship_IsIntroduced(recipient) && CanGiveNotableRewardNow(recipient);
}

const u8 *NotableCourier_GymObjectScript(const struct ObjectEvent *object, const u8 *script)
{
    if (!IsNotableCourierGymObject(object))
        return script;
    // A delivery here waited (a lesson cancelled): this talk runs the Gym, the next delivers again.
    if (NotableHaunts_HasCourierGymWaited())
    {
        NotableHaunts_SetCourierGymWaited(FALSE);
        return script;
    }
    return NotableCourier_EventScript_GymDelivery;
}

void NotableCourier_SetGymWaited(void)
{
    NotableHaunts_SetCourierGymWaited(TRUE);
}

void NotableCourier_PrepareGymDelivery(void)
{
    gSpecialVar_0x8004 = NotableHaunts_GetCourierRecipient();
    gSpecialVar_0x8005 = 0;
}

// The Masters stays off the record, so its away line says where it is held.
static const u8 sLeague_Indigo[] = _("INDIGO LEAGUE");
static const u8 sLeague_Hoenn[] = _("HOENN LEAGUE");
static const u8 sLeague_Masters[] = _("SEVII ISLANDS");

u8 GetNotableCourierFollowUp(u8 characterId)
{
    if (!NotableHaunts_IsCourierActive() || characterId == NOTABLE_TRAINER_NONE)
        return COURIER_FOLLOWUP_NONE;
    if (characterId == NotableHaunts_GetCourierRecipient())
        return COURIER_FOLLOWUP_DELIVERY;
    if (characterId == NotableHaunts_GetCourierSender() && !NotableHaunts_IsCourierTrailSaid())
        return COURIER_FOLLOWUP_TRAIL;
    return COURIER_FOLLOWUP_NONE;
}

static bool32 IsInAcceptedLineup(u8 characterId)
{
    const struct LeagueSavedTeam *team;
    u32 match;

    for (match = 0; match < LEAGUE_EVENT_LINEUP_SIZE; match++)
    {
        if (GetAcceptedLeagueEventMember(match, &team) && team->characterId == characterId)
            return TRUE;
    }
    return FALSE;
}

// Until the Sevii Masters partner exists, the trainer walking with the player is the one travelling with them.
static bool32 IsTravellingWithPlayer(u8 characterId)
{
    u8 slot = NotableInteractions_PartnerSlot();

    return slot < WORLD_SIM_TRAINER_COUNT && gWayfarerWorldTrainers[slot].characterId == characterId;
}

static const u8 *GetLeagueName(void)
{
    switch (GetAcceptedLeagueEventLeagueId())
    {
    case LEAGUE_ID_HOENN: return sLeague_Hoenn;
    case LEAGUE_ID_MASTERS: return sLeague_Masters;
    default: return sLeague_Indigo;
    }
}

bool8 BufferNotableCourierTrail(u8 characterId)
{
    u8 recipient = NotableHaunts_GetCourierRecipient();
    const u8 *line;

    if (recipient == NOTABLE_TRAINER_NONE || characterId != NotableHaunts_GetCourierSender())
        return FALSE;
    // Where the recipient is now, most direct first: with the player, away at the league, in their Gym, at a haunt.
    StringCopy(gStringVar1, NotableHaunt_TrainerName(recipient));
    if (IsTravellingWithPlayer(recipient))
    {
        line = sTrail_Partner;
    }
    else if (IsInAcceptedLineup(recipient))
    {
        StringCopy(gStringVar2, GetLeagueName());
        line = sTrail_League;
    }
    else if (NotableHaunts_IsGymObjectShown(recipient) && NotableHaunt_BufferHometown(gStringVar2, recipient))
    {
        line = sTrail_Place;
    }
    else if (NotableHaunt_BufferHauntName(gStringVar2, recipient))
    {
        line = sTrail_Place;
    }
    else
    {
        line = sTrail_Nobody;
    }
    StringExpandPlaceholders(gStringVar4, line);
    return TRUE;
}

// The proposal's YES (spec "Giving the parcel"): the PARCEL, the saved courier state and the haunt's claim bit
// together, or nothing. The claim holds this placement to one parcel; the next placement may give another.
bool8 NotableCourier_Give(void)
{
    u8 sender = gSpecialVar_0x8004;
    u8 haunt = gSpecialVar_0x8005;
    u8 recipient;

    if (NotableHaunts_IsCourierActive() || NotableHaunts_IsClaimed(haunt)
     || NotableHaunts_GetCharacterHaunt(sender) != haunt || !CheckBagHasSpace(ITEM_COURIER_PARCEL, 1))
        return FALSE;
    recipient = NotableHaunt_CourierRecipient(haunt, sender);
    if (recipient == NOTABLE_TRAINER_NONE || !NotableHaunts_StartCourier(sender, recipient))
        return FALSE;
    if (!AddBagItem(ITEM_COURIER_PARCEL, 1))
    {
        NotableHaunts_ClearCourier();
        return FALSE;
    }
    NotableHaunts_SetClaimed(haunt);
    return TRUE;
}

u16 NotableCourier_FollowUp(void)
{
    return GetNotableCourierFollowUp(gSpecialVar_0x8004);
}

// The trail plays once, until a recompute moves the sender or the recipient (placement clears the bit).
bool8 NotableCourier_BufferTrail(void)
{
    if (!BufferNotableCourierTrail(gSpecialVar_0x8004))
        return FALSE;
    NotableHaunts_SetCourierTrailSaid();
    return TRUE;
}

bool8 NotableCourier_BufferDelivery(void)
{
    if (GetNotableCourierFollowUp(gSpecialVar_0x8004) != COURIER_FOLLOWUP_DELIVERY)
        return FALSE;
    StringCopy(gStringVar1, NotableHaunt_TrainerName(NotableHaunts_GetCourierSender()));
    StringExpandPlaceholders(gStringVar4, sDelivery);
    return TRUE;
}

// The recipient's reward has been given (their counter and +10 with it): the PARCEL goes, the sender's +10 counts
// wherever they are, and the courier is settled. The sender's reward counter doesn't move.
void NotableCourier_Settle(void)
{
    u8 sender = NotableHaunts_GetCourierSender();

    if (!NotableHaunts_IsCourierActive())
        return;
    RemoveBagItem(ITEM_COURIER_PARCEL, CountTotalItemQuantityInBag(ITEM_COURIER_PARCEL));
    NotableHaunts_ClearCourier();
    NotableFriendship_AddQuestPoints(sender);
}

#endif // IS_WAYFARER
