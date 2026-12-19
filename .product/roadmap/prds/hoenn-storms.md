# Storms over Hoenn

Implemented: No

After Hoenn's weather crisis, a scientist at the Weather Institute reports
droughts and downpours around the region. Each one leads to Groudon or Kyogre.
Once both are caught, the reports stop for good. This feature brings them back
with Tornadus, Thundurus and, at the end, Landorus.

## Intent

Chasing a storm is one of Hoenn's best ideas: a place you know looks different
today, and you have to hurry. It should not end after two catches.

The three storm Pokémon have no source in the game. They belong here: Omega Ruby
and Alpha Sapphire also placed them in Hoenn's skies.

## Design

### The chase

1. Ask the scientist on the Institute's second floor. He names the route where
   the storm is.
2. Get there before it ends. It lasts about 1,000 steps.
3. The Pokémon is in the open, in the middle of the storm. There is no cave.

The storms use eight spots, two each on Routes 114, 115, 116 and 118. These are
where Groudon's cave used to open, or just beside it.

### The three storms

| Pokémon | Storm | When |
| --- | --- | --- |
| Tornadus | A gale, with leaves blowing across the screen | Groudon and Kyogre are both caught |
| Thundurus | A thunderstorm | The same |
| Landorus | A sandstorm, on a route that has no sand | Tornadus and Thundurus are both caught too |

While both Tornadus and Thundurus are out there, each new storm picks one at
random. Landorus keeps those two in line, so it comes only when both are gone.

### Catching one

- They [never faint](../../prds/legendaries-never-faint.md). Driven off, the Pokémon
  takes the storm with it and rests until the next in-game day. A later storm
  brings it back.
- After running or teleporting, the storm goes on. Leave the route and come back
  while it lasts to try again.
- After losing, the storm also goes on, for as many steps as it has left.
- Only catching it is permanent.

### When nothing is out

If the only Pokémon left is resting, the scientist says the sky is calm and to
ask again tomorrow. If Tornadus is resting and Thundurus is not, he reports
Thundurus. Once all three are caught, he gives today's closing line.

## Boundaries

- No new map, item, quest or character.
- Groudon and Kyogre's storms do not change. The new ones never mix with them,
  so they don't make those two harder to find.
- The four sea routes keep their downpours for Kyogre only.
- The Therian forms and the Reveal Glass are not part of this.
- No Hall of Fame is needed, in any region.

## Balance

All three are level 70, like Groudon, Kyogre and Rayquaza.

The scientist already waits for the end of Hoenn's crisis and for Trainer Rating
120. That makes the storms late content, on purpose: the player has just learned
the chase from Groudon and Kyogre.

The weather follows the player into battle. The thunderstorm brings rain, which
helps Thundurus. The sandstorm wears down most teams, but not Landorus.

## Presentation

The scientist first says his usual line, "I track weather patterns over the
HOENN region." Then, for Tornadus:

> Presently, violent winds have been recorded in ROUTE 116.
>
> They keep circling one spot, as if something were leading them…

For Thundurus:

> Presently, a lightning storm has been recorded over ROUTE 116.
>
> It keeps striking around one spot. Lightning shouldn't do that…

For Landorus:

> Presently, a sandstorm has been recorded in ROUTE 116.
>
> But there is no sand there! Where could it be coming from?

When the remaining Pokémon is resting:

> The skies are calm today.
>
> I doubt it's over, though. Please ask me again tomorrow!

On the first floor, the worker who mentions droughts and heavy rain mentions wild
winds and lightning instead.

## Interactions

- **Pokédex:** all three become obtainable, so completing the Pokédex now
  needs them. They are from Gen V, which is on Hoenn's home list, and can be
  caught without leaving Hoenn.
- **Clock:** resting follows the in-game clock, like every other legendary.

## Playtesting

- Do blowing leaves read as a gale, or does Tornadus need a stronger effect?
- Is 1,000 steps enough to reach the far spots without Fly?
- Does Landorus feel like a finale, or like a third repeat?
- Do players who caught Groudon and Kyogre think to ask the scientist again?

## References

- [Specification](../specs/hoenn-storms.md)
- [Legendaries never faint](../../prds/legendaries-never-faint.md)
- [Hoenn independent story beats](../../prds/hoenn-independent-story-beats.md)
