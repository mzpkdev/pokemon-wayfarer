# Wayfarer

Implemented: Yes

## Intent

Wayfarer is an **open world**, a **sandbox**, and a **forever save**. Every
feature is designed to fit all three.

- **Open world.** Kanto, Johto, Hoenn, and the lands beyond them share one
  world, open from the start. The player picks a hometown and goes anywhere in
  any order. A road can be blocked, but whole regions never are.
- **Sandbox.** The player sets their own goals. The original stories are
  standalone beats that make sense whenever the player reaches them, and
  badges, leagues, legendaries, and the Pokédex are goals, not a finish line.
  There is no ending: no win rolls credits or closes the game
  ([League circuit](wayfarer-interregional-league-circuit.md#intent)).
- **Forever save.** One save is meant to be played for as long as the player
  likes. The world keeps moving: trainers and items change from day to day
  ([Daily world slots](daily-world-slots.md)), swarms visit a route for a day
  ([Daily swarms](daily-swarms.md)), TVs announce one-day sales
  ([Televisions](televisions.md)), leagues call every season
  ([Leagues](leagues.md)), beaten trainers call for rematches, and an in-game
  clock runs the day ([In-game clock](in-game-clock.md)).

## Design

A feature fits Wayfarer when:

- it works in any regional order;
- it adds goals or keeps the world moving rather than ending something for
  good; and
- it scales with the player's progress (Trainer Rating), never with their
  party's levels, and leaves the level cap soft
  ([party progression](trainer-rating-party-progression.md#design)).

## Boundaries

This document states the product's direction. Each feature's own PRD owns its
rules.

## References

- [Player Trainer Rating](player-trainer-rating.md)
- [Wayfarer interregional League circuit](wayfarer-interregional-league-circuit.md)
- [Journey milestones](../roadmap/prds/journey-milestones.md)
