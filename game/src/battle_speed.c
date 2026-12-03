#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_speed.h"
#include "palette.h"
#include "random.h"
#include "test_runner.h"
#include "test/battle.h"

// Battles that always run at normal speed:
// - link battles: both consoles must stay in step;
// - recorded battles replay inputs frame by frame;
// - catch tutorials and Pokédude battles are cutscenes with authored pacing.
#define BATTLE_TYPES_ALWAYS_1X (BATTLE_TYPE_LINK            \
                              | BATTLE_TYPE_RECORDED        \
                              | BATTLE_TYPE_RECORDED_LINK   \
                              | BATTLE_TYPE_CATCH_TUTORIAL  \
                              | BATTLE_TYPE_POKEDUDE)

// Battles whose RNG never advances with time (unchanged from VBlankCB_Battle).
#define BATTLE_TYPES_FIXED_RNG (BATTLE_TYPE_LINK | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_RECORDED)

u32 GetBattleSpeedTicksFor(u32 option, u32 battleTypeFlags)
{
    if (battleTypeFlags & BATTLE_TYPES_ALWAYS_1X)
        return 1;
    if (option >= BATTLE_SPEED_COUNT)
        return 1;
    return option + 1;
}

u32 GetBattleSpeedTicks(void)
{
#if TESTING
    // The mechanics-test build runs at 1x unless a test sets the speed. Battle
    // tests run as recorded link battles, so the override skips the type rule.
    if (gBattleTestRunnerState->battleSpeedTicks != 0)
        return gBattleTestRunnerState->battleSpeedTicks;
    return 1;
#else
    return GetBattleSpeedTicksFor(gSaveBlock3Ptr->challengeSettings.battleSpeed, gBattleTypeFlags);
#endif
}

bool32 IsPlayerChoosingInBattle(void)
{
    enum BattlerId battler;

    for (battler = 0; battler < gBattlersCount; battler++)
    {
        if (IsPlayerControllerChoosing(battler) || IsSafariControllerChoosing(battler))
            return TRUE;
    }
    return FALSE;
}

bool32 CanRunExtraBattleTick(void)
{
    // Menus answer one press per frame.
    if (IsPlayerChoosingInBattle())
        return FALSE;
    // A fade steps once per VBlank transfer, so it can't run faster anyway.
    if (IsPaletteFadeOrTransferPending())
        return FALSE;
    // The capture stars blink every tick, and flicker when ticks share a frame.
    if (gBattleOutcome == B_OUTCOME_CAUGHT || IsBallCaptureSuccessAnimActive())
        return FALSE;
    return TRUE;
}

u32 GetBattleTicksThisFrame(void)
{
    if (!CanRunExtraBattleTick())
        return 1;
    return GetBattleSpeedTicks();
}

void AdvanceBattleRngAfterTick(void)
{
    // Same exclusions as VBlankIntr's advance: never in the mechanics tests.
    if (!gTestRunnerEnabled
     && !(gBattleTypeFlags & BATTLE_TYPES_FIXED_RNG)
     && IsPlayerChoosingInBattle())
        AdvanceRandom();
}
