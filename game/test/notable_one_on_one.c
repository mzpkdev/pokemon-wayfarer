#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "event_data.h"
#include "load_save.h"
#include "notable_interactions.h"
#include "notable_one_on_one.h"
#include "notable_trainers.h"
#include "nuzlocke.h"
#include "party_menu.h"
#include "pokemon.h"
#include "trainer_party_scaling.h"
#include "trainer_rating.h"
#include "test/battle.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/notable_trainers.h"
#include "constants/species.h"

// One on one (the Notable haunts roadmap spec: One on one).

#if IS_WAYFARER

extern u8 Test_CreateNotablePrebuiltEnemyParty(u16 trainerNum);
extern bool32 Test_IsMirrorChallengeBattle(void);
extern bool32 Test_RestorePartyAndCheckEvolution(void);

static void ResetOneOnOne(u32 rating, u8 pick)
{
    u16 hp = 30;

    NotableInteractions_ClearSpar();
    SetTrainerRating(rating);
    ResetTrainerScalingSnapshot();
    gIsDebugBattle = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Random_Trainer = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_TrainerScalingIVs = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_TrainerScalingEVs = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Mirror = FALSE;
    // Earlier tests in the same run may leave an enemy party: start from none.
    ZeroEnemyPartyMons();
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_PIKACHU, 20, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_MACHAMP, 40, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[2], SPECIES_ODDISH, 12, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gPlayerParty[0]);
    CalculateMonStats(&gPlayerParty[1]);
    CalculateMonStats(&gPlayerParty[2]);
    SetMonData(&gPlayerParty[1], MON_DATA_HP, &hp);
    CalculatePlayerPartyCount();
    memset(gSelectedOrderFromParty, 0, sizeof(gSelectedOrderFromParty));
    gSelectedOrderFromParty[0] = pick;
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
}

TEST("One on one fights Brock's lead ace alone with the one pick, with experience and no whiteout")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    u16 trainerId = GetNotableTrainerEncounterForCharacter(NOTABLE_TRAINER_BROCK);
    struct NotableTrainerSnapshot snapshot;

    ResetOneOnOne(40, 2);
    EXPECT(ResolveNotableTrainerSnapshot(brock, GetTrainerRating(), FALSE, &snapshot));
    EXPECT(NotableOneOnOne_SetUp());
    EXPECT(NotableOneOnOne_IsBattle());
    EXPECT(NotableOneOnOne_IsPartyReduced());
    EXPECT_EQ(TRAINER_BATTLE_PARAM.opponentA, trainerId);
    EXPECT(FlagGet(FLAG_NO_WHITEOUT));
    // Unlike a spar, a One on one gives experience.
    EXPECT(!FlagGet(FLAG_DISABLE_EXP_GAIN));
    // The pick alone, as it was.
    EXPECT_EQ(gPlayerPartyCount, 1);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_MACHAMP);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HP), 30);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_NONE);
    // The lead ace: roster slot 1, as the snapshot resolves it now, alone; the battle keeps it.
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), snapshot.members[0].species);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_LEVEL), snapshot.members[0].lvl);
    EXPECT_EQ(GetMonData(&gEnemyParty[1], MON_DATA_SPECIES), SPECIES_NONE);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    EXPECT_EQ(Test_CreateNotablePrebuiltEnemyParty(trainerId), 1);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), snapshot.members[0].species);
    // The Mirror challenge sits it out, so the parked party is never overwritten.
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Mirror = TRUE;
    EXPECT(!Test_IsMirrorChallengeBattle());
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Mirror = FALSE;
    // The party is parked whole.
    EXPECT_EQ(gSaveBlock1Ptr->playerPartyCount, 3);
    gBattleOutcome = B_OUTCOME_WON;
    EXPECT(NotableOneOnOne_End());
}

static void CheckRestore(u32 outcome)
{
    u16 hp = 7, zero = 0;
    u32 exp;

    ResetOneOnOne(40, 2);
    EXPECT(NotableOneOnOne_SetUp());
    // What the battle does to the pick stays with it: damage (or fainting) and experience.
    exp = GetMonData(&gPlayerParty[0], MON_DATA_EXP) + 500;
    SetMonData(&gPlayerParty[0], MON_DATA_EXP, &exp);
    SetMonData(&gPlayerParty[0], MON_DATA_HP, outcome == B_OUTCOME_WON ? &hp : &zero);
    gBattleOutcome = outcome;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    // The battle's end puts the party back around the pick; the evolution check runs for the player's own POKéMON.
    EXPECT_EQ(Test_RestorePartyAndCheckEvolution(), outcome == B_OUTCOME_WON || B_EVOLUTION_AFTER_WHITEOUT >= GEN_6);
    EXPECT(!NotableOneOnOne_IsPartyReduced());
    EXPECT(NotableOneOnOne_IsBattle());
    EXPECT_EQ(NotableOneOnOne_End(), outcome == B_OUTCOME_WON);

    EXPECT(!NotableOneOnOne_IsBattle());
    EXPECT(!NotableInteractions_IsSparBattle());
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    EXPECT(!FlagGet(FLAG_DISABLE_EXP_GAIN));
    EXPECT_EQ(gPlayerPartyCount, 3);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_PIKACHU);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_MACHAMP);
    EXPECT_EQ(GetMonData(&gPlayerParty[2], MON_DATA_SPECIES), SPECIES_ODDISH);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_EXP), exp);
    // A win keeps the damage; a loss doesn't white out, and the fainted pick gets up with 1 HP.
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HP), outcome == B_OUTCOME_WON ? 7 : 1);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), SPECIES_NONE);
}

TEST("One on one puts the pick back in its slot as the battle left it, won or lost")
{
    CheckRestore(B_OUTCOME_WON);
    CheckRestore(B_OUTCOME_LOST);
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

TEST("One on one isn't offered in a Nuzlocke run, either mode, and its set-up refuses")
{
    u32 easy;

    for (easy = 0; easy < 2; easy++)
    {
        ResetOneOnOne(40, 2);
        SetNuzlocke(TRUE, easy);
        EXPECT(NotableInteractions_IsNuzlockeRun());
        EXPECT(!NotableOneOnOne_SetUp());
        EXPECT(!NotableInteractions_IsSparBattle());
        EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
        EXPECT_EQ(gPlayerPartyCount, 3);
        EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), SPECIES_NONE);
        SetNuzlocke(FALSE, FALSE);
    }
    // Control: outside a run it sets up.
    ResetOneOnOne(40, 2);
    EXPECT(NotableOneOnOne_SetUp());
    gBattleOutcome = B_OUTCOME_WON;
    NotableOneOnOne_End();
    EXPECT_EQ(gPlayerPartyCount, 3);
}

TEST("One on one refuses no pick, two picks, a fainted pick or a second set-up, with nothing changed")
{
    u16 zero = 0;

    ResetOneOnOne(40, 0);
    EXPECT(!NotableOneOnOne_SetUp());
    ResetOneOnOne(40, 2);
    gSelectedOrderFromParty[1] = 1;
    EXPECT(!NotableOneOnOne_SetUp());
    ResetOneOnOne(40, 4);
    EXPECT(!NotableOneOnOne_SetUp());
    ResetOneOnOne(40, 2);
    SetMonData(&gPlayerParty[1], MON_DATA_HP, &zero);
    EXPECT(!NotableOneOnOne_SetUp());
    EXPECT(!NotableInteractions_IsSparBattle());
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    EXPECT_EQ(gPlayerPartyCount, 3);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), SPECIES_NONE);
    ResetOneOnOne(40, 2);
    EXPECT(NotableOneOnOne_SetUp());
    EXPECT(!NotableOneOnOne_SetUp());
    gBattleOutcome = 0;
    NotableOneOnOne_End();
    EXPECT_EQ(gPlayerPartyCount, 3);
}

TEST("One on one End puts the party back when the battle never ran")
{
    ResetOneOnOne(40, 3);
    EXPECT(NotableOneOnOne_SetUp());
    NotableOneOnOne_OnBattleAborted();
    EXPECT_EQ(gPlayerPartyCount, 3);
    EXPECT_EQ(GetMonData(&gPlayerParty[2], MON_DATA_SPECIES), SPECIES_ODDISH);
    gBattleOutcome = 0;
    EXPECT(!NotableOneOnOne_End());
    EXPECT(!NotableInteractions_IsSparBattle());
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
}

#endif // IS_WAYFARER
