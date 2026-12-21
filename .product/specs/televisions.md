# Televisions

PRD: [Televisions](../prds/televisions.md)
Implemented: Yes

## Scope

This spec defines what a television plays and in which order, what POKéMON NEWS says, the
scenes that replace it, and when a screen is lit. What swarms are belongs to
[Daily swarms](daily-swarms.md), what news events are to [News events](news-events.md),
and what programmes air to [TV programmes](tv-programmes.md).

## Behavior

### A broadcast

Every television that runs the shared TV script (`data/scripts/tv.inc`, `EventScript_TV`)
plays, in order:

1. **POKéMON NEWS.** "It's time for POKéMON NEWS!", then one message for each of today's
   swarms: the region the player is in first, then the others in the order of
   [Daily swarms](daily-swarms.md#the-days-swarms). The message gives the map's name, the
   region, and the stage the swarm most often has at the place's current level, as in
   "ROUTE 36, JOHTO: SMEARGLE are swarming today!". With no swarm anywhere, it says "No
   swarms have been reported today. Check in again tomorrow!"
2. **News events.** For each region with an event today or in the next two days, in the same
   region order, the event's news as [News events](news-events.md#the-news) defines it.
3. **One programme,** when one is on the air and none has aired on this map visit, as
   [TV programmes](tv-programmes.md) defines it.

Then the screen goes dark. The news is the same on every viewing, except that an event's
message changes at 20:00, and it works the same from the first day of a new game, in every
region.

A television with a script of its own shows only that script's lines.

### Scenes

Two televisions show a scene instead of a broadcast:

- the Latias and Latios news flash, in the player's Littleroot house while
  `FLAG_SYS_TV_LATIAS_LATIOS` is set (`CheckForPlayersHouseNews`);
- the film in Red's house in Pallet Town, for a Kanto-origin player before their first
  battle (`PalletTown_RedsHouse_1F_EventScript_KantoTV`). After it, that TV runs the
  shared script.

### The screen

Every screen on a map is lit when the map loads (`UpdateTVScreensOnMap`) and goes dark after
it has been watched. Televisions drawn with FireRed and LeafGreen tilesets have one look,
which doesn't change.

Loading a map also clears the record that a programme has aired
(`WayfarerTvWatchSet(FALSE)`), so each visit can have one programme. That record is one flag
in Hoenn's bank, shared by the TVs of every region.

The original game's mass outbreak doesn't run. One queued in an older save never airs.

## References

- `data/scripts/tv.inc`, `src/tv.c`, `src/wayfarer_swarms.c` (`WildSwarms_BufferNextReport`).
