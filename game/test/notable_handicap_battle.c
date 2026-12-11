#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "main.h"
#include "notable_ai.h"
#include "notable_handicap_battle.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "notable_swap_battle.h"
#include "notable_trainers.h"
#include "overworld.h"
#include "pokemon.h"
#include "trainer_party_scaling.h"
#include "trainer_rating.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/battle_ai.h"
#include "constants/notable_trainers.h"
#include "constants/species.h"

// Handicap battle engine (the Notable haunts roadmap spec: Handicap, and Engine notes "Handicap engine").

#if IS_WAYFARER

extern MainCallback Test_EndTrainerBattleCallback(void);
extern u8 Test_CreateNotablePrebuiltEnemyParty(u16 trainerNum);
extern bool32 Test_IsMirrorChallengeBattle(void);

static void ResetHandicap(u32 rating)
{
    NotableInteractions_ClearSpar();
    NotableHandicap_ClearTotemBoost();
    NotableHaunts_Reset();
    SetTrainerRating(rating);
    ResetTrainerScalingSnapshot();
    gIsDebugBattle = FALSE;
    gBattleOutcome = 0;
    gSaveBlock3Ptr->challengeSettings.tx_Random_Trainer = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Random_Moves = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_TrainerScalingIVs = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_TrainerScalingEVs = FALSE;
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_PIKACHU, 20, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_MACHAMP, 40, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gPlayerParty[0]);
    CalculateMonStats(&gPlayerParty[1]);
    CalculatePlayerPartyCount();
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
}

static bool32 PartyAtFullHp(void)
{
    u32 i;

    for (i = 0; i < gPlayerPartyCount; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_HP) != GetMonData(&gPlayerParty[i], MON_DATA_MAX_HP))
            return FALSE;
    }
    return TRUE;
}

static void FaintParty(void)
{
    u16 zero = 0;
    u32 i;

    for (i = 0; i < gPlayerPartyCount; i++)
        SetMonData(&gPlayerParty[i], MON_DATA_HP, &zero);
}

TEST("Handicap battle builds the trainer's lone ace from their whole team, never their second ace")
{
    struct NotableTrainerSnapshot snapshot;
    u16 trainerId;
    u32 move;

    // At the top rating Misty is a Double Ace trainer: her slot 1 and slot 3 are both aces.
    ResetHandicap(TRAINER_RATING_MAX);
    gSpecialVar_0x8004 = NOTABLE_TRAINER_MISTY;
    EXPECT(ResolveNotableTrainerSnapshot(GetNotableTrainerById(NOTABLE_TRAINER_MISTY), GetTrainerRating(), FALSE, &snapshot));
    EXPECT_GE(snapshot.aceCount, 2);

    EXPECT(NotableHandicap_SetUp());
    trainerId = TRAINER_BATTLE_PARAM.opponentA;
    AllocateBattleResources();
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    EXPECT_EQ(Test_CreateNotablePrebuiltEnemyParty(trainerId), 1);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), snapshot.members[0].species);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_HELD_ITEM), snapshot.members[0].heldItem);
    for (move = 0; move < MAX_MON_MOVES; move++)
        EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_MOVE1 + move), snapshot.members[0].moves[move]);
    for (move = 1; move < PARTY_SIZE; move++)
        EXPECT_EQ(GetMonData(&gEnemyParty[move], MON_DATA_SPECIES), SPECIES_NONE);
    FreeBattleResources();
    ResetTrainerScalingSnapshot();
    NotableHandicap_End();
}

TEST("Handicap battle's AI is the trainer's at its best: every tier, one ace, Omniscient")
{
    struct NotableTrainerSnapshot snapshot;
    u64 flags = 0, own;
    u16 trainerId;

    // Brock at rating 0 has no skill tier of his own.
    ResetHandicap(0);
    EXPECT(ResolveNotableTrainerSnapshot(GetNotableTrainerById(NOTABLE_TRAINER_BROCK), 0, FALSE, &snapshot));
    own = ResolveNotableTrainerAi(&snapshot, FALSE, FALSE);
    EXPECT(!(own & AI_FLAG_PREDICT_MOVE));
    EXPECT(!(own & AI_FLAG_OMNISCIENT));

    EXPECT(NotableHandicap_SetUp());
    trainerId = TRAINER_BATTLE_PARAM.opponentA;
    AllocateBattleResources();
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    EXPECT_EQ(Test_CreateNotablePrebuiltEnemyParty(trainerId), 1);
    EXPECT(GetNotableBattleAiFlags(trainerId, &flags));
    EXPECT_EQ(flags & own, own & ~AI_FLAG_DOUBLE_ACE_POKEMON);
    EXPECT(flags & AI_FLAG_BASIC_TRAINER);
    EXPECT(flags & AI_FLAG_SMART_MON_CHOICES);
    EXPECT(flags & AI_FLAG_ASSUME_STAB);
    EXPECT(flags & AI_FLAG_SMART_SWITCHING);
    EXPECT(flags & AI_FLAG_ASSUME_STATUS_MOVES);
    EXPECT(flags & AI_FLAG_WEIGH_ABILITY_PREDICTION);
    EXPECT(flags & AI_FLAG_PREDICT_SWITCH);
    EXPECT(flags & AI_FLAG_PREDICT_INCOMING_MON);
    EXPECT(flags & AI_FLAG_PREDICT_MOVE);
    EXPECT(flags & AI_FLAG_OMNISCIENT);
    EXPECT(flags & AI_FLAG_ACE_POKEMON);
    EXPECT(!(flags & AI_FLAG_DOUBLE_ACE_POKEMON));
    FreeBattleResources();
    ResetTrainerScalingSnapshot();
    NotableHandicap_End();

    // A Double Ace trainer still fights with one ace.
    EXPECT(ResolveNotableTrainerSnapshot(GetNotableTrainerById(NOTABLE_TRAINER_MISTY), TRAINER_RATING_MAX, FALSE, &snapshot));
    EXPECT(ResolveNotableTrainerAi(&snapshot, FALSE, FALSE) & AI_FLAG_DOUBLE_ACE_POKEMON);
    flags = ResolveNotableHandicapAi(&snapshot, FALSE);
    EXPECT(flags & AI_FLAG_ACE_POKEMON);
    EXPECT(!(flags & AI_FLAG_DOUBLE_ACE_POKEMON));
}

TEST("Handicap battle queues the totem aura: +1 to five stats, accuracy and evasion untouched")
{
    struct QueuedStatBoost *boost = &gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT];
    u32 i;

    ResetHandicap(40);
    EXPECT_EQ(boost->stats, 0);
    EXPECT(NotableHandicap_SetUp());
    EXPECT_EQ(boost->stats, 0x80 | 0x1F);
    for (i = 0; i < 5; i++)
        EXPECT_EQ(boost->statChanges[i], 1);
    EXPECT_EQ(boost->statChanges[5], 0);
    EXPECT_EQ(boost->statChanges[6], 0);
    EXPECT_EQ(gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].stats, 0);
    NotableHandicap_End();
    EXPECT_EQ(boost->stats, 0);
}

TEST("Handicap battle keeps experience, pays no money, and doesn't white out; a loss heals the party")
{
    u16 trainerId;

    ResetHandicap(40);
    EXPECT(NotableHandicap_SetUp());
    trainerId = TRAINER_BATTLE_PARAM.opponentA;
    EXPECT(FlagGet(FLAG_NO_WHITEOUT));
    EXPECT(!FlagGet(FLAG_DISABLE_EXP_GAIN));
    // The spar route: no prize money (BS_JumpIfNotableSpar), no beaten flag or win.
    EXPECT(NotableInteractions_IsSparBattle());
    EXPECT(!NotableSwap_IsSwapBattle());
    FaintParty();
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    gBattleOutcome = B_OUTCOME_LOST;
    EXPECT(Test_EndTrainerBattleCallback() == CB2_ReturnToFieldContinueScriptPlayMapMusic);
    EXPECT(!NotableHandicap_End());
    EXPECT(PartyAtFullHp());
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_MACHAMP);
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    EXPECT(!NotableInteractions_IsSparBattle());

    ResetHandicap(40);
    ClearTrainerFlag(trainerId);
    EXPECT(NotableHandicap_SetUp());
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    gBattleOutcome = B_OUTCOME_WON;
    Test_EndTrainerBattleCallback();
    EXPECT(!HasTrainerBeenFought(trainerId));
    EXPECT(NotableHandicap_End());
}

TEST("Handicap battle spends the one attempt, won or lost, and is refused after it")
{
    // A loss spends it, and isn't a beat.
    ResetHandicap(40);
    EXPECT(NotableHandicap_SetUp());
    FaintParty();
    gBattleOutcome = B_OUTCOME_LOST;
    EXPECT(!NotableHandicap_End());
    EXPECT(NotableHaunts_HandicapAttempted(NOTABLE_TRAINER_BROCK));
    EXPECT(!NotableHaunts_HandicapBeaten(NOTABLE_TRAINER_BROCK));
    EXPECT(!NotableHandicap_SetUp());
    EXPECT(!NotableInteractions_IsSparBattle());
    EXPECT_EQ(gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].stats, 0);

    // A win spends it and is a beat.
    ResetHandicap(40);
    EXPECT(NotableHandicap_SetUp());
    gBattleOutcome = B_OUTCOME_WON;
    EXPECT(NotableHandicap_End());
    EXPECT(NotableHaunts_HandicapAttempted(NOTABLE_TRAINER_BROCK));
    EXPECT(NotableHaunts_HandicapBeaten(NOTABLE_TRAINER_BROCK));
    EXPECT(!NotableHandicap_SetUp());

    // A battle that never ran spends nothing.
    ResetHandicap(40);
    EXPECT(NotableHandicap_SetUp());
    EXPECT(!NotableHandicap_End());
    EXPECT(!NotableHaunts_HandicapAttempted(NOTABLE_TRAINER_BROCK));
}

TEST("Handicap battle refuses an unknown trainer or a second set-up, with nothing changed")
{
    ResetHandicap(40);
    gSpecialVar_0x8004 = 0;
    EXPECT(!NotableHandicap_SetUp());
    EXPECT(!NotableInteractions_IsSparBattle());
    EXPECT_EQ(gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].stats, 0);
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));

    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT(NotableHandicap_SetUp());
    EXPECT(!NotableHandicap_SetUp());
    EXPECT(!NotableSwap_SetUp());
    EXPECT(NotableHandicap_IsHandicapBattle());
    NotableHandicap_End();
}

TEST("Handicap battle aborted before it starts drops the aura and spends nothing")
{
    ResetHandicap(40);
    EXPECT(NotableHandicap_SetUp());
    NotableSwap_OnBattleAborted();
    EXPECT(!NotableInteractions_IsSparBattle());
    EXPECT_EQ(gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].stats, 0);
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    EXPECT(!NotableHaunts_HandicapAttempted(NOTABLE_TRAINER_BROCK));
}

TEST("Handicap battle sits out the Mirror challenge")
{
    bool8 mirror = gSaveBlock3Ptr->challengeSettings.tx_Challenges_Mirror;

    ResetHandicap(40);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Mirror = TRUE;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    EXPECT(Test_IsMirrorChallengeBattle());
    EXPECT(NotableHandicap_SetUp());
    EXPECT(!Test_IsMirrorChallengeBattle());
    NotableHandicap_End();
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Mirror = mirror;
}

TEST("Handicap battle gate: the trainer's TR at least the player's plus the margin")
{
    u32 characterId, rating, open = 0, closed = 0;
    static const u8 ratings[] = {0, 40, 80};

    for (rating = 0; rating < ARRAY_COUNT(ratings); rating++)
    {
        SetTrainerRating(ratings[rating]);
        for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
        {
            const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
            bool32 expected;

            if (trainer == NULL)
            {
                EXPECT(!NotableHandicap_IsGateOpen(characterId));
                continue;
            }
            expected = GetNotableTrainerRating(trainer, ratings[rating]) >= ratings[rating] + HANDICAP_MARGIN;
            EXPECT_EQ(NotableHandicap_IsGateOpen(characterId), expected);
            if (expected)
                open++;
            else
                closed++;
        }
    }
    EXPECT_GT(open, 0);
    EXPECT_GT(closed, 0);
    EXPECT(!NotableHandicap_IsGateOpen(0));
}

#endif // IS_WAYFARER
