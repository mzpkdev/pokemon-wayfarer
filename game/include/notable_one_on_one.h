#ifndef GUARD_NOTABLE_ONE_ON_ONE_H
#define GUARD_NOTABLE_ONE_ON_ONE_H

// One on one (the Notable haunts roadmap spec: One on one): one able POKéMON of the player's against the trainer's
// lead ace, their signature POKéMON (roster slot 1) as their battle snapshot builds it now. A singles battle with no
// prize money and no whiteout. The pick keeps its damage, experience and level-ups; the rest of the party is parked in
// the save block for the battle and comes back around it as the battle ends, before the evolution check.
//
// A script runs the choice, SetUp, the battle and End with no save point between them:
//     setvar VAR_0x8004, <character>            @ the notable character
//     fadescreen FADE_TO_BLACK
//     special NotableOneOnOne_ChooseMon         @ the choose-party screen, exactly one able POKéMON
//     waitstate
//     goto_if_eq VAR_RESULT, FALSE, ...         @ cancelled: nothing starts
//     specialvar VAR_RESULT, NotableOneOnOne_SetUp
//     goto_if_eq VAR_RESULT, FALSE, ...         @ nothing changed
//     dotrainerbattle
//     specialvar VAR_RESULT, NotableOneOnOne_End  @ TRUE if the player won
// The battle is a spar (notable_interactions.h): no money, no friendship, no whiteout, no partner; unlike other
// spars it gives experience.

#include "global.h"

#if IS_WAYFARER

// Specials. ChooseMon: VAR_RESULT TRUE once one POKéMON is picked (gSelectedOrderFromParty[0]), FALSE on a cancel.
// SetUp: FALSE, with nothing changed, when the pick isn't an able non-Egg party POKéMON, the trainer has no
// single-battle encounter or ace, or a spar is already running. End: puts the party back if the battle didn't,
// clears the spar and its flags, and refreshes the following POKéMON; TRUE if the player won. After a loss the pick,
// fainted, gets up with 1 HP, as after a spar.
void NotableOneOnOne_ChooseMon(void);
u16 NotableOneOnOne_SetUp(void);
u16 NotableOneOnOne_End(void);
// Whether a One on one is set up, before, during or just after its battle.
bool8 NotableOneOnOne_IsBattle(void);
// Whether the party is parked and the pick fights alone.
bool8 NotableOneOnOne_IsPartyReduced(void);
// Puts the pick, as the battle left it, back into its party slot and the parked party around it, if still parked.
// The battle runs it as it ends.
void NotableOneOnOne_RestoreParty(void);
// When a notable battle is aborted before it starts: puts the party back. The spar itself is cleared by the caller.
void NotableOneOnOne_OnBattleAborted(void);

#endif // IS_WAYFARER

#endif // GUARD_NOTABLE_ONE_ON_ONE_H
