# Legendaries never faint

PRD: [Legendaries never faint](../prds/legendaries-never-faint.md)
Implemented: No

## Scope

This specification defines the battle rule, the rest period, and the changes to
every existing legendary encounter. Planned encounters adopt it in their own
specifications. Wayfarer only; standalone builds keep their behavior.

### Current Wayfarer behavior

- Knocking out a legendary ends the battle with `B_OUTCOME_WON`. Most scripts
  then set the same flag as a catch, so it never returns.
- Many HnS scripts check only for `B_OUTCOME_RAN`. Any other outcome, including
  the legendary teleporting away, also removes it for good.
- A roamer is deactivated when it is caught or knocked out.
- Nothing gives a second chance, with one exception: the Hoenn Hall of Fame
  clears the defeated flags of Mew, Deoxys, Lugia, Ho-Oh and the Southern Island
  Lati.

## Behavior

### Which battles

The rule protects the opposing Pokémon when all of these hold:

- the battle has `BATTLE_TYPE_LEGENDARY` or `BATTLE_TYPE_ROAMER`;
- it is not a trainer battle; and
- `B_FLAG_NO_CATCHING` is clear. This exempts Arceus's first battle.

Species marks (`isMythical` and so on) are not consulted. A new legendary gets
the rule by starting its battle through one of the legendary functions in
`battle_setup.c`.

### In battle

**Hold at 1 HP.** Apply the hold where HP is written, not in the damage formula,
so that no source of damage is missed. These are the writers, all in
`battle_script_commands.c`:

| Writer | Covers |
| --- | --- |
| `MoveDamageDataHpUpdate` | Attacks, one-hit KO moves, Future Sight |
| `PassiveDataHpUpdate` | Poison, burn, weather, Leech Seed, recoil, Perish Song, Destiny Bond, Bad Dreams |
| `Cmd_setatkhptozero` | The legendary's own Explosion, Memento and similar |

When a write would take a protected Pokémon to 0 HP, one shared helper writes
1 HP instead and marks it *driven off*.

`Cmd_healthbarupdate` and `Cmd_tryexplosion` move the HP bar before the write,
using the full damage. They must use the same helper first, so that the bar stops
at 1 instead of emptying.

A Pokémon that stays up by other means was not driven off. Endure, Sturdy,
Focus Sash, Focus Band and False Swipe all act in the damage formula before the
hold, so the battle goes on. Damage to a Substitute never counts.

**Flee.** The write that holds the Pokémon also sends the battle script straight
to a new flee script. Do not rely on `tryfaintmon` or the end-of-move faint
step: ordinary attacks never run the first, and the second skips a Pokémon that
still has HP. The flee script:

1. Shows "{species} clung on with the last of its strength!"
2. Shows the existing "The wild {species} fled!"
3. Ends the battle with `B_OUTCOME_MON_FLED`.

The one delay is the legendary's own Explosion or similar, which costs it its HP
before the blast lands. It finishes the move, then flees at the point where it
would have fainted.

Details:

- It flees before anything else happens: no further hits, recoil, added effects,
  held-item or Ability effects, or moves that turn.
- Trapping moves, trapping Abilities and No Retreat never stop it.
- `HandleEndTurn_MonFled` names `gBattlerAttacker`. Point it at the legendary,
  or it can name the player's Pokémon.
- If the player has no Pokémon left when the legendary is held, as after a last
  Explosion, skip the flee script. The battle is a loss, the legendary is not
  driven off, and it is there on the next visit.
- There is no experience, effort value or other knockout reward.
- Nuzlocke rules do not change. Legendary battles already leave the area's
  encounter unused.

**Tell the two kinds of fleeing apart.** Roamers also end battles with
`B_OUTCOME_MON_FLED` by fleeing normally. Keep one driven-off value that is
cleared when a battle starts and can still be read after it ends.
`gBattleStruct` is freed too early for this.

### After battle

One shared special gives every legendary script one of three results:

| Result | When | What the script does |
| --- | --- | --- |
| Caught | `B_OUTCOME_CAUGHT` | Set the resolved flag and remove the object |
| Driven off | The driven-off value is set | Start the rest, remove the object, show the rest line |
| Pending | Every other outcome | Leave it as running does today |

Rest line:

> {species} is gone for now.
>
> It may come back once it has rested.

Only a catch may set a resolved flag. Some of those flags are named
`FLAG_DEFEATED_*`; they keep their names and now mean "caught". The five that the
Hoenn Hall of Fame clears are different: a catch there sets the caught or battled
flag, as it does now, and nothing sets the defeated one. That clear then does
nothing and can stay. It must not touch a caught flag or a rest bit.

### Rest

- Each static encounter has one saved rest bit. Two places that hold the same
  species, such as Registeel in Hoenn and in the Sinjoh Ruins, have one each.
- `UpdatePerDay` ends every rest when the in-game day changes, beside
  `ClearDailyFlags`. Skipped days count as one change.
- A legendary driven off just before midnight is back just after it. This is
  accepted: the rule is the next day, not a number of hours.
- A legendary never appears while the player is standing on its map. It is there
  on the next map entry.

Encounters hide their object in two ways, and each needs its own step:

| Kind | While resting | When the rest ends |
| --- | --- | --- |
| The map's transition script shows the object (Emerald and FRLG maps) | The script also checks the rest bit | Nothing more |
| A saved hide flag alone (HnS maps) | The hide flag stays set | Clear the hide flag |

A table in C maps each rest bit to its hide flag, if it has one. Ending a rest
clears the hide flag only if the rest bit was set, and a catch always clears the
rest bit, so a caught legendary stays hidden.

Reserve 64 bits. About 35 encounters exist today and nine more are planned. The
proposed home is Hoenn source flags `0x268` to `0x2A7`, which Emerald leaves
unused and Wayfarer has not claimed; confirm with the source-constant audit. The
Coast bank has only 26 free flags and other plans use some of them.

### Roamers

- A driven-off roamer gets a resting mark, stored in a filler byte of
  `struct Roamer`, and its HP is set to full and its status cleared.
  `CreateInitialRoamerMon` must clear the mark, because slots are reused.
- While it rests it can't be met, and the Pokédex area screen does not show it.
  It stays `active`, so its slot is not reused.
- `UpdatePerDay` clears the mark.
- `SetRoamerInactive` runs only on a catch.
- A normal flee keeps HP and status, as now.

### Encounters that need more than the shared steps

Where a win does something today besides removing the Pokémon, such as giving a
ribbon or ending a scene, being driven off now does it. Each scene still plays
once.

| Encounter | Change |
| --- | --- |
| Lugia, Ho-Oh (the branch's main legendary) | Progress goes to 3 as now, so Pewter's other Wing unlocks. An uncaught, rested one then shows in its chamber at progress 3, at 29,12 for Lugia and in its usual place for Ho-Oh, at level 50. No Kimono Girls. |
| Lugia, Ho-Oh (the other one, from Pewter's Wing) | Progress stays at 4 when driven off and goes to 3 only on a catch. Level 70. Pewter's checks do not change. |
| Suicune, Route 25 | `VAR_SUICUNE_ENCOUNTERS` goes to 8 as now. The later battles use the script's existing branch without Eusine. |
| Celebi, Ilex Forest | Kurt's scene ends as now after any outcome. While Celebi is uncaught, the forest's second Celebi object, which Wayfarer never shows today, stands in for it: after a rest if it was driven off, or on the next map entry otherwise. Its script must set `FLAG_CAUGHT_CELEBI` on a catch, which it does not do today. |
| Jirachi, Mt. Moon | Add a saved caught flag; today nothing records a catch. The rock is blocked when Jirachi is caught, resting, or already standing there, and otherwise works at night. Its rest bit has no hide flag, so it returns only through the rock. |
| Groudon, Kyogre | Being driven off ends the abnormal weather as a win does. The Weather Institute (both floors), Slateport Harbor and `CreateAbnormalWeatherEvent` treat a resting one like a caught one, so the weather never leads to an empty cave. |
| Deoxys, Mew | `FLAG_DEFEATED_*` and `FLAG_BATTLED_DEOXYS` are not set when driven off. The puzzle or chase resets on entry. |
| The four Tapu | `FLAG_BATTLED_TAPU_*` is set as now, since Alola's story reads it. Only the hide flag follows the rest. |
| Arceus | The story is already at 12 or later, so a return goes straight to the second battle. |
| Latias, Latios on either Southern Island | The sibling chosen earlier does not change. On Hoenn's island a trigger script, not the transition, brings it in, so that script checks the rest bit beside its caught check. |

The rest use the shared steps alone: Articuno, Zapdos, both Moltres, Mewtwo,
both Rayquaza, the Hoenn Regis and the Sinjoh Regis.

Maps that Wayfarer can't reach keep their scripts. The implementer confirms that
list with a search for every caller of the legendary battle functions.

### Adding a legendary

A new static legendary needs three things: start the battle through a legendary
function, take a rest bit, and handle the three results. Add a content check
that fails when a reachable map starts a legendary battle without using the
shared result.

### Live documents to update when this ships

- [Wild encounters v2](../../prds/wild-encounters-v2.md#legendaries): add the
  rule.
- [FRLG Kanto story](../../prds/frlg-kanto-story-on-hns-maps.md) (Zapdos),
  [Seafoam Islands port](../../specs/frlg-seafoam-islands-port.md) (Articuno)
  and [Sevii independent story beats](../../specs/sevii-independent-story-beats.md)
  (Moltres): a knockout no longer resolves the encounter.
- [Johto independent story beats](../../specs/johto-independent-story-beats.md):
  what progress 3 means for Lugia and Ho-Oh.

## Validation

- **Every source of damage:** attack, multi-hit, one-hit KO, critical hit,
  poison, burn, weather, Leech Seed, recoil, Perish Song, Destiny Bond, Future
  Sight, and the legendary's own Explosion and Memento. Each leaves 1 HP, shows
  both lines in order and ends with `B_OUTCOME_MON_FLED`. The HP bar never
  empties.
- **Not driven off:** False Swipe, Endure, Sturdy, Focus Sash and a broken
  Substitute let the battle go on, and a Ball can be thrown.
- **Both sides fall:** the player's last Pokémon uses Explosion. The battle is a
  loss and the legendary is there on the next visit.
- **Exempt:** Arceus's first battle can be won. Trainers' legendaries faint.
  Ordinary wild Pokémon faint.
- **Outcomes:** for each encounter, test catch, driven off, run, teleport and
  loss, then re-enter, save and reload. It is absent for the rest of the day and
  present the next, at full HP. A caught one stays gone after several day
  changes and after a Hoenn Hall of Fame.
- **Roamers:** one that is driven off can't be met that day and returns healed.
  One that flees normally keeps its damage. Other roamers are unaffected.
- **Stories:** the Kimono ceremony, Eusine, Kurt, the weather event, Pewter's
  Wing and Alola each finish once after driving the legendary off, and none of
  their scenes replays when it returns.
- `make check` and the content checks pass.

## References

- [HP writes and fainting](../../../game/src/battle_script_commands.c)
- [Damage formula and Endure effects](../../../game/src/battle_util.c)
- [Legendary battle setup](../../../game/src/battle_setup.c)
- [Roamers](../../../game/src/roamer.c)
- [Daily update](../../../game/src/clock.c)
