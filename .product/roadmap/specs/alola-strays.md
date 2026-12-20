# Alola's strays

PRD: [Alola's strays](../prds/alola-strays.md)
Implemented: No

## Scope

This specification defines two gifts, three static encounters and Meltan's
evolution. Each of the five is independent and can ship in its own pull request.
Wayfarer only. No `map.bin` changes.

[Legendaries never faint](../../specs/legendaries-never-faint.md) defines the
hold at 1 HP, the flee and the rest.
[Puzzle legendaries](puzzle-legendaries.md#interaction) defines the shared rating
check, readiness text and "vanished" line. Whichever ships first adds them.

### Current Wayfarer behavior

- **Silph Co.:** the scientist at 29,9 on 8F stays after the building is freed
  and says "Thanks for saving us!" The 7F worker's Lapras is a gift to copy.
- **S.S. Anne:** B1F Room 5 holds a boy, his Machoke and one item. The ship
  enters service after `FLAG_WAYFARER_SS_ANNE_CAPTAIN_REWARDED`.
- **Power Plant:** `VAR_KANTO_ROCKET_STORY_STATE` becomes 7 when the Machine Part
  is returned. From then on the manager repeats one line.
- **New Mauville:** `VAR_NEW_MAUVILLE_STATE` becomes 2 when the generator is
  switched off. The entrance stays open.
- **Battle Tower:** `FLAG_SYS_TOWER_SILVER` is set on the first win against
  Anabel. Lilycove's charter goes to `BattleFrontier_BattleTowerLobby`.
- **Melmetal:** it has data, and nothing evolves into it.

## Behavior

### State

| Flag | Where | Set |
| --- | --- | --- |
| `FLAG_WAYFARER_MAGEARNA_RECEIVED` | Coast bank, free slots from 166 to 191 | When the gift is received |
| `FLAG_WAYFARER_<SPECIES>_RESOLVED`, three | The same | On capture |
| `FLAG_REST_<SPECIES>`, three | After the last used rest bit | When driven off. The daily update clears it |

The received and resolved flags are never cleared. Type: Null needs no flag, as
explained under Gifts. The three that fight, and the
box, each have a hide flag: a `FLAG_TEMP_*` the map does not use, worked out
again by the map's transition script on every entry.

### Gifts

Both check the shared rating first. Below the threshold, neither mentions the
Pokémon: the scientist keeps his present line, and the box shows its label.

Both use `givemon` and the usual nickname prompt. The Pokémon goes to the party,
or to the PC when the party is full. With no room in either, say so and leave the
offer open. Set Magearna's flag only after `givemon` succeeds.

**Type: Null.** In the 8F scientist's recovered branch, ask with a yes/no prompt
while Silvally is not registered as caught and the player owns no Type: Null.
Ownership uses the special from
[Cosmog and Necrozma](cosmog-necrozma.md#samson-oak). Without this, releasing it
would put Silvally, and so the National Pokédex, out of reach for good. Yes gives
`SPECIES_TYPE_NULL` at level 40. No ends the talk, and he asks again next time.
Afterwards he returns to his present line. Before the building is freed, nothing
changes.

**Magearna.** Add one `wayfarer_only` object at the end of
`SSAnne_B1F_Room5_Frlg`'s `object_events`, at 5,6, elevation 3, with
`OBJ_EVENT_GFX_MOVING_BOX`. It is visible while the captain flag is set and
`FLAG_WAYFARER_MAGEARNA_RECEIVED` is clear.

| Case | Result |
| --- | --- |
| Below the rating, or the first Pokémon's friendship is under 220 | The label |
| Both reached | The "tick" lines, then `SPECIES_MAGEARNA` at level 50, then remove the box |

Friendship is read from the first party Pokémon that is not an Egg, with the same
number as the cabin hosts' `FRIENDSHIP_REQUIRED`. `GetLeadMonFriendshipScore`
returns bands and can't tell 220 from 200, so add a special that compares the
number itself. Share the constant.

### Encounters

| Species | Level | Map | Tile | Appears when |
| --- | ---: | --- | --- | --- |
| `SPECIES_MELTAN` | 50 | `Route10_PowerPlantBackRoom_hns` | 9,10 | `VAR_KANTO_ROCKET_STORY_STATE` is 7 or more |
| `SPECIES_ZERAORA` | 70 | `NewMauville_Inside` | 28,5 | `VAR_NEW_MAUVILLE_STATE` is 2 |
| `SPECIES_MARSHADOW` | 70 | `BattleFrontier_BattleTowerLobby` | 2,8 | `FLAG_SYS_TOWER_SILVER` |

Each is one `wayfarer_only` object at the end of its map's `object_events`, at
elevation 3, with its `OBJ_EVENT_GFX_SPECIES` graphics, facing down and not
moving. By the collision data, none closes off a tile. Each is hidden while its
resolved flag or rest bit is set.

Interacting:

1. Run the shared rating check. If it fails, show the readiness text and stop.
2. Show the PRD's line for Zeraora or Marshadow. Meltan has none.
3. Play the cry and start the battle with `BattleSetup_StartLegendaryBattle`.

| Outcome | Result |
| --- | --- |
| Caught | Set the resolved flag and remove the object |
| Driven off | Start the rest, remove the object and show the shared rest line |
| Ran or teleported | Remove the object and show the shared "vanished" line. It is back on the next map entry |
| Lost or drew | The normal blackout runs. It is there on the next visit |

All three are mythical, so they use `B_TRANSITION_GRID_SQUARES` and `MUS_VS_MEW`.
Add them to `BattleSetup_StartLegendaryBattle` and `GetBattleBGM`, beside the two
that Puzzle legendaries adds.

**Meltan.** The manager's finished branch shows the PRD's "bolts" lines while
Meltan is visible, and his present line otherwise. The warps at 2,4 and 12,12
stay clear.

**Zeraora.** The shutdown happens in the same room, so Zeraora is not there at
that moment. It appears on the next entry.

**Marshadow.** In the lobby, the transition script must not change the reporter,
the apprentice or a challenge in progress. Coming back from a challenge must
never start this battle, and the battle must not change streaks, symbols or
Battle Points. `BattleFrontier_BattleTowerLobby_hns` does not change.

### Melmetal

Add one evolution to Meltan: `EVO_ITEM` with `ITEM_METAL_COAT`, to
`SPECIES_MELMETAL`. Metal Coats already evolve other Pokémon this way. Mahogany
Town's shop sells them.

### Pokédex

- Remove `dexNotRequired` from Type: Null and Silvally. The five mythicals have
  no such mark.
- Run `game/tools/wayfarer_pokedex/obtainability.py --write`, and update the
  counts pinned in `test_obtainability.py`.

### Live documents to update when this ships

- [Alola encounters](../../specs/alola-encounters.md): its Scope leaves
  mythicals and Type: Null to a later spec. Link this one.

## Validation

- **Visibility:** for each of the five, test the condition unmet, met, and done.
- **Rating:** at `WAYFARER_LEGENDARY_TR - 1` no gift is offered and no battle
  starts. At the threshold both work.
- **Gifts:** a free party slot, a full party, and a full party and PC. The last
  changes no state. Say No to the scientist, then come back. He offers
  another after a release, and none while one is in the PC or the Day Care, or
  once Silvally is registered.
- **Friendship:** 219 and 220, with an Egg in the first slot, and with a fainted
  first Pokémon.
- **Outcomes:** catch, driven off, run, teleport and blackout for the three, then
  re-enter, save and reload.
- **Melmetal:** a Metal Coat evolves Meltan and is used up. It still evolves the
  Pokémon it did before.
- **Silph Co.:** the 8F scientist is unchanged while Rockets hold the building.
- **S.S. Anne:** the box can be reached while the ship is docked and sailing, and
  the boy, Machoke and item still work.
- **Battle Tower:** enter, win, lose, pause and resume each kind of challenge
  with Marshadow in the lobby.
- `make wayfarer-pokedex-audit` and `make check` pass.

## References

- [Silph Co. scripts](../../../game/data/scripts/wayfarer_silph.inc)
- [S.S. Anne, B1F Room 5](../../../game/data/maps/SSAnne_B1F_Room5_Frlg/scripts.inc) and [cabin hosts](../../../game/src/wayfarer_ferry_cabins.c)
- [Power Plant generator room](../../../game/data/maps/Route10_PowerPlantBackRoom_hns/scripts.inc)
- [New Mauville](../../../game/data/maps/NewMauville_Inside/scripts.inc)
- [Battle Tower lobby](../../../game/data/maps/BattleFrontier_BattleTowerLobby/scripts.inc)
- [Zapdos encounter, the script to follow](../../../game/data/scripts/wayfarer_power_plant.inc)
