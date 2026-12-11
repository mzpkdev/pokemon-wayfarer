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
#include "nuzlocke.h"
#include "overworld.h"
#include "pokemon.h"
#include "trainer_party_scaling.h"
#include "trainer_rating.h"
#include "test/battle.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/battle_ai.h"
#include "constants/flags.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/species.h"

// Handicap battle engine (the Notable haunts roadmap spec: Handicap, and Engine notes "Handicap engine").

#if IS_WAYFARER

extern MainCallback Test_EndTrainerBattleCallback(void);
extern u8 Test_CreateNotablePrebuiltEnemyParty(u16 trainerNum);
extern bool32 Test_IsMirrorChallengeBattle(void);
extern u32 Test_GetNotableBattleTrainerRating(void);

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
    gSpecialVar_0x8006 = NOTABLE_HAUNT_FIGHTING_DOJO;
}

// Starts or ends a Nuzlocke run: the normal mode, or easy mode.
static void SetNuzlocke(bool32 on, bool32 easy)
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    if (on)
    {
        FlagSet(FLAG_SYS_POKEMON_GET);
        FlagSet(FLAG_START_NUZLOCKE);
        FlagClear(FLAG_END_NUZLOCKE);
    }
    else
    {
        FlagClear(FLAG_START_NUZLOCKE);
    }
    cs->tx_Challenges_Nuzlocke = on && !easy;
    cs->tx_Nuzlocke_EasyMode = on && easy;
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

TEST("Handicap battle won with the party fainted by recoil leaves each fainted POKéMON at 1 HP, and keeps the rest")
{
    u16 zero = 0, hp;

    ResetHandicap(40);
    EXPECT(NotableHandicap_SetUp());
    // The last able POKéMON fainted to recoil or a Life Orb as the ace went down: the battle is still won.
    FaintParty();
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    gBattleOutcome = B_OUTCOME_WON;
    Test_EndTrainerBattleCallback();
    EXPECT(NotableHandicap_End());
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HP), 1);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HP), 1);

    // A POKéMON still standing after a win keeps its damage; there is no heal.
    ResetHandicap(40);
    EXPECT(NotableHandicap_SetUp());
    hp = 7;
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);
    SetMonData(&gPlayerParty[1], MON_DATA_HP, &zero);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    gBattleOutcome = B_OUTCOME_WON;
    Test_EndTrainerBattleCallback();
    EXPECT(NotableHandicap_End());
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HP), 7);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HP), 1);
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
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_HANDICAP);
    NotableSwap_OnBattleAborted();
    EXPECT(!NotableInteractions_IsSparBattle());
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_NONE);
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

TEST("Handicap battle gate: the trainer's haunt TR, at least the player's plus the margin")
{
    u32 characterId, rating, open = 0, closed = 0;

    for (rating = 0; rating <= 200; rating += 20)
    {
        ResetHandicap(rating);
        for (characterId = 0; characterId <= NOTABLE_TRAINER_COUNT + 1; characterId++)
        {
            const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
            bool32 expected = trainer != NULL && NotableHaunts_GetTrainerRating(trainer) >= rating + HANDICAP_MARGIN;

            EXPECT_EQ(NotableHandicap_IsGateOpen(characterId), expected);
            if (expected)
                open++;
            else
                closed++;
        }
        // Brock's battle resolves the TR his gate read.
        EXPECT(NotableHandicap_SetUp());
        AllocateBattleResources();
        gBattleTypeFlags = BATTLE_TYPE_TRAINER;
        EXPECT_EQ(Test_CreateNotablePrebuiltEnemyParty(TRAINER_BATTLE_PARAM.opponentA), 1);
        EXPECT_EQ(Test_GetNotableBattleTrainerRating(), NotableHaunts_GetTrainerRating(GetNotableTrainerById(NOTABLE_TRAINER_BROCK)));
        FreeBattleResources();
        ResetTrainerScalingSnapshot();
        NotableHandicap_End();
    }
    EXPECT_GT(open, 0);
    EXPECT_GT(closed, 0);
}

// Placement's Handicap band (notable_haunts_placement.c): the haunt TR from the margin to this far above.
#define HANDICAP_BAND 70

// The ace's member level at a trainer TR: the team level plus roster slot 1's offset, 1 to 100.
static u32 AceLevel(const struct NotableTrainer *trainer, u32 trainerTR)
{
    s32 level = (s32)GetNotableTrainerTeamLevel(trainerTR) + trainer->levelOffsets[0];

    return level < 1 ? 1 : (level > MAX_LEVEL ? MAX_LEVEL : level);
}

TEST("Handicap battle with a league-scaled trainer at a haunt: the gate opens in the placement band, and the ace matches")
{
    static const u8 sLeagueScaled[] = {NOTABLE_TRAINER_BRUNO, NOTABLE_TRAINER_LANCE};
    u32 i, rating;

    for (i = 0; i < ARRAY_COUNT(sLeagueScaled); i++)
    {
        u8 characterId = sLeagueScaled[i];
        const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
        u16 trainerId = GetNotableTrainerEncounterForCharacter(characterId);
        u32 tr = 0, inBand = 0;

        // Outside a circuit room, as at any haunt.
        EXPECT_EQ(GetTrainerScalingPolicy(trainerId), TRAINER_SCALING_LEAGUE);
        for (rating = 0; rating <= 250; rating += 10)
        {
            ResetHandicap(rating);
            tr = NotableHaunts_GetTrainerRating(trainer);
            // The gate opens wherever placement's band would put the trainer at a Handicap haunt.
            if (tr >= rating + HANDICAP_MARGIN && tr <= rating + HANDICAP_BAND)
            {
                inBand++;
                EXPECT(NotableHandicap_IsGateOpen(characterId));
            }
            EXPECT_EQ(NotableHandicap_IsGateOpen(characterId), tr >= rating + HANDICAP_MARGIN);
            if (!NotableHandicap_IsGateOpen(characterId))
                continue;
            // The battle fields the ace of the TR the gate compared against: the haunt TR, not a circuit rating.
            gSpecialVar_0x8004 = characterId;
            EXPECT(NotableHandicap_SetUp());
            AllocateBattleResources();
            gBattleTypeFlags = BATTLE_TYPE_TRAINER;
            EXPECT_EQ(Test_CreateNotablePrebuiltEnemyParty(TRAINER_BATTLE_PARAM.opponentA), 1);
            EXPECT_EQ(Test_GetNotableBattleTrainerRating(), tr);
            EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_LEVEL), AceLevel(trainer, tr));
            FreeBattleResources();
            ResetTrainerScalingSnapshot();
            NotableHandicap_End();
        }
        EXPECT_GT(inBand, 0);
    }
}

#undef HANDICAP_BAND

TEST("Handicap battle isn't offered in a Nuzlocke run, either mode, and says why")
{
    u32 easy;

    for (easy = 0; easy < 2; easy++)
    {
        ResetHandicap(40);
        SetNuzlocke(TRUE, easy);
        EXPECT(NotableInteractions_IsNuzlockeRun());
        EXPECT(!NotableHandicap_SetUp());
        EXPECT_EQ(NotableHandicap_BufferRefusal(), HANDICAP_REFUSAL_NUZLOCKE);
        EXPECT(!NotableInteractions_IsSparBattle());
        EXPECT_EQ(gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].stats, 0);
        EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_NONE);
        SetNuzlocke(FALSE, FALSE);
    }
    // Control: outside a run it sets up.
    ResetHandicap(40);
    EXPECT_EQ(NotableHandicap_BufferRefusal(), HANDICAP_REFUSAL_NONE);
    EXPECT(NotableHandicap_SetUp());
    NotableHandicap_End();
}

TEST("Handicap battle refuses a double-battle trainer, no haunt and a busy quest, and says why")
{
    ResetHandicap(40);
    gSpecialVar_0x8004 = NOTABLE_TRAINER_TATE_LIZA;
    EXPECT(GetNotableTrainerById(NOTABLE_TRAINER_TATE_LIZA)->isDoubleBattle);
    EXPECT(!NotableHandicap_SetUp());
    EXPECT_EQ(NotableHandicap_BufferRefusal(), HANDICAP_REFUSAL_DOUBLE_BATTLE);
    EXPECT(!NotableInteractions_IsSparBattle());
    EXPECT_EQ(gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].stats, 0);

    ResetHandicap(40);
    gSpecialVar_0x8006 = 0;
    EXPECT(!NotableHandicap_SetUp());
    EXPECT_EQ(NotableHandicap_BufferRefusal(), HANDICAP_REFUSAL_NO_HAUNT);

    ResetHandicap(40);
    NotableHaunts_SetQuestInProgress(NOTABLE_HAUNT_DIGLETTS_CAVE, HAUNT_IN_PROGRESS_WALK);
    EXPECT(!NotableHandicap_SetUp());
    EXPECT_EQ(NotableHandicap_BufferRefusal(), HANDICAP_REFUSAL_BUSY);
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_WALK);

    ResetHandicap(40);
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(NotableHandicap_BufferRefusal(), HANDICAP_REFUSAL_UNKNOWN_TRAINER);
}

TEST("Handicap battle is the quest in progress from set-up to end, and a load mid-battle undoes it")
{
    ResetHandicap(40);
    EXPECT(NotableHandicap_SetUp());
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_HANDICAP);
    EXPECT_EQ((u32)gSaveBlock3Ptr->notableHaunts.questInProgress.haunt, NOTABLE_HAUNT_FIGHTING_DOJO);
    gBattleOutcome = B_OUTCOME_WON;
    NotableHandicap_End();
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_NONE);

    // A save written after the set-up holds the mark and the whiteout flag; loading it runs load validation.
    ResetHandicap(40);
    EXPECT(NotableHandicap_SetUp());
    EXPECT(FlagGet(FLAG_NO_WHITEOUT));
    EXPECT(NotableHaunts_IsValid());
    NotableInteractions_ClearSpar(); // a reload starts with no spar: its kind isn't saved
    FlagSet(FLAG_NO_WHITEOUT);       // but the flag is
    EXPECT(NotableHaunts_OnLoad());
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    EXPECT(!FlagGet(FLAG_DISABLE_EXP_GAIN));
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_NONE);
    EXPECT(!NotableHaunts_HandicapAttempted(NOTABLE_TRAINER_BROCK));
    NotableHandicap_ClearTotemBoost();
    // The attempt is still there to take.
    EXPECT(NotableHandicap_SetUp());
    NotableHandicap_End();
}

SINGLE_BATTLE_TEST("Handicap battle's totem aura raises the ace's five stats by one before the first turn")
{
    GIVEN {
        // What NotableHandicap_SetUp queues for the opponent's battler.
        NotableHandicap_QueueTotemBoost();
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_ONIX);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("The opposing ONIX's aura flared to life!");
        MESSAGE("The opposing ONIX's ATTACK rose!");
        MESSAGE("The opposing ONIX's DEFENSE rose!");
        MESSAGE("The opposing ONIX's SPEED rose!");
        MESSAGE("The opposing ONIX's SP. ATK rose!");
        MESSAGE("The opposing ONIX's SP. DEF rose!");
        MESSAGE("WOBBUFFET used CELEBRATE!");
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_ACC], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->statStages[STAT_EVASION], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

#endif // IS_WAYFARER
