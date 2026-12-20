# Cosmog and Necrozma

PRD: [Cosmog and Necrozma](../prds/cosmog-necrozma.md)
Implemented: No

## Scope

This specification defines Samson Oak's Cosmog gifts and one encounter in Akala
Cave. Wayfarer only. No `map.bin` changes.

[Legendaries never faint](../../specs/legendaries-never-faint.md) defines the
hold at 1 HP, the flee and the rest.
[Puzzle legendaries](puzzle-legendaries.md#interaction) defines the shared rating
check, readiness text and "vanished" line. Whichever ships first adds them.

### Current Wayfarer behavior

- Samson Oak stands in `Melemele_PlayerHouse_hns`. His script offers the Alola
  starter first, then follows the story.
- With all four `FLAG_BATTLED_TAPU_*` set and `VAR_ALOLA_STATE` at 3, he gives a
  Beast Ball and sets the state to 4. A later scene sets it to 5. From then on he
  repeats one line of thanks.
- `FLAG_BATTLED_TAPU_*` is set when a Tapu is caught or driven off.
- Akala Cave's back chamber is x 45 to 47, y 29 to 36, entered by the warp at
  46,36. Solrock and Lunatone are set into the wall at 44,27 and 48,27. The
  Alolan Marowak battle stands at 45,30.
- All five species are excused from the Pokédex with `dexNotRequired`.
- `setstartingstatus` exists and no map script uses it.

## Behavior

### State

| Flag | Where | Set | Cleared |
| --- | --- | --- | --- |
| `FLAG_WAYFARER_COSMOG_RECEIVED` | Coast bank, free slots from 166 to 191 | When the first gift is received | Never |
| `FLAG_WAYFARER_NECROZMA_RESOLVED` | The same | On capture | Never |
| `FLAG_REST_NECROZMA` | After the last used rest bit | When driven off | By the daily update |
| Necrozma's hide flag | A `FLAG_TEMP_*` the map does not use | See below | On every map load |

### Samson Oak

When `VAR_ALOLA_STATE` is 4 or more, his line of thanks is replaced by the first
row that applies. The starter offer still comes before all of them, and the
Beast Ball scene at state 3 does not change.

| Order | Condition | What he does |
| ---: | --- | --- |
| 1 | Never received Cosmog, rating below `WAYFARER_LEGENDARY_TR` | The "see more of the world" line |
| 2 | Never received Cosmog, rating reached | Gives the first Cosmog |
| 3 | Another Cosmog is due | Gives another Cosmog |
| 4 | [Wormhole news or Beast Balls](ultra-beasts.md#samson-oak) | As that spec says |
| 5 | Necrozma not resolved | The Akala Cave hint |
| 6 | Otherwise | His existing thanks |

Row 4 applies only once the Ultra Beasts plan has shipped.

**Another Cosmog is due** when either of these holds:

- Necrozma is not resolved, and the player owns no Cosmog, Cosmoem, Solgaleo or
  Lunala; or
- Necrozma is resolved, the player owns no Cosmog or Cosmoem, and Solgaleo or
  Lunala is not registered as caught.

The second case covers the normal gift after Necrozma. It also covers two that
evolved at the same time of day. Once both are registered, no more are given.

"Owns" means in the party, the PC or the Day Care. Nothing checks all three
today, so add one special that does, for a given species.
[Alola's strays](alola-strays.md#gifts) uses it too. The line he says depends on
whether Necrozma is resolved.

A gift is `givemon SPECIES_COSMOG, 40`, with the usual nickname prompt. It goes
to the party, or to the PC when the party is full. With no room in either, he
says so and the offer stays open. The received flag is set only after `givemon`
succeeds, and later gifts leave it set.

### Necrozma

Add one `wayfarer_only` object at the end of `Akala_Cave_hns`'s `object_events`:

| Species | Level | Tile | Elevation |
| --- | ---: | --- | ---: |
| `SPECIES_NECROZMA` | 70 | 46,29 | 3 |

It uses its `OBJ_EVENT_GFX_SPECIES` graphics, faces down and does not move. It
closes off no tile.

The map's transition script sets the hide flag, then clears it only when all of
these hold:

- `checkspecies` finds Solgaleo or Lunala in the party;
- `FLAG_WAYFARER_NECROZMA_RESOLVED` is clear; and
- `FLAG_REST_NECROZMA` is clear.

The chamber and the rest of the cave are one map, joined by a warp, so entering
the chamber runs the transition again.

Interacting:

1. Run the shared rating check. A traded Solgaleo can get here below the
   threshold.
2. Show the "light" line and play the cry.
3. `setstartingstatus STARTING_STATUS_PSYCHIC_TERRAIN`, the permanent one.
4. Start the battle with `BattleSetup_StartLegendaryBattle`, with its default
   transition and music.

| Outcome | Result |
| --- | --- |
| Caught | Set the resolved flag and remove the object |
| Driven off | Start the rest, remove the object and show the shared rest line |
| Ran or teleported | Remove the object and show the shared "vanished" line. It is back on the next map entry |
| Lost or drew | The normal blackout runs. It is there on the next visit |

The terrain must not carry over into the player's next battle after any outcome.

### Pokédex

- Remove `dexNotRequired` from Cosmog, Cosmoem, Solgaleo, Lunala and Necrozma.
- Run `game/tools/wayfarer_pokedex/obtainability.py --write`, and lower the
  pinned count in `test_obtainability.py`.

### Live documents to update when this ships

- [Alola encounters](../../specs/alola-encounters.md): its Scope leaves
  legendaries and Cosmog's line to a later spec. Link this one.

## Validation

- **Order:** each row of Samson Oak's table appears at the right moment, and the
  starter offer and Beast Ball scene still play once each.
- **Rating:** at `WAYFARER_LEGENDARY_TR - 1` he gives nothing and Necrozma does
  not fight. At the threshold both do.
- **Gifts:** receive each Cosmog with a free party slot, with a full party, and
  with a full party and PC. The last changes no state.
- **Another Cosmog:** release the first as Cosmog and as Solgaleo before
  Necrozma, then get another. After Necrozma, evolve two at the same time of day,
  then get a third. None is offered while one is in the PC or the Day Care, or
  once both Solgaleo and Lunala are registered.
- **Evolution:** 43 to Cosmoem, then 53 by day and at night.
- **Visibility:** Necrozma is absent without Solgaleo or Lunala in the party,
  with one only in the PC, and with Cosmoem. It is present with either one.
- **Outcomes:** catch, driven off, run, teleport and blackout, then re-enter,
  save and reload.
- **Terrain:** it is announced at the start and lasts past five turns. The next
  wild battle has none, after each outcome.
- **Room:** Marowak's battle and the warp still work with Necrozma present.
- `make wayfarer-pokedex-audit` and `make check` pass.

## References

- [Samson Oak](../../../game/data/maps/Melemele_PlayerHouse_hns/scripts.inc)
- [Akala Cave](../../../game/data/maps/Akala_Cave_hns/scripts.inc)
- [Starting effects](../../../game/src/battle_util.c)
- [Obtainability](../../specs/home-pokedex-lists.md#obtainability)
