# Galar's wanderers

PRD: [Galar's wanderers](../prds/galar-wanderers.md)
Implemented: No

## Scope

This specification defines three roamers in the Sevii Islands, the Kubfu gift and
the Zarude encounter. Each of the three parts can ship in its own pull request.
Wayfarer only. No `map.bin` changes.

[Legendaries never faint](../../specs/legendaries-never-faint.md) defines the hold at
1 HP, the flee and the rest, for roamers too.
[Puzzle legendaries](puzzle-legendaries.md) defines the shared rating check, readiness
text and "vanished" line, and the
[Sevii manifest](puzzle-legendaries.md#sevii-content-manifest) and
[Pokédex audit](puzzle-legendaries.md#pokédex) work. Whichever ships first adds them.

### Current Wayfarer behavior

- `ROAMER_COUNT` is 4. `SaveBlock1` keeps room for seven in total, with the other
  three as unused padding. [Emerald Lati roaming](emerald-lati-roaming.md) counts on
  all four: Raikou, Entei, one Kanto Lati and one Hoenn Lati.
- A roamer's location table holds full map IDs, group included. Johto's and most of
  Kanto's maps are in group 0. Kanto's Routes 19 to 21 are in the same group as the
  Sevii Islands, and work today.
- Koichi repeats a "stay and train" line once Hitmonlee or Hitmonchan is taken.
- Kubfu already evolves with a Razor Claw into Single Strike and with a Water Stone
  into Rapid Strike. Mahogany Town's shop sells Razor Claws.
- The sign at 7,27 in Berry Forest warns about wild Pokémon that love Berries.

## Behavior

### State

| Flag | Where | Set | Cleared |
| --- | --- | --- | --- |
| `FLAG_WAYFARER_SEVII_GALAR_BIRDS_STARTED` | Sevii bank, free slots from 208 to 255 | When the three start roaming | Never |
| `FLAG_WAYFARER_SEVII_ZARUDE_RESOLVED` | The same | On capture | Never |
| `FLAG_WAYFARER_SEVII_HIDE_ZARUDE` | The same | By the map's transition script | By the same |
| `FLAG_REST_ZARUDE` | After the last used rest bit | When driven off | By the daily update |

Kubfu needs no flag. The birds' own roamer slots hold their state.

### The three birds

**Capacity.** Raise Wayfarer's `ROAMER_COUNT` from 4 to 7. This uses up the padding,
so the save layout doesn't move. Unused slots in an existing save are zero, which
means inactive. Assert at build time that the count covers every planned roamer: two in
Johto, one in Kanto, one in Hoenn and three in Sevii.

**Table.** Sevii is table 3. Number 2 stays reserved for Hoenn. List the maps by their
full `MAP_*` IDs, not `MAP_NUM`. Nothing else in the roamer code has to change for it.

**Starting.** `OneIsland_Frlg` gains a frame script that runs once per entry, guarded by
an unused `VAR_TEMP_*`:

1. Set the guard variable. This must come first, or the script would run every frame.
2. Stop if the rating is below `WAYFARER_LEGENDARY_TR`, the started flag is set, or
   fewer than three roamer slots are inactive. The next entry tries again.
3. Play the three cries and show the PRD's lines.
4. Add the three with `TryAddRoamer`, at level 60, in the Sevii table.
5. Mark the three as seen in the Pokédex, as Johto's roamers are.
6. Set the started flag.

`WayfarerSevii_FourIsland_RivalTryScene` is the pattern to copy. The map has no script
rows in the Sevii manifest today, so this one is new. FRLG's own frame table there
holds Bill's first visit, and must not come across.

Nothing else in the region starts them. One Island is where the ferry arrives and the
Seagallop leaves.

The Pokédex audit finds roamers through the special that adds them. The species must
be named in `TryAddRoamer` calls inside one special, called from the scene.

**Where they roam.** Every map has grass. All ten are in map group 68:

| From | Next |
| --- | --- |
| Kindle Road | Treasure Beach, Cape Brink, Bond Bridge |
| Treasure Beach | Kindle Road, Cape Brink, Bond Bridge |
| Cape Brink | Kindle Road, Treasure Beach, Bond Bridge |
| Bond Bridge | Cape Brink, Kindle Road, Five Isle Meadow |
| Five Isle Meadow | Memorial Pillar, Bond Bridge, Water Path |
| Memorial Pillar | Five Isle Meadow, Bond Bridge, Ruin Valley |
| Water Path | Ruin Valley, Five Isle Meadow, Sevault Canyon entrance |
| Ruin Valley | Water Path, Memorial Pillar, Sevault Canyon entrance |
| Sevault Canyon entrance | Sevault Canyon, Water Path, Ruin Valley |
| Sevault Canyon | Sevault Canyon entrance, Water Path, Ruin Valley |

Movement, attraction, the one-in-four meeting, fleeing, rest and the flash when one is
near don't change.

At level 60 each bird knows the move made for it: Freezing Glare, Thunderous Kick or
Fiery Wrath.

Roamer battles stay single when a trainer walks with the player. Catching one then
needs the [catch fix](galar-heroes.md#fix-first-catching-beside-a-partner).

### Kubfu

In `SaffronCity_FightingDojo_EventScript_KarateMaster`, after the check that Hitmonlee
or Hitmonchan was taken, offer Kubfu when all of these hold:

- the rating is at least `WAYFARER_LEGENDARY_TR`;
- Kubfu or Urshifu is not registered as caught; and
- the player owns no Kubfu.

Ownership uses the special from
[Cosmog and Necrozma](cosmog-necrozma.md#samson-oak), which looks in the party, the PC
and the Day Care. Whichever ships first adds it. Otherwise Koichi says his present line. Below the rating he doesn't
mention Kubfu.

- **Yes:** `givemon SPECIES_KUBFU, 40`, with the usual nickname prompt. It goes to the
  party, or to the PC when the party is full. With no room in either, say so. The
  offer stays open.
- **No:** end the talk. He asks again next time.

Both Urshifu styles share one Pokédex entry, so either one counts.

### Zarude

Add one `wayfarer_only` object at the end of `ThreeIsland_BerryForest_Frlg`'s
`object_events`:

| Species | Level | Tile | Elevation |
| --- | ---: | --- | ---: |
| `SPECIES_ZARUDE` | 70 | 14,5 | 3 |

It uses its `OBJ_EVENT_GFX_SPECIES` graphics, faces down and does not move. By the
collision data it closes off no tile. The item at 12,5 stays reachable, and Cut isn't
needed to reach it. It is `exploration` content in the Sevii manifest. It is hidden
while resolved or resting. The map has no script rows there today, so it needs a new
transition row.

The chosen Berry is in `VAR_ITEM_ID`, which the Sevii script checker rejects today. Add
it to `TRANSIENT_VARS` in `game/tools/wayfarer_sevii_content/closure.py`.

Interacting:

1. Run the shared rating check. If it fails, show the readiness text and stop.
2. Show the PRD's prompt. No ends the talk.
3. Yes opens the Berry pocket with `Bag_ChooseBerry`, as planting does. Leaving it
   without a choice ends the talk.
4. Remove one of the chosen Berry, show the PRD's lines and play the cry. Prepare the
   battle with `setwildbattle` and start it with `BattleSetup_StartLegendaryBattle`.

| Outcome | Result |
| --- | --- |
| Caught | Set the resolved flag and remove the object |
| Driven off | Start the rest, remove the object and show the shared rest line |
| Ran or teleported | Remove the object and show the shared "vanished" line. It is back on the next map entry |
| Lost or drew | The normal blackout runs. It is there on the next visit |

The Berry is never returned. Zarude is mythical, so it uses
`B_TRANSITION_GRID_SQUARES` and `MUS_VS_MEW`. Add it to
`BattleSetup_StartLegendaryBattle` and `GetBattleBGM`.

### Pokédex

- Remove `dexNotRequired` from Kubfu, Urshifu and the three Galarian birds. Zarude has
  no such mark.
- Run `game/tools/wayfarer_pokedex/obtainability.py --write`, and update the counts
  pinned in `test_obtainability.py`.

### Live documents to update when this ships

- [Legendaries never faint](../../specs/legendaries-never-faint.md): seven roamers.
- [Origin parity](../../specs/origin-parity.md): Koichi's second gift.
- [Sevii encounters](../../specs/sevii-encounters.md): its Scope leaves legendaries to a
  later spec. Link this one.

## Validation

- **Start:** no birds at 119. At 120 the scene plays once on One Island, on arriving by
  ferry, by Fly and out of a building. Reload before and after it. With fewer than
  three free slots, the player keeps control and nothing starts.
- **Seven at once:** start Raikou, Entei, a Kanto Lati, a Hoenn Lati and the three
  birds in several orders. Each one stays in its own region. Starting another region
  never removes a bird.
- **Old save:** load a save from before the change. The four old roamers are unchanged.
- **Roaming:** every listed map can be entered and left by a bird. Meet one in the
  grass and while surfing. The Pokédex area screen shows it in the Sevii Islands.
- **Bird outcomes:** catch, driven off, its own fleeing and a loss. The other two are
  unaffected.
- **Kubfu:** below and at the rating, before and after the Hitmon choice, a full party,
  and a full party and PC. Say No and come back. He offers another after a release, and
  none while one is in the PC or the Day Care, or once both are registered. With only
  Urshifu registered, from a trade, he still offers one.
- **Urshifu:** both items, each giving its own style.
- **Zarude:** every outcome, then re-enter, save and reload. Choose no Berry, the last
  Berry and one of several. Exactly one is removed, and none when nothing is chosen.
- **Berry Forest:** Lostelle's rescue, the cut trees and every item still work.
- `make wayfarer-pokedex-audit`, the Sevii content checks and `make check` pass.

## References

- [Roamers](../../../game/src/roamer.c) and [their saved slots](../../../game/include/global.h)
- [Fighting Dojo](../../../game/data/maps/SaffronCity_FightingDojo_hns/scripts.inc)
- [Planting a Berry, the menu to copy](../../../game/data/scripts/berry_tree.inc)
- [Berry Forest](../../../game/data/maps/ThreeIsland_BerryForest_Frlg/map.json)
- [Obtainability](../../specs/home-pokedex-lists.md#obtainability)
