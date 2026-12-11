#ifndef GUARD_NOTABLE_SWAP_BATTLE_H
#define GUARD_NOTABLE_SWAP_BATTLE_H

// Swap battle (the Notable haunts roadmap spec: Swap battle): the player and a notable trainer trade places
// for one singles battle. The player fights with the trainer's signature ace, built from their battle snapshot; the
// trainer fights with a healed copy of the Pokémon the player picked. The party is parked in the save block for the
// battle and comes back untouched as the battle ends, before any post-battle evolution check.
//
// A script runs SetUp, the battle and End with no save point between them:
//     setvar VAR_0x8004, <character>       @ the notable character
//     setvar VAR_0x8005, <party slot>      @ the player's pick (an able, non-Egg Pokémon)
//     setvar VAR_0x8006, <haunt>           @ marked as the quest in progress until End
//     specialvar VAR_RESULT, NotableSwap_SetUp
//     goto_if_eq VAR_RESULT, FALSE, ...    @ nothing changed
//     dotrainerbattle
//     specialvar VAR_RESULT, NotableSwap_End  @ TRUE if the player won
// The battle is a spar (notable_interactions.h): no money, no experience, no friendship, no whiteout, no partner.

#include "global.h"

#if IS_WAYFARER

// Specials. SetUp: FALSE, with nothing changed, when the pick isn't an able non-Egg party Pokémon, the trainer has
// no single-battle encounter or snapshot, VAR_0x8006 names no haunt, or a spar or haunt quest is already in progress;
// otherwise the haunt's quest in progress is HAUNT_IN_PROGRESS_SWAP_BATTLE until End. End: puts the party back if the
// battle didn't, clears the spar, its flags and the quest in progress, refreshes the following Pokémon; TRUE if the
// player won.
u16 NotableSwap_SetUp(void);
u16 NotableSwap_End(void);

// Whether a Swap battle is set up, before, during or just after its battle.
bool8 NotableSwap_IsSwapBattle(void);
// Whether the party is parked and the ace stands in for it.
bool8 NotableSwap_IsPartySwapped(void);
// Puts the parked party back (LoadPlayerParty) if it is still parked. The battle runs it as it ends.
void NotableSwap_RestoreParty(void);
// When a notable battle is aborted before it starts (AbortUnpreparedNotableBattle discards the script, so End never
// runs): puts a Swap battle's party back, drops a Handicap battle's queued totem boost, and clears any spar, its kind,
// both flags and the quest in progress.
void NotableSwap_OnBattleAborted(void);
// For load validation, when a save says a Swap battle was in progress: clears FLAG_DISABLE_EXP_GAIN and
// FLAG_NO_WHITEOUT. The saved party is the whole one, since no save runs while it is parked. Nothing calls it yet:
// the haunts' load validation (NotableHaunts_OnLoad) clears both flags itself today, and wave 4 wires this in.
void NotableSwap_RecoverOnLoad(void);

// The ace as the player's: the trainer's name as OT (cut to PLAYER_NAME_LENGTH), their gender, and a fixed OT ID per
// character, one bit off if it would equal the player's. Shininess is kept.
void NotableSwap_SetAceOwner(struct Pokemon *ace, u16 trainerId, u8 characterId);
u32 NotableSwap_AceOtId(u8 characterId);

#endif // IS_WAYFARER
#endif // GUARD_NOTABLE_SWAP_BATTLE_H
