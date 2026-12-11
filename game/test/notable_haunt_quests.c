#include "global.h"
#include "chooseboxmon.h"
#include "event_data.h"
#include "item.h"
#include "money.h"
#include "notable_friendship.h"
#include "notable_haunt_talk.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "notable_quiz.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "script.h"
#include "string_util.h"
#include "text.h"
#include "wayfarer_daily_slots.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/notable_haunt_talk.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/party_menu.h"
#include "constants/species.h"

#if IS_WAYFARER

// Haunt quests and their rewards (notable haunts spec: "Quests", "Catch me one", "Quiz", "One on one", "Bring me",
// "Rewards and claims").

#define MESSAGE_LINE_PIXELS 208

static void ResetHaunts(u32 worldProgress)
{
    NotableHaunts_Reset();
    NotableFriendship_Reset();
    gDailySlotsDebugWorldProgress = worldProgress;
    gDailySlotsDebugFlags |= DAILY_DEBUG_WORLD_PROGRESS;
}

static void EndHaunts(void)
{
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
}

static void SetWorldProgress(u32 worldProgress)
{
    gDailySlotsDebugWorldProgress = worldProgress;
}

static void Place(u32 i, u8 haunt, u8 characterId)
{
    struct NotableHauntSlot *slot = &gSaveBlock3Ptr->notableHaunts.slots[i];

    memset(slot, 0, sizeof(*slot));
    slot->haunt = haunt;
    slot->characterId = characterId;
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

TEST("A quest pays the reward pool strictly in order: a gated entry is never skipped")
{
    u32 id, i;
    u16 item;

    ResetHaunts(0);
    for (id = 1; id <= NOTABLE_TRAINER_COUNT; id++)
    {
        const struct NotableTrainer *trainer = GetNotableTrainerById(id);
        if (trainer == NULL || trainer->rewardPool == NULL)
            continue;
        for (i = 0; i < trainer->rewardPoolCount; i++)
        {
            const struct NotableRewardEntry *entry = &trainer->rewardPool[i];
            NotableHaunts_SetRewardCounter(id, i);
            // Below its gate, the next entry waits and the fallback pays; at the gate it opens.
            if (entry->fromProgress > 0)
            {
                EXPECT_EQ(NotableHaunt_NextReward(id, entry->fromProgress - 1, &item), HAUNT_REWARD_MONEY);
                EXPECT_EQ(item, ITEM_NONE);
            }
            EXPECT_EQ(NotableHaunt_NextReward(id, entry->fromProgress, &item),
                      entry->item == ITEM_NONE ? HAUNT_REWARD_LESSON : HAUNT_REWARD_ITEM);
            EXPECT_EQ(item, entry->item);
        }
        // A used-up pool pays the fallback, at any world progress.
        NotableHaunts_SetRewardCounter(id, trainer->rewardPoolCount);
        EXPECT_EQ(NotableHaunt_NextReward(id, 255, &item), HAUNT_REWARD_MONEY);
    }
    // Brock at world progress 45: two items, then the lesson (gate 40); the Oval Stone (gate 50) waits even though
    // a later entry could never open first.
    ResetHaunts(45);
    EXPECT_EQ(NotableHaunt_NextReward(NOTABLE_TRAINER_BROCK, 45, &item), HAUNT_REWARD_ITEM);
    EXPECT_EQ(item, ITEM_PEWTER_CRUNCHIES);
    NotableHaunts_SetRewardCounter(NOTABLE_TRAINER_BROCK, 2);
    EXPECT_EQ(NotableHaunt_NextReward(NOTABLE_TRAINER_BROCK, 39, &item), HAUNT_REWARD_MONEY);
    EXPECT_EQ(NotableHaunt_NextReward(NOTABLE_TRAINER_BROCK, 45, &item), HAUNT_REWARD_LESSON);
    NotableHaunts_SetRewardCounter(NOTABLE_TRAINER_BROCK, 3);
    EXPECT_EQ(NotableHaunt_NextReward(NOTABLE_TRAINER_BROCK, 45, &item), HAUNT_REWARD_MONEY);
    EndHaunts();
}

TEST("A completed quest sets the claim, moves the counter for a pool entry, adds +10, and resets the quest")
{
    u8 score;

    ResetHaunts(20);
    Place(0, NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_BROCK);
    NotableHaunts_SetAsked(NOTABLE_HAUNT_VIRIDIAN_FOREST, TRUE);
    score = NotableFriendship_GetScore(NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_BROCK), HAUNT_TALK_SHOW);
    NotableHaunts_OnQuestCompleted(NOTABLE_HAUNT_VIRIDIAN_FOREST, TRUE);
    EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_VIRIDIAN_FOREST));
    EXPECT(!NotableHaunts_IsAsked(NOTABLE_HAUNT_VIRIDIAN_FOREST));
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_BROCK), 1);
    EXPECT_EQ(NotableFriendship_GetScore(NOTABLE_TRAINER_BROCK), score + NOTABLE_FRIENDSHIP_QUEST_POINTS);
    // Once paid, every talk is the greeting, QUIRK and BYE.
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_BROCK), HAUNT_TALK_QUIRK);

    // Lost something's found state goes back to none with the reward.
    ResetHaunts(20);
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_MISTY);
    NotableHaunts_SetSearch(NOTABLE_HAUNT_ROUTE_1, HAUNT_SEARCH_FOUND);
    NotableHaunts_OnQuestCompleted(NOTABLE_HAUNT_ROUTE_1, TRUE);
    EXPECT_EQ(NotableHaunts_GetSearch(NOTABLE_HAUNT_ROUTE_1), HAUNT_SEARCH_NONE);
    EndHaunts();
}

TEST("The fallback pays the trainer's prize money now and leaves the counter where it is")
{
    u32 money, before;
    u8 expected[16];

    ResetHaunts(30);
    Place(0, NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_BROCK);
    // Brock's next entry is the lesson at gate 40: at 30 it waits, so the quest pays the fallback.
    NotableHaunts_SetRewardCounter(NOTABLE_TRAINER_BROCK, 2);
    VarSet(VAR_HAUNT_CHARACTER, NOTABLE_TRAINER_BROCK);
    VarSet(VAR_HAUNT_NUMBER, NOTABLE_HAUNT_PEWTER_MUSEUM);
    money = NotableHaunts_GetPrizeMoney(GetNotableTrainerById(NOTABLE_TRAINER_BROCK), 30);
    EXPECT_GT(money, 0);
    EXPECT_EQ(NotableHaunt_FallbackMoney(NOTABLE_TRAINER_BROCK), money);
    EXPECT_EQ(NotableHaunt_PrepareReward(), HAUNT_REWARD_MONEY);
    ConvertIntToDecimalStringN(expected, money, STR_CONV_MODE_LEFT_ALIGN, 7);
    EXPECT_EQ(StringCompare(gStringVar1, expected), 0);
    SetMoney(&gSaveBlock1Ptr->money, 1000);
    before = GetMoney(&gSaveBlock1Ptr->money);
    NotableHaunt_GiveFallbackMoney();
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), before + money);
    NotableHaunt_ClaimReward();
    EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_PEWTER_MUSEUM));
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_BROCK), 2);
    EndHaunts();
}

TEST("The reward counter stops at the pool's length, and past it every quest pays the fallback")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    u16 item;
    u32 i;

    ResetHaunts(255);
    Place(0, NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_BROCK);
    VarSet(VAR_HAUNT_CHARACTER, NOTABLE_TRAINER_BROCK);
    VarSet(VAR_HAUNT_NUMBER, NOTABLE_HAUNT_PEWTER_MUSEUM);
    // Every entry is open at world progress 255: each claim takes the next, then the pool is used up.
    for (i = 0; i < brock->rewardPoolCount + 3; i++)
    {
        gSaveBlock3Ptr->notableHaunts.slots[0].claimed = FALSE;
        NotableHaunt_ClaimReward();
        EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_BROCK), min(i + 1, brock->rewardPoolCount));
    }
    EXPECT_EQ(NotableHaunt_NextReward(NOTABLE_TRAINER_BROCK, 255, &item), HAUNT_REWARD_MONEY);
    // Even a pool entry's completion never pushes it past the pool.
    NotableHaunts_OnQuestCompleted(NOTABLE_HAUNT_PEWTER_MUSEUM, TRUE);
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_BROCK), brock->rewardPoolCount);
    EndHaunts();
}

TEST("A reward that waits changes nothing: preparing it neither claims nor moves the counter")
{
    u16 item;

    ResetHaunts(20);
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK);
    VarSet(VAR_HAUNT_CHARACTER, NOTABLE_TRAINER_BROCK);
    VarSet(VAR_HAUNT_NUMBER, NOTABLE_HAUNT_ROUTE_1);
    EXPECT_EQ(NotableHaunt_PrepareReward(), HAUNT_REWARD_ITEM);
    EXPECT_EQ(gSpecialVar_0x8008, ITEM_PEWTER_CRUNCHIES);
    // A full Bag: giveitem fails, so the script never claims; the next quest pays the same entry.
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROUTE_1));
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_BROCK), 0);
    EXPECT_EQ(NotableHaunt_NextReward(NOTABLE_TRAINER_BROCK, 20, &item), HAUNT_REWARD_ITEM);
    EXPECT_EQ(item, ITEM_PEWTER_CRUNCHIES);
    // A lesson names the trainer for the storage screen's lesson mode; a cancel claims nothing either.
    NotableHaunts_SetRewardCounter(NOTABLE_TRAINER_BROCK, 2);
    SetWorldProgress(40);
    EXPECT_EQ(NotableHaunt_PrepareReward(), HAUNT_REWARD_LESSON);
    EXPECT_EQ(gSpecialVar_0x8006, NOTABLE_TRAINER_BROCK);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROUTE_1));
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_BROCK), 2);
    EndHaunts();
}

static bool32 LessonSelectable(void)
{
    static const u8 sScript[] = {SELECT_PC_MON_HAUNT_LESSON};
    struct ScriptContext ctx = {0};

    ctx.scriptPtr = sScript;
    CheckBoxMonSelectable(&ctx);
    return gSpecialVar_Result;
}

TEST("A lesson with nobody able to learn from the trainer's move pool answers NOT_READY")
{
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    gSpecialVar_0x8006 = NOTABLE_TRAINER_BROCK;
    // Nobody at all: the screen never opens.
    EXPECT(!LessonSelectable());
    // A Magikarp learns nothing Brock teaches.
    CreateMon(&gPlayerParty[0], SPECIES_MAGIKARP, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    EXPECT(!LessonSelectable());
    // An Onix does.
    CreateMon(&gPlayerParty[1], SPECIES_ONIX, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    EXPECT(LessonSelectable());
    ZeroPlayerPartyMons();
}

TEST("Catch me one's YES sets the asked bit, and the showing takes the proposal's place")
{
    ResetHaunts(20);
    Place(0, NOTABLE_HAUNT_POWER_PLANT, NOTABLE_TRAINER_LT_SURGE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_POWER_PLANT, NOTABLE_TRAINER_LT_SURGE), HAUNT_TALK_PROPOSAL);
    gSpecialVar_0x8005 = NOTABLE_HAUNT_POWER_PLANT;
    EXPECT_EQ(NotableHaunt_GetQuest(), HAUNT_QUEST_CATCH_ME_ONE);
    NotableHaunt_SetAsked();
    EXPECT(NotableHaunts_IsAsked(NOTABLE_HAUNT_POWER_PLANT));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_POWER_PLANT, NOTABLE_TRAINER_LT_SURGE), HAUNT_TALK_SHOW);
    // The pick screen's species, and Bring me's kind.
    VarSet(VAR_HAUNT_NUMBER, NOTABLE_HAUNT_POWER_PLANT);
    NotableHaunt_PrepareQuestArg();
    EXPECT_EQ(gSpecialVar_0x8009, SPECIES_VOLTORB);
    VarSet(VAR_HAUNT_NUMBER, NOTABLE_HAUNT_ROUTE_1);
    NotableHaunt_PrepareQuestArg();
    EXPECT_EQ(gSpecialVar_0x8005, HAUNT_ITEM_KIND_HEALING);
    EndHaunts();
}

TEST("One on one isn't offered in a Nuzlocke run, either mode: the haunt gives QUIRK")
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;
    u32 easy;

    ResetHaunts(20);
    Place(0, NOTABLE_HAUNT_SEAFOAM_ISLANDS, NOTABLE_TRAINER_MISTY);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_SEAFOAM_ISLANDS, NOTABLE_TRAINER_MISTY), HAUNT_TALK_PROPOSAL);
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_START_NUZLOCKE);
    FlagClear(FLAG_END_NUZLOCKE);
    for (easy = 0; easy < 2; easy++)
    {
        cs->tx_Challenges_Nuzlocke = !easy;
        cs->tx_Nuzlocke_EasyMode = easy;
        EXPECT(NotableInteractions_IsNuzlockeRun());
        EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_SEAFOAM_ISLANDS, NOTABLE_TRAINER_MISTY), HAUNT_TALK_QUIRK);
    }
    // Only for that talk: nothing is claimed.
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_SEAFOAM_ISLANDS));
    FlagClear(FLAG_START_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = FALSE;
    cs->tx_Nuzlocke_EasyMode = FALSE;
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_SEAFOAM_ISLANDS, NOTABLE_TRAINER_MISTY), HAUNT_TALK_PROPOSAL);
    EndHaunts();
}

TEST("Every quest's done and loss lines fit the message box")
{
    u32 haunt;
    bool32 quizLoss = FALSE;

    for (haunt = 1; haunt <= NOTABLE_HAUNT_COUNT; haunt++)
    {
        const struct NotableHaunt *data = NotableHaunt_Get(haunt);
        const u8 *done, *loss;
        if (data == NULL)
            continue;
        done = NotableHaunt_DoneLine(haunt);
        loss = NotableHaunt_LossLine(haunt);
        // Catch me one, the Quiz and Bring me always have a done line; the Quiz a loss line.
        if (data->quest == HAUNT_QUEST_CATCH_ME_ONE || data->quest == HAUNT_QUEST_QUIZ || data->quest == HAUNT_QUEST_BRING_ME)
            EXPECT(done != NULL);
        if (data->quest == HAUNT_QUEST_QUIZ)
        {
            EXPECT(loss != NULL);
            quizLoss = TRUE;
        }
        if (done != NULL)
        {
            StringExpandPlaceholders(gStringVar4, done);
            EXPECT(FitsMessageBoxes(gStringVar4));
        }
        if (loss != NULL)
        {
            StringExpandPlaceholders(gStringVar4, loss);
            EXPECT(FitsMessageBoxes(gStringVar4));
        }
    }
    EXPECT(quizLoss);
}

TEST("Every trainer's GIFT names their next item and fits the message box")
{
    u32 id, i;
    u8 name[ITEM_NAME_LENGTH + 1];

    for (i = 0; i < PLAYER_NAME_LENGTH; i++)
        gSaveBlock2Ptr->playerName[i] = CHAR_W;
    gSaveBlock2Ptr->playerName[PLAYER_NAME_LENGTH] = EOS;
    ResetHaunts(255);
    for (id = 1; id <= NOTABLE_TRAINER_COUNT; id++)
    {
        const struct NotableTrainer *trainer = GetNotableTrainerById(id);
        if (trainer == NULL || trainer->rewardPool == NULL)
            continue;
        for (i = 0; i < trainer->rewardPoolCount; i++)
        {
            if (trainer->rewardPool[i].item == ITEM_NONE)
                continue;
            NotableHaunts_SetRewardCounter(id, i);
            NotableHaunt_BufferVoiceText(id, HAUNT_VOICE_GIFT);
            CopyItemName(trainer->rewardPool[i].item, name);
            EXPECT_EQ(StringCompare(gStringVar2, name), 0);
            EXPECT(FitsMessageBoxes(gStringVar4));
        }
    }
    EndHaunts();
}

#endif // IS_WAYFARER
