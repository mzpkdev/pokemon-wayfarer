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
#include "string_util.h"
#include "constants/characters.h"
#include "constants/items.h"
#include "constants/notable_haunt_talk.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"

// Haunt quests and their rewards (notable haunts spec, "Quests" and "Rewards and claims"). Every quest pays the same
// way, from the trainer's reward pool: the scripts in wayfarer_notable_haunts.inc run each quest, and every
// completion goes through NotableHaunt_EventScript_Reward and NotableHaunts_OnQuestCompleted.

STATIC_ASSERT(HAUNT_QUIZ_QUESTIONS == NOTABLE_QUIZ_QUESTIONS, HauntQuizQuestions);

// --- Shared quest lines (spec "Catch me one", "Quiz", "Bring me") ----------------------------------------------

static const u8 sDone_CatchMeOne[] = _("That's a fine one.\nThanks for showing me.");
static const u8 sDone_Quiz[] = _("All correct.\nYou really know your stuff.");
static const u8 sDone_BringMe[] = _("That's the one.\nJust what this place calls for.");
static const u8 sLoss_Quiz[] = _("Not quite.\nBrush up and try again.");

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
    return data->quest == HAUNT_QUEST_QUIZ ? sLoss_Quiz : NULL;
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
