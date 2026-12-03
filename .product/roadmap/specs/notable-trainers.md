# Notable trainers (roadmap)

PRD: [Notable trainers](../prds/notable-trainers.md)
Implemented: No

Live doc: [Notable trainers](../../specs/notable-trainers.md).

## Haunt values

Each catalog entry also authors a **reward pool**, an ordered list of items and
lessons with a from-TR gate each, which pays for finished
[haunt quests](notable-haunts.md#rewards-and-claims). The
[haunt placement](notable-haunts.md#candidates) reads the traveller and aloof
traits, and [Notable haunts](notable-haunts.md#trainer-values) owns what the
buddy slot means there.

## Haunt quests and friendship

A completed haunt [quest](notable-haunts.md#quests) adds +10 friendship, at
most once per placement, and a Stranger can take quests too. A quest's points
come through `NotableFriendship_AddQuestPoints`, which exists and is unused
until quests do. A battle won inside a quest (One on one, Swap battle,
Handicap) counts as the completed quest, not as a battle won. Reaching Friend
through quests hands over the number like any other route.

## Traded slots

The battle snapshot reads the trainer's traded slot, if any, whose rules
[Notable haunts](notable-haunts.md#the-trainers-team-after-a-trade) owns. A
member the player traded into a filler slot takes the slot's species and
evolves forward, never below its traded stage; it draws from the pool like any
filler, but keeps its own ability, nature, and IVs.

## Later

- Calls from notable contacts: random calls, news, and invitations by
  stage.
- Asking a contact to be the Masters partner by phone
  ([Sevii Masters](sevii-masters.md#partner)).
- Notable trainer status for more characters, such as Red.
- Difficulty signposting: in-world hints about who is too strong (Gym guides,
  NPC gossip, a Trainer Card line), since TR is hidden.
- Testable feel targets for playtesting (first Gym winnable with a lightly
  trained team, first league at 8 badges near the level cap, late routes
  harmless to a capped team).
- A definition of the "next Gym's highest/lowest level" cap in an open world.
- Archetypes rolled per save (seeded), and other per-save seeded variation of
  trainers.
- Per-trainer speed multipliers and custom growth curves.
- Weighting TR sources differently for world progress.
- Notable trainers also growing from their own battles.
- Filler pools (weighted picks with seeded variation and gameplay-flag
  modifiers) and authored trade offers that fill filler slots; aces stay
  fixed ([roster influence](trainer-roster-influence.md)). Haunt
  [trades](notable-haunts.md#trade) are the v0 slice.
- Quality scalers beyond Lv 100 (items, IVs/EVs, movesets) with a higher
  ceiling TR, so extra TR stays meaningful; AI skill tiers belong to
  [Trainer AI](../../specs/trainer-ai.md#later).
- Offsets that shrink as TR rises.
- Gym arenas: a fixed field condition for both sides in a Gym battle, from
  the Gym as a place rather than the leader, like the leagues'
  [halls](../../specs/leagues.md#halls).
