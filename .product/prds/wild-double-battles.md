# Wild double battles

Implemented: Yes
Specification: [Wild double battles](../specs/wild-double-battles.md)

Applies alongside [Wild encounters v2](wild-encounters-v2.md), which owns the
tables and levels the two Pokémon come from.

## Intent

Now and then two wild Pokémon come out at once, as in later games. It makes
grass and water feel busier, puts a second party Pokémon to work, and gives a
place's rarer Pokémon a second chance to show up. Like the rest of
[Wild encounters v2](wild-encounters-v2.md), it follows geography: roads stay
quick and single, and doubles grow with how remote or hard a place is.

## Design

- An ordinary wild encounter (in grass, while surfing, or from a smashed rock)
  can be a double battle. The chance depends on the place's reach:

  | Reach | Double chance |
  | --- | ---: |
  | Road | 0% |
  | Wilds | 10% |
  | Outlands | 20% |
  | Dungeon | by its difficulty, below |

- A dungeon's chance follows the difficulty it already has for its levels:

  | Dungeon difficulty | Double chance | For example |
  | --- | ---: | --- |
  | Mild | 10% | Union Cave, Sprout Tower, Granite Cave |
  | Mild to moderate | 12% | Pokémon Mansion, Abandoned Ship |
  | Moderate | 15% | Ice Path, Mt. Mortar, Power Plant |
  | Moderate to hard | 18% | Seafoam Islands, Tin Tower, Meteor Falls |
  | Hard | 20% | Victory Road, Whirl Islands, Sky Pillar |
  | Brutal | 25% | Cerulean Cave, Mt. Silver |

- Both Pokémon come from the same place's table, at its usual levels. Either can
  be any species the place has, so a double can hold two of the same kind.
- A double needs two party Pokémon that can fight. With only one, every
  encounter stays single.
- As in Diamond and Pearl, a Ball can't be aimed while both Pokémon are
  standing: knock one out, then catch the other.

## Boundaries

A double never replaces a battle that has its own rules. These stay single:

- Fishing, Headbutt trees, Sweet Scent, roaming Pokémon, mass outbreaks, and
  scripted, static and gift encounters.
- Safari Zones and the Bug-Catching Contest.
- Pokémon Tower's ghosts while the player has no Silph Scope.
- Trainer-only encounters (no party).
- Runs with the Nuzlocke or One-Type challenge on, whose catch rules judge one
  Pokémon per encounter.

Repel and Keen Eye judge both Pokémon. If the second doesn't pass, the first is
fought alone, so a Repel never lets a weaker Pokémon through as the partner.

A shiny among the two counts for the TV's shiny news.

## References

- [Wild double battles specification](../specs/wild-double-battles.md)
- [Wild encounters v2](wild-encounters-v2.md)
