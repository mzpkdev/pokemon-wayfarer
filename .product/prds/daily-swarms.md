# Daily swarms

Implemented: Yes

Specifications: [Daily swarms](../specs/daily-swarms.md)

All numbers are tunable.

## Intent

A route's wild Pokémon are the same every day, so once you know a route there is
little reason to walk its grass again. A swarm gives a route one special day: a
species that doesn't live there fills half the grass, and it's gone tomorrow.

Travel in Wayfarer is costly: reaching another region takes ships, changes and a good
part of a day. Each region is home to its own Pokémon, so most swarms bring a visitor
from another region, and a day's swarm saves a trip across the sea and back.

Televisions say where: every TV opens with POKéMON NEWS on its own region's swarm
([Televisions](televisions.md)).

## Design

- **Each day, about half the regions have one swarm:** Kanto, Johto, Hoenn, the
  Sevii Islands, Alola and Sinjoh. A region never has two.
- **It's a visitor or a rarity,** from a list made for that region. About two in three
  swarms are a visitor: a Pokémon that's ordinary in another region and lives nowhere in
  this one. The rest are Pokémon that are rare in the region. On the swarm's route, half the
  grass encounters are that species.
- **It's as strong as the route.** A swarm follows the same level, stage and Repel
  rules as the route's own Pokémon.
- **It runs whether or not you watch.** You can walk into a swarm by chance.
- **A TV tells you about its own region's swarm:** the place and the species. On a day
  with none, it says so. Other regions' swarms aren't on the news; you learn of them by
  watching TV there.
- **No region is special.** Swarms follow the same rules everywhere; only each
  region's list differs.

## Boundaries

- Swarms are only outdoors, where you meet wild Pokémon on foot: not in caves, on
  water, in Safari Zones or in the Bug-Catching Contest.
- Starters, legendary Pokémon and pseudo-legendary lines don't swarm.
- **Visitors are never another region's prizes.** No prowler visits, and neither does a
  Pokémon that's common only in a Safari Zone. A swarm is one species for one day, so the
  rest of a region's Pokémon still need the trip.
- No swarm tips by phone or radio yet: see
  [roadmap](../roadmap/prds/daily-swarms.md).

## Interactions

- **Wild doubles:** a swarm encounter is always a single battle.
- **Nuzlocke and other challenge rules** judge a swarm encounter like any other.
- **Randomized wild Pokémon:** a swarm stays the species the news names.

## Playtesting

- Is one swarm in about half the regions a day often enough to be worth checking?
- Do visitors make players want to see the region they come from, or do they make the
  trip feel less needed?
- Is half the grass enough to find the species without effort, and not so much that
  the route stops feeling like itself?
