#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_gimmick.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "data.h"
#include "event_data.h"
#include "league_event_battle.h"
#include "load_save.h"
#include "constants/opponents.h"
#include "main.h"
#include "malloc.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "nuzlocke.h"
#include "notable_swap_battle.h"
#include "notable_trainers.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "trainer_party_scaling.h"
#include "trainer_rating.h"
#include "test/battle.h"
#include "constants/battle.h"
#include "constants/characters.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/species.h"

// Swap battle engine (the Notable haunts roadmap spec: Swap battle, and Engine notes "Swap battle engine").

#if IS_WAYFARER

extern MainCallback Test_EndTrainerBattleCallback(void);
extern u8 Test_CreateNotablePrebuiltEnemyParty(u16 trainerNum);
extern bool32 Test_IsMirrorChallengeBattle(void);
extern bool32 Test_RestorePartyAndCheckEvolution(void);
extern bool32 Test_ShouldSpreadPokerusAfterBattle(void);

static void GiveSwapParty(void)
{
    u16 hp = 5;
    u32 status = STATUS1_POISON;
    u16 item = ITEM_ORAN_BERRY;

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_PIKACHU, 20, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_MACHAMP, 40, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gPlayerParty[0]);
    CalculateMonStats(&gPlayerParty[1]);
    // The pick is hurt, poisoned and holds a berry: the copy is healed, the real one stays as it is.
    SetMonData(&gPlayerParty[1], MON_DATA_HP, &hp);
    SetMonData(&gPlayerParty[1], MON_DATA_STATUS, &status);
    SetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM, &item);
    CalculatePlayerPartyCount();
}

static void ResetSwap(u32 rating)
{
    NotableInteractions_ClearSpar();
    NotableHaunts_Reset();
    SetTrainerRating(rating);
    ResetTrainerScalingSnapshot();
    gIsDebugBattle = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Random_Trainer = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Random_Moves = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_TrainerScalingIVs = FALSE;
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_TrainerScalingEVs = FALSE;
    GiveSwapParty();
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    gSpecialVar_0x8005 = 1;
    gSpecialVar_0x8006 = NOTABLE_HAUNT_FIGHTING_DOJO;
}

TEST("Swap battle builds the trainer's ace as theirs, copies the pick healed, and parks the party")
{
    struct NotableTrainerSnapshot snapshot;
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    u16 trainerId = GetNotableTrainerEncounterForCharacter(NOTABLE_TRAINER_BROCK);
    u8 otName[PLAYER_NAME_LENGTH + 1];
    u8 brockName[PLAYER_NAME_LENGTH + 1];

    ResetSwap(40);
    EXPECT(ResolveNotableTrainerSnapshot(brock, GetTrainerRating(), FALSE, &snapshot));
    EXPECT(NotableSwap_SetUp());
    EXPECT(NotableSwap_IsSwapBattle());
    EXPECT(NotableSwap_IsPartySwapped());
    EXPECT(NotableInteractions_IsSparBattle());
    EXPECT_EQ(TRAINER_BATTLE_PARAM.opponentA, trainerId);
    EXPECT(FlagGet(FLAG_NO_WHITEOUT));
    EXPECT(FlagGet(FLAG_DISABLE_EXP_GAIN));

    // The player's side: the ace alone, roster slot 1 at Brock's rating today.
    EXPECT_EQ(gPlayerPartyCount, 1);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), snapshot.members[0].species);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_LEVEL), snapshot.members[0].lvl);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_NONE);
    // Brock's OT and his fixed ID, so the obedience rule reads the ace as someone else's.
    GetMonData(&gPlayerParty[0], MON_DATA_OT_NAME, otName);
    StringCopyN(brockName, GetTrainerNameFromId(trainerId), PLAYER_NAME_LENGTH);
    brockName[PLAYER_NAME_LENGTH] = EOS;
    EXPECT_EQ(StringCompare(otName, brockName), 0);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_OT_ID), NotableSwap_AceOtId(NOTABLE_TRAINER_BROCK));
    EXPECT(IsOtherTrainer(GetMonData(&gPlayerParty[0], MON_DATA_OT_ID), otName));

    // The trainer's side: the pick's copy, healed, still holding its berry.
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), SPECIES_MACHAMP);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_HP), GetMonData(&gEnemyParty[0], MON_DATA_MAX_HP));
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_STATUS), STATUS1_NONE);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_HELD_ITEM), ITEM_ORAN_BERRY);
    EXPECT_EQ(GetMonData(&gEnemyParty[1], MON_DATA_SPECIES), SPECIES_NONE);

    // Parked whole in the save block.
    EXPECT_EQ(gSaveBlock1Ptr->playerPartyCount, 2);
    EXPECT_EQ(GetMonData(&gSaveBlock1Ptr->playerParty[1], MON_DATA_HP), 5);
    NotableSwap_End();
}

static void CheckRestore(u32 outcome)
{
    u16 zero = 0;
    u16 noItem = ITEM_NONE;

    ResetSwap(40);
    EXPECT(NotableSwap_SetUp());
    // What the battle does to the ace (fainting, eating a berry) leaves with it.
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &zero);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &noItem);
    SetMonData(&gEnemyParty[0], MON_DATA_HELD_ITEM, &noItem);
    gBattleOutcome = outcome;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    // The battle's end (FreeResetData_ReturnToOvOrDoEvolutions) puts the party back and skips the evolution check,
    // then returning to the field rolls no Pokérus; End doesn't put the party back twice.
    EXPECT(!Test_RestorePartyAndCheckEvolution());
    EXPECT(!NotableSwap_IsPartySwapped());
    EXPECT(NotableSwap_IsSwapBattle());
    EXPECT(!Test_ShouldSpreadPokerusAfterBattle());
    EXPECT_EQ(NotableSwap_End(), outcome == B_OUTCOME_WON);

    EXPECT(!NotableSwap_IsSwapBattle());
    EXPECT(!NotableInteractions_IsSparBattle());
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    EXPECT(!FlagGet(FLAG_DISABLE_EXP_GAIN));
    EXPECT_EQ(gPlayerPartyCount, 2);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_PIKACHU);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_MACHAMP);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HP), 5);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_STATUS), STATUS1_POISON);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM), ITEM_ORAN_BERRY);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), SPECIES_NONE);
    // Any other battle that ends this way runs the evolution check and the Pokérus roll.
    EXPECT_EQ(Test_RestorePartyAndCheckEvolution(), outcome == B_OUTCOME_WON || B_EVOLUTION_AFTER_WHITEOUT >= GEN_6);
    EXPECT(Test_ShouldSpreadPokerusAfterBattle());
}

TEST("Swap battle restores the parked party untouched, won or lost, and clears its flags")
{
    CheckRestore(B_OUTCOME_WON);
    CheckRestore(B_OUTCOME_LOST);
}

TEST("Swap battle End restores the party when the battle never ran")
{
    ResetSwap(40);
    EXPECT(NotableSwap_SetUp());
    gBattleOutcome = 0;
    EXPECT(!NotableSwap_End());
    EXPECT_EQ(gPlayerPartyCount, 2);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_MACHAMP);
    EXPECT(!FlagGet(FLAG_DISABLE_EXP_GAIN));
}

TEST("Swap battle refuses a bad pick or a second set-up, with nothing changed")
{
    u16 zero = 0;

    // A fainted pick.
    ResetSwap(40);
    SetMonData(&gPlayerParty[1], MON_DATA_HP, &zero);
    EXPECT(!NotableSwap_SetUp());
    EXPECT(!NotableInteractions_IsSparBattle());
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_MACHAMP);
    // An empty slot.
    ResetSwap(40);
    gSpecialVar_0x8005 = 2;
    EXPECT(!NotableSwap_SetUp());
    gSpecialVar_0x8005 = PARTY_SIZE;
    EXPECT(!NotableSwap_SetUp());
    EXPECT_EQ(gPlayerPartyCount, 2);
    // A spar already running.
    ResetSwap(40);
    EXPECT(NotableSwap_SetUp());
    EXPECT(!NotableSwap_SetUp());
    NotableSwap_End();
    EXPECT_EQ(gPlayerPartyCount, 2);
    // No haunt to mark the quest at, or another haunt quest in progress.
    ResetSwap(40);
    gSpecialVar_0x8006 = 0;
    EXPECT(!NotableSwap_SetUp());
    EXPECT(!NotableInteractions_IsSparBattle());
    ResetSwap(40);
    NotableHaunts_SetQuestInProgress(NOTABLE_HAUNT_DIGLETTS_CAVE, HAUNT_IN_PROGRESS_WALK);
    EXPECT(!NotableSwap_SetUp());
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_WALK);
    EXPECT_EQ(gPlayerPartyCount, 2);
}

TEST("Swap battle is the quest in progress from set-up to end, and a load mid-swap undoes it")
{
    ResetSwap(40);
    EXPECT(NotableSwap_SetUp());
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_SWAP_BATTLE);
    EXPECT_EQ((u32)gSaveBlock3Ptr->notableHaunts.questInProgress.haunt, NOTABLE_HAUNT_FIGHTING_DOJO);
    NotableSwap_End();
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_NONE);

    // Aborted before the battle: the mark goes with the spar.
    ResetSwap(40);
    EXPECT(NotableSwap_SetUp());
    NotableSwap_OnBattleAborted();
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_NONE);

    // A save written after the set-up holds the mark and both flags; loading it runs load validation.
    ResetSwap(40);
    EXPECT(NotableSwap_SetUp());
    EXPECT(NotableHaunts_IsValid());
    NotableSwap_RestoreParty();
    NotableInteractions_ClearSpar(); // a reload starts with no spar: its kind isn't saved
    FlagSet(FLAG_DISABLE_EXP_GAIN);  // but the flags are
    FlagSet(FLAG_NO_WHITEOUT);
    EXPECT(NotableHaunts_OnLoad());
    EXPECT(!FlagGet(FLAG_DISABLE_EXP_GAIN));
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    EXPECT_EQ(NotableHaunts_GetQuestInProgress(), HAUNT_IN_PROGRESS_NONE);
}

TEST("Swap battle ace's OT ID is fixed per trainer and never the player's")
{
    u32 id = NotableSwap_AceOtId(NOTABLE_TRAINER_MISTY);
    u32 saved = READ_OTID_FROM_SAVE;

    EXPECT_NE(NotableSwap_AceOtId(NOTABLE_TRAINER_BROCK), id);
    EXPECT_EQ(NotableSwap_AceOtId(NOTABLE_TRAINER_MISTY), id);
    // A player whose ID happens to match gets the ID one bit off.
    gSaveBlock2Ptr->playerTrainerId[0] = id;
    gSaveBlock2Ptr->playerTrainerId[1] = id >> 8;
    gSaveBlock2Ptr->playerTrainerId[2] = id >> 16;
    gSaveBlock2Ptr->playerTrainerId[3] = id >> 24;
    EXPECT_EQ(NotableSwap_AceOtId(NOTABLE_TRAINER_MISTY), id ^ 1);
    gSaveBlock2Ptr->playerTrainerId[0] = saved;
    gSaveBlock2Ptr->playerTrainerId[1] = saved >> 8;
    gSaveBlock2Ptr->playerTrainerId[2] = saved >> 16;
    gSaveBlock2Ptr->playerTrainerId[3] = saved >> 24;
}

TEST("Swap battle keeps the ace whole and as shiny as it was across the OT change")
{
    struct Pokemon mon;
    bool32 shiny;
    u16 trainerId = GetNotableTrainerEncounterForCharacter(NOTABLE_TRAINER_BROCK);

    for (shiny = FALSE; shiny <= TRUE; shiny++)
    {
        CreateMon(&mon, SPECIES_ONIX, 20, 0x12345678, OTID_STRUCT_PRESET(0x9ABCDEF0));
        SetMonData(&mon, MON_DATA_IS_SHINY, &shiny);
        NotableSwap_SetAceOwner(&mon, trainerId, NOTABLE_TRAINER_BROCK);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_IS_SHINY), shiny);
        // The rest of the Pokémon survives the new OT ID (its data is encrypted with it).
        EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_ONIX);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), 20);
        EXPECT(!GetMonData(&mon, MON_DATA_SANITY_IS_BAD_EGG));
    }
}

TEST("Swap battle keeps the trainer's identity and AI, with the pick's copy as their whole party")
{
    u16 trainerId = GetNotableTrainerEncounterForCharacter(NOTABLE_TRAINER_BROCK);
    u64 flags = 0;

    ResetSwap(40);
    EXPECT(NotableSwap_SetUp());
    AllocateBattleResources();
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    EXPECT_EQ(Test_CreateNotablePrebuiltEnemyParty(trainerId), 1);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), SPECIES_MACHAMP);
    EXPECT_EQ(GetMonData(&gEnemyParty[1], MON_DATA_SPECIES), SPECIES_NONE);
    EXPECT(GetNotableBattleAiFlags(trainerId, &flags));
    EXPECT_NE(flags, 0);
    EXPECT_EQ((u32)gBattleStruct->opponentMonCanTera, 0);
    EXPECT_EQ((u32)gBattleStruct->opponentMonCanDynamax, 0);
    // No copy to fight with (as after a reset): the battle can't be prepared, and the abort that follows
    // (AbortUnpreparedNotableBattle, which discards the script before End) puts the party back and clears the spar.
    ZeroEnemyPartyMons();
    EXPECT_EQ(Test_CreateNotablePrebuiltEnemyParty(trainerId), 0);
    FreeBattleResources();
    ResetTrainerScalingSnapshot();
    NotableSwap_OnBattleAborted();
    EXPECT(!NotableInteractions_IsSparBattle());
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    EXPECT(!FlagGet(FLAG_DISABLE_EXP_GAIN));
    EXPECT_EQ(gPlayerPartyCount, 2);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_PIKACHU);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_MACHAMP);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HP), 5);
    EXPECT(!NotableSwap_End());
}

TEST("Swap battle sits out the Mirror challenge")
{
    bool8 mirror = gSaveBlock3Ptr->challengeSettings.tx_Challenges_Mirror;

    ResetSwap(40);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Mirror = TRUE;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    EXPECT(Test_IsMirrorChallengeBattle());
    EXPECT(NotableSwap_SetUp());
    EXPECT(!Test_IsMirrorChallengeBattle());
    NotableSwap_End();
    EXPECT(Test_IsMirrorChallengeBattle());
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Mirror = mirror;
}

TEST("Swap battle sits out the Nuzlocke deletion: the fainted ace isn't the player's")
{
    u16 zero = 0;

    ResetSwap(40);
    EXPECT(NotableSwap_SetUp());
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &zero);
    NuzlockeDeleteFaintedPartyPokemon();
    EXPECT_EQ(gPlayerPartyCount, 1);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_ONIX);
    NotableSwap_End();
    EXPECT_EQ(gPlayerPartyCount, 2);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_PIKACHU);
    // Outside a swap the same deletion takes a fainted Pokémon from the party.
    SetMonData(&gPlayerParty[1], MON_DATA_HP, &zero);
    NuzlockeDeleteFaintedPartyPokemon();
    CalculatePlayerPartyCount();
    EXPECT_EQ(gPlayerPartyCount, 1);
}

TEST("Swap battle loss doesn't white out and a win doesn't count as beating the trainer")
{
    u16 zero = 0;
    u16 trainerId;

    ResetSwap(40);
    EXPECT(NotableSwap_SetUp());
    trainerId = TRAINER_BATTLE_PARAM.opponentA;
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &zero);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    gBattleOutcome = B_OUTCOME_LOST;
    EXPECT(Test_EndTrainerBattleCallback() == CB2_ReturnToFieldContinueScriptPlayMapMusic);
    NotableSwap_End();

    ResetSwap(40);
    ClearTrainerFlag(trainerId);
    EXPECT(NotableSwap_SetUp());
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    gBattleOutcome = B_OUTCOME_WON;
    Test_EndTrainerBattleCallback();
    EXPECT(!HasTrainerBeenFought(trainerId));
    NotableSwap_End();
}

TEST("Swap battle turns every gimmick off on both sides")
{
    enum BattlerId battler;
    enum Gimmick gimmick;

    ResetSwap(40);
    EXPECT(NotableSwap_SetUp());
    AllocateBattleResources();
    gBattlersCount = 2;
    for (battler = 0; battler < 2; battler++)
        for (gimmick = 0; gimmick < GIMMICKS_COUNT; gimmick++)
            EXPECT(!CanActivateGimmick(battler, gimmick));
    FreeBattleResources();
    NotableSwap_End();
}

// The obedience rule (GetAttackerObedienceForAction): the ace has Brock's OT, so its current level is checked
// against the player's soft cap. Above the cap it may disobey; at or below, it always obeys.
static enum Obedience Obedience(struct Pokemon *mon, u32 seed)
{
    gBattlerAttacker = 0;
    gBattlerPartyIndexes[gBattlerAttacker] = 0;
    gBattlerBattleController[gBattlerAttacker] = BATTLE_CONTROLLER_PLAYER;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    gBattlersCount = 2;
    PokemonToBattleMon(mon, &gBattleMons[gBattlerAttacker]);
    gBattleMons[gBattlerAttacker].metLevel = GetMonData(mon, MON_DATA_MET_LEVEL);
    gBattleMons[gBattlerAttacker].status1 = 0;
    gCurrMovePos = gChosenMovePos = 0;
    gCurrentMove = gBattleMons[gBattlerAttacker].moves[0];
    SeedRng(seed);
    return GetAttackerObedienceForAction();
}

// A seed whose first roll makes a Pokémon of this level disobey under this cap, and whose second roll loafs,
// naps or hits itself rather than picking another move (that path needs a whole battle's move state).
static u32 DisobeyingSeed(u32 level, u32 cap)
{
    u32 seed;

    for (seed = 1; seed < 1000; seed++)
    {
        u32 rnd;

        SeedRng(seed);
        rnd = Random();
        if (((level + cap) * (rnd & 255) >> 8) >= cap && ((level + cap) * ((rnd >> 8) & 255) >> 8) >= cap)
            return seed;
    }
    return 0;
}

TEST("Swap battle ace above the player's soft cap may disobey; at or below it, it obeys")
{
    struct Pokemon ace, own;
    u8 cap, metLevel = 1;
    u8 playerName[PLAYER_NAME_LENGTH + 1];
    u32 otId = READ_OTID_FROM_SAVE, seed, i;

    ResetSwap(0);
    EXPECT(NotableSwap_SetUp());
    ace = gPlayerParty[0];
    AllocateBattleResources();
    cap = GetTrainerRatingSoftLevelCap();
    // Put the ace well above the cap.
    if (GetMonData(&ace, MON_DATA_LEVEL) <= cap)
    {
        u32 exp = gExperienceTables[gSpeciesInfo[GetMonData(&ace, MON_DATA_SPECIES)].growthRate][cap + 10];
        SetMonData(&ace, MON_DATA_EXP, &exp);
        CalculateMonStats(&ace);
        gPlayerParty[0] = ace;
    }
    seed = DisobeyingSeed(GetMonData(&ace, MON_DATA_LEVEL), cap);
    EXPECT_NE(seed, 0);
    // Someone else's: its current level is checked, and on a bad roll it disobeys.
    EXPECT_NE(Obedience(&ace, seed), OBEYS);
    // The same Pokémon as the player's own, met at level 1, obeys on that same roll.
    own = ace;
    // The test save's name isn't terminated; give the player one.
    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("RED"));
    StringCopy(playerName, gSaveBlock2Ptr->playerName);
    SetMonData(&own, MON_DATA_OT_NAME, playerName);
    SetMonOtId(&own, otId);
    SetMonData(&own, MON_DATA_MET_LEVEL, &metLevel);
    gPlayerParty[0] = own;
    EXPECT_EQ(Obedience(&own, seed), OBEYS);
    FreeBattleResources();
    NotableSwap_End();

    // Once the player's rating puts the cap at or above the ace, it always obeys.
    ResetSwap(TRAINER_RATING_MAX);
    EXPECT(NotableSwap_SetUp());
    ace = gPlayerParty[0];
    AllocateBattleResources();
    EXPECT_LE(GetMonData(&ace, MON_DATA_LEVEL), GetTrainerRatingSoftLevelCap());
    for (i = 1; i <= 16; i++)
        EXPECT_EQ(Obedience(&ace, i), OBEYS);
    FreeBattleResources();
    NotableSwap_End();
}

TEST("Swap battle load recovery clears the battle's flags")
{
    FlagSet(FLAG_DISABLE_EXP_GAIN);
    FlagSet(FLAG_NO_WHITEOUT);
    NotableSwap_RecoverOnLoad();
    EXPECT(!FlagGet(FLAG_DISABLE_EXP_GAIN));
    EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
}

// The ace's battle gives no experience through FLAG_DISABLE_EXP_GAIN, which SetUp sets (the set-up test checks the
// flag): this shows what the flag does in a battle.
SINGLE_BATTLE_TEST("Swap battle's FLAG_DISABLE_EXP_GAIN gives a battle no experience")
{
    GIVEN {
        FLAG_SET(FLAG_DISABLE_EXP_GAIN);
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); SEND_OUT(opponent, 1); }
    } SCENE {
        MESSAGE("WOBBUFFET used SCRATCH!");
        NOT EXPERIENCE_BAR(player);
    }
}

#endif // IS_WAYFARER
