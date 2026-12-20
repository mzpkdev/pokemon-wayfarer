# Daily swarms and TV news

Implemented: Yes

Specifications: [Daily swarms](../specs/daily-swarms.md)

All numbers are tunable.

## Intent

A route's wild Pokémon are the same every day, so once you know a route there is
little reason to walk its grass again. A swarm gives a route one special day: a
species that doesn't live there fills half the grass, and it's gone tomorrow.

Televisions say where. Every TV in every region shows POKéMON NEWS from the first
day of the game, so checking one is a small daily habit that can point you at a
place you weren't planning to visit.

## Design

- **Each day, about half the regions have one swarm:** Kanto, Johto, Hoenn, the
  Sevii Islands, Alola and Sinjoh. A region never has two.
- **It's a species you don't usually find there,** from a list made for that
  region. On the swarm's route, half the grass encounters are that species.
- **It's as strong as the route.** A swarm follows the same level, stage and Repel
  rules as the route's own Pokémon.
- **It runs whether or not you watch.** You can walk into a swarm by chance.
- **Any TV tells you about all of them,** your own region first: the place, the
  region and the species. On a day with none, it says so.
- **Special events work the same way.** On about one day in five, a region with events
  has one: a sale or a service day. It's on all day whether or not you watch, and every
  TV announces it from two days before.
- **You can watch as often as you like.** The news is the same all day.
- **A programme can follow the news,** on any TV, once per visit: Gabby and Ty's, or an
  interview you gave.
- **No region is special.** Swarms, events and TVs follow the same rules everywhere;
  only each region's lists differ.

## Boundaries

- Swarms are only outdoors, where you meet wild Pokémon on foot: not in caves, on
  water, in Safari Zones or in the Bug-Catching Contest.
- Starters, legendary Pokémon and pseudo-legendary lines don't swarm.
- The four Hoenn events (the Energy Guru's sale, the Lilycove clear-out sale, the
  Blend Master and the Game Corner's service day) still happen only in Hoenn. The
  Blend Master turns away anyone who isn't Hoenn's Champion.
- No sales outside Hoenn, and no swarm tips by phone or radio yet: see
  [roadmap](../roadmap/prds/daily-swarms.md).

## Interactions

- **Scenes on a home TV come first.** The Latias and Latios news flash in
  Littleroot, and the film in Red's house until a Kanto player's first battle.
- **Wild doubles:** a swarm encounter is always a single battle.
- **Nuzlocke and other challenge rules** judge a swarm encounter like any other.
- **Randomized wild Pokémon:** a swarm stays the species the news names.

## Playtesting

- Is one swarm in about half the regions a day often enough to be worth checking?
- Is half the grass enough to find the species without effort, and not so much that
  the route stops feeling like itself?
