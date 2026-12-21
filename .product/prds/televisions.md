# Televisions

Implemented: Yes

Specifications: [Televisions](../specs/televisions.md),
[News events](../specs/news-events.md),
[TV programmes](../specs/tv-programmes.md)

Not built yet: see [roadmap](../roadmap/prds/televisions.md).

All numbers are tunable.

## Intent

A television is a small daily habit: checking one tells you what's different about the
world today and points you at places you weren't planning to visit. Every TV in every
region plays the same broadcast from the first day of the game, so no region's sets are
better than another's and none stays dark until the story says so.

## Design

- **Every TV opens with POKéMON NEWS:** today's [swarms](daily-swarms.md) in every region,
  your own region first. On a day with none, it says so.
- **Then any news event that's on or coming up.** A news event is a one-day sale or
  service day in one region. On about one day in five a region with events has one. It's
  on all day whether or not you watch, and every TV announces it from two days before.
- **Then one programme, if one is on the air:** Gabby and Ty's, an interview you gave, or
  another show from the original game. One airs on each visit to a map, on any TV, and
  names the right place wherever you watch it.
- **You can watch as often as you like.** The news is the same all day.
- **No region is special.** TVs, events and programmes follow the same rules everywhere;
  only each region's lists differ.

### Hoenn's events

| Event | On its day |
| --- | --- |
| Energy Guru's sale, Slateport | His vitamins are half price. |
| Game Corner service day, Mauville | The slot machines and the second roulette table pay better. |
| Clear-out sale, Lilycove Department Store | A saleswoman on the roof sells secret base decorations. |
| Blend Master, Lilycove Contest Hall | An expert blends with you and makes much better Pokéblocks, the way to a Gold Pokéblock. |

## Boundaries

- Only Hoenn has news events. Sales in other regions are on the
  [roadmap](../roadmap/prds/televisions.md).
- The Blend Master blends only with Hoenn's Champion; his news airs for everyone.
- Shows about what you do (a catch, a shopping trip, a shiny Pokémon and others) still air
  only on a friend's game after mixing records, as in the original. Playing alone you see
  Gabby and Ty, your interviews, Contest shows and a few others.
- Show texts are the original game's. Some name Hoenn or a Hoenn town wherever they air.

## Interactions

- **Scenes on a home TV come first.** The Latias and Latios news flash in Littleroot, and
  the film in Red's house until a Kanto player's first battle.
- **Older saves:** an event or mass outbreak queued by the original game's schedule never
  happens, and no save space is added.

## Playtesting

- Is one event in about five days often enough that the news feels worth checking, and
  rare enough that an event feels special?
- Does two days' notice give time to travel to a sale from another region?
