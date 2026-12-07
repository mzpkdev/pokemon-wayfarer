# Johto Apricorns

Implemented: No

Specification: [Johto Apricorns](../specs/johto-apricorns.md)

## Intent

Kurt of Azalea makes the seven Johto balls (Level, Lure, Moon, Friend, Love,
Fast and Heavy), and Johto is where they come from. In the original games he
made them from Apricorns that grew on trees along Johto's routes. Wayfarer's
base put berry trees in those places instead, and Kurt takes berries. Berries
grow in every region, so his balls can be made from anything picked up anywhere.

Apricorn trees return to Johto, and Kurt makes his balls from Apricorns again.
Apricorns grow only in Johto, so his balls are a Johto specialty: something a
player sails to Johto for, and a reason to walk its routes again later in the
game. Berries stay what they are elsewhere: Kanto's trees, Hoenn's trees, the
Berry Master and Pokéblocks.

## Design

### Apricorn trees

Every berry tree in Johto becomes an Apricorn tree, in the same place. There
are twenty. Each bears one Apricorn of its colour a day, and a picked tree bears
again after the day changes. The seven colours are spread over Johto, about
three trees each, so every ball has its own handful of routes.

Kanto's berry trees stay berry trees. Hoenn's are unchanged.

### Kurt

Kurt makes a ball from one Apricorn of the matching colour, as in the original
games:

| Apricorn | Ball |
| --- | --- |
| Red | Level Ball |
| Yellow | Moon Ball |
| Blue | Lure Ball |
| Green | Friend Ball |
| Pink | Love Ball |
| White | Fast Ball |
| Black | Heavy Ball |

He keeps his current shop: the player picks a ball and a quantity, he takes that
many Apricorns, and the balls are ready at once. He no longer takes berries.
Everything else about Kurt (when he is home, the GS Ball, the Fast Ball he gives
on his return) is unchanged.

### Other sources

- The Bug-Catching Contest's third prize is one Apricorn of a random colour,
  replacing one of the seven berries Kurt used to take.
- Johto's daily item spots keep rolling Apricorns as local finds.

### What Johto says

Lines that told the player Kurt uses berries now say Apricorns: Kurt himself,
the Azalea Pokémon Center woman who explains how balls were first made, Bird
Keeper Bryan on Route 35, and the Violet Trainer School student. The Radio
Tower quiz's question about Kurt's ingredients is answered "yes", and Whitney's
line about getting it wrong is turned around to match.

## Boundaries

- Apricorns only grow in Johto. No tree outside Johto changes.
- No Apricorn Box, Aprijuice or Pokéathlon. Apricorns stay in the Items pocket.
- Kurt makes no new kind of ball, and no ball's price or catch rate changes.
- Kurt does not make the player wait a day; the trees are the daily loop.

## Balance

Twenty trees give up to twenty Apricorns a day, about three of each colour, so a
full walk around Johto makes a few of each ball a day. Daily item spots and the
Bug-Catching Contest add a little more. Before this change any of the seven
common berries, from any region, made a ball.

Johto loses its twenty berry trees, mostly healing berries (Oran, Pecha, Cheri,
Persim, Chesto, Rawst, Aspear, Sitrus, Leppa, Lum). They still grow in Hoenn
and turn up in daily item spots.

## Playtesting

- Do players sail back to Johto for Kurt's balls?
- Is a few of each ball a day enough, or does a favourite ball feel scarce?

## References

- [Daily world slots](../../prds/daily-world-slots.md) and the
  [world items spec](../../specs/world-items.md), for Johto's Apricorn finds
- [Global TR Pokémarts](../../prds/global-tr-pokemarts.md), where Kurt keeps
  his ball exchange
- [Journey milestones](journey-milestones.md), on what makes each region worth a
  trip
