# Cosmog and Necrozma

Implemented: No

Alola's story ends when the four Tapus have been met. Samson Oak says thank you
and has nothing more to show. This feature gives it one more chapter: a small
Pokémon to raise, and a dark one that comes for its light.

## Intent

Cosmog is not a Pokémon to hunt. Someone trusts you with it, and you raise it.
Necrozma is the answer to that: it comes only because of what you raised.

Neither has a source in the game today.

## Design

### Cosmog

Talk to Samson Oak in his villa on Melemele Isle. Once the story with the four
Tapus is finished and you have reached Trainer Rating 120, he gives you a
**Cosmog** at level 40.

It grows as in the original games:

| Pokémon | When |
| --- | --- |
| Cosmoem | Level 43 |
| Solgaleo | Level 53, by day |
| Lunala | Level 53, at night |

### Necrozma

Deep in Akala Cave there is a small room with a Solrock on one side and a
Lunatone on the other, a sun and a moon. Walk in with **Solgaleo or Lunala in
your party** and Necrozma is there, between them. It wants the light.

It is level 70. The battle starts with Psychic Terrain already covering the
ground, and the terrain never fades.

It [never faints](../../prds/legendaries-never-faint.md). Driven off, it rests
until the next in-game day. Only catching it is permanent.

### Another Cosmog

One Cosmog becomes either Solgaleo or Lunala, never both. After you catch
Necrozma, Samson Oak has found another Cosmog, and gives you that one too.

Neither one can be lost for good. He finds another if:

- you have not caught Necrozma yet and no longer have any of the family; or
- you have caught Necrozma, have no Cosmog or Cosmoem, and have still never had
  both Solgaleo and Lunala.

## Boundaries

- No new map, item or character.
- Necrozma does not need to be in the story to finish it. The Alola story, its
  surveys, Totems and Tapus do not change.
- Necrozma's fused forms and Ultra Necrozma are not part of this.
- No Hall of Fame is needed, in any region.

## Balance

Level 40 is three levels from Cosmoem and thirteen from the end, with the level
cap near 50 when the gift arrives. Cosmog can do almost nothing in battle, so
raising it is the cost.

Psychic Terrain strengthens Necrozma's Psychic moves and stops moves that would
strike first. It also helps the player's own Psychic Pokémon.

## Presentation

Samson Oak, when the Tapus are done but the rating is too low:

> There's one more thing I'd like to show you.
>
> But see a little more of the world first!

When he gives Cosmog:

> This little one fell out of the sky!
>
> It likes you far more than it likes me. Would you raise it?

When Cosmog has been received and no other news is waiting:

> In AKALA CAVE there's a room with a sun and a moon.
>
> The old stories say something there hungers for light…

When he gives another after Necrozma:

> You won't believe it. Another one!
>
> Raise it under the other sky this time.

When he gives another because the first is gone:

> Another little one fell out of the sky!
>
> Take good care of it, will you?

In Akala Cave, on talking to Necrozma:

> Your Pokémon's light is being drawn toward it…

## Interactions

- **Pokédex:** Cosmog, Cosmoem, Solgaleo, Lunala and Necrozma become obtainable,
  so completing the National Pokédex now needs them. They are on no region's
  home list.
- **Ultra Beasts:** Samson Oak also reports
  [wormholes](ultra-beasts.md). Cosmog comes first when both are waiting.
- **Clock:** day, night and resting follow the in-game clock.

## Playtesting

- Is raising Cosmog from level 40 pleasant or a chore?
- Do players connect the sun and moon room with Solgaleo and Lunala?
- Do they work out that a different time of day gives the other one?

## References

- [Specification](../specs/cosmog-necrozma.md)
- [Legendaries never faint](../../prds/legendaries-never-faint.md)
- [Ultra Beasts](ultra-beasts.md)
