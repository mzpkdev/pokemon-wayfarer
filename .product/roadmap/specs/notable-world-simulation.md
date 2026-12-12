# Notable world simulation (roadmap)

PRD: [Notable world simulation](../prds/notable-world-simulation.md)
Implemented: No

Live doc: [Notable world simulation](../../specs/notable-world-simulation.md).

## Haunts as destinations

Haunts plug in as a second destination kind (the record's reserved `destKind`
value): a routine step can pick a haunt as well as a spot, and haunt placement
becomes the simulation's choice. Haunt-pinned trainers count towards the
occupancy of their haunt's map. Today placement picks the haunt, and a placed
trainer is [Pinned](../../specs/notable-world-simulation.md#who-is-simulated) there.

## The Masters partner

A trainer who is the player's Sevii Masters partner is Away: partner and
travels with the player. Leaving the partner role re-seats the trainer like
leaving a league: they reappear at their home base and pick their next step at
once.

## Momentum

A trainer whose [momentum](../../specs/notable-haunts.md#momentum) is rising is Preparing:
a relax or sightsee step becomes train. Open question: does this make rising
trainers train too often mid-game, when many are rising? Play style or
momentum could also shape dwell lengths.

## Follow-ups and Courier

The [Courier delivery](../../specs/notable-haunts.md#delivery), the
[Egg sitting follow-up](../../specs/notable-haunts.md#the-follow-up) and the
[Courier trail](../../specs/notable-haunts.md#refreshing-the-trail) play wherever the
player finds the trainer, in the haunt talk flow's order. A **stay** is one
Dwelling period at one spot; the record's once-per-stay bits (`stayBits`) clear
when the trainer arrives at a new spot.

The Courier's `{PLACE}` names the recipient's current map: the location name of
the region-map section of their record's node's map, as
[Courier recipients at spots](notable-spots.md#courier-recipients-at-spots)
describes ("CERULEAN CITY", "ROUTE 2"). An away or home-locked recipient is
named by their home base's map, and a pinned one as the haunts spec names a
haunt.

## The in-game clock

A gameplay timer or the [in-game clock](../../specs/in-game-clock.md) drives
ticks between map changes, so dwelling and interiors move while the player
stands still. A clock tick would run the same step 2 of the heartbeat, without
changing the record.

## Saved state for the unbuilt systems

These are specified but not in code, and compete for `PokemonStorage` and
SaveBlock3 with the world state:

| State | Owner | Size | Intended home |
| --- | --- | ---: | --- |
| Reward counters | [Haunts](../../specs/notable-haunts.md#saved-state) | 19 | SaveBlock3 |
| Egg sitting outstanding bits and counts | Haunts | 24 | SaveBlock3 |
| Handicap bits | Haunts | 10 | SaveBlock3 |
| Courier state | Haunts | 2 | SaveBlock3 |
| Open-haunt slots: placement, claim, follow-up, and quest bits (16 × 3) | Haunts | 48 | SaveBlock3 |
| Quest in progress | Haunts | about 2 | SaveBlock3 |
| Masters partner choice and tag selection | [Sevii Masters](../../specs/sevii-masters.md#saved-state) | about 2 | league state |
| Traded-slot records (16 × 40) | Haunts | 640 | `PokemonStorage` |
| Masters lineup: 8 opponents and the partner, at 288 bytes a team | Sevii Masters | about 1,150 more than the five saved teams | `PokemonStorage` |

Adding the twelve face-only trainers (96 bytes, 312 in all) also grows the
world state.

## Later

- **Walking sprites for the face-only trainers:** new 9-frame sheets for the
  13, so they can be simulated with the routines already authored.
- **Surf- and Cut-aware walkers:** walkers that surf, cut, or push boulders in
  view, and Cut and Strength edges in the graph, for trainers whose team can use
  them. Off-screen water edges exist already.
- **Routines into the catalog:** the cycles and favourites live in
  `game/tools/wayfarer_world/routines.json`; they can become catalog values.
- **In-game debug menu:** shows a trainer's record, warps the player to a
  trainer, and forces a heartbeat.
