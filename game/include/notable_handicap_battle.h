#ifndef GUARD_NOTABLE_HANDICAP_BATTLE_H
#define GUARD_NOTABLE_HANDICAP_BATTLE_H

// Handicap battle (the Notable haunts roadmap spec: Handicap, and Engine notes "Handicap engine"): the player's whole
// team, Bag and all, against a notable trainer's lone signature ace, boosted by a totem aura, under the trainer's
// smartest AI. One attempt per trainer, ever, won or lost. A script runs, with no save point between:
//
//     setvar VAR_0x8004, <character>
//     setvar VAR_0x8006, <haunt>
//     specialvar VAR_RESULT, NotableHandicap_SetUp   @ FALSE: nothing was set up
//     goto_if_eq VAR_RESULT, FALSE, <refused>
//     dotrainerbattle
//     specialvar VAR_RESULT, NotableHandicap_End     @ TRUE if the player won
//
// The battle is a spar (NOTABLE_SPAR_HANDICAP): no prize money, no beaten flag or win, no walking partner, and
// FLAG_NO_WHITEOUT. Unlike the other spars it keeps the player's experience, level-ups and evolution. From set-up to
// end the haunt's quest in progress is HAUNT_IN_PROGRESS_HANDICAP, so a save written in between loads undone.

// The gate: the trainer's TR, as their battle resolves it, is at least the player's TR (GetTrainerRating) plus this.
#define HANDICAP_MARGIN 40

// Why a Handicap battle can't be set up (NotableHandicap_BufferRefusal).
enum
{
    HANDICAP_REFUSAL_NONE,
    HANDICAP_REFUSAL_BUSY,           // a spar or another haunt quest is already in progress
    HANDICAP_REFUSAL_NO_HAUNT,       // VAR_0x8006 names no haunt
    HANDICAP_REFUSAL_UNKNOWN_TRAINER,
    HANDICAP_REFUSAL_DOUBLE_BATTLE,
    HANDICAP_REFUSAL_NUZLOCKE,       // a loss would delete the whole team
    HANDICAP_REFUSAL_ATTEMPT_SPENT,
    HANDICAP_REFUSAL_NO_ABLE_PARTY,
    HANDICAP_REFUSAL_NO_ACE,
};

// Sets the battle up against the character in VAR_0x8004 at the haunt in VAR_0x8006: queues the totem boost (+1
// Attack, Defense, Speed, Sp. Atk and Sp. Def for B_POSITION_OPPONENT_LEFT), the spar and the quest in progress.
// FALSE, with nothing changed, for any HANDICAP_REFUSAL_*. The battle builds the ace as it starts
// (CreateNotablePrebuiltEnemyParty in battle_main.c).
u16 NotableHandicap_SetUp(void);
// After a refused set-up: puts why in gStringVar1 (a debug line) and returns the HANDICAP_REFUSAL_*.
u16 NotableHandicap_BufferRefusal(void);
// After the battle: spends the trainer's attempt (NotableHaunts_RecordHandicap: attempted, and beaten on a win),
// clears the spar and the quest in progress, after a loss heals the party, which no whiteout healed, and brings the
// following Pokémon back. TRUE if the player won. A battle that never ran spends nothing.
u16 NotableHandicap_End(void);

// Whether a Handicap battle is set up.
bool8 NotableHandicap_IsHandicapBattle(void);
// Whether the character is far enough ahead of the player to offer a Handicap (HANDICAP_MARGIN): their haunt TR
// (NotableHaunts_GetTrainerRating), which placement and their battle read too, against the player's TR as world
// progress. Nothing is saved.
bool8 NotableHandicap_IsGateOpen(u8 characterId);
// The totem boost the set-up queues, and dropping it, as when the battle is aborted before it starts.
void NotableHandicap_QueueTotemBoost(void);
void NotableHandicap_ClearTotemBoost(void);

#endif // GUARD_NOTABLE_HANDICAP_BATTLE_H
