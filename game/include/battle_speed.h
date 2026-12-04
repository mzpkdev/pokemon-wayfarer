#ifndef GUARD_BATTLE_SPEED_H
#define GUARD_BATTLE_SPEED_H

// BATTLE SPEED option: the main battle runs this many ticks per drawn frame.
// Stored in ChallengeSettings.battleSpeed (two bits).
enum BattleSpeedOption
{
    BATTLE_SPEED_1X,
    BATTLE_SPEED_2X,
    BATTLE_SPEED_3X,
    BATTLE_SPEED_COUNT,
};

#define BATTLE_SPEED_DEFAULT BATTLE_SPEED_2X

// Ticks per frame for a speed option and battle type, before the per-tick
// guards: 1 for battles that always run at normal speed.
u32 GetBattleSpeedTicksFor(u32 option, u32 battleTypeFlags);
// Ticks per frame the current battle may run: the option, or 1 where the
// battle type (or the mechanics-test build) pins it to normal speed.
u32 GetBattleSpeedTicks(void);
// FALSE while something on screen must run at normal speed: the player is
// choosing, a palette fade is running, or a Pokémon is being caught.
bool32 CanRunExtraBattleTick(void);
// The two above combined: how many ticks the next frame would run.
u32 GetBattleTicksThisFrame(void);
// TRUE while the player is choosing an action, move, target or Pokémon.
bool32 IsPlayerChoosingInBattle(void);
// Called after every battle tick. The battle RNG advances only on ticks where
// the player is choosing, which always run one per frame, so every roll is
// the same at every speed. See VBlankCB_Battle.
void AdvanceBattleRngAfterTick(void);

#endif // GUARD_BATTLE_SPEED_H
