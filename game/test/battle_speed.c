#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_speed.h"
#include "new_game.h"
#include "option_menu.h"
#include "palette.h"
#include "string_util.h"
#include "random.h"
#include "constants/rgb.h"
#include "test/battle.h"
#include "test/test.h"

static void ResetBattleSpeedGuards(void)
{
    enum BattlerId battler;

    for (battler = 0; battler < MAX_BATTLERS_COUNT; battler++)
        gBattlerControllerFuncs[battler] = BattleControllerDummy;
    gBattlersCount = 2;
    gBattleOutcome = 0;
    ResetPaletteFadeControl();
    BATTLE_SPEED_TICKS(0);
}

static const u32 sOptionSpeedBattleTypes[] =
{
    0, // wild
    BATTLE_TYPE_TRAINER,
    BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE,
    BATTLE_TYPE_SAFARI,
    BATTLE_TYPE_ROAMER | BATTLE_TYPE_LEGENDARY,
    BATTLE_TYPE_TRAINER | BATTLE_TYPE_FRONTIER,
};

static const u32 sAlways1xBattleTypes[] =
{
    BATTLE_TYPE_LINK | BATTLE_TYPE_TRAINER,
    BATTLE_TYPE_RECORDED | BATTLE_TYPE_TRAINER,
    BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_TRAINER,
    BATTLE_TYPE_CATCH_TUTORIAL,
    BATTLE_TYPE_POKEDUDE,
};

TEST("Battle speed: wild, trainer, double, Safari and Frontier battles run at the option's speed")
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sOptionSpeedBattleTypes); i++)
    {
        EXPECT_EQ(GetBattleSpeedTicksFor(BATTLE_SPEED_1X, sOptionSpeedBattleTypes[i]), 1);
        EXPECT_EQ(GetBattleSpeedTicksFor(BATTLE_SPEED_2X, sOptionSpeedBattleTypes[i]), 2);
        EXPECT_EQ(GetBattleSpeedTicksFor(BATTLE_SPEED_3X, sOptionSpeedBattleTypes[i]), 3);
    }
}

TEST("Battle speed: link, recorded, catch-tutorial and Pokédude battles always run at 1x")
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sAlways1xBattleTypes); i++)
    {
        EXPECT_EQ(GetBattleSpeedTicksFor(BATTLE_SPEED_1X, sAlways1xBattleTypes[i]), 1);
        EXPECT_EQ(GetBattleSpeedTicksFor(BATTLE_SPEED_2X, sAlways1xBattleTypes[i]), 1);
        EXPECT_EQ(GetBattleSpeedTicksFor(BATTLE_SPEED_3X, sAlways1xBattleTypes[i]), 1);
    }
}

TEST("Battle speed: an out-of-range stored value runs at 1x")
{
    EXPECT_EQ(GetBattleSpeedTicksFor(BATTLE_SPEED_COUNT, 0), 1);
}

TEST("Battle speed: the mechanics-test build runs at 1x unless a test sets the speed")
{
    ResetBattleSpeedGuards();
    gSaveBlock3Ptr->challengeSettings.battleSpeed = BATTLE_SPEED_3X;
    gBattleTypeFlags = 0;
    EXPECT_EQ(GetBattleSpeedTicks(), 1);
    EXPECT_EQ(GetBattleTicksThisFrame(), 1);

    BATTLE_SPEED_TICKS(3);
    EXPECT_EQ(GetBattleSpeedTicks(), 3);
    EXPECT_EQ(GetBattleTicksThisFrame(), 3);
    ResetBattleSpeedGuards();
}

static void (*const sChoosingControllerFuncs[])(enum BattlerId) =
{
    HandleChooseMoveAfterDma3,
    HandleInputChooseMove,
    HandleInputChooseTarget,
    HandleInputShowTargets,
    HandleInputShowEntireFieldTargets,
    HandleMoveSwitching,
};

TEST("Battle speed: the battle runs at 1x while the player chooses")
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sChoosingControllerFuncs); i++)
    {
        ResetBattleSpeedGuards();
        BATTLE_SPEED_TICKS(3);
        EXPECT_EQ(GetBattleTicksThisFrame(), 3);
        EXPECT(!IsPlayerChoosingInBattle());

        // The player's second battler in a double battle chooses too.
        gBattlersCount = 4;
        gBattlerControllerFuncs[2] = sChoosingControllerFuncs[i];
        EXPECT(IsPlayerChoosingInBattle());
        EXPECT(!CanRunExtraBattleTick());
        EXPECT_EQ(GetBattleTicksThisFrame(), 1);
    }
    ResetBattleSpeedGuards();
}

TEST("Battle speed: the battle runs at 1x during a palette fade")
{
    ResetBattleSpeedGuards();
    BATTLE_SPEED_TICKS(2);
    EXPECT_EQ(GetBattleTicksThisFrame(), 2);

    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    EXPECT(IsPaletteFadeOrTransferPending());
    EXPECT_EQ(GetBattleTicksThisFrame(), 1);
    ResetBattleSpeedGuards();
}

TEST("Battle speed: the battle runs at 1x once a Pokémon is caught")
{
    ResetBattleSpeedGuards();
    BATTLE_SPEED_TICKS(3);
    gBattleOutcome = B_OUTCOME_CAUGHT;
    EXPECT_EQ(GetBattleTicksThisFrame(), 1);
    ResetBattleSpeedGuards();
}

TEST("Battle speed: a new game defaults to 2x")
{
    gSaveBlock3Ptr->challengeSettings.battleSpeed = BATTLE_SPEED_1X;
    SetDefaultChallengeSettings();
    EXPECT_EQ((u32)gSaveBlock3Ptr->challengeSettings.battleSpeed, BATTLE_SPEED_2X);
    EXPECT_EQ(BATTLE_SPEED_DEFAULT, BATTLE_SPEED_2X);
}

TEST("Battle speed: the option fits ChallengeSettings' spare bits")
{
    EXPECT_EQ(sizeof(struct ChallengeSettings), 32);
    gSaveBlock3Ptr->challengeSettings.battleSpeed = BATTLE_SPEED_3X;
    EXPECT_EQ((u32)gSaveBlock3Ptr->challengeSettings.battleSpeed, BATTLE_SPEED_3X);
    gSaveBlock3Ptr->challengeSettings.battleSpeed = BATTLE_SPEED_DEFAULT;
}

TEST("Battle speed: BATTLE SPEED replaces FAST BATTLES on the BATTLE OPTIONS tab")
{
    u32 i;
    bool32 hasBattleSpeed = FALSE;

    for (i = 0; i < OptionMenu_GetBattleItemCount(); i++)
    {
        const u8 *name = OptionMenu_GetBattleItemName(i);

        EXPECT_NE(StringCompare(name, COMPOUND_STRING("FAST BATTLES")), 0);
        if (StringCompare(name, COMPOUND_STRING("BATTLE SPEED")) == 0)
        {
            hasBattleSpeed = TRUE;
            // Right after FAST INTRO, where FAST BATTLES was.
            EXPECT_EQ(i, 1);
            EXPECT_EQ(OptionMenu_GetBattleItemChoiceCount(i), BATTLE_SPEED_COUNT);
        }
    }
    EXPECT(hasBattleSpeed);
}

// The same seed and the same choices give the same battle at every speed:
// the same damage, the same catch, and the same RNG state at the end.
WILD_BATTLE_TEST("Battle speed: the same seed gives the same battle at 1x, 2x and 3x", s16 damage, u32 rngA, u32 rngB, u32 rngC, u32 rngCtr, u8 outcome)
{
    u32 ticks = 0;

    PARAMETRIZE { ticks = 1; }
    PARAMETRIZE { ticks = 2; }
    PARAMETRIZE { ticks = 3; }

    GIVEN {
        RNGSeed(LocalRandomSeed(0xB5BEED));
        BATTLE_SPEED_TICKS(ticks);
        FORCE_MOVE_ANIM(TRUE);
        PLAYER(SPECIES_WOBBUFFET) { Level(5); }
        OPPONENT(SPECIES_CATERPIE) { Level(30); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
        TURN { USE_ITEM(player, ITEM_POKE_BALL); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } THEN {
        results[i].rngA = gRngValue.a;
        results[i].rngB = gRngValue.b;
        results[i].rngC = gRngValue.c;
        results[i].rngCtr = gRngValue.ctr;
        results[i].outcome = gBattleOutcome;
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_EQ(results[0].damage, results[2].damage);
        EXPECT_EQ(results[0].outcome, results[1].outcome);
        EXPECT_EQ(results[0].outcome, results[2].outcome);
        EXPECT_EQ(results[0].rngA, results[1].rngA);
        EXPECT_EQ(results[0].rngA, results[2].rngA);
        EXPECT_EQ(results[0].rngB, results[1].rngB);
        EXPECT_EQ(results[0].rngB, results[2].rngB);
        EXPECT_EQ(results[0].rngC, results[1].rngC);
        EXPECT_EQ(results[0].rngC, results[2].rngC);
        EXPECT_EQ(results[0].rngCtr, results[1].rngCtr);
        EXPECT_EQ(results[0].rngCtr, results[2].rngCtr);
    }
}
