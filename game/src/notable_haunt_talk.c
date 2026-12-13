#include "global.h"
#include "notable_haunt_talk.h"

#if IS_WAYFARER

#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_name_box.h"
#include "fieldmap.h"
#include "item.h"
#include "league_selection.h"
#include "notable_friendship.h"
#include "notable_haunt_walk.h"
#include "notable_haunts.h"
#include "notable_courier.h"
#include "notable_egg.h"
#include "notable_handicap_battle.h"
#include "notable_interactions.h"
#include "notable_trade.h"
#include "notable_trainers.h"
#include "notable_wanted.h"
#include "pokemon.h"
#include "region_map.h"
#include "sprite.h"
#include "string_util.h"
#include "wayfarer_walkers.h"
#include "wayfarer_world_data.h"
#include "wayfarer_world_sim.h"
#include "constants/characters.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/region_map_sections.h"
#include "constants/wayfarer_world.h"

// --- Shared haunt lines (notable haunts spec, "Quests": each quest type's proposal) ------------------------------
// Line breaks are placed for the longest value each slot takes; a mechanics test measures every haunt's line.

static const u8 sProposal_LostSomething[] = _("Something valuable went missing around\nhere, {STR_VAR_2}. Find it?");
static const u8 sProposal_CatchMeOne[] = _("A wild {STR_VAR_2} lives around here.\nCatch one and show me?");
static const u8 sProposal_Quiz[] = _("Three questions on type matchups.\nThink you can answer them?");
static const u8 sProposal_OneOnOne[] = _("Your best POKéMON against {STR_VAR_3}.\nUp for it?");
static const u8 sProposal_BringMe[] = _("Got a {STR_VAR_2} on you?\nBring me one.");
static const u8 sProposal_SwapBattle[] = _("One POKéMON each. Pick your best?");
static const u8 sProposal_Handicap[] = _("Your whole team against my {STR_VAR_3}.\nThink that's enough?");
static const u8 sProposal_Trade[] = _("I'd trade {STR_VAR_2} for one of yours.\nInterested?");
static const u8 sProposal_TradeBack[] = _("I'd trade {STR_VAR_2} back\nfor the one you got from me.\lInterested?");
static const u8 sProposal_Wanted[] = _("I'm looking for {STR_VAR_1}.\nGot one to trade?");
static const u8 sProposal_EggSitting[] = _("Could you hold on to this egg for a\nwhile?");
static const u8 sProposal_Courier[] = _("Could you take this to {STR_VAR_1}?\nLast I heard, they were around\l{STR_VAR_2}.");

// {KIND}: the kind table's display text, by HAUNT_ITEM_KIND_*.
static const u8 sKind_Berry[] = _("BERRY");
static const u8 sKind_Healing[] = _("healing item");
static const u8 sKind_Fossil[] = _("fossil");
static const u8 sKind_Stone[] = _("stone");
static const u8 sKind_Pearl[] = _("pearl or shell");
static const u8 sKind_Drink[] = _("drink");

static const u8 *const sKindNames[HAUNT_ITEM_KIND_COUNT] =
{
    [HAUNT_ITEM_KIND_BERRY] = sKind_Berry,
    [HAUNT_ITEM_KIND_HEALING] = sKind_Healing,
    [HAUNT_ITEM_KIND_FOSSIL] = sKind_Fossil,
    [HAUNT_ITEM_KIND_STONE] = sKind_Stone,
    [HAUNT_ITEM_KIND_PEARL] = sKind_Pearl,
    [HAUNT_ITEM_KIND_DRINK] = sKind_Drink,
};

// {PLACE} for a recipient at home in their Gym: the location name of the Gym's town, by HAUNT_HOMETOWN_*.
static const u8 sHometownSections[] =
{
    [HAUNT_HOMETOWN_NONE] = MAPSEC_NONE,
    [HAUNT_HOMETOWN_VIRIDIAN] = MAPSEC_VIRIDIAN_CITY,
    [HAUNT_HOMETOWN_PEWTER] = MAPSEC_PEWTER_CITY,
    [HAUNT_HOMETOWN_CERULEAN] = MAPSEC_CERULEAN_CITY,
    [HAUNT_HOMETOWN_VERMILION] = MAPSEC_VERMILION_CITY,
    [HAUNT_HOMETOWN_CELADON] = MAPSEC_CELADON_CITY,
    [HAUNT_HOMETOWN_FUCHSIA] = MAPSEC_FUCHSIA_CITY,
    [HAUNT_HOMETOWN_SAFFRON] = MAPSEC_SAFFRON_CITY,
    [HAUNT_HOMETOWN_CINNABAR] = MAPSEC_CINNABAR_ISLAND,
    [HAUNT_HOMETOWN_VIOLET] = MAPSEC_VIOLET_CITY,
    [HAUNT_HOMETOWN_AZALEA] = MAPSEC_AZALEA_TOWN,
    [HAUNT_HOMETOWN_GOLDENROD] = MAPSEC_GOLDENROD_CITY,
    [HAUNT_HOMETOWN_ECRUTEAK] = MAPSEC_ECRUTEAK_CITY,
    [HAUNT_HOMETOWN_CIANWOOD] = MAPSEC_CIANWOOD_CITY,
    [HAUNT_HOMETOWN_OLIVINE] = MAPSEC_OLIVINE_CITY,
    [HAUNT_HOMETOWN_MAHOGANY] = MAPSEC_MAHOGANY_TOWN,
    [HAUNT_HOMETOWN_BLACKTHORN] = MAPSEC_BLACKTHORN_CITY,
    [HAUNT_HOMETOWN_RUSTBORO] = MAPSEC_RUSTBORO_CITY,
    [HAUNT_HOMETOWN_DEWFORD] = MAPSEC_DEWFORD_TOWN,
    [HAUNT_HOMETOWN_MAUVILLE] = MAPSEC_MAUVILLE_CITY,
    [HAUNT_HOMETOWN_LAVARIDGE] = MAPSEC_LAVARIDGE_TOWN,
    [HAUNT_HOMETOWN_PETALBURG] = MAPSEC_PETALBURG_CITY,
    [HAUNT_HOMETOWN_FORTREE] = MAPSEC_FORTREE_CITY,
    [HAUNT_HOMETOWN_MOSSDEEP] = MAPSEC_MOSSDEEP_CITY,
    [HAUNT_HOMETOWN_SOOTOPOLIS] = MAPSEC_SOOTOPOLIS_CITY,
};

static const u8 sUnknownName[] = _("???");

// --- Pure helpers ----------------------------------------------------------------------------------------------

static u32 HauntWorldProgress(void)
{
    return NotableHaunts_GetWorldProgress();
}

static u16 SlotSpecies(const struct NotableTrainer *trainer, u32 slot)
{
    return GetNotableTrainerSlotSpecies(trainer, slot, HauntWorldProgress());
}

u8 NotableHaunt_FillerSlot(const struct NotableTrainer *trainer)
{
    s32 slot;

    if (trainer == NULL)
        return 0;
    for (slot = PARTY_SIZE - 1; slot > 0; slot--)
    {
        if (!(trainer->aceMask & (1 << slot)))
            return slot;
    }
    return 0;
}

const struct NotableHauntLostSpot *NotableHaunt_ActiveLostSpot(const struct NotableHaunt *haunt, u8 characterId)
{
    if (haunt == NULL || haunt->lostSpots == NULL || haunt->lostSpotCount == 0 || characterId == NOTABLE_TRAINER_NONE)
        return NULL;
    return &haunt->lostSpots[(characterId - 1) % haunt->lostSpotCount];
}

static bool8 IsPlaced(const struct NotableHauntPlacement *placement, u8 characterId)
{
    u32 i;
    for (i = 0; i < placement->count && i < NOTABLE_HAUNT_OPEN_SLOTS; i++)
    {
        if (placement->characterId[i] == characterId)
            return TRUE;
    }
    return FALSE;
}

// The region a haunt's player can reach without the S.S. Ticket, as a group: a Sevii haunt counts as Kanto, as for the
// candidates (the Seagallop needs no Ticket), and every other region stands alone.
static u8 ReachGroup(u8 region)
{
    return region == HAUNT_REGION_SEVII ? HAUNT_REGION_KANTO : region;
}

// The region of the haunt a placed trainer holds, or 0xFF if they hold none.
static u8 PlacedRegion(const struct NotableHauntPlacement *placement, u8 characterId)
{
    u32 i;

    for (i = 0; i < placement->count && i < NOTABLE_HAUNT_OPEN_SLOTS; i++)
    {
        if (placement->characterId[i] == characterId && NotableHaunt_Get(placement->haunt[i]) != NULL)
            return NotableHaunt_Get(placement->haunt[i])->region;
    }
    return 0xFF;
}

u8 NotableHaunt_PickRecipient(u8 sender, const struct NotableHaunt *haunt, const struct NotableHauntPlacement *placement,
                              u32 worldProgress, bool8 hasTicket, u64 homeGyms)
{
    const struct NotableTrainer *from = GetNotableTrainerById(sender);
    u8 list[NOTABLE_TRAINER_COUNT];
    u32 k, count, pass;
    bool8 away;

    if (from == NULL || haunt == NULL || placement == NULL)
        return NOTABLE_TRAINER_NONE;
    // A Sevii haunt counts as Kanto, as for the candidates; Alola is nobody's home.
    switch (haunt->region)
    {
    case HAUNT_REGION_KANTO:
    case HAUNT_REGION_SEVII: away = from->homeRegion != NOTABLE_REGION_KANTO; break;
    case HAUNT_REGION_JOHTO: away = from->homeRegion != NOTABLE_REGION_JOHTO; break;
    case HAUNT_REGION_HOENN: away = from->homeRegion != NOTABLE_REGION_HOENN; break;
    default: away = TRUE; break;
    }
    for (pass = 0; pass < 2; pass++)
    {
        count = 0;
        // Catalog order from the trainer after the sender, wrapping.
        for (k = 1; k < NOTABLE_TRAINER_COUNT; k++)
        {
            u8 id = ((sender - 1 + k) % NOTABLE_TRAINER_COUNT) + 1;
            const struct NotableTrainer *other = GetNotableTrainerById(id);
            bool8 placed = IsPlaced(placement, id);

            // Tate & Liza are never placed: only their home Gym names them.
            if (other == NULL)
                continue;
            // Never a recipient the player can't reach yet: without the Ticket, only one placed in the haunt's own
            // region (spec "The recipient").
            if (placed && !hasTicket && ReachGroup(PlacedRegion(placement, id)) != ReachGroup(haunt->region))
                placed = FALSE;
            if (pass == 0)
            {
                // The region list.
                if (other->homeRegion != from->homeRegion)
                    continue;
                if (!placed && !(away && hasTicket && (homeGyms & (1ull << (id - 1)))))
                    continue;
            }
            else if (!placed)
            {
                continue; // the fallback list: every other placed trainer
            }
            list[count++] = id;
        }
        if (count != 0)
            return list[worldProgress % count];
    }
    return NOTABLE_TRAINER_NONE;
}

// Today's saved placement, as the computed placement's shape.
static void GetSavedPlacement(struct NotableHauntPlacement *placement)
{
    u32 i;

    placement->count = NotableHaunts_GetOpenHaunts(placement->haunt);
    for (i = 0; i < NOTABLE_HAUNT_OPEN_SLOTS; i++)
        placement->characterId[i] = i < placement->count ? NotableHaunts_GetPlacedCharacter(placement->haunt[i]) : 0;
}

// The Gym Leaders really at home in their Gym right now (the world simulation's state), unplaced, whom the player has
// met (a Gym delivers only to a leader already introduced), bit characterId - 1.
static u64 HomeGyms(const struct NotableHauntPlacement *placement)
{
    u64 mask = 0;
    u32 id;

    for (id = 1; id <= NOTABLE_TRAINER_COUNT; id++)
    {
        if (NotableHaunts_GetTrainerHometown(id) != HAUNT_HOMETOWN_NONE && !IsPlaced(placement, id)
         && NotableFriendship_IsIntroduced(id) && WayfarerWalkers_IsLeaderAtHome(id))
            mask |= 1ull << (id - 1);
    }
    return mask;
}

// A successor's Gym town is their predecessor's hometown: Blue's, once he holds it, is Giovanni's Viridian City.
static u8 GymHometown(u8 characterId)
{
    u8 hometown = NotableHaunts_GetTrainerHometown(characterId);
    u8 slot = WorldSim_SlotForCharacter(characterId);
    u8 leader;

    if (hometown != HAUNT_HOMETOWN_NONE || slot >= WORLD_SIM_TRAINER_COUNT
     || !(gWayfarerWorldTrainers[slot].flags & WORLD_TRAINER_FLAG_SUCCESSOR))
        return hometown;
    for (leader = 0; leader < WORLD_SIM_TRAINER_COUNT; leader++)
    {
        if ((gWayfarerWorldTrainers[leader].flags & WORLD_TRAINER_FLAG_GYM_LEADER)
         && gWayfarerWorldTrainers[leader].gymNode == gWayfarerWorldTrainers[slot].gymNode)
            return NotableHaunts_GetTrainerHometown(gWayfarerWorldTrainers[leader].characterId);
    }
    return HAUNT_HOMETOWN_NONE;
}

bool8 NotableHaunt_BufferHometown(u8 *dest, u8 characterId)
{
    u8 hometown = GymHometown(characterId);

    if (hometown == HAUNT_HOMETOWN_NONE || hometown >= ARRAY_COUNT(sHometownSections))
    {
        dest[0] = EOS;
        return FALSE;
    }
    GetMapName(dest, sHometownSections[hometown], 0);
    return TRUE;
}

bool8 NotableHaunt_BufferHauntName(u8 *dest, u8 characterId)
{
    u8 haunt = NotableHaunts_GetCharacterHaunt(characterId);

    if (haunt == 0 || NotableHaunt_Get(haunt) == NULL)
    {
        dest[0] = EOS;
        return FALSE;
    }
    StringCopy(dest, NotableHaunt_Get(haunt)->name);
    return TRUE;
}

u8 NotableHaunt_CourierRecipient(u8 haunt, u8 sender)
{
    struct NotableHauntPlacement placement;

    GetSavedPlacement(&placement);
    return NotableHaunt_PickRecipient(sender, NotableHaunt_Get(haunt), &placement, HauntWorldProgress(),
                                      CheckBagHasItem(ITEM_SS_TICKET, 1), HomeGyms(&placement));
}

bool8 NotableHaunt_PairFits(u8 freeSlots, u8 freePalettes, u8 palettesNeeded, bool8 withBuddy)
{
    if (freeSlots < (withBuddy ? 2 : 1) + WALKER_SPAWN_FREE_SLOTS)
        return FALSE;
    return palettesNeeded == 0 || freePalettes >= palettesNeeded + HAUNT_SPARE_PALETTES;
}

u8 NotableHaunt_FollowUp(u8 haunt, u8 characterId)
{
    u8 courier = GetNotableCourierFollowUp(characterId);

    // A delivery settles the parcel and pays, so it comes first; only while the recipient's reward can be given now,
    // so one that would wait doesn't play again at every talk (the parcel waits, as at their Gym).
    if (courier == COURIER_FOLLOWUP_DELIVERY && CanGiveNotableRewardNow(characterId))
        return HAUNT_FOLLOW_UP_DELIVERY;
    // An egg is asked after once per meeting. A hatchling is asked after as soon as its reward can be given now,
    // and not while it would wait: the haunt's own talk plays meanwhile, as for a Courier delivery.
    if (NotableHaunts_IsEggOutstanding(characterId))
    {
        bool32 asks = FindNotableEgg(characterId, NULL) == NOTABLE_EGG_HATCHLING
                    ? CanGiveNotableRewardNow(characterId)
                    : !NotableHaunts_IsFollowUp(haunt);

        if (asks)
            return HAUNT_FOLLOW_UP_EGG;
    }
    // The trail only informs, so it comes last.
    if (courier == COURIER_FOLLOWUP_TRAIL)
        return HAUNT_FOLLOW_UP_TRAIL;
    return HAUNT_FOLLOW_UP_NONE;
}

u8 NotableHaunt_TalkStep(u8 haunt, u8 characterId)
{
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);

    if (data == NULL || characterId == NOTABLE_TRAINER_NONE || NotableHaunts_GetPlacedCharacter(haunt) != characterId)
        return HAUNT_TALK_NONE;
    // A follow-up from an earlier meeting takes the talk first, whatever the haunt's own quest (spec "Talk flow").
    if (NotableHaunt_FollowUp(haunt, characterId) != HAUNT_FOLLOW_UP_NONE)
        return HAUNT_TALK_FOLLOW_UP;
    // A reward that waited comes next, ahead of the claim (spec "The handicap outcome"): Handicap's, and Trade's, which
    // Wanted shares, the quests with an owed bit.
    if (NotableHaunts_IsOwed(haunt)
     && (data->quest == HAUNT_QUEST_HANDICAP || data->quest == HAUNT_QUEST_TRADE || data->quest == HAUNT_QUEST_WANTED))
        return HAUNT_TALK_OWED;
    if (NotableHaunts_IsClaimed(haunt))
        return HAUNT_TALK_QUIRK;
    switch (data->quest)
    {
    case HAUNT_QUEST_EGG_SITTING:
        // One egg outstanding per trainer, at most fifteen ever, an egg species, and no Nuzlocke or One-Type run
        // (spec "Egg limits").
        if (!CanNotableTrainerGiveEgg(characterId))
            return HAUNT_TALK_QUIRK;
        break;
    case HAUNT_QUEST_COURIER:
        // One parcel at a time, and none with no recipient (spec "Giving the parcel").
        if (NotableHaunts_IsCourierActive()
         || NotableHaunt_CourierRecipient(haunt, characterId) == NOTABLE_TRAINER_NONE)
            return HAUNT_TALK_QUIRK;
        break;
    case HAUNT_QUEST_CATCH_ME_ONE:
        // Asked: the showing takes the proposal's place (spec "Catch me one").
        if (NotableHaunts_IsAsked(haunt))
            return HAUNT_TALK_SHOW;
        break;
    case HAUNT_QUEST_TRADE:
        // No offer (a double-battle trainer, a Nuzlocke or One-Type run): QUIRK (spec "Trade").
        if (NotableTrade_OfferFor(characterId, NULL) == NOTABLE_TRADE_OFFER_NONE)
            return HAUNT_TALK_QUIRK;
        break;
    case HAUNT_QUEST_ONE_ON_ONE:
        // A Nuzlocke run, either mode, is offered no spar (spec "Challenge modes").
        if (NotableInteractions_IsNuzlockeRun())
            return HAUNT_TALK_QUIRK;
        break;
    case HAUNT_QUEST_WALK_WITH_ME:
        // Never proposed when it can't be done (spec "Walk with me", Offered): as if completed, with the claim clear.
        if (!NotableHaunt_CanOfferWalk(haunt, characterId))
            return HAUNT_TALK_QUIRK;
        break;
    case HAUNT_QUEST_LOST_SOMETHING:
        // The keepsake is found: the next talk completes the quest.
        if (NotableHaunts_GetSearch(haunt) == HAUNT_SEARCH_FOUND)
            return HAUNT_TALK_DONE;
        break;
    case HAUNT_QUEST_HANDICAP:
        // One attempt per trainer, ever, then the callback; no spar in a Nuzlocke run; then the gate, checked at
        // every talk (spec "The gate", "Challenge modes").
        if (NotableHaunts_HandicapAttempted(characterId))
            return HAUNT_TALK_CALLBACK;
        if (NotableInteractions_IsNuzlockeRun())
            return HAUNT_TALK_QUIRK;
        if (!NotableHandicap_IsGateOpen(characterId))
            return HAUNT_TALK_GATE;
        break;
    case HAUNT_QUEST_WANTED:
        // The talk's one derivation of the wanted species, kept in VAR_0x8009 for the proposal and the trade (spec
        // "Wanted engine"). No trade for the trainer (a double-battle trainer, a Nuzlocke or One-Type run): QUIRK;
        // nothing fair to offer: the no-offer line in the proposal's place (spec "No fair offer").
        switch (NotableWanted_OfferFor(haunt, characterId, &gSpecialVar_0x8009))
        {
        case NOTABLE_TRADE_OFFER_NONE:
            return HAUNT_TALK_QUIRK;
        case NOTABLE_TRADE_OFFER_NO_FAIR:
            return HAUNT_TALK_NO_OFFER;
        default:
            return HAUNT_TALK_PROPOSAL;
        }
    }
    return NotableHaunt_PrepareProposal(haunt, characterId) != NULL ? HAUNT_TALK_PROPOSAL : HAUNT_TALK_QUIRK;
}

const u8 *NotableHaunt_TrainerName(u8 characterId)
{
    const struct LeagueTrainer *trainer = GetLeagueTrainer(characterId);

    // The league registry names each character's own encounter, as the phone does.
    if (trainer == NULL || trainer->characterId != characterId || trainer->sourceTrainerId >= TRAINERS_COUNT)
        return sUnknownName;
    return GetTrainerNameFromId(trainer->sourceTrainerId);
}

static void BufferSpecies(u8 *dest, u16 species)
{
    StringCopy(dest, GetSpeciesName(species));
}

// {ACE}: the signature POKéMON (slot 1) at its current species.
static void BufferAce(const struct NotableTrainer *trainer)
{
    BufferSpecies(gStringVar3, SlotSpecies(trainer, 0));
}

void NotableHaunt_BufferAce(u8 characterId)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);

    gStringVar3[0] = EOS;
    if (trainer != NULL)
        BufferAce(trainer);
}

const u8 *NotableHaunt_PrepareProposal(u8 haunt, u8 characterId)
{
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
    const struct NotableHauntLostSpot *spot;
    const u8 *line;
    u8 recipient;

    gStringVar1[0] = gStringVar2[0] = gStringVar3[0] = EOS;
    if (data == NULL || trainer == NULL)
        return NULL;
    BufferAce(trainer);
    line = data->proposalLine;
    switch (data->quest)
    {
    case HAUNT_QUEST_LOST_SOMETHING:
        spot = NotableHaunt_ActiveLostSpot(data, characterId);
        if (spot == NULL)
            return NULL;
        StringCopy(gStringVar2, spot->hint);
        return line != NULL ? line : sProposal_LostSomething;
    case HAUNT_QUEST_CATCH_ME_ONE:
        BufferSpecies(gStringVar2, data->questArg);
        return line != NULL ? line : sProposal_CatchMeOne;
    case HAUNT_QUEST_QUIZ:
        return line != NULL ? line : sProposal_Quiz;
    case HAUNT_QUEST_ONE_ON_ONE:
        return line != NULL ? line : sProposal_OneOnOne;
    case HAUNT_QUEST_BRING_ME:
        if (data->questArg >= HAUNT_ITEM_KIND_COUNT)
            return NULL;
        StringCopy(gStringVar2, sKindNames[data->questArg]);
        return line != NULL ? line : sProposal_BringMe;
    case HAUNT_QUEST_SWAP_BATTLE:
        return line != NULL ? line : sProposal_SwapBattle;
    case HAUNT_QUEST_HANDICAP:
        return line != NULL ? line : sProposal_Handicap;
    case HAUNT_QUEST_TRADE:
        // While the trainer holds the player's POKéMON, the quest is its trade-back, whatever the haunt's own line.
        switch (NotableTrade_OfferFor(characterId, gStringVar2))
        {
        case NOTABLE_TRADE_OFFER_TRADE:
            return line != NULL ? line : sProposal_Trade;
        case NOTABLE_TRADE_OFFER_TRADE_BACK:
            return sProposal_TradeBack;
        default:
            return NULL;
        }
    case HAUNT_QUEST_WANTED:
        // The trade-back while the trainer holds the player's POKéMON, as at Trade; else the wanted species, as the
        // talk step derived it into VAR_0x8009.
        if (NotableTrade_FindRecord(characterId) != NULL)
        {
            if (NotableTrade_OfferFor(characterId, gStringVar2) != NOTABLE_TRADE_OFFER_TRADE_BACK)
                return NULL;
            return sProposal_TradeBack;
        }
        if (gSpecialVar_0x8009 == SPECIES_NONE || gSpecialVar_0x8009 >= NUM_SPECIES)
            return NULL;
        BufferSpecies(gStringVar1, gSpecialVar_0x8009);
        return line != NULL ? line : sProposal_Wanted;
    case HAUNT_QUEST_EGG_SITTING:
        return line != NULL ? line : sProposal_EggSitting;
    case HAUNT_QUEST_COURIER:
        recipient = NotableHaunt_CourierRecipient(haunt, characterId);
        if (recipient == NOTABLE_TRAINER_NONE)
            return NULL;
        StringCopy(gStringVar1, NotableHaunt_TrainerName(recipient));
        // A recipient not placed is at home in their Gym, so the Gym's town is always right here.
        if (!NotableHaunt_BufferHauntName(gStringVar2, recipient))
            NotableHaunt_BufferHometown(gStringVar2, recipient);
        return line != NULL ? line : sProposal_Courier;
    case HAUNT_QUEST_WALK_WITH_ME:
        // Every walk names its own destination, so the haunt always authors the line.
    default:
        return line;
    }
}

// --- Text ------------------------------------------------------------------------------------------------------

static const u8 *VoiceBit(const struct NotableVoice *voice, u8 bit)
{
    switch (bit)
    {
    case HAUNT_VOICE_ASK: return voice->ask;
    case HAUNT_VOICE_YES: return voice->yes;
    case HAUNT_VOICE_NO: return voice->no;
    case HAUNT_VOICE_NOT_READY: return voice->notReady;
    case HAUNT_VOICE_PRAISE: return voice->praise;
    case HAUNT_VOICE_QUIRK: return voice->quirk;
    case HAUNT_VOICE_GIFT: return voice->gift;
    default: return NULL;
    }
}

void NotableHaunt_BufferVoiceText(u8 characterId, u8 bit)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
    const u8 *text;

    gStringVar4[0] = EOS;
    if (trainer == NULL)
        return;
    text = VoiceBit(&gNotableVoices[characterId - 1], bit);
    if (text == NULL)
        return;
    gStringVar1[0] = gStringVar2[0] = gStringVar3[0] = EOS;
    if (trainer->buddySlot >= 1 && trainer->buddySlot <= PARTY_SIZE)
        BufferSpecies(gStringVar1, GetNotableTrainerBuddySpecies(trainer, HauntWorldProgress()));
    BufferAce(trainer);
    // {ITEM}: the item the next reward gives, when it is one.
    if (bit == HAUNT_VOICE_GIFT)
    {
        u16 item = ITEM_NONE;
        if (NotableHaunt_NextReward(characterId, HauntWorldProgress(), &item) == HAUNT_REWARD_ITEM)
            CopyItemName(item, gStringVar2);
    }
    StringExpandPlaceholders(gStringVar4, text);
}

void NotableHaunt_BufferProposalText(u8 haunt, u8 characterId)
{
    const u8 *line = NotableHaunt_PrepareProposal(haunt, characterId);

    gStringVar4[0] = EOS;
    if (line != NULL)
        StringExpandPlaceholders(gStringVar4, line);
}

// --- Objects ---------------------------------------------------------------------------------------------------

static u16 CurrentMap(void)
{
    return gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);
}

static u16 ObjectMap(const struct ObjectEvent *objectEvent)
{
    return objectEvent->mapNum | (objectEvent->mapGroup << 8);
}

static bool8 IsWalkPartner(u8 characterId)
{
    u8 slot = NotableInteractions_PartnerSlot();
    if (characterId != NOTABLE_TRAINER_NONE && characterId == NotableHaunts_GetWalkCharacter())
        return TRUE;
    return slot < WORLD_SIM_TRAINER_COUNT && gWayfarerWorldTrainers[slot].characterId == characterId;
}

// The open haunt standing on this map and its placed trainer, or 0. The trainer walking with the player stays
// with the player, never at the haunt.
static u8 HauntOnMap(u16 map, u8 *characterId)
{
    u8 haunt = NotableHaunts_GetOpenHauntOnMap(map);
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);

    *characterId = NOTABLE_TRAINER_NONE;
    if (data == NULL || data->stand.map != map)
        return 0;
    *characterId = NotableHaunts_GetPlacedCharacter(haunt);
    if (*characterId == NOTABLE_TRAINER_NONE || IsWalkPartner(*characterId))
    {
        *characterId = NOTABLE_TRAINER_NONE;
        return 0;
    }
    return haunt;
}

static bool8 HasBuddyTile(const struct NotableHaunt *haunt)
{
    return haunt->buddy.map == haunt->stand.map;
}

// A world trainer stands as their walker sprite; a face-only trainer as their league object.
u16 NotableHaunt_TrainerGraphics(u8 characterId)
{
    const struct LeagueTrainer *league = GetLeagueTrainer(characterId);
    u32 slot;

    for (slot = 0; slot < WORLD_SIM_TRAINER_COUNT; slot++)
    {
        if (gWayfarerWorldTrainers[slot].characterId == characterId)
            return gWayfarerWorldTrainers[slot].graphicsId;
    }
    return league != NULL ? league->objectGraphicsId : OBJ_EVENT_GFX_BOY_1;
}

u16 NotableHaunt_BuddyGraphics(u8 characterId)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
    u16 species;

    if (trainer == NULL || trainer->buddySlot < 1 || trainer->buddySlot > PARTY_SIZE)
        return OBJ_EVENT_GFX_BOY_1;
    // A traded buddy shows as the individual: shiny, and female where the species looks different.
    species = GetNotableTrainerBuddySpecies(trainer, HauntWorldProgress());
    return species + OBJ_EVENT_MON + NotableTrade_TradedObjectFlags(characterId, trainer->buddySlot - 1, species);
}

// A palette tag the object would load that isn't loaded yet. A POKéMON object's tag is its graphics id.
static bool8 NeedsPalette(u16 graphicsId)
{
    u16 tag = (graphicsId & OBJ_EVENT_MON) ? graphicsId : GetObjectEventGraphicsInfo(graphicsId)->paletteTag;

    if (tag == TAG_NONE || tag == OBJ_EVENT_PAL_TAG_DYNAMIC)
        return FALSE;
    return IndexOfSpritePaletteTag(tag) == 0xFF;
}

u8 NotableHaunt_PalettesNeeded(u8 characterId, bool8 withBuddy)
{
    u16 trainer = NotableHaunt_TrainerGraphics(characterId);
    u16 buddy = NotableHaunt_BuddyGraphics(characterId);

    return NeedsPalette(trainer) + (withBuddy && NeedsPalette(buddy));
}

static struct ObjectEvent *FindObject(u8 localId)
{
    u32 i;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].localId == localId)
            return &gObjectEvents[i];
    }
    return NULL;
}

bool8 NotableHaunt_IsTrainerObject(const struct ObjectEvent *objectEvent)
{
    return objectEvent->active && objectEvent->localId == LOCALID_NOTABLE_HAUNT_TRAINER;
}

bool8 NotableHaunt_IsBuddyObject(const struct ObjectEvent *objectEvent)
{
    return objectEvent->active && objectEvent->localId == LOCALID_NOTABLE_HAUNT_BUDDY;
}

// The tile is within the object view the engine keeps (RemoveObjectEventsOutsideView).
static bool8 IsInView(s16 x, s16 y)
{
    s16 px = gSaveBlock1Ptr->pos.x, py = gSaveBlock1Ptr->pos.y;
    x += MAP_OFFSET;
    y += MAP_OFFSET;
    return x >= px - 2 && x <= px + MAP_OFFSET_W + 2 && y >= py && y <= py + MAP_OFFSET_H + 2;
}

static u8 SpawnAt(u16 graphicsId, u8 localId, s16 x, s16 y)
{
    u8 elevation = MapGridGetElevationAt(x + MAP_OFFSET, y + MAP_OFFSET);
    u8 objectId;

    if (elevation == 15)
        elevation = gObjectEvents[gPlayerAvatar.objectEventId].currentElevation;
    objectId = SpawnSpecialObjectEventParameterized(graphicsId, MOVEMENT_TYPE_NONE, localId, x + MAP_OFFSET, y + MAP_OFFSET, elevation);
    if (objectId < OBJECT_EVENTS_COUNT)
        ObjectEventTurn(&gObjectEvents[objectId], DIR_SOUTH);
    return objectId;
}

static void RemovePair(void)
{
    struct ObjectEvent *obj;

    if ((obj = FindObject(LOCALID_NOTABLE_HAUNT_TRAINER)) != NULL)
        RemoveObjectEvent(obj);
    if ((obj = FindObject(LOCALID_NOTABLE_HAUNT_BUDDY)) != NULL)
        RemoveObjectEvent(obj);
}

// Spawning this object loads no palette, or one is free for it: the engine is never handed palette 0xFF.
static bool8 HasPaletteFor(u16 graphicsId)
{
    return !NeedsPalette(graphicsId) || WayfarerWalkers_FreeSpritePalettes() > 0;
}

void NotableHaunt_TrySpawnObjects(void)
{
    const struct NotableHaunt *haunt;
    u8 characterId, trainerId;
    u16 trainerGfx, buddyGfx;
    bool8 buddy;

    if (gSaveBlock1Ptr == NULL || gMapHeader.events == NULL)
        return;
    haunt = NotableHaunt_Get(HauntOnMap(CurrentMap(), &characterId));
    // One pair at a time: across a seam the old map's pair keeps the ids until it leaves view.
    if (haunt == NULL || FindObject(LOCALID_NOTABLE_HAUNT_TRAINER) != NULL || FindObject(LOCALID_NOTABLE_HAUNT_BUDDY) != NULL)
        return;
    buddy = HasBuddyTile(haunt);
    if (!IsInView(haunt->stand.x, haunt->stand.y) || (buddy && !IsInView(haunt->buddy.x, haunt->buddy.y)))
        return;
    // Both or neither, leaving the slots the walkers keep for the map's own objects coming into view and a spare
    // palette.
    if (!NotableHaunt_PairFits(WayfarerWalkers_FreeObjectSlots(), WayfarerWalkers_FreeSpritePalettes(),
                               NotableHaunt_PalettesNeeded(characterId, buddy), buddy))
        return;
    if (GetObjectEventIdByXY(haunt->stand.x + MAP_OFFSET, haunt->stand.y + MAP_OFFSET) != OBJECT_EVENTS_COUNT
     || (buddy && GetObjectEventIdByXY(haunt->buddy.x + MAP_OFFSET, haunt->buddy.y + MAP_OFFSET) != OBJECT_EVENTS_COUNT))
        return;
    trainerGfx = NotableHaunt_TrainerGraphics(characterId);
    buddyGfx = NotableHaunt_BuddyGraphics(characterId);
    if (!HasPaletteFor(trainerGfx))
        return;
    trainerId = SpawnAt(trainerGfx, LOCALID_NOTABLE_HAUNT_TRAINER, haunt->stand.x, haunt->stand.y);
    if (trainerId >= OBJECT_EVENTS_COUNT || !buddy)
        return;
    if (!HasPaletteFor(buddyGfx) || SpawnAt(buddyGfx, LOCALID_NOTABLE_HAUNT_BUDDY, haunt->buddy.x, haunt->buddy.y) >= OBJECT_EVENTS_COUNT)
        RemoveObjectEvent(&gObjectEvents[trainerId]);
}

void NotableHaunt_UpdateObjects(void)
{
    struct ObjectEvent *trainer = FindObject(LOCALID_NOTABLE_HAUNT_TRAINER);
    struct ObjectEvent *buddy = FindObject(LOCALID_NOTABLE_HAUNT_BUDDY);
    const struct NotableHaunt *haunt;
    u8 characterId;

    if (gSaveBlock1Ptr == NULL || gMapHeader.events == NULL)
        return;
    if (trainer != NULL || buddy != NULL)
    {
        // The pair belongs to the map it spawned on, which across a seam may not be the current map. It stays
        // while it is that map's trainer and buddy today, both or neither (the engine culls each on its own at
        // the view's edge).
        u16 map = ObjectMap(trainer != NULL ? trainer : buddy);
        bool8 wantBuddy;

        haunt = NotableHaunt_Get(HauntOnMap(map, &characterId));
        wantBuddy = haunt != NULL && HasBuddyTile(haunt);
        if (haunt == NULL || trainer == NULL || trainer->graphicsId != NotableHaunt_TrainerGraphics(characterId)
         || (wantBuddy && (buddy == NULL || ObjectMap(buddy) != map || buddy->graphicsId != NotableHaunt_BuddyGraphics(characterId)))
         || (!wantBuddy && buddy != NULL))
            RemovePair();
        else
            return;
    }
    NotableHaunt_TrySpawnObjects();
}

// --- Specials --------------------------------------------------------------------------------------------------

u32 NotableHaunt_PrepareTalk(void)
{
    u8 characterId, haunt;

    if (gSelectedObjectEvent >= OBJECT_EVENTS_COUNT || !NotableHaunt_IsTrainerObject(&gObjectEvents[gSelectedObjectEvent]))
        return HAUNT_TALK_NONE;
    // The haunt of the map the object stands for, which across a seam may be the neighbouring map's.
    haunt = HauntOnMap(ObjectMap(&gObjectEvents[gSelectedObjectEvent]), &characterId);
    if (haunt == 0)
        return HAUNT_TALK_NONE;
    gSpecialVar_0x8004 = characterId;
    gSpecialVar_0x8005 = haunt;
    return NotableHaunt_TalkStep(haunt, characterId);
}

u32 NotableHaunt_PrepareBuddy(void)
{
    const struct NotableTrainer *trainer;
    u8 characterId;

    if (gSelectedObjectEvent >= OBJECT_EVENTS_COUNT || !NotableHaunt_IsBuddyObject(&gObjectEvents[gSelectedObjectEvent])
     || HauntOnMap(ObjectMap(&gObjectEvents[gSelectedObjectEvent]), &characterId) == 0)
        return FALSE;
    trainer = GetNotableTrainerById(characterId);
    if (trainer == NULL || trainer->buddySlot < 1 || trainer->buddySlot > PARTY_SIZE)
        return FALSE;
    gSpecialVar_0x8005 = GetNotableTrainerBuddySpecies(trainer, HauntWorldProgress());
    return TRUE;
}

void NotableHaunt_SetSpeaker(void)
{
    gSpeakerName = NotableHaunt_TrainerName(gSpecialVar_0x8004);
}

void NotableHaunt_BufferVoice(void)
{
    NotableHaunt_BufferVoiceText(gSpecialVar_0x8004, gSpecialVar_0x8006);
}

void NotableHaunt_BufferProposal(void)
{
    NotableHaunt_BufferProposalText(gSpecialVar_0x8005, gSpecialVar_0x8004);
}

#endif // IS_WAYFARER
