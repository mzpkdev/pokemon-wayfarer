#ifndef GUARD_NOTABLE_MOVES_H
#define GUARD_NOTABLE_MOVES_H

#include "notable_trainers.h"

#define MAX_NOTABLE_MOVE_POOL 32

struct TrainerMon;

// Apply the shared evolution-level table's downward rule to the authored species.
u16 StepDownSpeciesToLevel(u16 species, u8 level);
// The haunts spec's forward rule for a traded POKéMON: from the species it was traded as, follow each next
// evolution whose evolution level (the game's, or the shared table's) is at most the level. At a branch it takes
// the first evolution whose gender condition the personality's gender meets, ignoring every other condition; an
// evolution with no level never happens. It never steps down.
u16 EvolveSpeciesForwardToLevel(u16 species, u8 level, u32 personality);

// The edge into a species for the wild stage rules: its non-baby predecessor and the
// level that edge evolves at (0 if the shared table has none). SPECIES_NONE for a line's first stage.
u16 GetSpeciesStepDownPredecessor(u16 species, u8 *evolutionLevel);
bool32 IsBabySpecies(u16 species);
// The earliest stage a species' pre-evolutions reach, baby forms included: ZUBAT for CROBAT, PICHU for RAICHU. A form
// with no pre-evolution of its own goes through its base form: DARUMAKA for Zen Mode Darmanitan.
// Two species with the same root are one family.
u16 GetSpeciesFamilyRoot(u16 species);
// The lowest known evolution level among a species' evolutions; 0 if it has none.
u8 GetSpeciesLowestEvolutionLevel(u16 species);

// Members remain indexed by their stable roster slots. Returns FALSE on invalid input.
bool32 ResolveNotableTrainerMoves(struct TrainerMon *members, u8 count, u8 aceMask,
                                  const struct NotableMovePoolEntry *pool, u32 poolCount,
                                  bool32 skipPool);

// A haunt lesson's eligibility (notable-haunts.md "Rewards and claims"): the move pool's rule for an
// entry with a from level, at any level. A level-up move of the species or an earlier form, a
// TM/tutor move of the species, or an egg move of the line's base species.
bool32 CanSpeciesLearnNotableLessonMove(u16 species, u16 move);
// The first move in the trainer's move pool that the species can learn and isn't among knownMoves
// (MAX_MON_MOVES entries); MOVE_NONE if none.
u16 GetNotableLessonMove(const struct NotableTrainer *trainer, u16 species, const u16 *knownMoves);

#endif
