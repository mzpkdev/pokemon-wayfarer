#include "global.h"
#include "event_data.h"
#include "test/battle.h"

#if IS_WAYFARER

static void LegendaryBattle(u32 flags)
{
    gBattleTestRunnerState->data.recordedBattle.battleFlags |= flags;
    gBattleTypeFlags |= flags;
    FlagClear(B_FLAG_NO_CATCHING);
}

WILD_BATTLE_TEST("Wayfarer legendary attacks stop at 1 HP and flee")
{
    u32 move = MOVE_SCRATCH;
    bool32 critical = FALSE;
    u32 flags = BATTLE_TYPE_LEGENDARY;
    PARAMETRIZE { move = MOVE_SCRATCH; }
    PARAMETRIZE { critical = TRUE; }
    PARAMETRIZE { move = MOVE_DOUBLE_KICK; }
    PARAMETRIZE { move = MOVE_FISSURE; }
    PARAMETRIZE { flags = BATTLE_TYPE_ROAMER; }
    GIVEN {
        LegendaryBattle(flags);
        PLAYER(SPECIES_WOBBUFFET) { Level(50); Ability(ABILITY_SHADOW_TAG); }
        OPPONENT(SPECIES_MEWTWO) { Level(40); MaxHP(100); HP(2); }
    } WHEN {
        TURN { MOVE(player, move, criticalHit: critical); MOVE(opponent, MOVE_GROWL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent, hp: 1);
        NONE_OF {
            ANIMATION(ANIM_TYPE_MOVE, move, player);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_GROWL, opponent);
        }
        MESSAGE("MEWTWO clung on with the last of its strength!");
        MESSAGE("{PLAY_SE SE_FLEE}The wild MEWTWO fled!");
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
        EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_EXP), gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][50]);
    }
}

WILD_BATTLE_TEST("Wayfarer legendary poison and burn stop at 1 HP and flee")
{
    u32 status = STATUS1_POISON;
    PARAMETRIZE { status = STATUS1_POISON; }
    PARAMETRIZE { status = STATUS1_BURN; }
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MEWTWO) { MaxHP(100); HP(2); Status1(status); }
    } WHEN {
        TURN {}
    } SCENE {
        HP_BAR(opponent, hp: 1);
        MESSAGE("MEWTWO clung on with the last of its strength!");
        MESSAGE("{PLAY_SE SE_FLEE}The wild MEWTWO fled!");
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
    }
}

WILD_BATTLE_TEST("Wayfarer legendary weather and Leech Seed stop at 1 HP and flee")
{
    u32 move = MOVE_SANDSTORM;
    PARAMETRIZE { move = MOVE_SANDSTORM; }
    PARAMETRIZE { move = MOVE_LEECH_SEED; }
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_STEELIX) { HP(100); MaxHP(200); }
        OPPONENT(SPECIES_MEWTWO) { MaxHP(100); HP(2); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent, hp: 1);
        MESSAGE("MEWTWO clung on with the last of its strength!");
        MESSAGE("{PLAY_SE SE_FLEE}The wild MEWTWO fled!");
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
    }
}

WILD_BATTLE_TEST("Wayfarer legendary recoil stops at 1 HP and flees")
{
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MEWTWO) { MaxHP(100); HP(2); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_DOUBLE_EDGE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DOUBLE_EDGE, opponent);
        HP_BAR(player);
        HP_BAR(opponent, hp: 1);
        MESSAGE("MEWTWO clung on with the last of its strength!");
        MESSAGE("{PLAY_SE SE_FLEE}The wild MEWTWO fled!");
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
    }
}

WILD_BATTLE_TEST("Wayfarer legendary Perish Song stops at 1 HP and flees")
{
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_MEWTWO);
    } WHEN {
        TURN { MOVE(player, MOVE_PERISH_SONG); }
        TURN { SWITCH(player, 1); }
        TURN {}
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PERISH_SONG, player);
        HP_BAR(opponent, hp: 1);
        MESSAGE("MEWTWO clung on with the last of its strength!");
        MESSAGE("{PLAY_SE SE_FLEE}The wild MEWTWO fled!");
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
    }
}

WILD_BATTLE_TEST("Wayfarer legendary Destiny Bond stops at 1 HP with a surviving player party")
{
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_MEWTWO);
    } WHEN {
        TURN { MOVE(player, MOVE_DESTINY_BOND); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DESTINY_BOND, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        HP_BAR(opponent, hp: 1);
        MESSAGE("MEWTWO clung on with the last of its strength!");
        MESSAGE("{PLAY_SE SE_FLEE}The wild MEWTWO fled!");
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
    }
}

WILD_BATTLE_TEST("Wayfarer legendary Future Sight stops at 1 HP and flees")
{
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MEWTWO) { MaxHP(100); HP(2); }
    } WHEN {
        TURN { MOVE(player, MOVE_FUTURE_SIGHT); }
        TURN {}
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FUTURE_SIGHT, player);
        HP_BAR(opponent, hp: 1);
        MESSAGE("MEWTWO clung on with the last of its strength!");
        MESSAGE("{PLAY_SE SE_FLEE}The wild MEWTWO fled!");
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
    }
}

WILD_BATTLE_TEST("Wayfarer legendary self KO finishes its move then flees at 1 HP")
{
    u32 move = MOVE_EXPLOSION;
    PARAMETRIZE { move = MOVE_EXPLOSION; }
    PARAMETRIZE { move = MOVE_MEMENTO; }
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(1000); HP(1000); }
        OPPONENT(SPECIES_MEWTWO);
    } WHEN {
        TURN { MOVE(opponent, move); }
    } SCENE {
        HP_BAR(opponent, hp: 1);
        ANIMATION(ANIM_TYPE_MOVE, move, opponent);
        if (move == MOVE_EXPLOSION)
            HP_BAR(player);
        MESSAGE("MEWTWO clung on with the last of its strength!");
        MESSAGE("{PLAY_SE SE_FLEE}The wild MEWTWO fled!");
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
    }
}

WILD_BATTLE_TEST("Wayfarer legendary Explosion flees after its target has fainted")
{
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        PLAYER(SPECIES_WYNAUT) { Speed(50); }
        OPPONENT(SPECIES_MEWTWO) { Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_MEMENTO); MOVE(opponent, MOVE_EXPLOSION); }
    } SCENE {
        HP_BAR(player, hp: 0);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MEMENTO, player);
        HP_BAR(opponent, hp: 1);
        MESSAGE("MEWTWO clung on with the last of its strength!");
        MESSAGE("{PLAY_SE SE_FLEE}The wild MEWTWO fled!");
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(gBattleResults.legendaryDrivenOff);
        EXPECT(!gBattleResults.legendarySelfKoPending);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
    }
}

WILD_BATTLE_TEST("Wayfarer last player Explosion loses without driving off the legendary")
{
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MEWTWO) { MaxHP(100); HP(2); }
    } WHEN {
        TURN { MOVE(player, MOVE_EXPLOSION); }
    } SCENE {
        HP_BAR(player, hp: 0);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EXPLOSION, player);
        HP_BAR(opponent, hp: 1);
        NOT MESSAGE("MEWTWO clung on with the last of its strength!");
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(!gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_LOST);
    }
}

WILD_BATTLE_TEST("Wayfarer False Swipe and Endure let a legendary stay at 1 HP")
{
    bool32 endure = FALSE;
    PARAMETRIZE { endure = FALSE; }
    PARAMETRIZE { endure = TRUE; }
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MEWTWO) { MaxHP(100); HP(2); }
    } WHEN {
        TURN {
            if (endure) MOVE(opponent, MOVE_ENDURE);
            MOVE(player, endure ? MOVE_SCRATCH : MOVE_FALSE_SWIPE);
        }
        TURN { USE_ITEM(player, ITEM_MASTER_BALL); }
    } SCENE {
        HP_BAR(opponent, hp: 1);
        NOT MESSAGE("MEWTWO clung on with the last of its strength!");
        ANIMATION(ANIM_TYPE_SPECIAL, B_ANIM_BALL_THROW, player);
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(!gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_CAUGHT);
    }
}

WILD_BATTLE_TEST("Wayfarer Sturdy and Focus Sash let a legendary stay at 1 HP")
{
    bool32 sash = FALSE;
    PARAMETRIZE { sash = FALSE; }
    PARAMETRIZE { sash = TRUE; }
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        WITH_CONFIG(B_STURDY, GEN_5);
        gSaveBlock3Ptr->challengeSettings.tx_Mode_Sturdy = TRUE;
        PLAYER(SPECIES_WOBBUFFET) { Level(100); Attack(999); }
        OPPONENT(SPECIES_MEWTWO) { MaxHP(50); HP(50); Defense(1); Ability(sash ? ABILITY_PRESSURE : ABILITY_STURDY); Item(sash ? ITEM_FOCUS_SASH : ITEM_NONE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { USE_ITEM(player, ITEM_MASTER_BALL); }
    } SCENE {
        HP_BAR(opponent, hp: 1);
        NOT MESSAGE("MEWTWO clung on with the last of its strength!");
        ANIMATION(ANIM_TYPE_SPECIAL, B_ANIM_BALL_THROW, player);
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT(!gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_CAUGHT);
    }
}

WILD_BATTLE_TEST("Wayfarer breaking a legendary Substitute does not drive it off")
{
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET) { Attack(999); }
        OPPONENT(SPECIES_MEWTWO) { MaxHP(100); HP(26); Defense(1); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SUBSTITUTE); }
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_SPLASH); }
        TURN { USE_ITEM(player, ITEM_MASTER_BALL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SUBSTITUTE, opponent);
        HP_BAR(opponent, hp: 1);
        MESSAGE("The wild MEWTWO's substitute faded!");
        NOT MESSAGE("MEWTWO clung on with the last of its strength!");
        ANIMATION(ANIM_TYPE_SPECIAL, B_ANIM_BALL_THROW, player);
    } THEN {
        EXPECT_EQ(opponent->hp, 1);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_CAUGHT);
        EXPECT(!gBattleResults.legendaryDrivenOff);
    }
}

WILD_BATTLE_TEST("Wayfarer ordinary wild Pokemon and uncatchable legendaries faint normally")
{
    bool32 noCatching = FALSE;
    PARAMETRIZE { noCatching = FALSE; }
    PARAMETRIZE { noCatching = TRUE; }
    GIVEN {
        LegendaryBattle(noCatching ? BATTLE_TYPE_LEGENDARY : 0);
        if (noCatching) FlagSet(B_FLAG_NO_CATCHING);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MEWTWO) { MaxHP(100); HP(2); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, hp: 0);
        MESSAGE("The wild MEWTWO fainted!");
        NOT MESSAGE("MEWTWO clung on with the last of its strength!");
    } THEN {
        EXPECT_EQ(opponent->hp, 0);
        EXPECT(!gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_WON);
        FlagClear(B_FLAG_NO_CATCHING);
    }
}

SINGLE_BATTLE_TEST("Wayfarer trainer legendaries faint normally")
{
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MEWTWO) { MaxHP(100); HP(2); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, hp: 0);
        MESSAGE("The opposing MEWTWO fainted!");
        NOT MESSAGE("MEWTWO clung on with the last of its strength!");
    } THEN {
        EXPECT_EQ(opponent->hp, 0);
        EXPECT(!gBattleResults.legendaryDrivenOff);
    }
}

WILD_BATTLE_TEST("Wayfarer the player's legendary faints normally")
{
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_MEWTWO) { HP(2); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(player, hp: 0);
        MESSAGE("MEWTWO fainted!");
        NOT MESSAGE("MEWTWO clung on with the last of its strength!");
    } THEN {
        EXPECT_EQ(player->hp, 0);
        EXPECT(!gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_LOST);
    }
}

WILD_BATTLE_TEST("Wayfarer driving off a legendary skips the attacker's Life Orb recoil")
{
    GIVEN {
        LegendaryBattle(BATTLE_TYPE_LEGENDARY);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_LIFE_ORB); MaxHP(200); HP(200); }
        OPPONENT(SPECIES_MEWTWO) { HP(2); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, hp: 1);
        MESSAGE("MEWTWO clung on with the last of its strength!");
        MESSAGE("{PLAY_SE SE_FLEE}The wild MEWTWO fled!");
        NOT HP_BAR(player);
    } THEN {
        EXPECT_EQ(player->hp, 200);
        EXPECT(gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
    }
}

#endif
