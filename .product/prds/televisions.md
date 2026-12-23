# Televisions

Implemented: Yes

Specifications: [Televisions](../specs/televisions.md),
[News events](../specs/news-events.md),
[TV programmes](../specs/tv-programmes.md),
[TV world news](../specs/tv-world-news.md)

All numbers are tunable.

## Intent

A television is a small daily habit: checking one tells you what's different about the
world today and points you at places you weren't planning to visit. Every TV in every
region plays the same broadcast from the first day of the game, so no region's sets are
better than another's and none stays dark until the story says so.

## Design

- **Every TV opens with POKéMON NEWS:** today's [swarm](daily-swarms.md) in the region
  the TV is in. On a day with none, it says so.
- **Then the region's news event, if one is on or coming up.** A news event is a one-day
  sale or service day in one region. On about one day in five a region with events has
  one. It's on all day whether or not you watch, and the region's TVs announce it from two
  days before.
- **Then one story about the region:** a well-known trainer seen nearby, a rumour of a
  legendary's cry, or a ship calling at a port. For two days after you win a badge or a
  League, every TV in every region leads with that instead. See
  [TV world news](tv-world-news.md).
- **The news is local.** A TV never reports another region's swarms, events or stories:
  they'd need a long trip to reach, so the news sticks to what's around you. Your own wins
  are the one exception: your fame travels.
- **Then one programme, if one is on the air:** Gabby and Ty's, an interview you gave, or
  another of your own shows from the original game. One airs on each visit to a map, on any
  TV.
- **You can watch as often as you like.** The news only changes with the day, when the
  world story stops being true, and when an event's message turns to "ends today" at
  20:00.
- **No region is special.** TVs, events and programmes follow the same rules everywhere;
  only each region's lists differ.

### Hoenn's events

| Event | On its day |
| --- | --- |
| Energy Guru's sale, Slateport | His vitamins are half price. |
| Game Corner service day, Mauville | The slot machines pay better, and the second roulette table takes bigger bets. |
| Clear-out sale, Lilycove Department Store | A saleswoman on the roof sells secret base decorations. |
| Blend Master, Lilycove Contest Hall | An expert blends with you and makes much better Pokéblocks, the way to a Gold Pokéblock. |

## Boundaries

- Only Hoenn has news events, so only Hoenn's TVs report one. Sales in other regions are
  on the [roadmap](../roadmap/prds/televisions.md).
- The Blend Master blends only with Hoenn's Champion; his news airs on every Hoenn TV for everyone.
- **No record-mixing shows.** The original game makes shows about what you do (a catch, a
  shopping trip, a shiny Pokémon and others) for a friend's game. Wayfarer doesn't, and
  mixing records leaves TV alone.
- Show texts are the original game's. The Trainer Fan Club's special names Hoenn wherever it
  airs.

## Interactions

- **Scenes on a home TV come first.** The Latias and Latios news flash in Littleroot, and
  the film in Red's house until a Kanto player's first battle.
- **Older saves:** an event or mass outbreak queued by the original game's schedule never
  happens. The world story's record of your newest win takes 12 bytes; a save from before
  it never reports a win from before.

## Playtesting

- Is one event in about five days often enough that the news feels worth checking, and
  rare enough that an event feels special?
- Does two days' notice give time to plan a trip to a sale across the region?
- With news only about your own region, do players miss hearing what's on elsewhere?
