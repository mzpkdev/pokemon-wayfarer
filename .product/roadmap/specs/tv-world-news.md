# TV world news

PRD: [TV world news](../prds/tv-world-news.md)
Implemented: No

## Scope

This spec defines the world story that follows the news in a broadcast:
- how the story's kind and subject are picked;
- what each of the four kinds reads and says;
- the saved record behind the rising trainer story.

Where the story sits in a broadcast amends [Televisions](../../specs/televisions.md). Swarms,
news events and programmes keep their own specs. Wayfarer only.

## Behavior

### Place in the broadcast

`EventScript_PokemonNews` (`data/scripts/tv.inc`) calls a new special,
`TvWorldNews_BufferStory`, at `EventScript_PokemonNewsEnd`, so it runs on both the event
and no-event paths. When it returns TRUE, the script shows the story text it buffered;
otherwise nothing is added. The order becomes: swarm, news event, **world story**,
programme. When this lands, the [Televisions](../../specs/televisions.md#a-broadcast)
broadcast list gains this step, and the new special is added to `data/specials.inc`, which
re-pins that file's hashes.

The story uses the same region as the rest of the broadcast, `WildSwarms_PlayerRegion()`.
A map in none of the regions has no story.

### Picking the story

For region `R` and today's day (`DailySlots_GetStampedDay()`):

1. **Rising trainer first.** If the saved deed's region is `R` and it was recorded today
   or yesterday (`TV_RISING_TRAINER_DAYS`, 2), the story is the rising trainer story.
2. **Today's chance.** Otherwise, `roll(DAILY_ROLL_TV_STORY, R, 0) % 100` under
   `TV_WORLD_STORY_CHANCE` (placeholder: 100) means a story airs today.
3. **The kind.** Build the list of kinds that have at least one subject right now, in the
   fixed order trainer sightings, legendary stirrings, harbor report. If it's empty,
   there's no story. Otherwise the kind is entry `roll(DAILY_ROLL_TV_STORY_KIND, R, 0) %
   count`.
4. **The subject.** List the kind's subjects in the fixed order given below. The subject
   is entry `roll(DAILY_ROLL_TV_STORY_PICK, R, kind) % count`.

`DAILY_ROLL_TV_STORY`, `DAILY_ROLL_TV_STORY_KIND` and `DAILY_ROLL_TV_STORY_PICK` are
appended to `enum DailyRollKind`, so existing draws don't change. Nothing about the pick
is saved. Every viewing runs the pick again on the current state, so the story is the
same all day. If its subject stops being true, for example the legendary is driven off
or the trainer joins the player on a walk, the next viewing picks again from what is
still true.

### Trainer sightings

**Subjects:** the open haunts of region `R` (`NotableHaunts_GetOpenHaunts`, filtered on
`NotableHaunt_Get(h)->region`), in catalog order, that pass all three checks:

- a trainer is placed there (`NotableHaunts_GetPlacedCharacter(h)` is not 0);
- that trainer isn't on a walk with the player (`NotableHaunts_GetWalkCharacter()`) and
  isn't the player's partner (`NotableInteractions_PartnerSlot()`);
- the player can reach the haunt. A new catalog field, `reach`, lists the field moves the
  haunt needs from the nearest Pokémon Center: Surf for Seafoam Islands and the Cinnabar
  shore, for example, and none for most. Each move must pass the field's own check for
  using it now ([Badge-free HM field use](../../specs/hm-field-use.md)). Every haunt's
  `reach` is authored with the catalog; a haunt with none needs nothing.

Placement already skips haunts the player's progress doesn't allow (Elite gates, reach
band, story exclusions, the unbeaten Gym rule), so the news adds no other check.

**Text:** `{STR_VAR_1}` is `NotableHaunt_TrainerName(character)` and `{STR_VAR_2}` is the
haunt's `name`:

> Trainer sightings! {STR_VAR_1} has been
> spotted at {STR_VAR_2} today.

It says "spotted", not what the trainer is doing: placement records only that they're
there.

### Legendary stirrings

**Subjects:** the entries of a new static table, `sTvLegendaryStirrings`, whose place is
in region `R` (`WildSwarms_RegionOfMap` on the entry's map), in table order, that pass all
three checks:

- it is available: the entry's own predicate is TRUE (below);
- it isn't resting: its `FLAG_REST_*` is clear (a legendary driven off today rests until
  the next day, as in [Legendaries never faint](../../specs/legendaries-never-faint.md));
- it isn't settled: its caught, defeated or resolved flag or var says it can still be
  met.

Each entry holds the rest flag, the map whose place name is reported, the settled check
and the predicate. The table lists only live Wayfarer encounters, not every script that
starts a legendary battle: retired map copies such as the FRLG caves and Navel Rock also
start them.

| Region | Encounter (place) | Predicate |
| --- | --- | --- |
| Kanto | Mewtwo (Cerulean Cave) | its guard's TR, `WAYFARER_LEGENDARY_TR` |
| Kanto | Articuno (Seafoam Islands), Zapdos (Power Plant) | their own predicates (`WAYFARER_BIRD_CAPTURE_TR`) |
| Kanto | Suicune (Route 25) | `VAR_SUICUNE_ENCOUNTERS` at the Route 25 stage |
| Kanto | Jirachi (Mt. Moon) | its time-of-day window is open now |
| Sevii | Moltres (Mt. Ember) | its Sevii predicate |
| Johto | Lugia, Ho-Oh | `VAR_COMPLETED_LUGIA` / `VAR_COMPLETED_HO_OH` at the encounter stage |
| Johto | Celebi (Ilex Forest shrine) | the GS Ball shrine stage of `VAR_AZALEA_TOWN_STATE` |
| Johto | Moltres (Mt. Silver) | `WayfarerMtSilver_IsMoltresEligible` |
| Johto | Rayquaza (Embedded Tower) | its encounter's own condition |
| Hoenn | Regirock, Regice, Registeel | each chamber's puzzle-completed flag |
| Hoenn | Groudon, Kyogre | `WayfarerHoenn_IsLateLegendaryReady` and the current abnormal-weather spot is the Pokémon's; the place is that route |
| Hoenn | Rayquaza (Sky Pillar) | `WayfarerHoenn_IsLateLegendaryReady` |
| Event island | Latias or Latios (Southern Island) | the Bag holds the Eon Ticket |
| Event island | Mew (Faraway Island) | the Bag holds the Old Sea Map |
| Event island | Deoxys (Birth Island) | `WayfarerCanSailToBirthIsland` |
| Sinjoh | Arceus, the six Regis | `VAR_SINJOH_STORYLINE` and each Regi's own condition |
| Alola | the four Tapus | each shrine's own condition |

The event islands' region comes from `WildSwarms_RegionOfMap`; the table doesn't assume
one.

**Text:** `{STR_VAR_1}` is `WayfarerGetPlaceNameOfMap` of the entry's map:

> Hikers report a strange cry echoing
> from {STR_VAR_1}…

The species is never named.

### Harbor report

**Subjects:** for each port in region `R`, in `sPorts` order, the day sailing and then the
night sailing, when a ship calls then. A new `Ferry_PortRegion(port)` gives each port's
region: Olivine is Johto, Vermilion Kanto, Slateport and Lilycove Hoenn, One and Seven
Island Sevii, Melemele Alola. For a sailing:

- the ship is `Ferry_ShipAt(port, hour)` at hour 12 for the day and 20 for the night, and
  must not be `FERRY_SHIP_NONE`;
- it must not be one of the cases `Ferry_GetPortShip` handles only for the current hour:
  the Slateport berth closed (`VAR_SLATEPORT_HARBOR_STATE` 1), the S.S. Aqua away on a
  Johto start's maiden voyage, or the S.S. Anne's first departure overriding Vermilion.
  The report applies the same checks for the sailing's hour;
- the next port is `Ferry_GetLoopPort(ship, Ferry_GetPortStop(ship, port) + 1)`.

**Text:** `{STR_VAR_1}` is the ship's name, `{STR_VAR_2}` the port's name and `{STR_VAR_3}`
the next port's name. `GetPortName` is exported as `Ferry_GetPortName` so that two names
can be buffered:

> Harbor report: the {STR_VAR_1} calls at
> {STR_VAR_2} today, bound for {STR_VAR_3}.

The night sailing says "tonight". The report doesn't mention the S.S. Ticket, or the ship
the player may be aboard: a boarded ship keeps its own voyage clock.

### Rising trainer

**What counts:** a badge newly held in a region with badges (Kanto, Johto, Hoenn), or a
League stage newly cleared. Trainer Rating never counts: it is global and never shown.

**Saved record:** `struct TvWorldNewsRecord`, appended to the end of SaveBlock3 after
`apricornTrees`, with the block's size assert updated (about 60 bytes are free):

| Field | Size | Meaning |
| --- | --- | --- |
| `badges[3]` | 3 bytes | the last seen badge bits for Kanto, Johto and Hoenn (`GetBadgeStateForRegion`) |
| `stages` | 1 byte | the last seen cleared League stages (`HasClearedCircuitStage`) |
| `deedKind` | 1 byte | none, badge or League |
| `deedRegion` | 1 byte | the region it belongs to |
| `deedDetail` | 1 byte | the badge index, or the League stage |
| `seeded` | 1 byte | 0 until the snapshot has been taken once |
| `deedDay` | 2 bytes | the day it was recorded |

**Recording:** on every map load (with `DailySlots_OnMapLoad`), the current badge bits and
cleared stages are compared with the snapshot:

- If `seeded` is 0 (a new game, or a save from before this feature), the snapshot is
  taken and no deed is recorded. Old saves never report earlier deeds.
- A newly set badge or stage becomes the deed, dated today. If several appear at once, the
  last one in region, badge and stage order wins.
- Then the snapshot is updated.

Recording happens when the change is noticed, which is the next map load after the badge
or win, the same day in practice.

**Region and text:** a badge's region is its own. A League stage's region is the region
of that stage's League in the [League circuit](../../specs/wayfarer-interregional-league-circuit.md).
A static table gives each region's eight badge names and Gym towns. `{STR_VAR_1}` is the
Gym town and `{STR_VAR_2}` the badge name:

> Big news from the {STR_VAR_1} GYM!
> A young trainer named {PLAYER} has won
> the {STR_VAR_2}!

For a League stage, `{STR_VAR_1}` is the League's name:

> Big news from the {STR_VAR_1}! A young
> trainer named {PLAYER} has won it all!

### Text

The story's pages follow the news's line width. On the event path, "In other news…" has
already been shown, so the story starts straight away. On the no-event path, the story
opens with "In other news…" first.

### Tunables

| Name | Placeholder | Meaning |
| --- | --- | --- |
| `TV_WORLD_STORY_CHANCE` | 100 | percent of days a region airs a world story, when one is available |
| `TV_RISING_TRAINER_DAYS` | 2 | days, counting the deed's day, that a region leads with the player's deed |

## Open questions

- Each Sinjoh Regi's and each Tapu's unlock condition, and every table entry's settled
  flag, are to be confirmed against their scripts before the table is written.
- Whether the rising trainer story should also air in other regions (see the PRD).

## References

- `data/scripts/tv.inc`, `src/wayfarer_news_events.c` (the pattern for a buffered
  report), `src/wayfarer_daily_slots.c`, `src/notable_haunts.c`,
  `src/notable_haunt_talk.c`, `src/legendary_rest.c`, `src/wayfarer_ferry.c`,
  `src/wayfarer_persistence.c`, `src/league_circuit.c`.
- [Notable haunts](../../specs/notable-haunts.md), [Daily world slots](../../specs/daily-world-slots.md#deterministic-draws),
  [S.S. ferries](../../specs/ss-ferries.md).
