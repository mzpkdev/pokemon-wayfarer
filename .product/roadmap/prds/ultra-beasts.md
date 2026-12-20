# Ultra Beasts

Implemented: No

Some days a wormhole opens on a route somewhere, and an Ultra Beast stands in
front of it. It is gone by the next day.

## Intent

Ultra Beasts don't belong anywhere. That is the whole idea of them, so they
should not live in ten caves. They turn up on roads the player already knows, in
any region, and the player has a day to get there.

Samson Oak already gives the player one Beast Ball at the end of Alola's story,
saying he isn't sure what it's for. This is what it's for.

## Design

### The chase

1. After Samson Oak's Beast Ball and Trainer Rating 120, a wormhole opens on
   about one in-game day in two.
2. Samson Oak phones and names the place. Without a phone, or to hear it again,
   ask him in his villa.
3. The wormhole stays until the next in-game day, about two hours of play.

There is one wormhole at a time, with one Ultra Beast.

### Where

Ten spots: three in Kanto, three in Johto, three in Hoenn and one in Alola. A
wormhole opens only in regions the player has already visited. The Sevii Islands
have none.

| Region | Spots |
| --- | --- |
| Kanto | Routes 9, 15 and 25 |
| Johto | Routes 44 and 45, Lake of Rage |
| Hoenn | Routes 119, 120 and 123 |
| Alola | Ula'ula Isle |

### Who

Nihilego, Buzzwole, Pheromosa, Xurkitree, Celesteela, Kartana, Guzzlord,
Poipole, Stakataka and Blacephalon. Each wormhole picks one at random from those
not yet caught. Each can be caught once. Once all ten are caught, no more
wormholes open.

Naganadel comes from Poipole, as in the original games.

### Catching one

- They [never faint](../../prds/legendaries-never-faint.md). Driven off, the
  Ultra Beast goes back through and the wormhole closes for the day. It can turn
  up again behind a later one.
- After running, teleporting or losing, the wormhole stays. Come back the same
  day and try again.
- Only catching it is permanent.

### Beast Balls

A Beast Ball works very well on an Ultra Beast. Any other Ball works very badly.
That is already how the game works, but today there is only one Beast Ball.

Samson Oak now refills the player's Bag to five Beast Balls when they visit, once
per in-game day, until all ten are caught.

A Master Ball catches an Ultra Beast for certain, as in the original games. Today
it does not.

## Boundaries

- No new map, quest or character.
- Ultra Space is not a place to visit.
- None of them is needed to complete the Pokédex.
- The Sevii Islands can get spots later.
- No Hall of Fame is needed, in any region.

## Balance

All ten are level 70, like the other late legendaries.

At one wormhole every two in-game days, the whole set takes about 40 hours of
play, if every one is caught the first time. It is meant to run in the
background of a long save, not to be finished in a week.

## Presentation

Samson Oak on the phone, with the place filled in:

> Alola, cousin! It's SAMSON OAK!
>
> A hole has opened in the sky over ROUTE 119!
>
> Something came out of it. It won't stay past today!

In the villa, when the player has room for more Beast Balls:

> I've been busy making these. Take some!

The wormhole is one new sprite, a pale ring of light that stands behind the
Ultra Beast. It does not move and can't be entered.

When the Ultra Beast is caught or driven off:

> The wormhole closed.

## Interactions

- **Clock:** the wormhole follows the same day as the world's daily items. A day
  that ends while the player stands on the route does not take it away in front
  of them. It is gone once they leave the route.
- **Storms:** a [storm](hoenn-storms.md) and a wormhole never share a route.
- **League calls:** a league's call comes first. Samson Oak's waits for it.
- **Pokédex:** they can be registered, but the National Pokédex does not ask for
  them.

## Playtesting

- Is one day in two right, or does the phone become a nuisance?
- Is an in-game day long enough to reach a wormhole in another region?
- Do players go to Samson Oak for more Beast Balls without being told?
- Is the wormhole easy to see when entering each route?

## References

- [Specification](../specs/ultra-beasts.md)
- [Cosmog and Necrozma](cosmog-necrozma.md)
- [Legendaries never faint](../../prds/legendaries-never-faint.md)
