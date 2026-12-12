#include "global.h"
#include "notable_interactions.h"
#include "notable_trade.h"

#if IS_WAYFARER
#include "battle.h"
#include "battle_setup.h"
#include "challenge_menu.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "follower_npc.h"
#include "league_event_battle.h"
#include "notable_friendship.h"
#include "notable_haunt_walk.h"
#include "notable_trainers.h"
#include "nuzlocke.h"
#include "pokemon.h"
#include "trainer_party_scaling.h"
#include "wayfarer_local_adventures.h"
#include "wayfarer_walker_beats.h"
#include "wayfarer_walkers.h"
#include "wayfarer_world.h"
#include "wayfarer_world_data.h"
#include "constants/battle_partner.h"
#include "constants/flags.h"
#include "constants/follower_npc.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "constants/items.h"
#include "constants/notable_trainers.h"
#include "constants/trainers.h"
#include "constants/vars.h"
#include "constants/wayfarer_world.h"

#define SLOT_NONE 0xFF
#define PARTNER_PARTY_SIZE 3
#define GIFT_FLAG(slot) (FLAG_WAYFARER_NOTABLE_GIFT_FIRST + (slot))
// A walking partner keeps up on land and water, and stays through a whiteout.
#define PARTNER_FOLLOWER_FLAGS (FNPC_ALL_LAND | FNPC_ALL_WATER)

STATIC_ASSERT(WAYFARER_HOENN_NOTABLE_GIFT_SOURCE_FLAG_START + WORLD_SIM_TRAINER_COUNT - 1 <= WAYFARER_HOENN_DAILY_FLAGS_END,
              notableGiftFlagsFitDailyBank);

// The gift lists by stage (notable-interactions.md#gift). Placeholders for review.
static const u16 sGiftsFriend[] =
{
    ITEM_POTION, ITEM_POKE_BALL, ITEM_ANTIDOTE, ITEM_PARALYZE_HEAL, ITEM_ORAN_BERRY, ITEM_ESCAPE_ROPE,
};
static const u16 sGiftsClose[] =
{
    ITEM_SUPER_POTION, ITEM_GREAT_BALL, ITEM_FULL_HEAL, ITEM_REVIVE, ITEM_SITRUS_BERRY, ITEM_ETHER,
};

static const u8 sSparDefeatText[] = _("Good match! That was fun.");

// The walker the player is talking to (its world slot), set by PickOffer for the offer's own specials.
static EWRAM_DATA u8 sTalkSlot = 0;
static EWRAM_DATA u8 sSparKind = NOTABLE_SPAR_NONE; // enum NotableSparKind
// The follower's tile and facing, read before it is destroyed at the end of a walk.
static EWRAM_DATA s16 sPartnerX = 0;
static EWRAM_DATA s16 sPartnerY = 0;
static EWRAM_DATA u8 sPartnerFacing = 0;
// The partner's trainer data and team for a battle beside the player.
static EWRAM_DATA struct Trainer sPartnerTrainer = {0};
static EWRAM_DATA struct NotableTrainerSnapshot sPartnerSnapshot = {0};
static EWRAM_DATA struct TrainerMon sPartnerMembers[PARTNER_PARTY_SIZE] = {0};
static EWRAM_DATA bool8 sPartnerFrontPic = FALSE;

// ---------- The greeting beat ----------

// The follower emote sheet's frames (as wayfarer_walker_beats.c uses them).
#define EMOTE_FRAME_MUSIC 9
#define EMOTE_FRAME_LOVE  6

static EWRAM_DATA u8 sBeatFrame = 0;

static struct ObjectEvent *VisibleFollower(void)
{
    struct ObjectEvent *follower = GetFollowerObject();
    if (follower == NULL || !follower->active || follower->invisible)
        return NULL;
    return follower;
}

static bool8 ShareAType(u16 a, u16 b)
{
    u8 i, j;
    for (i = 0; i < 2; i++)
        for (j = 0; j < 2; j++)
            if (gSpeciesInfo[a].types[i] == gSpeciesInfo[b].types[j])
                return TRUE;
    return FALSE;
}

static void Emote(const struct ObjectEvent *obj, u8 frame)
{
    if (FieldEffectActiveListContains(FLDEFF_EMOTE))
        return;
    gFieldEffectArguments[0] = obj->localId;
    gFieldEffectArguments[1] = obj->mapNum;
    gFieldEffectArguments[2] = obj->mapGroup;
    gFieldEffectArguments[7] = frame;
    FieldEffectStart(FLDEFF_EMOTE);
}

u16 NotableInteractions_AceOut(void)
{
    const struct ObjectEvent *walker, *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct ObjectEvent *follower = VisibleFollower(), *ace;
    s16 tx = player->currentCoords.x, ty = player->currentCoords.y;

    if (gSelectedObjectEvent >= OBJECT_EVENTS_COUNT)
        return FALSE;
    walker = &gObjectEvents[gSelectedObjectEvent];
    if (follower != NULL)
    {
        tx = follower->currentCoords.x;
        ty = follower->currentCoords.y;
    }
    ace = WayfarerWalkers_TalkAceOut(walker, tx, ty);
    if (ace == NULL)
        return FALSE;
    gSpecialVar_0x8005 = ace->graphicsId - OBJ_EVENT_MON;
    sBeatFrame = EMOTE_FRAME_MUSIC;
    if (follower != NULL)
    {
        u32 species = SPECIES_NONE;
        bool32 shiny, female;
        GetFollowerInfo(&species, &shiny, &female);
        ObjectEventTurn(follower, GetDirectionToFace(follower->currentCoords.x, follower->currentCoords.y,
                                                     ace->currentCoords.x, ace->currentCoords.y));
        if (ShareAType(species, gSpecialVar_0x8005))
            sBeatFrame = EMOTE_FRAME_LOVE;
    }
    return TRUE;
}

void NotableInteractions_AceEmote(void)
{
    struct ObjectEvent *ace = WayfarerWalkers_TalkAce();
    if (ace != NULL)
        Emote(ace, sBeatFrame);
}

u16 NotableInteractions_FollowerEmote(void)
{
    struct ObjectEvent *follower = VisibleFollower();
    if (follower == NULL || WayfarerWalkers_TalkAce() == NULL)
        return FALSE;
    Emote(follower, sBeatFrame);
    return TRUE;
}

void NotableInteractions_AceIn(void)
{
    WayfarerWalkers_TalkAceIn();
}

// ---------- The offer ----------

NotableOfferId NotableInteractions_OfferFor(const struct NotableOfferInputs *in)
{
    bool8 atSpot = in->place != NOTABLE_PLACE_WALKING;
    bool8 friend = in->stage >= NOTABLE_STAGE_FRIEND;

    if (atSpot && friend && in->partyHurt)
        return NOTABLE_OFFER_HEAL;
    if (!atSpot && friend && in->canWalk)
        return NOTABLE_OFFER_WALK;
    if (in->place == NOTABLE_PLACE_SHOP_SPOT && friend && !in->giftGivenToday)
        return NOTABLE_OFFER_GIFT;
    if (in->place == NOTABLE_PLACE_TRAIN_SPOT && in->stage >= NOTABLE_STAGE_MET && !in->noSpar)
        return NOTABLE_OFFER_SPAR;
    return NOTABLE_OFFER_NONE;
}

u16 NotableInteractions_GiftFor(u8 characterId, u8 stage, u16 day)
{
    const u16 *list = stage >= NOTABLE_STAGE_CLOSE ? sGiftsClose : sGiftsFriend;
    return list[(characterId + day) % ARRAY_COUNT(sGiftsFriend)];
}

static bool8 IsPartyMon(struct Pokemon *mon)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
    return species != SPECIES_NONE && species != SPECIES_EGG;
}

bool8 NotableInteractions_IsPartyHurt(void)
{
    u32 i;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (IsPartyMon(&gPlayerParty[i])
         && GetMonData(&gPlayerParty[i], MON_DATA_HP) * 2 < GetMonData(&gPlayerParty[i], MON_DATA_MAX_HP))
            return TRUE;
    }
    return FALSE;
}

static u8 PlaceOf(const struct ObjectEvent *obj, const struct WayfarerWorldRecord *record)
{
    if (!WayfarerWalkers_IsAtSpot(obj))
        return NOTABLE_PLACE_WALKING;
    if (record->destKind == WORLD_DEST_SPOT && record->destId < gWayfarerWorldSpotCount)
    {
        switch (gWayfarerWorldSpots[record->destId].kind)
        {
        case WORLD_SPOT_STORE:
            return NOTABLE_PLACE_SHOP_SPOT;
        case WORLD_SPOT_TALL_GRASS:
            return NOTABLE_PLACE_TRAIN_SPOT;
        case WORLD_SPOT_NAMED:
            if (record->activity == WORLD_ACTIVITY_SHOP)
                return NOTABLE_PLACE_SHOP_SPOT;
            if (record->activity == WORLD_ACTIVITY_TRAIN)
                return NOTABLE_PLACE_TRAIN_SPOT;
            break;
        }
    }
    return NOTABLE_PLACE_SPOT;
}

u16 NotableInteractions_PickOffer(void)
{
    struct NotableOfferInputs inputs;
    const struct ObjectEvent *obj;
    const struct NotableTrainer *trainer;
    u8 slot, characterId;
    NotableOfferId offer;

    sTalkSlot = SLOT_NONE;
    if (gSelectedObjectEvent >= OBJECT_EVENTS_COUNT)
        return NOTABLE_OFFER_NONE;
    obj = &gObjectEvents[gSelectedObjectEvent];
    slot = WayfarerWalkers_ObjectSlot(obj);
    if (slot >= WORLD_SIM_TRAINER_COUNT)
        return NOTABLE_OFFER_NONE;
    characterId = gWayfarerWorldTrainers[slot].characterId;
    trainer = GetNotableTrainerById(characterId);
    if (trainer == NULL)
        return NOTABLE_OFFER_NONE;
    sTalkSlot = slot;
    gSpecialVar_0x8004 = characterId;

    inputs.stage = NotableFriendship_GetStage(characterId);
    inputs.place = PlaceOf(obj, &WayfarerWorld_GetState()->records[slot]);
    inputs.partyHurt = NotableInteractions_IsPartyHurt();
    inputs.giftGivenToday = FlagGet(GIFT_FLAG(slot));
    // A partner's team would break a Nuzlocke or One-Type run's rules, so those runs never get the walk.
    inputs.canWalk = !PlayerHasFollowerNPC() && WayfarerCanStartOrdinaryBattleForScript()
                  && !IsNuzlockeActive() && !IsOneTypeChallengeActive();
    inputs.noSpar = NotableInteractions_IsNuzlockeRun();
    offer = NotableInteractions_OfferFor(&inputs);
    // A double-battle duo has no single battle to spar in.
    if (offer == NOTABLE_OFFER_SPAR
     && (trainer->isDoubleBattle || GetNotableTrainerEncounterForCharacter(characterId) == TRAINER_NONE))
        offer = NOTABLE_OFFER_NONE;
    return offer;
}

// ---------- Gift ----------

void NotableInteractions_BufferGift(void)
{
    u8 characterId = gSpecialVar_0x8004;
    gSpecialVar_0x8005 = NotableInteractions_GiftFor(characterId, NotableFriendship_GetStage(characterId), VarGet(VAR_DAYS));
}

void NotableInteractions_MarkGiftGiven(void)
{
    if (sTalkSlot < WORLD_SIM_TRAINER_COUNT)
        FlagSet(GIFT_FLAG(sTalkSlot));
}

// ---------- Spar ----------

bool8 NotableInteractions_IsSparBattle(void)
{
    return sSparKind != NOTABLE_SPAR_NONE;
}

u8 NotableInteractions_GetSparKind(void)
{
    return sSparKind;
}

void NotableInteractions_SetSparKind(u8 kind)
{
    sSparKind = kind;
}

// Sets up a battle of this kind against the talked-to trainer (VAR_0x8004): no money, no experience, no
// friendship, and a loss doesn't white out. FALSE, with nothing changed, when the player has no Pokémon able to
// battle or the character has no encounter.
bool32 NotableInteractions_BeginSpar(u8 kind)
{
    u16 trainerId = GetNotableTrainerEncounterForCharacter(gSpecialVar_0x8004);

    if (trainerId == TRAINER_NONE || !WayfarerCanStartOrdinaryBattleForScript())
        return FALSE;
    InitTrainerBattleParameter();
    TRAINER_BATTLE_PARAM.opponentA = trainerId;
    TRAINER_BATTLE_PARAM.defeatTextA = (u8 *)sSparDefeatText;
    FlagSet(FLAG_NO_WHITEOUT);
    // A Handicap battle is fought with the player's own team at full stakes, and a One on one's pick keeps what it
    // earns: both keep their experience.
    if (kind != NOTABLE_SPAR_HANDICAP && kind != NOTABLE_SPAR_ONE_ON_ONE)
        FlagSet(FLAG_DISABLE_EXP_GAIN);
    sSparKind = kind;
    return TRUE;
}

// Clears what BeginSpar set. The party is left alone.
void NotableInteractions_ClearSpar(void)
{
    FlagClear(FLAG_NO_WHITEOUT);
    FlagClear(FLAG_DISABLE_EXP_GAIN);
    sSparKind = NOTABLE_SPAR_NONE;
}

bool8 NotableInteractions_IsNuzlockeRun(void)
{
    return IsNuzlockeActive() || IsNuzlockeEasyActive();
}

// FALSE, with nothing set up, in a Nuzlocke run, which never offers a spar.
u16 NotableInteractions_SetUpSpar(void)
{
    if (NotableInteractions_IsNuzlockeRun())
        return FALSE;
    return NotableInteractions_BeginSpar(NOTABLE_SPAR_PLAIN);
}

// After the spar: TRUE if the player won. The party stays as the battle left it, except that each fainted Pokémon
// gets up with 1 HP, so the player isn't left with no Pokémon able to move on.
u16 NotableInteractions_EndSpar(void)
{
    u32 i;
    u16 hp = 1;
    bool32 won = gBattleOutcome == B_OUTCOME_WON;

    NotableInteractions_ClearSpar();
    // Won or lost: recoil or a Life Orb can faint a Pokémon on a win, and there is no whiteout either way.
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (IsPartyMon(&gPlayerParty[i]) && GetMonData(&gPlayerParty[i], MON_DATA_HP) == 0)
            SetMonData(&gPlayerParty[i], MON_DATA_HP, &hp);
    }
    // The battle may have fainted the lead, won or lost; the following Pokémon follows the party as it now stands.
    UpdateFollowingPokemon();
    return won;
}

// ---------- Walk with me ----------

// The world trainer the notable follower is, from either walk: the battle partner.
static u8 FollowerSlot(void)
{
    u16 graphicsId;
    u8 slot;

    if (!PlayerHasFollowerNPC() || GetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER) != PARTNER_NOTABLE)
        return SLOT_NONE;
    // The follower's own sprite names the partner (every notable has their own, test/notable_interactions.c),
    // so a stale Away: partner record or a league lineup taking them can't swap who walks with the player.
    graphicsId = GetFollowerNPCData(FNPC_DATA_GFX_ID);
    for (slot = 0; slot < WORLD_SIM_TRAINER_COUNT; slot++)
    {
        if (gWayfarerWorldTrainers[slot].graphicsId == graphicsId)
            return slot;
    }
    return SLOT_NONE;
}

// A haunt walk's trainer stays Pinned at their haunt (notable haunts spec, Engine notes "Follower NPCs"): they are the
// battle partner, but not this walk's partner, so neither the world context, placement nor the phone treats them as
// walking with the player.
u8 NotableInteractions_PartnerSlot(void)
{
    if (NotableHaunts_GetWalkHaunt() != 0)
        return SLOT_NONE;
    return FollowerSlot();
}

// The talked-to walker leaves the map and follows the player. The world simulation keeps them Away: partner
// for as long as they walk with the player (WayfarerWorld_BuildContext).
void NotableInteractions_StartWalk(void)
{
    u8 slot = sTalkSlot;
    struct WayfarerWorldRecord *record;

    if (slot >= WORLD_SIM_TRAINER_COUNT || PlayerHasFollowerNPC())
        return;
    // A routine advance queued for this walker must not land after the record is set.
    WayfarerWalkers_FlushWorldJobs();
    record = &WayfarerWorld_GetState()->records[slot];
    record->state = WORLD_STATE_AWAY_PARTNER;
    record->arrival = WORLD_ARRIVAL_NONE;
    record->crossing = 0;
    record->waited = FALSE;
    WayfarerWalkers_RemoveSlot(slot);
    SetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER, PARTNER_NOTABLE);
    CreateFollowerNPC(gWayfarerWorldTrainers[slot].graphicsId, PARTNER_FOLLOWER_FLAGS, NotableInteractions_EventScript_PartnerTalk);
    // Creating the partner doesn't put the following Pokémon away; this does (DestroyFollowerNPC brings it back).
    UpdateFollowingPokemon();
}

// Talking to the partner: VAR_0x8004 = their character, and their tile is kept for the end of the walk.
void NotableInteractions_PreparePartnerTalk(void)
{
    u8 slot = NotableInteractions_PartnerSlot();
    const struct ObjectEvent *follower, *player = &gObjectEvents[gPlayerAvatar.objectEventId];

    sTalkSlot = slot;
    gSpecialVar_0x8004 = slot < WORLD_SIM_TRAINER_COUNT ? gWayfarerWorldTrainers[slot].characterId : 0;
    follower = &gObjectEvents[GetFollowerNPCObjectId()];
    sPartnerX = follower->currentCoords.x;
    sPartnerY = follower->currentCoords.y;
    sPartnerFacing = follower->facingDirection;
    // Never on the player's own tile: one step behind the player instead.
    if (sPartnerX == player->currentCoords.x && sPartnerY == player->currentCoords.y)
    {
        MoveCoords(GetOppositeDirection(player->facingDirection), &sPartnerX, &sPartnerY);
        sPartnerFacing = player->facingDirection;
    }
}

// After destroyfollowernpc: the trainer is a walker on the player's map again, at the follower's tile, and picks
// the next step of their routine from here. On a map outside the walker graph they go home instead (the next
// heartbeat brings them back from Away: partner).
void NotableInteractions_EndWalk(void)
{
    u8 slot = sTalkSlot;
    u16 node = WayfarerWalkers_PlayerMapNode();
    struct WayfarerWorldRecord *record;

    if (slot >= WORLD_SIM_TRAINER_COUNT)
        return;
    record = &WayfarerWorld_GetState()->records[slot];
    if (record->state != WORLD_STATE_AWAY_PARTNER || node == WORLD_NODE_NONE)
        return;
    record->node = node;
    record->state = WORLD_STATE_DWELLING;
    record->destKind = WORLD_DEST_NONE;
    record->destId = 0;
    record->dwell = 0;
    record->arrival = WORLD_ARRIVAL_NONE;
    record->crossing = 0;
    record->waited = FALSE;
    // The next advance takes the routine's first step, as on any return from Away: partner.
    record->step = gWayfarerWorldTrainers[slot].cycleLength - 1;
    WayfarerWalkers_ResumeSlotAt(slot, sPartnerX, sPartnerY, sPartnerFacing);
}

// ---------- The partner in battle ----------

bool8 NotableInteractions_PartnerSitsOut(u16 opponentTrainerId)
{
    if (GetNotableTrainerForEncounter(opponentTrainerId) != NULL)
        return TRUE;
#if WAYFARER_LEAGUE_EVENTS
    if (IsLeagueEventBattleInProgress())
        return TRUE;
#endif
    return FALSE;
}

bool8 NotableInteractions_PartnerUsesFrontPic(void)
{
    NotableInteractions_PartnerTrainer();
    return sPartnerFrontPic;
}

const struct Trainer *NotableInteractions_PartnerTrainer(void)
{
    u8 slot = FollowerSlot();
    u8 characterId = slot < WORLD_SIM_TRAINER_COUNT ? gWayfarerWorldTrainers[slot].characterId : 0;
    u16 trainerId = GetNotableTrainerEncounterForCharacter(characterId);
    const struct TrainerMon *party = sPartnerTrainer.party;
    u8 partySize = sPartnerTrainer.partySize;

    if (trainerId == TRAINER_NONE)
    {
        sPartnerTrainer = gBattlePartners[PARTNER_NOTABLE];
        sPartnerFrontPic = FALSE;
        return &sPartnerTrainer;
    }
    sPartnerTrainer = *GetTrainerStructFromId(trainerId);
    sPartnerTrainer.party = party;
    sPartnerTrainer.partySize = partySize;
    sPartnerTrainer.overrideTrainer = 0;
    sPartnerFrontPic = FALSE;
    switch (characterId)
    {
    case NOTABLE_TRAINER_LANCE:
        sPartnerTrainer.trainerBackPic = TRAINER_PIC_BACK_LANCE_HNS;
        break;
    case NOTABLE_TRAINER_STEVEN:
        sPartnerTrainer.trainerBackPic = TRAINER_PIC_BACK_STEVEN;
        break;
    default:
        // No back picture: drawn from the front, as Battle Frontier partners are. A back picture is still
        // needed for a mid-battle slide; the player's own stands in.
        sPartnerFrontPic = TRUE;
        sPartnerTrainer.trainerBackPic = gSaveBlock2Ptr->playerGender + TRAINER_BACK_PIC_PLAYER_MALE;
        break;
    }
    return &sPartnerTrainer;
}

// Up to three Pokémon of the partner's current team, at their current strength: the first three of their roster
// (the signature ace and the next two), fillers leading.
void NotableInteractions_FillPartnerParty(void)
{
    u8 slot = FollowerSlot();
    const struct NotableTrainer *trainer = slot < WORLD_SIM_TRAINER_COUNT
                                         ? GetNotableTrainerById(gWayfarerWorldTrainers[slot].characterId) : NULL;
    u8 i, count = 0;

    sPartnerTrainer.party = sPartnerMembers;
    sPartnerTrainer.partySize = 0;
    if (trainer != NULL && ResolveNotableTrainerSnapshot(trainer, GetTrainerScalingSnapshot(), FALSE, &sPartnerSnapshot))
    {
        for (i = 0; i < sPartnerSnapshot.teamSize && count < PARTNER_PARTY_SIZE; i++)
        {
            u8 rosterSlot = sPartnerSnapshot.battleOrder[i];
            if (rosterSlot < PARTNER_PARTY_SIZE)
                sPartnerMembers[count++] = sPartnerSnapshot.members[rosterSlot];
        }
    }
    sPartnerTrainer.partySize = count;
    NotableInteractions_PartnerTrainer();
}

void NotableInteractions_ApplyPartnerTradedSlot(struct Pokemon *partnerParty)
{
    const struct NotableTrainer *trainer = sPartnerSnapshot.trainer;
    u8 i, count = 0;

    if (trainer == NULL || partnerParty == NULL)
        return;
    // The same walk as NotableInteractions_FillPartnerParty: the partner's n-th member is the n-th listed slot.
    for (i = 0; i < sPartnerSnapshot.teamSize && count < PARTNER_PARTY_SIZE; i++)
    {
        u8 rosterSlot = sPartnerSnapshot.battleOrder[i];
        if (rosterSlot >= PARTNER_PARTY_SIZE)
            continue;
        if (NotableTrade_IsTradedSlot(trainer->characterId, rosterSlot))
            NotableTrade_ApplyTradedIdentity(trainer->characterId, &partnerParty[count]);
        count++;
    }
}

#endif // IS_WAYFARER
