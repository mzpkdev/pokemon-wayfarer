#ifndef GUARD_NOTABLE_EGG_H
#define GUARD_NOTABLE_EGG_H

#include "pokemon_storage_system.h"
#include "constants/notable_egg.h"

struct NotableTrainer;

// Egg sitting's engine (notable haunts spec, Egg sitting and Egg engine). The egg is derived, never stored:
// its species from the trainer's filler slot, its personality from the trainer and their eggs-given count,
// so the outstanding egg is the one at the trainer's current count.

// Where FindNotableEgg found it: a box and position, or the party or the Day Care with a slot.
#define NOTABLE_EGG_IN_PARTY   TOTAL_BOXES_COUNT
#define NOTABLE_EGG_IN_DAYCARE (TOTAL_BOXES_COUNT + 1)

struct NotableEggLocation
{
    u8 box; // a box, NOTABLE_EGG_IN_PARTY or NOTABLE_EGG_IN_DAYCARE
    u8 position;
};

// The egg species: what breeding the filler slot's authored species produces, or SPECIES_NONE.
u16 GetNotableEggSpecies(const struct NotableTrainer *trainer);
// The first move in the trainer's move pool that is an egg move of the egg's species and that the egg
// doesn't know, or MOVE_NONE.
u16 GetNotableEggMove(const struct NotableTrainer *trainer, struct Pokemon *egg);
// The egg's personality: a fixed function of the trainer and the eggs-given count once it is counted (1-15).
u32 GetNotableEggPersonality(u8 characterId, u8 count);
// Builds the character's egg number `count` with the player as OT, never shiny. FALSE if there is none.
bool32 CreateNotableEgg(struct Pokemon *mon, u8 characterId, u8 count);
// The same from a trainer record, the catalog's or a test's.
bool32 CreateNotableEggFrom(struct Pokemon *mon, const struct NotableTrainer *trainer, u8 count);
// Whether the trainer could hand over an egg now: no outstanding egg, below the cap, a filler slot, and no
// Nuzlocke or One-Type run.
bool32 CanNotableTrainerGiveEgg(u8 characterId);
// Looks for the character's outstanding egg or its hatchling; NOTABLE_EGG_GONE with no outstanding egg.
u32 FindNotableEgg(u8 characterId, struct NotableEggLocation *where);

// Script specials. Each takes the character in VAR_0x8004.
bool8 NotableEgg_CanPropose(void);  // VAR_RESULT: TRUE if the proposal may play
u16 NotableEgg_Give(void);          // VAR_RESULT: MON_GIVEN_TO_PARTY, MON_GIVEN_TO_PC or MON_CANT_GIVE
u16 NotableEgg_Find(void);          // VAR_RESULT: a NOTABLE_EGG_* value
bool8 NotableEgg_TakeBack(void);    // VAR_RESULT: TRUE if the egg was removed and settled
void NotableEgg_Settle(void);

#endif // GUARD_NOTABLE_EGG_H
