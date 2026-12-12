#include "global.h"
#include "notable_haunt_talk.h"

#if IS_WAYFARER

#include "event_data.h"
#include "field_name_box.h"
#include "money.h"
#include "notable_friendship.h"
#include "notable_haunts.h"
#include "notable_quiz.h"
#include "notable_trainers.h"
#include "party_menu.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/items.h"
#include "constants/notable_haunt_talk.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/species.h"

// Haunt quests and their rewards (notable haunts spec, "Quests" and "Rewards and claims"). Every quest pays the same
// way, from the trainer's reward pool: the scripts in wayfarer_notable_haunts.inc run each quest, and every
// completion goes through NotableHaunt_EventScript_Reward and NotableHaunts_OnQuestCompleted.

STATIC_ASSERT(HAUNT_QUIZ_QUESTIONS == NOTABLE_QUIZ_QUESTIONS, HauntQuizQuestions);

// --- Shared quest lines (spec "Catch me one", "Quiz", "Bring me", "Swap battle") ----------------------------------

static const u8 sDone_CatchMeOne[] = _("That's a fine one.\nThanks for showing me.");
static const u8 sDone_Quiz[] = _("All correct.\nYou really know your stuff.");
static const u8 sDone_BringMe[] = _("That's the one.\nJust what this place calls for.");
static const u8 sLoss_Quiz[] = _("Not quite.\nBrush up and try again.");
static const u8 sDone_SwapBattle[] = _("You made it listen.\nNot bad at all.");
static const u8 sDone_Trade[] = _("A fair trade.\nLook after that one.");
static const u8 sLoss_SwapBattle[] = _("It had a mind of its own.\nTry again?");
// Handicap (spec "Handicap"): the gate, the outcome by win or loss, and the callback after the one attempt.
static const u8 sHandicap_Gate[] = _("Heh. You don't need my handicap\nanymore.");
static const u8 sHandicap_Won[] = _("…Six against one, and you actually\ndid it.");
static const u8 sHandicap_Lost[] = _("Not bad for being outnumbered.\nTake this anyway.");
static const u8 sHandicap_CallbackWon[] = _("Still thinking about our six-on-one?");
static const u8 sHandicap_CallbackLost[] = _("Come back when you can take me\none-on-one.");
// Swap battle's reveal, after the pick, before the battle; {ACE} is STR_VAR_3.
static const u8 sReveal_SwapBattle[] = _("Here's the twist: you take {STR_VAR_3},\nand I'll take yours!");

// Egg sitting (spec "Giving the egg", "The follow-up"), by HAUNT_EGG_LINE_*.
static const u8 *const sEggLines[HAUNT_EGG_LINE_COUNT] =
{
    [HAUNT_EGG_LINE_RECEIVED] = COMPOUND_STRING("{PLAYER} received an EGG."),
    [HAUNT_EGG_LINE_TO_PC] = COMPOUND_STRING("There's no room in the party.\nThe EGG was sent to the PC."),
    [HAUNT_EGG_LINE_ASK] = COMPOUND_STRING("Still holding on to my egg?"),
    [HAUNT_EGG_LINE_HATCHED] = COMPOUND_STRING("It hatched?! …It's already attached\nto you.\pKeep it. It belongs with you now."),
    [HAUNT_EGG_LINE_STILL] = COMPOUND_STRING("Thanks for keeping it safe. Could you\nhold on to it a little longer?"),
    [HAUNT_EGG_LINE_TAKEN_BACK] = COMPOUND_STRING("Of course. Thanks for looking after it."),
    [HAUNT_EGG_LINE_EXPLAINED] = COMPOUND_STRING("{PLAYER} explained what happened…"),
    [HAUNT_EGG_LINE_WHAT] = COMPOUND_STRING("…You WHAT?!"),
    [HAUNT_EGG_LINE_GOOD_HANDS] = COMPOUND_STRING("…Well. I hope it's in good hands,\nwherever it is."),
};

static const u8 *const sTradeLines[HAUNT_TRADE_LINE_COUNT] =
{
    [HAUNT_TRADE_LINE_UNFAIR] = COMPOUND_STRING("That's not a fair trade."),
    [HAUNT_TRADE_LINE_FUSED] = COMPOUND_STRING("A fused POKéMON can't be traded.\nIts partner is waiting in the PC."),
    [HAUNT_TRADE_LINE_BAG_FULL] = COMPOUND_STRING("There's no room in the BAG\nfor its held item."),
    [HAUNT_TRADE_LINE_MAILBOX_FULL] = COMPOUND_STRING("There's no room in the PC's MAILBOX\nfor its MAIL."),
    // Wanted's (spec "Wanted"): {WANTED} is STR_VAR_1 and {FILLER} STR_VAR_2.
    [HAUNT_TRADE_LINE_WANTED_OFFER] = COMPOUND_STRING("My {STR_VAR_2} for\nyour {STR_VAR_1}, then."),
    [HAUNT_TRADE_LINE_WANTED_NO_FAIR] =
        COMPOUND_STRING("I've been looking for a {STR_VAR_1},\nbut I've nothing fair to trade\lfor one."),
};

// --- Rewards -----------------------------------------------------------------------------------------------------

u8 NotableHaunt_NextReward(u8 characterId, u32 worldProgress, u16 *item)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
    const struct NotableRewardEntry *entry;
    u8 counter = NotableHaunts_GetRewardCounter(characterId);

    *item = ITEM_NONE;
    if (trainer == NULL || trainer->rewardPool == NULL || counter >= trainer->rewardPoolCount)
        return HAUNT_REWARD_MONEY;
    entry = &trainer->rewardPool[counter];
    if (entry->fromProgress > worldProgress)
        return HAUNT_REWARD_MONEY;
    *item = entry->item;
    return entry->item == ITEM_NONE ? HAUNT_REWARD_LESSON : HAUNT_REWARD_ITEM;
}

u32 NotableHaunt_FallbackMoney(u8 characterId)
{
    return NotableHaunts_GetPrizeMoney(GetNotableTrainerById(characterId), NotableHaunts_GetWorldProgress());
}

void NotableHaunts_PayTrainer(u8 characterId, bool8 poolEntry)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
    u8 counter;

    if (trainer == NULL)
        return;
    counter = NotableHaunts_GetRewardCounter(characterId);
    // The counter records pool entries received, so it never passes the pool (nor the 4 bits it is saved in).
    if (poolEntry && counter < trainer->rewardPoolCount && counter < NOTABLE_HAUNT_COUNTER_MAX)
        NotableHaunts_SetRewardCounter(characterId, counter + 1);
    NotableFriendship_AddQuestPoints(characterId);
}

void NotableHaunts_OnQuestCompleted(u8 haunt, bool8 poolEntry)
{
    u8 characterId = NotableHaunts_GetPlacedCharacter(haunt);

    if (characterId == NOTABLE_TRAINER_NONE)
        return;
    NotableHaunts_PayTrainer(characterId, poolEntry);
    NotableHaunts_SetClaimed(haunt);
    NotableHaunts_SetOwed(haunt, FALSE);
    NotableHaunts_SetAsked(haunt, FALSE);
    NotableHaunts_SetSearch(haunt, HAUNT_SEARCH_NONE);
}

// --- Lines -------------------------------------------------------------------------------------------------------

const u8 *NotableHaunt_DoneLine(u8 haunt)
{
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);

    if (data == NULL)
        return NULL;
    if (data->doneLine != NULL)
        return data->doneLine;
    switch (data->quest)
    {
    case HAUNT_QUEST_CATCH_ME_ONE: return sDone_CatchMeOne;
    case HAUNT_QUEST_QUIZ: return sDone_Quiz;
    case HAUNT_QUEST_BRING_ME: return sDone_BringMe;
    case HAUNT_QUEST_SWAP_BATTLE: return sDone_SwapBattle;
    // A Wanted trade completes exactly as Trade's (spec "Wanted"), its done line included.
    case HAUNT_QUEST_TRADE:
    case HAUNT_QUEST_WANTED: return sDone_Trade;
    default: return NULL;
    }
}

const u8 *NotableHaunt_LossLine(u8 haunt)
{
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);

    if (data == NULL)
        return NULL;
    if (data->lossLine != NULL)
        return data->lossLine;
    switch (data->quest)
    {
    case HAUNT_QUEST_QUIZ: return sLoss_Quiz;
    case HAUNT_QUEST_SWAP_BATTLE: return sLoss_SwapBattle;
    default: return NULL;
    }
}

static u32 BufferLine(const u8 *line)
{
    gStringVar4[0] = EOS;
    if (line == NULL)
        return FALSE;
    StringExpandPlaceholders(gStringVar4, line);
    return TRUE;
}

// --- Specials ------------------------------------------------------------------------------------------------------

void NotableHaunt_ClearSpeaker(void)
{
    gSpeakerName = NULL;
}

u32 NotableHaunt_GetQuest(void)
{
    const struct NotableHaunt *data = NotableHaunt_Get(gSpecialVar_0x8005);

    return data != NULL ? data->quest : 0;
}

void NotableHaunt_PrepareQuestArg(void)
{
    const struct NotableHaunt *data = NotableHaunt_Get(VarGet(VAR_HAUNT_NUMBER));

    if (data == NULL)
        return;
    if (data->quest == HAUNT_QUEST_CATCH_ME_ONE)
        gSpecialVar_0x8009 = data->questArg;
    else if (data->quest == HAUNT_QUEST_BRING_ME)
        gSpecialVar_0x8005 = data->questArg;
}

void NotableHaunt_SetAsked(void)
{
    NotableHaunts_SetAsked(gSpecialVar_0x8005, TRUE);
}

u32 NotableHaunt_BufferDoneLine(void)
{
    return BufferLine(NotableHaunt_DoneLine(gSpecialVar_0x8005));
}

u32 NotableHaunt_BufferLossLine(void)
{
    return BufferLine(NotableHaunt_LossLine(gSpecialVar_0x8005));
}

u32 NotableHaunt_PrepareReward(void)
{
    u8 characterId = VarGet(VAR_HAUNT_CHARACTER);
    u16 item;
    u8 reward = NotableHaunt_NextReward(characterId, NotableHaunts_GetWorldProgress(), &item);

    switch (reward)
    {
    case HAUNT_REWARD_ITEM:
        gSpecialVar_0x8008 = item;
        break;
    case HAUNT_REWARD_LESSON:
        gSpecialVar_0x8006 = characterId;
        break;
    default:
        ConvertIntToDecimalStringN(gStringVar1, NotableHaunt_FallbackMoney(characterId), STR_CONV_MODE_LEFT_ALIGN, 7);
        break;
    }
    return reward;
}

void NotableHaunt_GiveFallbackMoney(void)
{
    u32 money = NotableHaunt_FallbackMoney(VarGet(VAR_HAUNT_CHARACTER));

    AddMoney(&gSaveBlock1Ptr->money, money);
    ConvertIntToDecimalStringN(gStringVar1, money, STR_CONV_MODE_LEFT_ALIGN, 7);
}

// One on one's and Swap battle's pick: an able, non-Egg party POKéMON.
u32 NotableHaunt_HasAblePick(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);

        if (species != SPECIES_NONE && species != SPECIES_EGG && GetMonData(&gPlayerParty[i], MON_DATA_HP) != 0)
            return TRUE;
    }
    return FALSE;
}

void NotableHaunt_BufferSwapReveal(void)
{
    NotableHaunt_BufferAce(VarGet(VAR_HAUNT_CHARACTER));
    StringExpandPlaceholders(gStringVar4, sReveal_SwapBattle);
}

void NotableHaunt_PrepareSwap(void)
{
    gSpecialVar_0x8004 = VarGet(VAR_HAUNT_CHARACTER);
    gSpecialVar_0x8005 = gSelectedOrderFromParty[0] != 0 ? gSelectedOrderFromParty[0] - 1 : PARTY_SIZE;
    gSpecialVar_0x8006 = VarGet(VAR_HAUNT_NUMBER);
}

void NotableHaunt_BufferHandicapGate(void)
{
    BufferLine(sHandicap_Gate);
}

u32 NotableHaunt_BufferHandicapOutcome(void)
{
    bool32 beaten = NotableHaunts_HandicapBeaten(VarGet(VAR_HAUNT_CHARACTER));

    BufferLine(beaten ? sHandicap_Won : sHandicap_Lost);
    return beaten;
}

u32 NotableHaunt_SetOwed(void)
{
    u8 haunt = VarGet(VAR_HAUNT_NUMBER);

    NotableHaunts_SetOwed(haunt, TRUE);
    return NotableHaunts_IsOwed(haunt);
}

void NotableHaunt_HandicapCallback(void)
{
    BufferLine(NotableHaunts_HandicapBeaten(gSpecialVar_0x8004) ? sHandicap_CallbackWon : sHandicap_CallbackLost);
    // The callback is the step's remark: the claim, with no reward and no friendship.
    NotableHaunts_SetClaimed(gSpecialVar_0x8005);
}

u32 NotableHaunt_GetFollowUp(void)
{
    return NotableHaunt_FollowUp(gSpecialVar_0x8005, gSpecialVar_0x8004);
}

void NotableHaunt_EggGiven(void)
{
    u8 haunt = VarGet(VAR_HAUNT_NUMBER);

    NotableHaunts_SetClaimed(haunt);
    NotableHaunts_SetFollowUp(haunt, TRUE);
}

void NotableHaunt_SetFollowUpPlayed(void)
{
    NotableHaunts_SetFollowUp(gSpecialVar_0x8005, TRUE);
}

void NotableHaunt_BufferEggLine(void)
{
    BufferLine(gSpecialVar_0x8006 < HAUNT_EGG_LINE_COUNT ? sEggLines[gSpecialVar_0x8006] : NULL);
}

void NotableHaunt_BufferTradeLine(void)
{
    BufferLine(gSpecialVar_0x8006 < HAUNT_TRADE_LINE_COUNT ? sTradeLines[gSpecialVar_0x8006] : NULL);
}

void NotableHaunt_ClaimReward(void)
{
    u16 item;
    u8 characterId = VarGet(VAR_HAUNT_CHARACTER);
    u8 reward = NotableHaunt_NextReward(characterId, NotableHaunts_GetWorldProgress(), &item);
    u8 haunt = VarGet(VAR_HAUNT_NUMBER);

    // No haunt: a reward that belongs to no placement (a Courier delivery), paid to the trainer with no claim.
    if (haunt == 0)
        NotableHaunts_PayTrainer(characterId, reward != HAUNT_REWARD_MONEY);
    else
        NotableHaunts_OnQuestCompleted(haunt, reward != HAUNT_REWARD_MONEY);
}

#endif // IS_WAYFARER
