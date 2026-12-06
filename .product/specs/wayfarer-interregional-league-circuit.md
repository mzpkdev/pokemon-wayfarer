# Wayfarer interregional League circuit

PRD: [Wayfarer interregional League circuit](../prds/wayfarer-interregional-league-circuit.md)
Implemented: Yes

The runtime uses one persisted circuit stage identity for FRLG Indigo, Sevii
Masters, and Hoenn. Regional Champion flags are projections of committed league
wins rather than the source of circuit progression. Which league calls, who
fields each lineup, admission, order, replays, and the run lifecycle are the
[Leagues](leagues.md); this spec owns the circuit around them.

## Scope

This specification owns:

- global badge aggregation;
- the circuit stage identities and first-league-win recording;
- shared Kanto/Johto Champion recognition from Indigo;
- the Seven Island battle-house entrance and HNS room-chain reuse;
- Trainer Card circuit presentation; and
- Red's circuit-completion admission at Mt. Silver.

Regional badge awards, local stories, ordinary travel, wild populations,
regular trainer scaling, Gym scaling, and league lineups and levels remain with
their owning specifications ([Leagues](leagues.md),
[Notable trainers](notable-trainers.md)).

## Circuit identities

A circuit-stage identity is distinct from `enum Region`:

```text
CIRCUIT_STAGE_INDIGO
CIRCUIT_STAGE_MASTERS
CIRCUIT_STAGE_HOENN
```

Region identifies map and story provenance. Circuit stage identifies
first-league-win state, reward, and presentation. The Masters maps resolve to
Sevii/Kanto for ordinary regional systems and to `CIRCUIT_STAGE_MASTERS` only
while dispatching the event.

The three stages are:

| Stage | Location | Rooms |
| --- | --- | --- |
| Indigo | FRLG Indigo rooms | Lorelei's, Bruno's, Agatha's and Lance's halls, then the Champion's Room |
| Masters | Seven Island battle house into HNS rooms | Will's, Koga's, Bruno's and Karen's halls, then the Champion's Room |
| Hoenn | Emerald League rooms | Sidney's, Phoebe's, Glacia's and Drake's halls, then the Champion's Room |

Red at Mt. Silver requires all three first league wins. Red is not a circuit
stage and does not create a run record.

## Global badges

The global count is derived without separate mutable storage:

```text
globalBadges = kantoBadges + johtoBadges + hoennBadges
```

Each regional count is between zero and eight. Re-reading an earned badge or
re-running its award script cannot increase the result. Regional displays and
story checks keep badge identity and origin.

All twenty-four badges are obtainable with zero league wins. Initial Gym entry,
reward-bearing Leader battles, and deferred badge awards never read a league-win
cap. Eight, sixteen, or twenty-four badges with no league wins are valid states.

Coherent local prerequisites exist, including Jasmine's medicine errand,
Misty's Power Plant and Route 25 sequence, Juan's weather story, and Norman's
Wally tutorial. Clair has no badge requirement: the Blackthorn gym boy never
blocks the Gym, and Clair and the Dragon's Den work with zero other badges.
Prerequisites recognize already-satisfied facts on revisit and do not depend on
an exact global badge count.

The Johto Rocket takeover reads no badge at all. It starts only when the player
follows the Rocket scout outside the Goldenrod Radio Tower (see
[Johto independent story beats](johto-independent-story-beats.md)). Whitney and
Clair's deferred rewards are reachable and once-only at every global badge count
and circuit state. Wattson's New Mauville relocation requires the Dynamo Badge
and TM Shock Wave, and reads no other Gym. Initial-badge protections hold for
Chuck, Giovanni or the selected Viridian owner, Clair, and Blaine.

Victory Road's corridor never depends on Silver. He is a talk-to object in the
alcove beside the 1F lane at `(27-29,7)`, shown to Johto-origin players while
his chapter 10 battle is playable. The lane has no coordinate trigger, so
crossing it writes no story state; declining or losing his battle leaves the
corridor passable and his offer available.

## Opening and travel

Every opening (Johto, Hoenn and Kanto) initializes zero badges, no league wins,
no regional Champion/game-clear result, and TR 0.

The [S.S. ferries](ss-ferries.md) are the route between regions. Each start
gets the S.S. Ticket its own way. For a Johto start, the S.S. Aqua maiden voyage
awards the Ticket during its reunion flow and reaches state 8 on arrival at
Vermilion. A Kanto start gets it from Bill on Route 25, and a Hoenn start at the
Slateport gangway. Neither has a maiden voyage.

Numbered Sevii-island service is available from Vermilion independently of
badges, league wins, the Rainbow Pass, Bill, Celio, the National Pokédex,
Trainer Tower, or a Sevii quest. The Masters entrance is the only part of Seven
Island that depends on the player's league state.

Every league is reachable from every threshold-badge location without another
badge, the league win being pursued, or an unrelated local story. Completion,
loss, or voluntary exit returns the player to a location connected to the wider
travel network.

## Indigo League

The existing maps and their linked layouts, scripts, audio, and tilesets are:

```text
PokemonLeague_LoreleisRoom_Frlg
PokemonLeague_BrunosRoom_Frlg
PokemonLeague_AgathasRoom_Frlg
PokemonLeague_LancesRoom_Frlg
PokemonLeague_ChampionsRoom_Frlg
PokemonLeague_HallOfFame_Frlg
```

Lineups are [Leagues](leagues.md) lineups of [notable
trainers](notable-trainers.md); each opponent fights through a Wayfarer-owned
Trainer ID. Raw FRLG Trainer IDs are source provenance only because they
collide with active HNS IDs, and the active Wayfarer Trainer table is never
indexed with one.

### Wayfarer map and content adaptation

The six FRLG Indigo maps are in the Wayfarer selected-map allowlist and
dependency closure. Only their required layouts, scripts, audio, tilesets,
objects, text, movements, Trainer presentation, and Hall of Fame dependencies
are selected; general FRLG map or campaign content stays disabled.

Under `IS_WAYFARER`, the Indigo Plateau League entrance leads to
`PokemonLeague_LoreleisRoom_Frlg` instead of the HNS Will room. Lorelei's back
warp targets the Wayfarer Indigo lobby at a validated walkable tile, not the
unselected FRLG Pokémon Center. Completion, loss, voluntary exit, invalid-run
recovery, and Hall of Fame return go to the same lobby or another named
connected travel-network location. The six source script tables are available
through narrow Wayfarer-owned entry points, with no broad `IS_FRLG` guards
around unrelated scripts.

The first league win atomically:

1. records the canonical Indigo league win;
2. establishes Champion and game-clear recognition for both Kanto and Johto;
3. performs one FRLG Hall of Fame registration and Champion Ribbon flow;
4. resets Indigo room/run state; and
5. returns the player to the travel network without credits.

Kanto and Johto recognition is projected into both regional helpers, but
neither flag is an independent league win or reward input. Clearing or resetting
unrelated Hoenn content cannot change Indigo. Indigo cleanup runs no second
regional Hall of Fame path.

A replay uses the same rooms. It runs the ordinary victory presentation needed
to leave the chain, but registers no circuit Hall of Fame record, awards no
Champion Ribbon, runs no credits, and changes no first-league-win fact.

## Sevii Masters

### Public entrance

The registered maps are:

```text
SevenIsland_House_Room1_Frlg
SevenIsland_House_Room2_Frlg
```

`SevenIsland_UnusedHouse` has no entrance.

Room 1 is the public Masters House. A `masters` content-domain handler runs the
elderly former Trainer and the box background event, keeping the exterior warp,
map layout, old-woman graphics, coordinates, and local ID. Until the player is
a [Master](sevii-masters.md#master), the caretaker states the immediate
requirement and the box stays closed. For a Master she moves the box and
selects the existing door-open layout. Room 2 is the Masters antechamber and
forwards an admitted run into the HNS room chain. It does not dispatch e-Reader
or visiting-Trainer behavior in Wayfarer; standalone FRLG is unchanged.
Declining, leaving, losing, or abandoning a run changes no first-league-win
state.

### Challenge chain

The HNS maps are:

```text
PokemonLeague_WillsRoom_hns
PokemonLeague_KogasRoom_hns
PokemonLeague_BrunosRoom_hns
PokemonLeague_KarensRoom_hns
PokemonLeague_ChampionsRoom_hns
PokemonLeague_HallOfFame_hns
```

The source maps are `REGION_JOHTO` and `MAPSEC_INDIGO_PLATEAU` in standalone
HNS. Whenever any of the six maps is loaded in Wayfarer, a Wayfarer-only
map-context override applies: ordinary region dispatch resolves to
`REGION_KANTO`, the displayed map section resolves to Seven Island or Masters
Hall, and healing, blackout, Dig, Escape Rope, Pokédex-area, and invalid-run
recovery return through the Masters House rather than the HNS Indigo Plateau
lobby. This context does not depend on a valid active-run record. The Will-room
back warp targets `SevenIsland_House_Room2_Frlg` at a validated walkable tile.
Shared HNS map metadata and standalone HNS behavior are unchanged.

Presentation identifies the opponents as invited Masters. Lance may be described
as a former Champion. The final room is the `Masters Gallery` in Wayfarer
presentation; its map asset and transition role are kept, but regional Hall of
Fame recording, Champion Ribbon award, regional cleanup, game-clear state, and
credits are bypassed.

The first league win atomically:

1. records the dedicated Masters league win and its Gallery win;
2. resets HNS room/run state;
3. returns the player to the Masters House; and
4. leaves Seven Island harbor and all independent Sevii content available.

Masters completion never starts, finishes, or inspects Celio's repair, Lostelle,
Lorelei's Icefall confrontation, Selphy, Tanoby Key, Trainer Tower, Moltres,
the Rocket Warehouse, or another Sevii objective.

### Sevii content ownership

`game/src/data/wayfarer_sevii_maps.json` has a selectable `masters` domain owned
by this specification. It overrides the passive old-woman script, the box event,
and the Room 2 handlers. The manifest names each displaced baseline or passive
record and proves that the exterior warp and return path remain reachable.

The domain may override the existing actor's script and the two maps'
selected map/background handlers. It authorizes no new actor, coordinate change,
layout byte edit, ferry change, or modification to another Sevii domain. It
selects between the existing closed- and open-box source layouts through a
reviewed Wayfarer map-layout predicate; that is a selection, not a layout edit.

## Hoenn League and Red

Hoenn keeps its Emerald room chain, regional Hall of Fame, Champion and
game-clear state, and cleanup. Its first league win records the canonical
Hoenn win; the circuit is complete when all three wins exist, in any order. A
replay grants no additional circuit reward.

Red's Mt. Silver encounter requires `indigoCleared && mastersCleared &&
hoennCleared`. No duplicate Kanto or Johto League result exists. Red's authored
encounter, party, loss/retry, and one-time or repeat behavior are unchanged, and
the circuit adds no Red reward. In Wayfarer his win sets the respawn and the
continue warp to `HEAL_LOCATION_MT_SILVER_HNS` rather than HNS's New Bark home.

### No credits

Wayfarer has no ending. The Emerald Hall of Fame (`hall_of_fame.c`), which
Hoenn's first win and Red use, does not start `CB2_StartCreditsSequence` or
soft-reset in Wayfarer: on exit it warps to `continueGameWarp`, the heal
location `GameClear` set (`HEAL_LOCATION_EVER_GRANDE_CITY_POKEMON_LEAGUE`
for Hoenn, `HEAL_LOCATION_MT_SILVER_HNS` for Red, each the Fly spot outside the
building), as Indigo's FRLG Hall of Fame already warps to the Indigo Pokémon
Center. The continue-warp status stays set until the player's next save, so a
power-off before then resumes at the same spot. Standalone Emerald,
FRLG, and HNS keep their credits.

## Persistent circuit state

Canonical first-league-win state is stored separately from region identity:

```text
indigoCleared
mastersCleared
hoennCleared
```

Hoenn's regional bit may be the canonical Hoenn fact, with one write and one
read authority. Indigo has one canonical saved fact even though completion
projects true into both Kanto and Johto Champion helpers. The Masters has a
dedicated saved fact in the Wayfarer circuit or Sevii state bank.

Canonical league wins are never calculated from a sum of regional Champion
flags. Copied badge totals, reward counts, roster choices, and derived TR are
not stored. New game initializes every league win false.

First-league-win recording is transactional. A failed ceremony, save
interruption, duplicate callback, or return-map load cannot retain a league win
without its reward fact or consume the wrong stage.

## Run lifecycle

An accepted event's run follows [Leagues](leagues.md#active-run-and-dispatch).
Loading an invalid or absent run record inside a circuit room returns the player
to that league's lobby without a league win or reward: Indigo to its League
lobby, Masters to Room 1 of the Seven Island battle house, and Hoenn to its
native lobby. An out-of-context debug battle may use its authored fallback but
cannot create a circuit run, defeat a room member, or award a league win.

## Trainer Card

The local Trainer Card status view displays:

```text
Badges: NN/24
Indigo League: <state>
  Skill + Kanto/Johto badge
Sevii Masters: <state>
  Skill + both league clears
Hoenn League: <state>
  Skill + Hoenn badge
```

The state is `Locked`, `Available`, `Accepted` (an accepted event waits at that
league) or `Cleared`. After all three are won, `Circuit complete` is appended.
Red does not occupy a fourth status row.

Opening, badge awards, qualification, Hall of Fame returns, and unrelated Sevii
interactions produce no automatic circuit announcements. League dialogue may
state its immediate unmet requirement. Masters dialogue does not call the event
a League, call its winner Champion, or claim Lance is current Indigo Champion.

## Kanto story ownership

The FRLG Kanto story port assigns the Earth Badge to Giovanni after its named
Rocket finale: exactly one initial Earth Badge. Blue is Indigo Champion for
every origin and a personal rival only for Kanto-origin players.

The [Viridian finale specification](frlg-kanto-viridian-finale.md) selects the
full FRLG Gym, Giovanni's permanent departure, and no Blue successor or Gym
rematches. Blue's Dojo battle unlocks on the committed first Indigo Champion
victory, including when Indigo precedes Giovanni. A battle start or loss does
not unlock it. This reads Indigo's canonical first-league-win fact and adds no
circuit reward. Blue's Dojo visibility is projected from
`HasCommittedFirstIndigoVictory()` on each Dojo entry; league commit and Hall of
Fame rollback never touch the Dojo flag, so a rolled-back first victory leaves
Blue hidden.

## Validation

### Static and mechanics coverage

1. Global badge totals 0 through 24 from every regional distribution, and
   duplicate badge awards rejected.
2. Stage identity independent of region: Masters maps are Sevii/Kanto for
   ordinary systems while their battles dispatch as the Masters.
3. Indigo projects both Kanto and Johto Champion recognition while adding one
   canonical league win. The Masters changes neither regional Champion state.
   Hoenn changes only Hoenn's regional result.
4. Transactional first-league-win recording, duplicate ceremony callbacks, and
   interrupted returns.
5. Trainer Card text and states for every threshold, first league win, accepted
   event, and circuit completion.

### Map and script coverage

1. Seven Island's battle house is entered from its exterior warp before and
   after the player is a Master, and its return warp and island services stay
   reachable.
2. The old woman and box use exact retained source identities, and the
   `masters` domain conflicts with no story, regular trainer, or Tower record.
3. The closed box, each refusal, accepted admission, the Room 2 transition,
   every HNS room, the Masters Gallery, loss at every opponent, voluntary exit,
   blackout, save/load, invalid-run recovery, first-league-win return, and
   replay.
4. No e-Reader or visiting-Trainer route is reachable in Wayfarer, and
   standalone FRLG keeps its source behavior.
5. FRLG Indigo and Emerald Hoenn run equivalent run-lifecycle cases, with one
   Hall of Fame registration where required and none at the Masters.
6. No league win or Red runs credits: Indigo's and Hoenn's first clears and
   Red's win return the player to the world at the league or Mt. Silver after
   the Hall of Fame, and the Masters returns to the Masters House.
7. After all three clears, Red can be reached and battled at Mt. Silver; before
   each missing clear the encounter stays unavailable without changing the rest
   of Mt. Silver.

### Regional journey coverage

A Johto-start journey collects all twenty-four badges with zero league wins,
including mixed regional order, deferred Whitney and Clair rewards, the selected
Viridian badge owner, Wattson's relocation with and without Norman's badge, and
the Goldenrod scout's takeover start with no badges, then clears Indigo, the
Masters, and Hoenn and reaches Red. A Hoenn-origin journey covers the leagues
without the maiden voyage.

If shared engine or source scripts change, standalone Emerald, FireRed,
LeafGreen, and HNS are compiled and their native League and Seven Island
behavior stays intact. Map-version builds run serially because generated map
files are shared.

## References

- [Product requirements](../prds/wayfarer-interregional-league-circuit.md)
- [Leagues](leagues.md)
- [Runtime foundation](wayfarer-runtime-foundation.md)
- [Sevii content overlay](sevii-content-overlay.md)
- [Sevii Trainer Tower](sevii-trainer-tower.md)
- [FRLG Kanto story port](../prds/frlg-kanto-story-on-hns-maps.md)
- [Trainer Rating party progression](trainer-rating-party-progression.md)
