# Wild double battles

Implemented: Yes
Specification: [Wild double battles](../specs/wild-double-battles.md)

Applies alongside [Wild encounters v2](wild-encounters-v2.md), which owns the
tables and levels the two Pokémon come from.

## Intent

Now and then two wild Pokémon come out at once, as in later games. It makes
grass and water feel busier, puts a second party Pokémon to work, and gives a
place's rarer Pokémon a second chance to show up.

## Design

- About one ordinary wild encounter in ten is a double battle: in grass, while
  surfing, and from a smashed rock.
- Both Pokémon come from the same place's table, at its usual levels. Either can
  be any species the place has, so a double can hold two of the same kind.
- A double needs two party Pokémon that can fight. With only one, every
  encounter stays single.
- As in Diamond and Pearl, a Ball can't be aimed while both Pokémon are
  standing: knock one out, then catch the other.

## Boundaries

A double never replaces a battle that has its own rules. These stay single:

- Fishing, roaming Pokémon, mass outbreaks, and scripted, static and gift
  encounters.
- Safari Zones and the Bug-Catching Contest.
- Pokémon Tower's ghosts while the player has no Silph Scope.
- Trainer-only encounters (no party).
- Runs with the Nuzlocke or One-Type challenge on, whose catch rules judge one
  Pokémon per encounter.

Repel and Keen Eye still judge the first Pokémon, which decides whether the
encounter happens at all.

## References

- [Wild double battles specification](../specs/wild-double-battles.md)
- [Wild encounters v2](wild-encounters-v2.md)
