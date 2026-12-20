# Alola's strays

Implemented: No

Five more Pokémon from Alola's generation have no source in the game: Type: Null,
Magearna, Meltan, Zeraora and Marshadow. This feature gives each one a home
outside Alola, in a place that already fits it.

## Intent

Alola is four small islands here, and they are already full. These five are lab
experiments, machines and wanderers, so they can turn up anywhere. Each one is a
small surprise in a place the player knows.

## Design

Each one opens on its own, in any order, and can be built on its own. All five
also need Trainer Rating 120.

| Pokémon | Where | When | How |
| --- | --- | --- | --- |
| **Type: Null** | Silph Co., 8F | After Team Rocket has left the building | A gift from the scientist, level 40 |
| **Magearna** | The S.S. Anne, below deck | When the ship is in service, with a first Pokémon that adores you | It wakes up and joins you, level 50 |
| **Meltan** | The Kanto Power Plant, generator room | After the missing Machine Part is returned | A battle, level 50 |
| **Zeraora** | New Mauville, beside the generator | After you shut the generator down for Wattson | A battle, level 70 |
| **Marshadow** | The Battle Tower lobby | After you win the Tower's Silver Symbol from Anabel | A battle, level 70 |

### Type: Null

Silph built it and can't handle it. The scientist on 8F has seen what the player
can do, and asks them to take it. It becomes Silvally by friendship, as in the
original games. If it is lost before that, the scientist offers another.

### Magearna

A box nobody claimed stands in the cabin where a boy shows off his Machoke. It
doesn't move for a stranger. With a first Pokémon whose friendship is 220 or
more, the box opens.

### Meltan

The manager has his generator back, but the bolts keep going missing. Meltan is
on the floor of the same room, eating them.

Meltan can't evolve in the game today, so Melmetal doesn't exist. Use a **Metal
Coat** on Meltan to get Melmetal.

### Zeraora

The generator is off, yet something in the room is still crackling. Zeraora
stores electricity and has come for what's left.

### Marshadow

Marshadow lives in other people's shadows and learns by watching strong trainers.
After Anabel, there is one shadow in the lobby that belongs to nobody.

### Catching the three that fight

They [never faint](../../prds/legendaries-never-faint.md). Driven off, they rest
until the next in-game day. Only catching one is permanent.

## Boundaries

- No new map, item or quest. The people and places are already there.
- Silvally's Memory items are not part of this.
- Gigantamax Melmetal is not part of this.
- No Hall of Fame check is added. The Battle Frontier is reached only after
  Hoenn's League, so Marshadow comes after it anyway.

## Balance

Type: Null and Magearna cost no battle. The story before them is the price, and
for Magearna also the friendship.

Marshadow is the hardest to reach. Anabel first appears at the end of a streak of
35 wins.

## Presentation

The 8F scientist:

> You beat TEAM ROCKET, so let me ask you something.
>
> We made a Pokémon here to fight anything. It never trusted us.
>
> Will you take it?

The box on the S.S. Anne, before and after:

> The label reads: "Whoever is kind."
>
> Nobody has claimed it.

> {Pokémon} nudged the box…
>
> Something inside began to tick!

The Power Plant's manager, while Meltan is there:

> MANAGER: My beloved generator!
>
> But who keeps eating the bolts?

Zeraora, on talking to it:

> The air is crackling. The generator is still off…

Marshadow, on talking to it:

> It's a shadow. There's nobody here to cast it…

## Interactions

- **Pokédex:** Type: Null and Silvally are now needed to complete the National
  Pokédex. The other four and Melmetal are mythical, so it never asks for them.
- **Power Plant:** Zapdos and the old plant do not change.
- **Ferry:** Magearna's box needs the ferry's Trainer Rating and friendship
  habits only. It does not use a cabin host's request.

## Playtesting

- Do players find the box and the 8F scientist without help?
- Does the label on the box hint at friendship clearly enough?
- Do players try a Metal Coat on Meltan?

## References

- [Specification](../specs/alola-strays.md)
- [Legendaries never faint](../../prds/legendaries-never-faint.md)
- [S.S. ferries](../../prds/ss-ferries.md)
