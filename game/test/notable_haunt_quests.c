#include "global.h"
#include "chooseboxmon.h"
#include "event_data.h"
#include "field_message_box.h"
#include "item.h"
#include "mail.h"
#include "money.h"
#include "notable_friendship.h"
#include "notable_haunt_talk.h"
#include "notable_courier.h"
#include "notable_egg.h"
#include "notable_handicap_battle.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "notable_quiz.h"
#include "notable_trade.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "script.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "wayfarer_daily_slots.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/notable_haunt_talk.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/party_menu.h"
#include "constants/pokeball.h"
#include "constants/species.h"

#if IS_WAYFARER

// Haunt quests and their rewards (notable haunts spec: "Quests", "Catch me one", "Quiz", "One on one", "Bring me",
// "Swap battle", "Handicap", "Egg sitting", "Rewards and claims").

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

// These give the Fighting Dojo the quest through the test hook, so a test can place any trainer there by hand.
static void ForceHandicap(void)
{
    gNotableHauntsDebugHaunt = NOTABLE_HAUNT_FIGHTING_DOJO;
    gNotableHauntsDebugQuest = HAUNT_QUEST_HANDICAP;
}

static void EndHandicap(void)
{
    gNotableHauntsDebugHaunt = 0;
    gNotableHauntsDebugQuest = 0;
    EndHaunts();
}

// A trainer whose gate is open at world progress 0, and a world progress at which it is closed. The gate compares the
// trainer's haunt TR with the world progress, as placement's Handicap band does.
static u8 FindHandicapTrainer(u32 *closedProgress)
{
    u32 characterId, progress;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        gDailySlotsDebugWorldProgress = 0;
        if (!NotableHandicap_IsGateOpen(characterId))
            continue;
        for (progress = 10; progress <= 250; progress += 10)
        {
            gDailySlotsDebugWorldProgress = progress;
            if (!NotableHandicap_IsGateOpen(characterId))
            {
                *closedProgress = progress;
                gDailySlotsDebugWorldProgress = 0;
                return characterId;
            }
        }
    }
    gDailySlotsDebugWorldProgress = 0;
    return NOTABLE_TRAINER_NONE;
}

TEST("The quest test hook gives one haunt another quest with that quest's own lines, and leaves the catalog as it is")
{
    const struct NotableHaunt *data;

    ForceHandicap();
    data = NotableHaunt_Get(NOTABLE_HAUNT_FIGHTING_DOJO);
    EXPECT_EQ(data->quest, HAUNT_QUEST_HANDICAP);
    EXPECT(data->proposalLine == NULL && data->doneLine == NULL && data->lossLine == NULL);
    EXPECT_EQ(data->number, NOTABLE_HAUNT_FIGHTING_DOJO);
    EXPECT_EQ(gNotableHaunts[NOTABLE_HAUNT_FIGHTING_DOJO - 1].quest, HAUNT_QUEST_SWAP_BATTLE);
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_ROUTE_1), &gNotableHaunts[NOTABLE_HAUNT_ROUTE_1 - 1]);
    EndHandicap();
    EXPECT_EQ(NotableHaunt_Get(NOTABLE_HAUNT_FIGHTING_DOJO), &gNotableHaunts[NOTABLE_HAUNT_FIGHTING_DOJO - 1]);
}

TEST("Handicap's talk: the proposal while the gate holds, the gate line once it doesn't, and nothing spent")
{
    u32 closedProgress = 0;
    u8 characterId;
    const u8 *proposal;

    ResetHaunts(0);
    ForceHandicap();
    characterId = FindHandicapTrainer(&closedProgress);
    EXPECT_NE(characterId, NOTABLE_TRAINER_NONE);
    Place(0, NOTABLE_HAUNT_FIGHTING_DOJO, characterId);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_FIGHTING_DOJO, characterId), HAUNT_TALK_PROPOSAL);
    // "Your whole team against my {ACE}.", the ace named.
    proposal = NotableHaunt_PrepareProposal(NOTABLE_HAUNT_FIGHTING_DOJO, characterId);
    EXPECT(proposal != NULL);
    EXPECT_NE(gStringVar3[0], EOS);
    StringExpandPlaceholders(gStringVar4, proposal);
    EXPECT(FitsMessageBoxes(gStringVar4));
    // The world catches up: the gate line, and the proposal returns once the gate holds again.
    gDailySlotsDebugWorldProgress = closedProgress;
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_FIGHTING_DOJO, characterId), HAUNT_TALK_GATE);
    NotableHaunt_BufferHandicapGate();
    EXPECT(FitsMessageBoxes(gStringVar4));
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_FIGHTING_DOJO));
    EXPECT(!NotableHaunts_HandicapAttempted(characterId));
    gDailySlotsDebugWorldProgress = 0;
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_FIGHTING_DOJO, characterId), HAUNT_TALK_PROPOSAL);
    EndHandicap();
}

TEST("Handicap isn't offered in a Nuzlocke run: the haunt gives QUIRK")
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;
    u32 closedProgress = 0;
    u8 characterId;

    ResetHaunts(0);
    ForceHandicap();
    characterId = FindHandicapTrainer(&closedProgress);
    Place(0, NOTABLE_HAUNT_FIGHTING_DOJO, characterId);
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_START_NUZLOCKE);
    FlagClear(FLAG_END_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = TRUE;
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_FIGHTING_DOJO, characterId), HAUNT_TALK_QUIRK);
    FlagClear(FLAG_START_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = FALSE;
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_FIGHTING_DOJO, characterId), HAUNT_TALK_PROPOSAL);
    EndHandicap();
}

TEST("Handicap's outcome is owed until its reward is given, ahead of the claim, and plays again")
{
    u32 closedProgress = 0, beaten;
    u8 characterId;

    for (beaten = 0; beaten < 2; beaten++)
    {
        ResetHaunts(0);
        ForceHandicap();
        characterId = FindHandicapTrainer(&closedProgress);
        Place(0, NOTABLE_HAUNT_FIGHTING_DOJO, characterId);
        VarSet(VAR_HAUNT_CHARACTER, characterId);
        VarSet(VAR_HAUNT_NUMBER, NOTABLE_HAUNT_FIGHTING_DOJO);
        // Nothing is owed before the attempt is spent: a battle that never ran pays nothing.
        EXPECT_EQ(NotableHaunt_SetOwed(), FALSE);
        EXPECT(!NotableHaunts_IsOwed(NOTABLE_HAUNT_FIGHTING_DOJO));
        NotableHaunts_RecordHandicap(characterId, beaten);
        EXPECT_EQ(NotableHaunt_SetOwed(), TRUE);
        EXPECT(NotableHaunts_IsOwed(NOTABLE_HAUNT_FIGHTING_DOJO));
        // A reward that waited: the next talk is the outcome again, the win or loss line by the beaten bit.
        EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_FIGHTING_DOJO, characterId), HAUNT_TALK_OWED);
        EXPECT_EQ(NotableHaunt_BufferHandicapOutcome(), beaten);
        EXPECT(FitsMessageBoxes(gStringVar4));
        // Given: the claim, and nothing owed.
        NotableHaunts_OnQuestCompleted(NOTABLE_HAUNT_FIGHTING_DOJO, TRUE);
        EXPECT(!NotableHaunts_IsOwed(NOTABLE_HAUNT_FIGHTING_DOJO));
        EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_FIGHTING_DOJO));
        EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_FIGHTING_DOJO, characterId), HAUNT_TALK_QUIRK);
        EndHandicap();
    }
}

TEST("An owed bit at a quest whose owed completion isn't built yet leaves the talk to the claim and the quest")
{
    ResetHaunts(20);
    // Wanted, standing in at the Cinnabar shore: no owed completion that would end in QUIRK every talk.
    gNotableHauntsDebugHaunt = NOTABLE_HAUNT_CINNABAR_SHORE;
    gNotableHauntsDebugQuest = HAUNT_QUEST_WANTED;
    Place(0, NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE);
    NotableHaunts_SetOwed(NOTABLE_HAUNT_CINNABAR_SHORE, TRUE);
    EXPECT(NotableHaunts_IsOwed(NOTABLE_HAUNT_CINNABAR_SHORE));
    EXPECT_NE(NotableHaunt_TalkStep(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE), HAUNT_TALK_OWED);
    gNotableHauntsDebugQuest = 0;
    gNotableHauntsDebugHaunt = 0;
    EndHaunts();
}

// A traded-slot record: the player's POKéMON, named to fill the nickname, in the character's offered slot.
static void PutTradeRecordAt(u32 index, u8 characterId)
{
    struct NotableTradedSlot *record = &gPokemonStoragePtr->notableTradedSlots[index];
    u32 i;

    memset(record, 0, sizeof(*record));
    record->personality = 0xCAFE;
    record->otId = 0x12345678;
    record->species = SPECIES_GEODUDE;
    for (i = 0; i < POKEMON_NAME_LENGTH; i++)
        record->nickname[i] = CHAR_W;
    record->otName[0] = CHAR_R;
    record->otName[1] = EOS;
    record->characterId = characterId;
    record->slot = NotableTrade_OfferSlot(characterId) + 1;
    record->tradeLevel = 20;
    record->ball = BALL_POKE;
}

static void PutTradeRecord(u8 characterId)
{
    PutTradeRecordAt(0, characterId);
}

TEST("Trade at a haunt: the filler's proposal, its trade-back's while the trainer holds the player's POKéMON, and QUIRK with no offer")
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;
    const u8 *line;
    bool32 hadPokemon, hadEnded;

    ResetHaunts(50);
    NotableTrade_ResetRecords();
    Place(0, NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE), HAUNT_TALK_PROPOSAL);
    line = NotableHaunt_PrepareProposal(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE);
    EXPECT(line != NULL);
    EXPECT_EQ(StringCompare(gStringVar2, GetSpeciesName(NotableTrade_OfferSpecies(NOTABLE_TRAINER_BLUE))), 0);
    // The spec's worked scene: at world progress 50, Blue's slot 5 is SCYTHER.
    EXPECT_EQ(NotableTrade_OfferSpecies(NOTABLE_TRAINER_BLUE), SPECIES_SCYTHER);
    NotableHaunt_BufferProposalText(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE);
    EXPECT(FitsMessageBoxes(gStringVar4));

    // Holding the player's POKéMON: its trade-back, by nickname, at its widest.
    PutTradeRecord(NOTABLE_TRAINER_BLUE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE), HAUNT_TALK_PROPOSAL);
    line = NotableHaunt_PrepareProposal(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE);
    EXPECT(line != NULL);
    EXPECT_EQ(gStringVar2[0], CHAR_W);
    NotableHaunt_BufferProposalText(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE);
    EXPECT(FitsMessageBoxes(gStringVar4));
    NotableTrade_ResetRecords();

    // A Nuzlocke run has no trade: QUIRK. The run's flags are put back as they were.
    hadPokemon = FlagGet(FLAG_SYS_POKEMON_GET);
    hadEnded = FlagGet(FLAG_END_NUZLOCKE);
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_START_NUZLOCKE);
    FlagClear(FLAG_END_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = TRUE;
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE), HAUNT_TALK_QUIRK);
    FlagClear(FLAG_START_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = FALSE;
    if (!hadPokemon)
        FlagClear(FLAG_SYS_POKEMON_GET);
    if (hadEnded)
        FlagSet(FLAG_END_NUZLOCKE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE), HAUNT_TALK_PROPOSAL);
    EndHaunts();
}

TEST("A Trade whose reward waited plays its done flow at the next talk, ahead of the claim, until it is given")
{
    ResetHaunts(20);
    Place(0, NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE);
    VarSet(VAR_HAUNT_NUMBER, NOTABLE_HAUNT_CINNABAR_SHORE);
    EXPECT(NotableHaunt_SetOwed());
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE), HAUNT_TALK_OWED);
    // The done line is Trade's own, by default.
    EXPECT_EQ(StringCompare(NotableHaunt_DoneLine(NOTABLE_HAUNT_CINNABAR_SHORE), COMPOUND_STRING("A fair trade.\nLook after that one.")), 0);
    NotableHaunts_OnQuestCompleted(NOTABLE_HAUNT_CINNABAR_SHORE, TRUE);
    EXPECT(!NotableHaunts_IsOwed(NOTABLE_HAUNT_CINNABAR_SHORE));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE), HAUNT_TALK_QUIRK);
    EndHaunts();
}

// Fills the Bag pocket of the given item with other items, until the item has no room.
static void FillPocketOf(u16 wanted)
{
    u16 item;

    for (item = ITEM_NONE + 1; item < ITEMS_COUNT && CheckBagHasSpace(wanted, 1); item++)
    {
        if (item != wanted && GetItemPocket(item) == GetItemPocket(wanted))
            AddBagItem(item, 1);
    }
}

extern const u8 NotableHaunt_EventScript_Trade[];
extern const u8 NotableHaunt_EventScript_TradePicked[];

// Runs a haunt script up to its first wait, a message box here, and leaves the script context shut down. With no
// main loop the box never prints, so the script stops at its first line.
static void RunToFirstWait(const u8 *script)
{
    static const struct WindowTemplate sNoWindows[] = { DUMMY_WIN_TEMPLATE };

    // The runner gives each test a fresh heap but keeps gWindows: a window an earlier test left on bg 0 would keep
    // the name plate's RemoveWindow from freeing the tilemap buffer its AddWindow allocates. Forget them; there is
    // nothing to free.
    InitWindows(sNoWindows);
    ScriptContext_SetupScript(script);
    ScriptContext_RunScript();
    ScriptContext_Init();
    UnlockPlayerFieldControls();
    // The box never draws: take it down with its name plate, and free its text printer.
    HideFieldMessageBox();
    DeactivateAllTextPrinters();
}

static void GiveTradeMon(u32 slot, u16 species, u8 level)
{
    CreateMon(&gPlayerParty[slot], species, level, 0x1234 + slot, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gPlayerParty[slot]);
    CalculatePlayerPartyCount();
}

// Blue at the Cinnabar shore, at the talk's YES: the talk vars kept, a Lv 23 HOUNDOUR (his types, Houndoom's line
// value meeting SCYTHER's) in slot 0 and a PIKACHU in slot 1. The script runs to its first message box.
static void ArrangeTrade(void)
{
    ResetHaunts(50);
    NotableTrade_ResetRecords();
    ClearBag();
    ClearAllMail();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    Place(0, NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE);
    VarSet(VAR_HAUNT_CHARACTER, NOTABLE_TRAINER_BLUE);
    VarSet(VAR_HAUNT_NUMBER, NOTABLE_HAUNT_CINNABAR_SHORE);
    GiveTradeMon(0, SPECIES_HOUNDOUR, 23);
    GiveTradeMon(1, SPECIES_PIKACHU, 20);
    gSpecialVar_0x8006 = NOTABLE_TRAINER_BLUE;
}

// Nothing was traded: the party as arranged, no record, and the quest still open.
static void ExpectNothingTraded(u16 first)
{
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), first);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_PIKACHU);
    EXPECT_EQ(NotableTrade_OfferFor(NOTABLE_TRAINER_BLUE, NULL), NOTABLE_TRADE_OFFER_TRADE);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_CINNABAR_SHORE));
    EXPECT(!NotableHaunts_IsOwed(NOTABLE_HAUNT_CINNABAR_SHORE));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BLUE), HAUNT_TALK_PROPOSAL);
}

static void ExpectTradeLine(u32 line)
{
    u8 expected[128];

    gSpecialVar_0x8006 = line;
    StringCopy(expected, gStringVar4);
    NotableHaunt_BufferTradeLine();
    EXPECT_EQ(StringCompare(expected, gStringVar4), 0);
}

TEST("Trade's YES with every record in use is NOT_READY before the pick, and nothing changes")
{
    u32 characterId, index = 0;
    u8 notReady[128];

    ArrangeTrade();
    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT && index < NOTABLE_TRADE_RECORD_COUNT; characterId++)
    {
        if (characterId == NOTABLE_TRAINER_BLUE || NotableTrade_OfferSlot(characterId) == 0)
            continue;
        PutTradeRecordAt(index++, characterId);
    }
    EXPECT_EQ(index, NOTABLE_TRADE_RECORD_COUNT);
    NotableHaunt_BufferVoiceText(NOTABLE_TRAINER_BLUE, HAUNT_VOICE_NOT_READY);
    StringCopy(notReady, gStringVar4);
    gStringVar4[0] = EOS;
    RunToFirstWait(NotableHaunt_EventScript_Trade);
    EXPECT_EQ(StringCompare(notReady, gStringVar4), 0);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_HOUNDOUR);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_CINNABAR_SHORE));
    EXPECT(!NotableHaunts_IsOwed(NOTABLE_HAUNT_CINNABAR_SHORE));
    NotableTrade_ResetRecords();
    EndHaunts();
}

TEST("Trade's pick cancelled ends the talk with the party unchanged and the quest open")
{
    ArrangeTrade();
    gSpecialVar_0x8004 = PARTY_NOTHING_CHOSEN;
    RunToFirstWait(NotableHaunt_EventScript_TradePicked);
    ExpectNothingTraded(SPECIES_HOUNDOUR);
    // The talk vars are back for the farewell.
    EXPECT_EQ(gSpecialVar_0x8004, NOTABLE_TRAINER_BLUE);
    EXPECT_EQ(gSpecialVar_0x8005, NOTABLE_HAUNT_CINNABAR_SHORE);
    EndHaunts();
}

TEST("Trade's unfair pick plays the trainer's line, and nothing is traded")
{
    ArrangeTrade();
    GiveTradeMon(0, SPECIES_SLUGMA, 20);
    gSpecialVar_0x8004 = 0;
    RunToFirstWait(NotableHaunt_EventScript_TradePicked);
    ExpectTradeLine(HAUNT_TRADE_LINE_UNFAIR);
    ExpectNothingTraded(SPECIES_SLUGMA);
    EndHaunts();
}

TEST("Trade's fused pick plays the system line, and nothing is traded")
{
    ArrangeTrade();
    GiveTradeMon(0, SPECIES_NECROZMA_DUSK_MANE, 60);
    gSpecialVar_0x8004 = 0;
    RunToFirstWait(NotableHaunt_EventScript_TradePicked);
    ExpectTradeLine(HAUNT_TRADE_LINE_FUSED);
    ExpectNothingTraded(SPECIES_NECROZMA_DUSK_MANE);
    EndHaunts();
}

TEST("Trade with no room in the Bag for the held item plays the system line, and the POKéMON keeps it")
{
    ArrangeTrade();
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &(u16){ITEM_CHARCOAL});
    FillPocketOf(ITEM_CHARCOAL);
    EXPECT(!CheckBagHasSpace(ITEM_CHARCOAL, 1));
    gSpecialVar_0x8004 = 0;
    RunToFirstWait(NotableHaunt_EventScript_TradePicked);
    ExpectTradeLine(HAUNT_TRADE_LINE_BAG_FULL);
    ExpectNothingTraded(SPECIES_HOUNDOUR);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_CHARCOAL);
    ClearBag();
    EndHaunts();
}

TEST("Trade with no room in the PC mailbox plays the system line, and the POKéMON keeps its Mail")
{
    u32 i, mailId;

    ArrangeTrade();
    mailId = GiveMailToMonByItemId(&gPlayerParty[0], ITEM_ORANGE_MAIL);
    EXPECT_NE(mailId, MAIL_NONE);
    for (i = PARTY_SIZE; i < MAIL_COUNT; i++)
        gSaveBlock1Ptr->mail[i].itemId = ITEM_WAVE_MAIL;
    gSpecialVar_0x8004 = 0;
    RunToFirstWait(NotableHaunt_EventScript_TradePicked);
    ExpectTradeLine(HAUNT_TRADE_LINE_MAILBOX_FULL);
    ExpectNothingTraded(SPECIES_HOUNDOUR);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_ORANGE_MAIL);
    ClearAllMail();
    EndHaunts();
}

TEST("A Trade at a haunt shows on the buddy only when the offered slot is the buddy's, and the buddy reads the record")
{
    u32 characterId;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
        u8 slot = NotableTrade_OfferSlot(characterId);
        u16 own;

        if (trainer == NULL || slot == 0 || trainer->buddySlot < 1 || trainer->buddySlot > PARTY_SIZE)
            continue;
        ResetHaunts(100);
        NotableTrade_ResetRecords();
        own = GetNotableTrainerBuddySpecies(trainer, 100);
        // What a haunt trade records: the player's POKéMON in the offered slot.
        PutTradeRecord(characterId);
        // The traded GEODUDE evolves forward by the member level, so it is told only from the trainer's own.
        if (trainer->buddySlot - 1 == slot)
            EXPECT_NE(GetNotableTrainerBuddySpecies(trainer, 100), own);
        else
            EXPECT_EQ(GetNotableTrainerBuddySpecies(trainer, 100), own);
    }
    NotableTrade_ResetRecords();
    EndHaunts();
}

TEST("Trade's lines fit the message box")
{
    u32 line;

    for (line = 0; line < HAUNT_TRADE_LINE_COUNT; line++)
    {
        gSpecialVar_0x8006 = line;
        NotableHaunt_BufferTradeLine();
        EXPECT_NE(gStringVar4[0], EOS);
        EXPECT(FitsMessageBoxes(gStringVar4));
    }
}

TEST("Handicap's callback follows the one attempt, by win or loss, sets the claim with no reward, and plays once")
{
    u32 closedProgress = 0, beaten;
    u8 characterId;
    u8 lines[2][64];

    for (beaten = 0; beaten < 2; beaten++)
    {
        ResetHaunts(0);
        ForceHandicap();
        characterId = FindHandicapTrainer(&closedProgress);
        Place(0, NOTABLE_HAUNT_FIGHTING_DOJO, characterId);
        NotableHaunts_RecordHandicap(characterId, beaten);
        // At any Handicap haunt of theirs, open gate or not.
        gDailySlotsDebugWorldProgress = closedProgress;
        EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_FIGHTING_DOJO, characterId), HAUNT_TALK_CALLBACK);
        gSpecialVar_0x8004 = characterId;
        gSpecialVar_0x8005 = NOTABLE_HAUNT_FIGHTING_DOJO;
        NotableHaunt_HandicapCallback();
        EXPECT(FitsMessageBoxes(gStringVar4));
        StringCopy(lines[beaten], gStringVar4);
        EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_FIGHTING_DOJO));
        EXPECT_EQ(NotableHaunts_GetRewardCounter(characterId), 0);
        EXPECT_EQ(NotableFriendship_GetScore(characterId), 0);
        EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_FIGHTING_DOJO, characterId), HAUNT_TALK_QUIRK);
        EndHandicap();
    }
    EXPECT_NE(StringCompare(lines[0], lines[1]), 0);
}

TEST("Swap battle's reveal names the trainer's ace and fits the message box")
{
    u32 characterId;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        if (GetNotableTrainerById(characterId) == NULL)
            continue;
        VarSet(VAR_HAUNT_CHARACTER, characterId);
        NotableHaunt_BufferSwapReveal();
        EXPECT_NE(gStringVar3[0], EOS);
        EXPECT(FitsMessageBoxes(gStringVar4));
    }
}

// A party of one GEODUDE, empty boxes, and no egg outstanding for anyone.
static void ResetEggs(void)
{
    u32 characterId, box, position;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
        NotableHaunts_SetEggsGiven(characterId, 0);
    ZeroPlayerPartyMons();
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (position = 0; position < IN_BOX_COUNT; position++)
            ZeroBoxMonAt(box, position);
    CreateMon(&gPlayerParty[0], SPECIES_GEODUDE, 10, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    FlagSet(FLAG_SYS_POKEMON_GET);
}

TEST("Egg sitting's YES gives the egg and claims the haunt, and that meeting never asks after it")
{
    ResetHaunts(20);
    ResetEggs();
    Place(0, NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_BROCK), HAUNT_TALK_PROPOSAL);
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT_EQ(NotableEgg_Give(), MON_GIVEN_TO_PARTY);
    VarSet(VAR_HAUNT_NUMBER, NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE);
    NotableHaunt_EggGiven();
    EXPECT(NotableHaunts_IsClaimed(NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE));
    EXPECT(NotableHaunts_IsFollowUp(NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE));
    // No reward and no friendship until the hatched follow-up.
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_BROCK), 0);
    EXPECT_EQ(NotableFriendship_GetScore(NOTABLE_TRAINER_BROCK), 0);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_BROCK), HAUNT_TALK_QUIRK);
    EndHaunts();
}

TEST("Egg sitting's follow-up takes the talk once per meeting, at any haunt, or as soon as the egg hatches")
{
    bool8 isEgg = FALSE;

    ResetHaunts(20);
    ResetEggs();
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT_EQ(NotableEgg_Give(), MON_GIVEN_TO_PARTY);
    // A later meeting at Route 1, whose Bring me is open: the follow-up comes first, ahead of the proposal.
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_TALK_FOLLOW_UP);
    gSpecialVar_0x8005 = NOTABLE_HAUNT_ROUTE_1;
    EXPECT_EQ(NotableHaunt_GetFollowUp(), HAUNT_FOLLOW_UP_EGG);
    NotableHaunt_SetFollowUpPlayed();
    // Played this meeting: the next talk returns to the haunt's own quest, which the follow-up left open.
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_TALK_PROPOSAL);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROUTE_1));
    // Hatched: the follow-up plays again at once, ahead of a claim.
    SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_ROUTE_1);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_TALK_FOLLOW_UP);
    EndHaunts();
}

TEST("Egg sitting's hatched follow-up pays the trainer with no claim, and settling it ends the follow-ups")
{
    bool8 isEgg = FALSE;

    ResetHaunts(20);
    ResetEggs();
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT_EQ(NotableEgg_Give(), MON_GIVEN_TO_PARTY);
    SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_TALK_FOLLOW_UP);
    // The reward with no haunt: the counter and +10, and Route 1's quest stays open.
    VarSet(VAR_HAUNT_CHARACTER, NOTABLE_TRAINER_BROCK);
    VarSet(VAR_HAUNT_NUMBER, 0);
    NotableHaunt_ClaimReward();
    EXPECT_EQ(NotableHaunts_GetRewardCounter(NOTABLE_TRAINER_BROCK), 1);
    EXPECT_EQ(NotableFriendship_GetScore(NOTABLE_TRAINER_BROCK), NOTABLE_FRIENDSHIP_QUEST_POINTS);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROUTE_1));
    NotableEgg_Settle();
    EXPECT(!NotableHaunts_IsEggOutstanding(NOTABLE_TRAINER_BROCK));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_TALK_PROPOSAL);
    EndHaunts();
}

TEST("Egg sitting's hatched follow-up waits while the reward can't be given now, and the haunt's own talk plays")
{
    bool8 isEgg = FALSE;
    u16 item;

    ResetHaunts(20);
    ResetEggs();
    gSpecialVar_0x8004 = NOTABLE_TRAINER_JANINE;
    EXPECT_EQ(NotableEgg_Give(), MON_GIVEN_TO_PARTY);
    SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_JANINE);
    // Her reward is an item, and its pocket is full: no follow-up, though it hasn't played this meeting, and Route
    // 1's own Bring me plays; once claimed, QUIRK.
    EXPECT_EQ(NotableHaunt_NextReward(NOTABLE_TRAINER_JANINE, 20, &item), HAUNT_REWARD_ITEM);
    FillPocketOf(item);
    EXPECT(!CanGiveNotableRewardNow(NOTABLE_TRAINER_JANINE));
    EXPECT_EQ(NotableHaunt_FollowUp(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_JANINE), HAUNT_FOLLOW_UP_NONE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_JANINE), HAUNT_TALK_PROPOSAL);
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_ROUTE_1);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_JANINE), HAUNT_TALK_QUIRK);
    EXPECT(NotableHaunts_IsEggOutstanding(NOTABLE_TRAINER_JANINE));
    // Room again: the hatched follow-up takes the next talk, ahead of the claim, even once played this meeting.
    ClearBag();
    NotableHaunts_SetFollowUp(NOTABLE_HAUNT_ROUTE_1, TRUE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_JANINE), HAUNT_TALK_FOLLOW_UP);
    EXPECT_EQ(NotableHaunt_FollowUp(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_JANINE), HAUNT_FOLLOW_UP_EGG);
    EndHaunts();
}

TEST("Courier's trail takes the sender's talk once, after an Egg sitting follow-up, and then the quest returns")
{
    ResetHaunts(20);
    ResetEggs();
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK);
    EXPECT(NotableHaunts_StartCourier(NOTABLE_TRAINER_BROCK, NOTABLE_TRAINER_MISTY));
    // The gift tells the trail; a recompute that moves either of them clears its bit.
    EXPECT_EQ(NotableHaunt_FollowUp(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_FOLLOW_UP_NONE);
    gSaveBlock3Ptr->notableHaunts.courier.trail = FALSE;
    // An outstanding egg goes first; the trail waits for the next talk.
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT_EQ(NotableEgg_Give(), MON_GIVEN_TO_PARTY);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_TALK_FOLLOW_UP);
    EXPECT_EQ(NotableHaunt_FollowUp(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_FOLLOW_UP_EGG);
    NotableHaunts_SetFollowUp(NOTABLE_HAUNT_ROUTE_1, TRUE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_TALK_FOLLOW_UP);
    EXPECT_EQ(NotableHaunt_FollowUp(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_FOLLOW_UP_TRAIL);
    // Telling it sets the trail bit, and the talk after is the haunt's own quest. The recipient has no trail: theirs is
    // the delivery.
    EXPECT(NotableCourier_BufferTrail());
    EXPECT(FitsMessageBoxes(gStringVar4));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_TALK_PROPOSAL);
    EXPECT_EQ(NotableHaunt_FollowUp(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_MISTY), HAUNT_FOLLOW_UP_DELIVERY);
    NotableHaunts_ClearCourier();
    EndHaunts();
}

TEST("Courier's delivery takes the recipient's talk first, only while their reward can be given now")
{
    u16 item;

    ResetHaunts(20);
    ResetEggs();
    ClearBag();
    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_MISTY);
    EXPECT(NotableHaunts_StartCourier(NOTABLE_TRAINER_BROCK, NOTABLE_TRAINER_MISTY));
    // Misty's egg is outstanding too: the delivery goes first.
    gSpecialVar_0x8004 = NOTABLE_TRAINER_MISTY;
    EXPECT_EQ(NotableEgg_Give(), MON_GIVEN_TO_PARTY);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_MISTY), HAUNT_TALK_FOLLOW_UP);
    EXPECT_EQ(NotableHaunt_FollowUp(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_MISTY), HAUNT_FOLLOW_UP_DELIVERY);
    // Her reward is an item, and its pocket is full: no delivery, and the parcel waits. The egg follow-up plays,
    // then the haunt's own quest.
    EXPECT_EQ(NotableHaunt_NextReward(NOTABLE_TRAINER_MISTY, 20, &item), HAUNT_REWARD_ITEM);
    FillPocketOf(item);
    EXPECT(!CanGiveNotableRewardNow(NOTABLE_TRAINER_MISTY));
    EXPECT_EQ(NotableHaunt_FollowUp(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_MISTY), HAUNT_FOLLOW_UP_EGG);
    NotableHaunts_SetFollowUp(NOTABLE_HAUNT_ROUTE_1, TRUE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_MISTY), HAUNT_TALK_PROPOSAL);
    EXPECT(NotableHaunts_IsCourierActive());
    // Room again: the next talk delivers.
    ClearBag();
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_MISTY), HAUNT_TALK_FOLLOW_UP);
    EXPECT_EQ(NotableHaunt_FollowUp(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_MISTY), HAUNT_FOLLOW_UP_DELIVERY);
    // The sender has nothing to deliver.
    EXPECT_NE(NotableHaunt_FollowUp(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_FOLLOW_UP_DELIVERY);
    NotableHaunts_ClearCourier();
    EndHaunts();
}

TEST("Egg sitting isn't offered in a Nuzlocke run: the haunt gives QUIRK")
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    ResetHaunts(20);
    ResetEggs();
    Place(0, NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_BROCK);
    FlagSet(FLAG_START_NUZLOCKE);
    FlagClear(FLAG_END_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = TRUE;
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_BROCK), HAUNT_TALK_QUIRK);
    FlagClear(FLAG_START_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = FALSE;
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_BROCK), HAUNT_TALK_PROPOSAL);
    EndHaunts();
}

TEST("Egg sitting's lines fit the message box")
{
    u32 line;

    // The widest name the player can have.
    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("WWWWWWW"));
    for (line = 0; line < HAUNT_EGG_LINE_COUNT; line++)
    {
        gSpecialVar_0x8006 = line;
        NotableHaunt_BufferEggLine();
        EXPECT_NE(gStringVar4[0], EOS);
        EXPECT(FitsMessageBoxes(gStringVar4));
    }
}

#endif // IS_WAYFARER
