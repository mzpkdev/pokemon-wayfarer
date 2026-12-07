# Trainer Rating party progression

Implemented: Yes
Specification: [Party progression](../specs/trainer-rating-party-progression.md), [Trainer Rating lifecycle](../specs/player-trainer-rating.md#trainer-rating-lifecycle)

## Intent

Keep the world's difficulty tied to how far the player's career has come, while
limiting how quickly an underqualified Trainer can command a high-level
Pokémon. One global Trainer Rating (TR) gives every region in Wayfarer the same
progression baseline. How TR is earned is in
[Player Trainer Rating](player-trainer-rating.md); wild Pokémon levels are in
[Wild encounters v2](wild-encounters-v2.md). This document covers the level
cap and what it governs.

## Design

TR is a persistent progression value that never decreases: the game never
lowers a saved TR. A new Wayfarer game starts at 0.

TR maps to a level cap. The cap is soft, and always will be: a Pokémon at or
above it receives half the numerical experience it would otherwise earn, so
training past the cap is slower but never blocked. Wayfarer's own rules never
add a hard cap; a hard limit exists only as the opt-in Level Cap challenge
option the player chooses. The cap also controls
whether a high-level Pokémon obeys its Trainer. Raising TR raises the cap, so a
Pokémon that disobeyed can become obedient.

The cap rises with every badge, from Lv 15 at the start to Lv 35 at eight
badges, Lv 50 at sixteen and Lv 75 with all 24 badges, and league wins do not
raise it. Levels 75 to 100 are for training past the soft cap. The exact curve is in the
[party progression specification](../specs/trainer-rating-party-progression.md#level-cap-curve).
It is separate from the wild level curve, so either can be tuned without
silently changing the other.

## Balance

The level cap should slow over-levelling without making a long-term partner
unreliable. A same-OT Pokémon first obtained within the Trainer's cap remains
obedient if it later grows beyond the cap, even though its experience gain
slows. A same-OT Pokémon obtained above the cap may disobey until the cap covers
its met level. A foreign-OT Pokémon may disobey whenever its current level is
above the cap.

### Party progression

A Pokémon whose current level is at or above the level cap receives half of its
otherwise-awarded covered numerical experience. Exp. Candy and Rare
Candy bypass the level cap: Exp. Candy grants its full displayed numerical award
and Rare Candy grants its normal level increase. The party-progression technical
specification defines the remaining covered experience sources, exact ordering,
threshold crossing, and rounding.

Obedience uses the Pokémon's ownership and acquisition history:

- A same-OT Pokémon checks the level at which it was met against the current
  level cap.
- A foreign-OT Pokémon checks its current level against the current level cap.
- A Pokémon exactly at the cap obeys.
- Eggs obey.

The missing-badge catch penalty stays active. Wild level scaling, the catch
penalty, experience reduction, and obedience each keep their distinct purpose.

## Boundaries

- Wild scaling covers only ordinary wild encounter profiles; the rules are in
  [Wild encounters v2](wild-encounters-v2.md).
- TR uses the existing save-block layout and is stored as a high-water value
  that no read lowers.
- Standalone builds keep their existing progression.

## Later

Not built yet: see [roadmap](../roadmap/prds/player-trainer-rating.md).

## References

- [Trainer Rating lifecycle](../specs/player-trainer-rating.md#trainer-rating-lifecycle)
- [Party progression technical specification](../specs/trainer-rating-party-progression.md)
- [Player Trainer Rating](player-trainer-rating.md)
- [Wayfarer interregional League circuit](wayfarer-interregional-league-circuit.md)
