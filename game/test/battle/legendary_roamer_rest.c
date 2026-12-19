#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "legendary_rest.h"
#include "pokemon.h"
#include "roamer.h"
#include "test/battle.h"

#if IS_WAYFARER

WILD_BATTLE_TEST("Wayfarer a driven-off roamer rests after battle and returns healed after the daily reset")
{
    u16 maxHp;
    u8 mapGroup, mapNum;

    GIVEN {
        DeactivateAllRoamers();
        InitRoamer();
        gEncounteredRoamerIndex = 0;
        gBattleTestRunnerState->data.recordedBattle.battleFlags |= BATTLE_TYPE_ROAMER;
        gBattleTypeFlags |= BATTLE_TYPE_ROAMER;
        FlagClear(B_FLAG_NO_CATCHING);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_SHADOW_TAG); }
        OPPONENT(SPECIES_RAIKOU) {
            Level(40);
            MaxHP(gSaveBlock1Ptr->roamer[0].hp);
            HP(2);
            Status1(STATUS1_POISON);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, hp: 1);
        MESSAGE("RAIKOU clung on with the last of its strength!");
        MESSAGE("{PLAY_SE SE_FLEE}The wild RAIKOU fled!");
    } THEN {
        EXPECT(gBattleResults.legendaryDrivenOff);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
        EXPECT_EQ(opponent->hp, 1);
        maxHp = GetMonData(&gEnemyParty[0], MON_DATA_MAX_HP);
        EXPECT_GT(maxHp, 1);
        EXPECT(gSaveBlock1Ptr->roamer[0].active);
        EXPECT(!gSaveBlock1Ptr->roamer[0].resting);

        // The recorded battle runner reaches THEN before overworld cleanup.
        // Execute the same roamer outcome handler used by that cleanup.
        UpdateRoamerAfterBattle();
        EXPECT(gSaveBlock1Ptr->roamer[0].active);
        EXPECT(gSaveBlock1Ptr->roamer[0].resting);
        EXPECT_EQ(gSaveBlock1Ptr->roamer[0].hp, maxHp);
        EXPECT_EQ(gSaveBlock1Ptr->roamer[0].statusA, 0);
        EXPECT_EQ(gSaveBlock1Ptr->roamer[0].statusB, 0);
        EXPECT(!gSaveBlock1Ptr->roamer[1].resting);
        EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), SPECIES_NONE);
        GetRoamerLocation(0, &mapGroup, &mapNum);
        EXPECT(!IsRoamerAt(0, mapGroup, mapNum));

        ResetLegendaryRestDaily();
        EXPECT(gSaveBlock1Ptr->roamer[0].active);
        EXPECT(!gSaveBlock1Ptr->roamer[0].resting);
        EXPECT(IsRoamerAt(0, mapGroup, mapNum));
        CreateRoamerMonInstance(0);
        EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_HP), maxHp);
        EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_MAX_HP), maxHp);
        EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_STATUS), 0);
        DeactivateAllRoamers();
    }
}

#endif
