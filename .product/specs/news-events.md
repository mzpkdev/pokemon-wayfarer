# News events

PRD: [Televisions](../prds/televisions.md)
Implemented: Yes

## Scope

This spec defines news events: which day a region has one, what each event does on its
day, and what televisions say about it. Where the event's news sits in a broadcast belongs
to [Televisions](televisions.md), and the draws to
[Daily world slots](daily-world-slots.md#deterministic-draws).

## Behavior

### The day's event

A news event is a sale or service day in one region. The code is
`src/wayfarer_news_events.c`. Every region works the same way: it has a list of events,
which may be empty, and two draws decide each day:

1. `roll(DAILY_ROLL_NEWS_EVENT, region, 0) % 100` under `NEWS_EVENT_REGION_CHANCE` (20): the
   region has an event that day.
2. `roll(DAILY_ROLL_NEWS_EVENT_PICK, region, 0)` modulo the length of the region's list:
   which one.

The regions are those of [Daily swarms](daily-swarms.md#the-days-swarms). A region never has
two events on one day. The event is on all that day, whether or not its news was watched,
and nothing is saved. The news can look ahead because the same draws answer for later days
(`DailySlots_RollAhead`), up to `NEWS_EVENT_NOTICE_DAYS` (2).

An event's effect applies only where the event belongs, through `IsPokeNewsActive`, which
asks both that the event is on today and that the player is in its place.

### The events

Only Hoenn's list has entries. The other regions' lists are empty.

| Event | Where | On its day |
| --- | --- | --- |
| Energy Guru's sale | the Energy Guru's stall in Slateport City | His vitamins (Protein, Iron, Carbos, Zinc, Calcium, HP Up) cost half. The other stalls keep their prices. |
| Game Corner service day | Mauville Game Corner | No slot machine is unlucky: of the twelve, six are Lucky, four Luckier and two Luckiest. On other days six are unlucky (one Unluckiest, two Unluckier, three Unlucky), three Lucky, two Luckier and one Luckiest. The second roulette table takes 6-coin bets instead of 3, so its payouts double. |
| Clear-out sale | Lilycove Department Store rooftop | A saleswoman sells secret base decorations: Mud Ball, both fences, Tire, Breakable Door, Solid Board, Sand Ornament, Stand, Slide, the three TVs, Wailmer Doll and Rhydon Doll. On other days she isn't there. |
| Blend Master | Lilycove Contest Hall, blender 1 | The Blend Master replaces the usual expert. Blending with him uses his name, his berries and his skill, which makes much better Pokéblocks. |

The Blend Master blends only with Hoenn's Champion
(`WayfarerIsCurrentRegionChampionForScript`), as on any day at that blender; anyone else is
turned away. His news airs for everyone. In the minigame, `IsBlendMasterHere` decides
whether the opponent is him: in Hoenn that is his event day.

### The news

For each region with an event today or in the next two days, in the order of
[Daily swarms](daily-swarms.md#the-days-swarms), a broadcast says "And now, the latest from"
the region, then the event's own message from the original game, without its old greeting:

- before the day, the countdown message, with the number of days left;
- on the day before 20:00, the message that it's on;
- on the day from 20:00, the message that it ends today.

Only the region's soonest event is reported.

The original game's schedule, which a battle started and the TV switched on, doesn't run,
and an event queued in an older save never happens. The rooftop man who says TV never
advertises the sale dates keeps his original line.

## References

- [Daily swarms](daily-swarms.md): the regions and their order.
- `src/wayfarer_news_events.c`, `src/tv.c` (`IsPokeNewsActive`, `ShowPokeNewsMessage`).
