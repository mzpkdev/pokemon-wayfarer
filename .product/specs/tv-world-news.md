# TV world news

PRD: [TV world news](../prds/tv-world-news.md)
Implemented: Yes

## Scope

This spec defines the world story that follows the news in a broadcast:
- how the story's kind and subject are picked;
- what each of the four kinds reads and says;
- the saved record behind the rising trainer story.

[Televisions](televisions.md#a-broadcast) places the story in the broadcast. Swarms, news
events and programmes keep their own specs. Wayfarer only (`src/wayfarer_tv_world_news.c`,
`src/wayfarer_tv_world_legendaries.c`).

## Behavior

### Place in the broadcast

`EventScript_PokemonNews` (`data/scripts/tv.inc`) calls the special `TvWorldNews_BufferStory`
after the news event. It buffers the story and returns its `TV_STORY_*` (`constants/tv.h`),
or `TV_STORY_NONE`. The script then shows that story's text:
- When a news event aired, "In other news…" has already been shown before the event, and
  the story follows the event.
- When none aired, "In other news…" opens the story. With no story, nothing is added.

The story uses the broadcast's region, `WildSwarms_PlayerRegion()`, except the rising
trainer story, which airs everywhere. On a map in none of the regions, only the rising
trainer story can air.

### Picking the story

At each viewing, for region `R` and today's day (`DailySlots_GetStampedDay()`):

1. **Rising trainer first.** If a deed is saved and was recorded today or yesterday
   (`TV_RISING_TRAINER_DAYS`, 2), the story is the rising trainer story, whatever region
   the deed belongs to and whatever `R` is.
2. **The kind.** Of the kinds that have at least one subject right now (`TV_KIND_SIGHTING`,
   `TV_KIND_STIRRING`, `TV_KIND_HARBOR`), the one with the highest
   `DailySlots_Roll(DAILY_ROLL_TV_STORY_KIND, R, kind)` airs. If none has a subject,
   there's no story.
3. **The subject.** Of that kind's subjects, the one with the highest
   `DailySlots_Roll(DAILY_ROLL_TV_STORY_PICK, R, kind * 256 + key)` airs, where `key` is the
   subject's key given under each kind below. Ties go to the lower key.

Every broadcast carries a story whenever one has a subject. `DAILY_ROLL_TV_STORY_KIND` and
`DAILY_ROLL_TV_STORY_PICK` come last in `enum DailyRollKind`, so the older draws are
unchanged. Nothing about the pick is saved.

Picking the highest score, not an index into the list, keeps the story steady through
the day. A subject coming or going changes the story only if it outscores today's story,
or it is today's story. That happens when, for example:
- the legendary is driven off;
- Jirachi's night window opens or closes;
- the abnormal weather moves to another route;
- a placement recompute moves the trainer;
- the player's party gains or loses a field move a way in needs;
- the day sailing leaves at 20:00.

### Ways in

A trainer sighting or a legendary stirring names a place only when the way in is open now.
A way in (`struct TvWayIn`) lists what any way there needs, not counting Fly:

- **Field moves** (`WAY_*`): Surf, Strength, Waterfall, Whirlpool, Dive, Rock Smash.
  - Each one must resolve a party user (`ResolveFieldMoveUser(...) == FIELD_MOVE_USER_FOUND`),
    the field's own check ([Badge-free HM field use](hm-field-use.md)).
  - Dive must also pass `WayfarerIsDiveAuthorizedForMap` on the place's map, not the TV's.
- **At most one story gate** (`enum TvGate`):

| Gate | Open when |
| --- | --- |
| `TV_GATE_CERULEAN_CAVE` | the guard has left the door (`FLAG_HIDE_CERULEANCAVE_GUARD`) |
| `TV_GATE_JOHTO_SAFARI` | the player has met Baoba at the gate (`VAR_SAFARI_ZONE_GATE_STATE` at least 4) |
| `TV_GATE_FRONTIER` | Scott's invitation, which opens the Lilycove charter (`Ferry_IsBattleFrontierInvited`) |
| `TV_GATE_MT_SILVER` | Oak has sent the Reception Gate's Mt. Silver guard away (`FLAG_INDIGOJUNCTION_HIDE_SILVER_GUARD`, at 8 Kanto badges) |
| `TV_GATE_INDIGO` | the Reception Gate's north door: the Kanto guard has gone (`FLAG_INDIGOJUNCTION_HIDE_KANTO_GUARD`, once the Vermilion Snorlax is dealt with), or a Surf user for Route 27's water from Johto |

Where it's unclear what a way needs, it asks for more, so a doubtful story is left out
rather than untrue.

### Trainer sightings

**Subjects:** the haunts open today (`NotableHaunts_GetOpenHaunts`) whose region is `R`. An
explicit table turns `HAUNT_REGION_*` into a region; it doesn't rely on matching numbers.
A haunt is a subject when all three are true:
- a trainer is placed there (`NotableHaunts_GetPlacedCharacter` is not 0);
- that trainer isn't on a walk with the player (`NotableHaunts_GetWalkCharacter`). Placement
  already keeps the player's partner out of haunts;
- its way in is open.

Placement checks the player's progress (Elite gates, the reach band, story exclusions,
the unbeaten Gym rule), but not whether the player can get there. The ways in come from each
haunt's "Reaching it" in [Notable haunts](notable-haunts.md); every haunt not listed needs
nothing:

| Haunt | Way in |
| --- | --- |
| Seafoam Islands, Cinnabar shore, Cianwood shore, Tohjo Falls | Surf |
| Mt. Silver | Surf, the Mt. Silver gate |
| Cerulean Cave | Surf, the Cerulean Cave gate |
| Victory Road, Indigo Plateau, League plaza (Kanto) | Strength, the Indigo gate |
| Johto Safari Zone | Surf, the Johto Safari gate |
| Mt. Pyre, Shoal Cave | Surf |
| Hoenn Victory Road | Surf, Waterfall |
| Battle Frontier | the Frontier gate |
| Ember Spa, Treasure Beach, Resort Gorgeous, Trainer Tower, Akala Forest | Surf |

**Key:** the haunt's catalog number.

**Text:** `{STR_VAR_1}` is `NotableHaunt_TrainerName(character)` and `{STR_VAR_2}` is the
haunt's `name`:

    Trainer sightings! {STR_VAR_1}
    has been spotted at
    {STR_VAR_2} today.

It says "spotted", not what the trainer is doing: placement records only that they're
there.

### Legendary stirrings

**Subjects:** the entries of `gTvLegendaryStirrings` whose region is `R` that pass all four
checks:
- **available:** the entry's predicate is TRUE;
- **not resting:** its rest flag is clear. A legendary driven off today rests until the next
  day ([Legendaries never faint](legendaries-never-faint.md));
- **not settled:** its settled check, when it has one, is FALSE;
- **the way in is open.**

Each entry holds:
- its region, written in the table rather than worked out from the map;
- the map whose place name is reported;
- the way in;
- the rest flag;
- the availability predicate;
- the settled check.

Only live Wayfarer encounters are listed. Retired map copies (the FRLG caves, Navel Rock,
the `_HNS` event islands) also start legendary battles and are left out. Hoenn-source flags
and vars are read through the Hoenn bank (`HOENN_FLAG_ID`, `HOENN_VAR_ID`).

| Region | Encounter (place) | Available | Settled | Way in |
| --- | --- | --- | --- | --- |
| Kanto | Mewtwo (Cerulean Cave) | `WayfarerCeruleanCave_IsMewtwoEligible` | `FLAG_HIDE_MEWTWO` | Surf, Rock Smash, the Cerulean Cave gate |
| Kanto | Articuno (Seafoam Islands) | `WayfarerCoast_IsArticunoEligible` | `FLAG_WAYFARER_FOUGHT_ARTICUNO` | Surf, Strength |
| Kanto | Zapdos (Power Plant) | `WayfarerPowerPlant_IsZapdosEligible` | `FLAG_WAYFARER_POWER_PLANT_ZAPDOS_RESOLVED` | |
| Kanto | Suicune (Route 25) | `VAR_SUICUNE_ENCOUNTERS` at least 6, and not hidden | | |
| Kanto | Jirachi (Mt. Moon) | night (`FLAG_NIGHT_POKEMON` clear), or summoned and not hidden | `FLAG_CAUGHT_JIRACHI` | Surf |
| Kanto | Deoxys (Birth Island) | `WayfarerCanSailToBirthIsland` | battled or defeated | |
| Sevii | Moltres (Mt. Ember) | `WayfarerSevii_IsMoltresEligible` | `FLAG_WAYFARER_SEVII_MOLTRES_RESOLVED` | Surf, Strength |
| Johto | Lugia (Whirl Islands) | `VAR_COMPLETED_LUGIA` at least 2 | `FLAG_CAUGHT_LUGIA` | Surf, Whirlpool |
| Johto | Ho-Oh (Tin Tower) | `VAR_COMPLETED_HO_OH` at least 2 | `FLAG_CAUGHT_HO_OH` | |
| Johto | Celebi (Ilex Forest) | `VAR_AZALEA_TOWN_STATE` 9 with the GS Ball, or at least 10 | `FLAG_CAUGHT_CELEBI` | |
| Johto | Moltres (Mt. Silver) | `WayfarerMtSilver_IsMoltresEligible` | `FLAG_HIDE_MOLTRES` | Surf, Waterfall, the Mt. Silver gate |
| Johto | Rayquaza (Embedded Tower) | always | `FLAG_HIDE_RAYQUAZA` | Surf |
| Hoenn | Regirock (Desert Ruins) | its puzzle is done and the Bag holds the Go-Goggles | Hoenn `0x1BB` | |
| Hoenn | Regice (Island Cave) | its puzzle is done | Hoenn `0x1BC` | Surf |
| Hoenn | Registeel (Ancient Tomb) | its puzzle is done | Hoenn `0x1BD` | Surf |
| Hoenn | Groudon (Routes 114, 115, 116, 118) | `WayfarerHoenn_IsLateLegendaryReady`, and the abnormal weather is on that route | Hoenn `0x1BF` | 114: Surf, Waterfall; 115, 118: Surf; 116: none |
| Hoenn | Kyogre (Routes 105, 125, 127, 129) | the same, for its routes | Hoenn `0x1BE` | Surf, Dive |
| Hoenn | Rayquaza (Sky Pillar) | `WayfarerHoenn_IsLateLegendaryReady` and the Bag holds the Mach Bike | Hoenn `0x1C0` | Surf |
| Hoenn | Latias or Latios (Southern Island) | the Bag holds the Eon Ticket | Hoenn `0x1C8` or `0x1C9` | |
| Hoenn | Mew (Faraway Island) | the Bag holds the Old Sea Map | Hoenn `0x1C7` or `0x1CA` | |
| Sinjoh | Arceus | `VAR_SINJOH_STORYLINE` at least 11, and not hidden | | |
| Sinjoh | Regirock, Regice, Registeel, Regieleki, Regidrago | `VAR_PLATECOUNTER` at least 3, 6, 9, 12, 15, and not hidden | | |
| Sinjoh | Regigigas | `VAR_REGIS_SCANNED` at least 5, and not hidden | | |
| Alola | Tapu Koko, Lele, Bulu, Fini | Samson Oak beaten, and the Tapu isn't hidden or has a flyover | | Koko: none; the others: Surf |

More about the table:
- **Groudon and Kyogre** have one entry per route, each reporting that route. The abnormal
  weather's spots (`VAR_ABNORMAL_WEATHER_LOCATION`) run two per route: 1 to 8 are
  Groudon's, 9 to 16 Kyogre's.
- **Deoxys** is Kanto's because its Seagallop trip leaves from Vermilion. Its map resolves
  to no region in `WildSwarms_RegionOfMap`.
- **A Tapu's battled flag** is also set when it's driven off, so it is no settled check.
- **Where hidden flags meet rest:** a driven-off legendary rests until the day changes, and
  its hidden flag clears on the map load after that. A TV is watched after a map load.

**Key:** the entry's index in the table.

**Text:** `{STR_VAR_1}` is `WayfarerGetPlaceNameOfMap` of the entry's map:

    Hikers report a strange cry
    echoing from {STR_VAR_1}…

The species is never named.

### Harbor report

**Subjects:** for each port in region `R`, the sailings still to come today. Between 8:00 and
20:00 that's the day sailing (hour 12) and the night sailing (hour 20); from 20:00 to 8:00
only the night sailing. `Ferry_PortRegion(port)` gives each port's region:

| Port | Region |
| --- | --- |
| Olivine | Johto |
| Vermilion | Kanto |
| Slateport, Lilycove | Hoenn |
| One Island, Seven Island | Sevii |
| Melemele | Alola |

A sailing's ship is `Ferry_GetPortShipAt(port, hour)`: the ship the berth will offer at that
hour.
- With the Slateport berth closed (`VAR_SLATEPORT_HARBOR_STATE` 1), there's none.
- At Vermilion, while the S.S. Anne's first departure is pending, it's the Anne.
- At Olivine, while a Johto start's maiden voyage is pending, it's the S.S. Aqua.
- Otherwise it's `Ferry_ShipAt(port, hour)`. A ship not in service, such as the Anne before
  her captain's reward, is none.

A sailing with no ship is not a subject. The next port is
`Ferry_GetLoopPort(ship, Ferry_GetPortStop(ship, port) + 1)`. That is also each pending
voyage's destination: the Anne leaves Vermilion for One Island, and the Aqua leaves Olivine
for Vermilion.

**Key:** port × 2, plus 1 for the night sailing.

**Text:** `{STR_VAR_1}` is the ship's name, `{STR_VAR_2}` the port's name and `{STR_VAR_3}`
the next port's name (`Ferry_GetPortName`):

    Harbor report! The {STR_VAR_1}
    calls at {STR_VAR_2} today,
    bound for {STR_VAR_3}.

The night sailing says "tonight". The report doesn't mention the S.S. Ticket, or the ship
the player may be aboard: a boarded ship keeps its own voyage clock.

### Rising trainer

**What counts:** a badge newly held in Kanto, Johto or Hoenn, or a League stage newly
cleared. Trainer Rating never counts: it is global and never shown.

#### Saved record

`struct TvWorldNewsRecord` (12 bytes) is `gPokemonStoragePtr->tvWorldNews`. It is the last
Wayfarer field of PokemonStorage and is cleared by `TvWorldNews_InitNewGame`. SaveBlock3 is
not used, because `apricornTrees` must stay its last field.

| Field | Size | Meaning |
| --- | --- | --- |
| `badges[3]` | 3 bytes | the last seen badge bits for Kanto, Johto and Hoenn (`GetBadgeStateForRegion`) |
| `stages` | 1 byte | the last seen cleared League stages, `1 << CIRCUIT_STAGE_*` (`HasClearedCircuitStage`) |
| `deedKind` | 1 byte | `TV_DEED_NONE`, `TV_DEED_BADGE` or `TV_DEED_LEAGUE` |
| `deedRegion` | 1 byte | the badge's region: 0 Kanto, 1 Johto, 2 Hoenn |
| `deedDetail` | 1 byte | the badge index, or the League stage |
| `seeded` | 1 byte | `TV_RECORD_SEEDED` (0xA5) once the snapshot has been taken |
| `deedDay` | 2 bytes | the low 16 bits of the day it was recorded |
| padding | 2 bytes | |

#### Recording

`TvWorldNews_OnMapLoad` runs on every map load, after the day is stamped and haunts are
placed. It compares the current badge bits and cleared stages with the snapshot:
- If `seeded` isn't `TV_RECORD_SEEDED`, the snapshot is taken and no deed is recorded. This
  covers a new game and a save from before this feature, whatever those bytes held. Old
  saves never report earlier deeds.
- A newly set badge or stage becomes the deed, dated today. If several appear at once, the
  last one in region, badge and stage order wins.
- Then the snapshot is updated.

A deed is recorded at the next map load after the badge or win, which in practice is the
same day.

#### Text

A badge story names the region and the badge (for example "JOHTO" and "ZEPHYR BADGE"):

    Big news from {STR_VAR_1}!
    A young trainer named {PLAYER}
    has won the {STR_VAR_2}!

It names the region, not the Gym town: the Volcano Badge can be won at Cinnabar or in the
Seafoam Islands, and the region is true for both.

A League story names the League: "INDIGO PLATEAU", "SEVII MASTERS" or "HOENN LEAGUE".

    Big news from the {STR_VAR_1}!
    A young trainer named {PLAYER}
    has won it all!

### Text width

Every line fits the 208-pixel message line with the longest value each placeholder can take
and a seven-letter player name. A test holds this for every trainer, haunt, legendary place,
ship, port and League name.

### Tunables

| Name | Value | Meaning |
| --- | --- | --- |
| `TV_RISING_TRAINER_DAYS` | 2 | days, counting the deed's day, that every TV leads with the player's deed |

## References

- `data/scripts/tv.inc`, `src/wayfarer_tv_world_news.c`, `src/wayfarer_tv_world_legendaries.c`,
  `include/wayfarer_tv_world_news.h`, `include/wayfarer_tv_world_legendaries.h`.
- Tests: `test/wayfarer_tv_world_news.c`, `e2e/src/journeys/wayfarer-tv-world-news.e2e.ts`.
- [Notable haunts](notable-haunts.md),
  [Daily world slots](daily-world-slots.md#deterministic-draws),
  [S.S. ferries](ss-ferries.md).
