#ifndef GUARD_NOTABLE_AI_H
#define GUARD_NOTABLE_AI_H

struct NotableTrainerSnapshot;

u64 ResolveNotableTrainerAi(const struct NotableTrainerSnapshot *snapshot, bool32 speciesRandomized, bool32 doubleBattle);
// A Handicap battle's AI: the trainer's own resolution (Basic and their play style) with every skill tier up to 3
// (Predictive) whatever their TR, one Ace Pokemon, and Omniscient. 0 when the trainer can't be resolved.
u64 ResolveNotableHandicapAi(const struct NotableTrainerSnapshot *snapshot, bool32 speciesRandomized);

#endif
