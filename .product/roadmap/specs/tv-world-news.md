# TV world news

PRD: [TV world news](../prds/tv-world-news.md)
Implemented: No

## Scope

This spec defines the world story that follows the news in a broadcast:
- how the story's kind and subject are picked;
- what each of the four kinds reads and says;
- the saved record behind the rising trainer story.

It amends [Televisions](../../specs/televisions.md) where the story sits in a broadcast and
where the TV rules change (below). Swarms, news events and programmes keep their own specs.
Wayfarer only.

## Behavior

### Place in the broadcast

`EventScript_PokemonNews` (`data/scripts/tv.inc`) calls a new special,
`TvWorldNews_BufferStory`, at `EventScript_PokemonNewsEnd`. That label ends both the event
and no-event paths, so the call runs on both. When it returns TRUE, the script shows the
story it buffered; otherwise nothing is added. The order becomes: swarm, news event,
**world story**, programme.

The story uses the broadcast's region, `WildSwarms_PlayerRegion()`, except the rising
trainer story, which airs everywhere. On a map in none of the regions, only the rising
trainer story can air.

### Changes to the TV rules when this lands

- [Televisions spec](../../specs/televisions.md#a-broadcast): the broadcast list gains the
  world story. The rule "the news is the same on every viewing, except at 20:00" gains a
  second exception: the world story follows what is true at the moment of viewing (see
  [Picking the story](#picking-the-story)). "Other regions' swarms and events are never
  reported" stays; the rising trainer story is the one story that isn't local.
- [Televisions PRD](../../prds/televisions.md): "The news only changes with the day" and
  "The news is local" gain the same exceptions, and "no save space is added" no longer
  holds: the [rising trainer record](#saved-record) is added.
- `TvWorldNews_BufferStory` is added to `data/specials.inc`, which re-pins that file's
  hashes.

### Picking the story

At each viewing, for region `R` and today's day (`DailySlots_GetStampedDay()`):

1. **Rising trainer first.** If a deed is saved and was recorded today or yesterday
   (`TV_RISING_TRAINER_DAYS`, 2), the story is the rising trainer story, whatever region
   the deed belongs to and whatever `R` is.
2. **The kind.** Of the kinds that have at least one subject right now (trainer
   sightings, legendary stirrings, harbor report), the kind with the highest
   `DailySlots_Roll(DAILY_ROLL_TV_STORY_KIND, R, kind)` airs. If none has a subject,
   there's no story.
3. **The subject.** Of that kind's subjects, the one with the highest
   `DailySlots_Roll(DAILY_ROLL_TV_STORY_PICK, R, kind * 256 + key)` airs, where `key` is the
   subject's key given under each kind below. Ties go to the lower key.

Every broadcast carries a story whenever one has a subject. `DAILY_ROLL_TV_STORY_KIND` and
`DAILY_ROLL_TV_STORY_PICK` are appended to `enum DailyRollKind`, so existing draws don't
change. Nothing about the pick is saved.

Picking the highest score, not an index into the list, keeps the story steady through
the day. A subject coming or going changes the story only if it outscores today's story,
or it is today's story. That happens when, for example:
- the legendary is driven off;
- Jirachi's night window opens or closes;
- the abnormal weather moves to another route;
- a placement recompute moves the trainer;
- the player's party gains or loses a field move a way in needs;
- the day sailing leaves at 20:00.

### Trainer sightings

**Subjects:** the haunts open today (`NotableHaunts_GetOpenHaunts`, which lists them in fill
order) whose region is `R`. A haunt's `HAUNT_REGION_*` is turned into a region by an
explicit table, not by matching numbers. A haunt is a subject when all three are true:

- a trainer is placed there (`NotableHaunts_GetPlacedCharacter(h)` is not 0);
- that trainer isn't on a walk with the player (`NotableHaunts_GetWalkCharacter()`).
  Placement already keeps the player's partner out of haunts;
- **the way in is open.** A new catalog field, `wayIn`, names what any way to the haunt
  needs, not counting Fly:
  - field moves (Surf for Seafoam Islands, for example), each passing the field's own
    check for using it now ([Badge-free HM field use](../../specs/hm-field-use.md));
  - a story gate. Cerulean Cave needs its guard gone (`FLAG_HIDE_CERULEANCAVE_GUARD` set),
    because a trainer drawn there before the Masters clear is placed out of the player's
    reach ([Notable haunts](../../specs/notable-haunts.md)).

  A haunt whose `wayIn` is empty needs nothing. Every haunt's `wayIn` is authored with
  the catalog.

Placement checks the player's progress (Elite gates, the reach band, story exclusions,
the unbeaten Gym rule), but not whether the player can get there. `wayIn` covers that.

**Key:** the haunt's catalog `number`.

**Text:** `{STR_VAR_1}` is `NotableHaunt_TrainerName(character)` and `{STR_VAR_2}` is the
haunt's `name` (at most 20 characters):

    Trainer sightings! {STR_VAR_1}
    has been spotted at
    {STR_VAR_2} today.

It says "spotted", not what the trainer is doing: placement records only that they're
there.

### Legendary stirrings

**Subjects:** the entries of a new static table, `sTvLegendaryStirrings`, whose region is `R`,
that pass all four checks:

- **available:** the entry's predicate is TRUE;
- **not resting:** its rest flag is clear. A legendary driven off today rests until the
  next day ([Legendaries never faint](../../specs/legendaries-never-faint.md));
- **not settled:** its caught, defeated or resolved flag or var says it can still be met;
- **the way in is open:** the entry's `wayIn`, with the same meaning as a haunt's.

Each entry holds:
- its region, written in the table rather than worked out from the map;
- the rest flag;
- the map whose place name is reported;
- the settled check;
- the predicate;
- `wayIn`.

The table lists only live Wayfarer encounters. A list built by grepping for battle starts
would be wrong, because retired map copies such as the FRLG caves and Navel Rock also
start legendary battles. Where a predicate already checks the rest flag or the settled
flag (the Articuno, Zapdos and Sevii Moltres predicates do), checking again does no harm.

| Region | Encounter (place) | Predicate | Way in (examples) |
| --- | --- | --- | --- |
| Kanto | Mewtwo (Cerulean Cave) | `WayfarerCeruleanCave_IsMewtwoEligible` | Surf; the guard gone (`FLAG_HIDE_CERULEANCAVE_GUARD`) |
| Kanto | Articuno (Seafoam Islands) | `WayfarerCoast_IsArticunoEligible` | Surf |
| Kanto | Zapdos (Power Plant) | `WayfarerPowerPlant_IsZapdosEligible` | as its map needs |
| Kanto | Suicune (Route 25) | `VAR_SUICUNE_ENCOUNTERS` at the Route 25 stage | |
| Kanto | Jirachi (Mt. Moon) | its time-of-day window is open now | |
| Kanto | Deoxys (Birth Island) | `WayfarerCanSailToBirthIsland` | |
| Sevii | Moltres (Mt. Ember) | `WayfarerSevii_IsMoltresEligible` | |
| Johto | Lugia (Whirl Islands), Ho-Oh (Bell Tower) | `VAR_COMPLETED_LUGIA` / `VAR_COMPLETED_HO_OH` at a stage where the Pokémon waits | Whirlpool for Lugia |
| Johto | Celebi (Ilex Forest shrine) | the GS Ball shrine stage of `VAR_AZALEA_TOWN_STATE` | |
| Johto | Moltres (Mt. Silver) | `WayfarerMtSilver_IsMoltresEligible` | |
| Johto | Rayquaza (Embedded Tower) | its encounter's own condition | |
| Hoenn | Regirock, Regice, Registeel | each chamber's puzzle-completed flag | |
| Hoenn | Groudon, Kyogre | `WayfarerHoenn_IsLateLegendaryReady`, and the current abnormal-weather spot is that Pokémon's; the place is that route | Dive for Kyogre |
| Hoenn | Rayquaza (Sky Pillar) | `WayfarerHoenn_IsLateLegendaryReady` | |
| Hoenn | Latias or Latios (Southern Island) | the Bag holds the Eon Ticket; rest flag `FLAG_REST_LATI_HOENN` | |
| Hoenn | Mew (Faraway Island) | the Bag holds the Old Sea Map; rest flag `FLAG_REST_MEW_HOENN` | |
| Sinjoh | Arceus, the six Regis | `VAR_SINJOH_STORYLINE` and each Regi's own condition | |
| Alola | the four Tapus | each shrine's own condition | |

Deoxys is listed under Kanto because its Seagallop trip leaves from Vermilion. Its map,
`BirthIsland_Exterior_hns`, resolves to no region in `WildSwarms_RegionOfMap`. Southern
Island and Faraway Island are reached from Lilycove and resolve to Hoenn. The `_HNS` rest
flags for those two islands belong to map copies the game doesn't use.

**Key:** the entry's index in the table.

**Text:** `{STR_VAR_1}` is `WayfarerGetPlaceNameOfMap` of the entry's map (at most 16
characters):

    Hikers report a strange cry
    echoing from {STR_VAR_1}…

The species is never named.

### Harbor report

**Subjects:** for each port in region `R` (`sPorts` order), the sailings still to come
today. Between 8:00 and 20:00 that's the day sailing (hour 12) and the night sailing
(hour 20). From 20:00 to 8:00 it's only the night sailing. A new `Ferry_PortRegion(port)`
gives each port's region:

| Port | Region |
| --- | --- |
| Olivine | Johto |
| Vermilion | Kanto |
| Slateport, Lilycove | Hoenn |
| One Island, Seven Island | Sevii |
| Melemele | Alola |

A sailing's ship is worked out the way `Ferry_GetPortShip` does, with the sailing's hour in
place of the current hour:
- with the Slateport berth closed (`VAR_SLATEPORT_HARBOR_STATE` 1), there's no ship;
- at Vermilion, while the S.S. Anne's first departure is pending, it's the Anne;
- at Olivine, while a Johto start's maiden voyage is pending, it's the S.S. Aqua;
- otherwise it's `Ferry_ShipAt(port, hour)`.

None of these overrides depends on the hour, so they apply to both sailings. A sailing
with no ship is not a subject. Before the Anne's captain rewards the player, the Anne is
out of service and `Ferry_ShipAt` gives none for her slots.

The next port is `Ferry_GetLoopPort(ship, Ferry_GetPortStop(ship, port) + 1)`. While one of
the first two overrides is pending, the next port is the overriding voyage's destination.

**Key:** port × 2, plus 1 for the night sailing.

**Text:** `{STR_VAR_1}` is the ship's name, `{STR_VAR_2}` the port's name and `{STR_VAR_3}`
the next port's name. `GetPortName` is exported as `Ferry_GetPortName`, so that two port
names can be buffered at once:

    Harbor report! The {STR_VAR_1}
    calls at {STR_VAR_2} today,
    bound for {STR_VAR_3}.

The night sailing says "tonight". The report doesn't mention the S.S. Ticket, or the ship
the player may be aboard: a boarded ship keeps its own voyage clock.

### Rising trainer

**What counts:** a badge newly held in a region with badges (Kanto, Johto, Hoenn), or a
League stage newly cleared. Trainer Rating never counts: it is global and never shown.

#### Saved record

`struct TvWorldNewsRecord` (12 bytes) is placed in PokemonStorage after its existing
Wayfarer fields, the way the ferry voyage is, and cleared by its own new-game init. It
stays within the block's ceiling in `src/save.c`: about 82 bytes there aren't promised to
anything else. SaveBlock3 is not used, because `apricornTrees` must stay its last field.

| Field | Size | Meaning |
| --- | --- | --- |
| `badges[3]` | 3 bytes | the last seen badge bits for Kanto, Johto and Hoenn (`GetBadgeStateForRegion`) |
| `stages` | 1 byte | the last seen cleared League stages (`HasClearedCircuitStage`) |
| `deedKind` | 1 byte | none, badge or League |
| `deedRegion` | 1 byte | the badge's region |
| `deedDetail` | 1 byte | the badge index, or the League stage |
| `seeded` | 1 byte | `TV_RECORD_SEEDED` (0xA5) once the snapshot has been taken |
| `deedDay` | 2 bytes | the day it was recorded |
| padding | 2 bytes | |

#### Recording

On every map load (with `DailySlots_OnMapLoad`), the current badge bits and cleared stages
are compared with the snapshot:

- If `seeded` isn't `TV_RECORD_SEEDED`, the snapshot is taken and no deed is recorded.
  This covers a new game and a save from before this feature, whatever those bytes held.
  Old saves never report earlier deeds.
- A newly set badge or stage becomes the deed, dated today. If several appear at once, the
  last one in region, badge and stage order wins.
- Then the snapshot is updated.

A deed is recorded when the change is noticed, at the next map load after the badge or
win. In practice that's the same day.

#### Text

A static table gives each region's name and its eight badge names. `{STR_VAR_1}` is the
region's name and `{STR_VAR_2}` the badge's name:

    Big news from {STR_VAR_1}!
    A young trainer named {PLAYER}
    has won the {STR_VAR_2}!

The story names the region, not the Gym town. The Volcano Badge can be won at Cinnabar or
in the Seafoam Islands, and the region is true for both.

For a League stage, a static table gives each stage's League name (at most 16 characters),
so the stage needs no region:

    Big news from the {STR_VAR_1}!
    A young trainer named {PLAYER}
    has won it all!

### Text width

The example texts above are laid out for the longest values each placeholder can take,
with no line over 35 characters, the width of the news's own lines. Each break shown is a
line break; the implementation pages them as the news does (`\n`, then `\p`).

On the event path, "In other news…" has already been shown, so the story starts straight
away. On the no-event path, the story opens with "In other news…".

### Tunables

| Name | Placeholder | Meaning |
| --- | --- | --- |
| `TV_RISING_TRAINER_DAYS` | 2 | days, counting the deed's day, that every TV leads with the player's deed |

## Open questions

- Before the table is written, confirm against their scripts:
  - each Sinjoh Regi's unlock condition, and each Tapu's;
  - every entry's settled flag and `wayIn`;
  - the Lugia and Ho-Oh stages where each Pokémon waits. Both chambers have a story stage
    and a post-story stage.
- The League names to use, measured against the 35-character line.

## References

- `data/scripts/tv.inc`; `src/wayfarer_news_events.c` (the pattern for a buffered report).
- `src/wayfarer_daily_slots.c`, `src/notable_haunts.c`, `src/notable_haunt_talk.c`,
  `src/legendary_rest.c`, `src/wayfarer_ferry.c`, `src/wayfarer_persistence.c`,
  `src/league_circuit.c`.
- [Notable haunts](../../specs/notable-haunts.md),
  [Daily world slots](../../specs/daily-world-slots.md#deterministic-draws),
  [S.S. ferries](../../specs/ss-ferries.md).
