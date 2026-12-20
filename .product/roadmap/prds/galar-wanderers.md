# Galar's wanderers

Implemented: No

Five more of Galar's rare Pokémon: three birds that roam the Sevii Islands, a
young fighter at a karate dojo, and a thief in a forest full of Berries.

## Intent

The Sevii Islands are this game's home for Galar. Each Pokémon here uses something
the game already does: roaming, a gift, and the Bag's Berry pocket.

## Design

All of them need Trainer Rating 120. They are independent, and each part can be
built on its own.

| Pokémon | Where | How |
| --- | --- | --- |
| **Galarian Articuno, Zapdos and Moltres** | Roaming the Sevii Islands | Random meetings, level 60 |
| **Kubfu** | The Fighting Dojo, Saffron City | A gift from Koichi, level 40 |
| **Zarude** | Berry Forest, Three Island | Offer it a Berry, then a battle, level 70 |

### The three birds

The first time the player steps out onto One Island at Trainer Rating 120, three
birds fly over and scatter. From then on each one moves between the islands' wild
areas as the player travels.

They behave like Raikou and Entei. Each one can turn up in place of a wild
Pokémon, runs at the first chance, and keeps its damage until the next meeting.
Driven off, it rests until the next in-game day, healed.

### Kubfu

Koichi runs the dojo. Once the player has beaten him and taken Hitmonlee or
Hitmonchan, he offers Kubfu. Saying no is fine. He asks again next time.

Kubfu evolves into Urshifu, and the item decides which kind:

| Item | Urshifu |
| --- | --- |
| Razor Claw | Single Strike Style |
| Water Stone | Rapid Strike Style |

If Kubfu is lost before the Pokédex has both Kubfu and Urshifu, Koichi offers
another.

### Zarude

A sign in Berry Forest already warns about wild Pokémon that love Berries. Zarude
is the one it means. It sits at the top of the forest and won't fight over nothing.
Give it any Berry, and it wants the rest of the Bag.

The Berry is used up. Each new try costs another.

## Boundaries

- No new map or item.
- The Kanto Articuno, Zapdos and Moltres don't change.
- The Scrolls, Gigantamax Urshifu and Dada Zarude are not part of this.
- No story or Hall of Fame is needed.

## Balance

- **The birds are the long hunt.** Three of them share ten areas, so one is often
  near, and catching it takes several meetings.
- **Kubfu costs no battle.** Beating Koichi is the price.
- **Zarude costs a Berry.** It is a small price that keeps the try deliberate.

## Presentation

On One Island:

> Three strange birds flew overhead!
>
> They scattered across the islands…

Koichi:

> KOICHI: You hit harder than anyone here.
>
> This one wants to learn from you. Will you take KUBFU?

After the gift:

> KOICHI: A RAZOR CLAW teaches one great blow. A WATER STONE teaches many.
>
> You choose its path!

Zarude:

> ZARUDE is staring at your BAG.
>
> Offer it a BERRY?

After a Berry:

> ZARUDE ate it in one bite.
>
> Now it wants all of them!

## Interactions

- **Pokédex:** the three birds, Kubfu and Urshifu are now needed to complete the
  National Pokédex. One Urshifu of either style is enough. Zarude is mythical and
  never needed.
- **Other roamers:** Raikou, Entei, Latias and Latios keep their places. All of
  them can roam at the same time as the birds.
- **Lostelle:** her rescue in Berry Forest doesn't change.

## Playtesting

- Do three roamers in a small region feel exciting or tiring?
- Do players connect the forest's sign with Zarude?
- Does anyone use the wrong item on Kubfu without knowing there was a choice?

## References

- [Specification](../specs/galar-wanderers.md)
- [Legendaries never faint](../../prds/legendaries-never-faint.md)
- [Emerald Lati roaming](emerald-lati-roaming.md)
