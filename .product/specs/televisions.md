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

1. **POKéMON NEWS.** "It's time for POKéMON NEWS!", then today's
   [swarm](daily-swarms.md#the-days-swarms) in the region the TV is in
   (`WildSwarms_PlayerRegion`, the region of the player's map): the map's name and the stage
   the swarm most often has at the place's current level, as in "ROUTE 36: SMEARGLE are
   swarming today!". When the region has no swarm today, it says "No swarms have been
   reported today. Check in again tomorrow!"
2. **News event.** When the region has an event today or in the next two days, its news as
   [News events](news-events.md#the-news) defines it.
3. **World story.** One story about the region, or the player's own new badge or League
   win, as [TV world news](tv-world-news.md) defines it. "In other news…" opens it when no
   news event came first.
4. **One programme,** when one is on the air and none has aired on this map visit, as
   [TV programmes](tv-programmes.md) defines it.

Other regions' swarms, events and world stories are never reported; the player's own deed
is the one story that airs everywhere. On a map in none of the regions, the news has no
swarm, no event, and no world story other than the player's deed.

Then the screen goes dark. The news is the same on every viewing, except that an event's
message changes at 20:00, and the world story follows what is true when it airs (see
[TV world news](tv-world-news.md#picking-the-story)). It works the same from the first day
of a new game, in every region.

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

- `data/scripts/tv.inc`, `src/tv.c`, `src/wayfarer_swarms.c` (`WildSwarms_BufferReport`), `src/wayfarer_news_events.c` (`NewsEvents_BufferReport`).
