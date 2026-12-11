#ifndef GUARD_NOTABLE_HANDICAP_BATTLE_H
#define GUARD_NOTABLE_HANDICAP_BATTLE_H

// Handicap battle (the Notable haunts roadmap spec: Handicap, and Engine notes "Handicap engine"): the player's whole
// team, Bag and all, against a notable trainer's lone signature ace, boosted by a totem aura, under the trainer's
// smartest AI. One attempt per trainer, ever, won or lost. A script runs, with no save point between:
//
//     setvar VAR_0x8004, <character>
//     specialvar VAR_RESULT, NotableHandicap_SetUp   @ FALSE: nothing was set up
//     goto_if_eq VAR_RESULT, FALSE, <refused>
//     dotrainerbattle
//     specialvar VAR_RESULT, NotableHandicap_End     @ TRUE if the player won
//
// The battle is a spar (NOTABLE_SPAR_HANDICAP): no prize money, no beaten flag or win, no walking partner, and
// FLAG_NO_WHITEOUT. Unlike the other spars it keeps the player's experience, level-ups and evolution.

// The gate: the trainer's current TR is at least the player's TR (GetTrainerRating) plus this margin.
#define HANDICAP_MARGIN 40

// Sets the battle up against the character in VAR_0x8004: queues the totem boost (+1 Attack, Defense, Speed,
// Sp. Atk and Sp. Def for B_POSITION_OPPONENT_LEFT) and the spar. FALSE, with nothing changed, when a spar is already
// set up, the trainer is unknown or a double-battle trainer, their attempt is spent, or they have no ace to fight
// with. The battle builds the ace as it starts (CreateNotablePrebuiltEnemyParty in battle_main.c).
u16 NotableHandicap_SetUp(void);
// After the battle: spends the trainer's attempt (NotableHaunts_RecordHandicap: attempted, and beaten on a win),
// clears the spar, and after a loss heals the party, which no whiteout healed. TRUE if the player won. A battle that
// never ran spends nothing.
u16 NotableHandicap_End(void);

// Whether a Handicap battle is set up.
bool8 NotableHandicap_IsHandicapBattle(void);
// Whether the character is far enough ahead of the player to offer a Handicap (HANDICAP_MARGIN). Nothing is saved.
bool8 NotableHandicap_IsGateOpen(u8 characterId);
// Drops the queued totem boost, as when the battle is aborted before it starts.
void NotableHandicap_ClearTotemBoost(void);

#endif // GUARD_NOTABLE_HANDICAP_BATTLE_H
