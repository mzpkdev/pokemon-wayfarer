# Reshiram and Zekrom, together

PRD: [Reshiram and Zekrom, together](../prds/reshiram-zekrom.md)
Implemented: No

## Scope

This specification defines the Reshiram and Zekrom encounter in
`MeteorFalls_B1F_2R`, and the change that lets one legendary leave a battle
while another stays. Wayfarer only. No `map.bin` changes.

[Legendaries never faint](../../specs/legendaries-never-faint.md) defines the
hold at 1 HP, the flee and the rest.

### Current Wayfarer behavior

- `setwildbattle` accepts a second species and prepares a wild double battle.
  Only `dowildbattle` starts one, and it doesn't set `BATTLE_TYPE_LEGENDARY`. The
  legendary start functions are all single battles.
- `GetBallThrowableState` (`game/src/item_use.c`) refuses a Ball while both
  opponents are alive. With one left, `GetCatchingBattler` finds it in either
  position.
- `TryLegendaryFlee` (`game/src/battle_main.c`) ends the whole battle as soon as
  any legendary is held at 1 HP.
- One wild Pokémon can already leave a double battle. Teleport and Emergency Exit
  call `setteleportoutcome`: if the partner is alive, it empties that battler's
  slot and the battle goes on. Emergency Exit plays `B_ANIM_SLIDE_OFFSCREEN` first.
- `GetLegendaryResult` returns one result, from the outcome of the whole battle.

## Behavior

### State

| Flag | Where | Set | Cleared |
| --- | --- | --- | --- |
| `FLAG_WAYFARER_RESHIRAM_RESOLVED`, `FLAG_WAYFARER_ZEKROM_RESOLVED` | Coast bank, free slots from 166 to 191 | On capture | Never |
| `FLAG_REST_RESHIRAM`, `FLAG_REST_ZEKROM` | After the last used rest bit | When driven off | By the daily update |
| The objects' hide flags | Two `FLAG_TEMP_*` flags | See below | On every map load |

No existing constant changes value.

### In the room

`MeteorFalls_B1F_2R` gains two `wayfarer_only` objects at the end of its
`object_events`, with `OBJ_EVENT_GFX_SPECIES` graphics:

| Pokémon | Tile | Elevation | Faces |
| --- | --- | ---: | --- |
| Reshiram | 3,3 | 3 | Right |
| Zekrom | 7,3 | 3 | Left |

Both stand on the north shore, which is five tiles wide and two deep. The TM is at
5,3. Each sprite is four tiles wide, so at this distance they meet without
overlapping. The row below, from 3,4 to 7,4, stays open, so the player can reach
both dragons and the TM from the water.

The map has no scripts today. On transition:

1. Set both hide flags.
2. If `GetTrainerRating()` is at least `WAYFARER_LEGENDARY_TR`, clear the hide flag
   of each dragon that is neither resolved nor resting.

Only the rating is checked. `WayfarerHoenn_IsLateLegendaryReady` also requires
Hoenn's crisis to be resolved, so it can't be used here.

### Starting the battle

| Dragons present | Player | What happens |
| --- | --- | --- |
| Two | Two usable Pokémon (`HasEnoughMonsForDoubleBattle`) | Both cries, both turn to the player, then the double battle |
| Two | `GetMaxPartySize()` is 1 | A single battle with the one talked to |
| Two | One usable Pokémon, otherwise | The "two POKéMON" line. No battle |
| One | Any | Its cry, then a single battle |

A dragon that turned to the player and is still there afterwards turns back.

- The double battle uses
  `setwildbattle SPECIES_RESHIRAM, 70, ITEM_NONE, SPECIES_ZEKROM, 70, ITEM_NONE`.
  Reshiram is always on the left. The Pokédex audit reads both species from this
  line.
- A new `BattleSetup_StartLegendaryDoubleBattle` starts it. It does what
  `BattleSetup_StartLegendaryBattle` does, with
  `BATTLE_TYPE_LEGENDARY | BATTLE_TYPE_DOUBLE`, and the default transition and
  music.
- Single battles use `BattleSetup_StartLegendaryBattle`.

`BufferStringBattle` checks for a legendary before it checks for two Pokémon, so
it would name only Reshiram. A legendary double battle must use
`sText_TwoWildPkmnAppeared`.

At level 70 with the current learnsets, Reshiram knows Extrasensory, Fusion Flare,
Dragon Pulse and Noble Roar. Zekrom knows Zen Headbutt, Fusion Bolt, Dragon Claw and
Noble Roar. They use the normal wild move choice.

With the randomizer on, `CreateScriptedWildMon` randomizes a single battle and
`CreateScriptedDoubleWildMon` doesn't. So the pair is always Reshiram and Zekrom, and
one met alone is randomized like other legendaries. This is accepted.

### Leaving one at a time

In a legendary double battle, when a dragon would be driven off, check in this
order:

1. If the other dragon already left this turn, hold this one at 1 HP and print only
   the cling line, once per turn. It stays.
2. If the other dragon is alive, this one leaves and the battle goes on, as below.
3. Otherwise `TryLegendaryFlee` ends the battle, as today.

The first check must come first. A spread move resolves one target completely before
the next, so by the second target the first dragon is already gone and no longer
counts as alive. The same check covers the player's second Pokémon and damage at the
end of the turn. It resets when the next turn begins.

To leave:

1. **Hold.** `ShouldHoldLegendary` and the three HP writers leave 1 HP, unchanged.
   Instead of ending the battle, mark the battler as leaving. From here it can't
   act, use an ability, or take a secondary effect, status or item effect.
2. **Leave.** Handle the mark where a faint would be handled: `MoveEndFaintBlock`
   for a move, `Cmd_tryfaintmon` for everything else. Bad Dreams reaches
   `tryfaintmon` only when its target has no HP, so its script must check the mark
   too. Run a new battle script, in this order:
   - the cling line and the flee line;
   - `B_ANIM_SLIDE_OFFSCREEN`;
   - hide the sprite directly, because the animation is skipped when the Battle
     Scene option is off;
   - `setteleportoutcome`;
   - set `battlerState.fainted`. Nothing sets it today without also playing the
     faint animation, so this needs a small new command. Without it,
     `Cmd_tryfaintmon` would make the dragon faint after it fled.
3. **Continue.** The script returns, and the rest of the move and the turn play out.
   Emergency Exit's script ends with `finishaction`. Don't copy that, or a spread
   move would never reach the second dragon. A multi-hit move stops. A move aimed at
   the empty slot finds a new target or fails, as after a faint.

Leaving gives no experience and doesn't count as a knockout.
`NumFaintedBattlersByAttacker` and Fell Stinger count any damaged battler at 0 HP, so
both must skip one that left. Otherwise Moxie and similar abilities would activate.

**Losing.** If the player has no usable Pokémon left, the loss takes priority, as
today. No dragon leaves.

### After the battle

`gBattleResults.legendaryDrivenOff` is one bit for the whole battle. Add one bit
per enemy party slot for who left. The struct has unused bytes, is cleared when a
battle starts and is still readable when the script resumes. The final, battle-ending flee sets its slot's bit too.

A new macro, `legendarypairresult FLAG_REST_RESHIRAM, FLAG_REST_ZEKROM`, gives each
dragon one of the three results `legendaryresult` uses. Reshiram's goes in
`VAR_0x8005` and Zekrom's in `VAR_0x8006`:

| Result | When | What the script does |
| --- | --- | --- |
| Driven off | Its slot's bit is set, whatever the battle's outcome | Start its rest and remove its object |
| Caught | The outcome is `B_OUTCOME_CAUGHT` and its bit is clear | Set its resolved flag and remove its object |
| Pending | Anything else | Remove its object for this visit |

A Ball can only be thrown after one dragon has left, so a catch always has exactly
one clear bit.

Remove the objects in one fade. Then show one message for each group that
applies, resting first. Both existing lines name `STR_VAR_1`, so buffer the right
species name before each. `lastOpponentSpecies` holds only one name and can't be used
here.

| Group | One dragon | Both |
| --- | --- | --- |
| Resting | `Text_LegendaryResting` | "RESHIRAM and ZEKROM are gone for now." and its second page, with "they" |
| Pending | `gText_LegendaryFlewAway` | "RESHIRAM and ZEKROM flew away!" |

After a loss the normal blackout runs and the script doesn't resume. Nothing is
saved, so both dragons are back on the next visit, even if one had left.

Single battles use `legendaryresult` and the usual three branches, and only touch
the dragon that was fought.

### John and Jay

In `MeteorFalls_1F_2R`, while the rating is at least `WAYFARER_LEGENDARY_TR` and
both dragons are unresolved, John and Jay say the PRD's lines instead of
`JohnPostBattle` and `JayPostBattle`. Their battle, their rematch and the lines
after it don't change.

### Pokédex

- Remove `dexNotRequired` from `SPECIES_RESHIRAM` and `SPECIES_ZEKROM`.
- Run `game/tools/wayfarer_pokedex/obtainability.py --write`.
- In `test_obtainability.py`, lower the pinned count and take both names out of
  `test_prd_gen_v_species_are_unobtainable`.

### Content check

`tools/johto_story/test_legendary_results.py` finds legendary battles by the name
of the function that starts them. Add the new function, and require
`legendarypairresult` after it.

### Live documents to update when this ships

- [Legendaries never faint](../../prds/legendaries-never-faint.md), PRD and
  [spec](../../specs/legendaries-never-faint.md): two legendaries in one battle,
  and the one-per-turn rule.

## Validation

- **Appearing:** nobody is there at TR 119. Both are there at 120, without
  Hoenn's story or any Hall of Fame. Check every mix of caught, resting and free.
- **Room:** reach both dragons and the TM from the water. Take the TM before and
  after the battle. Check the sprites, their shadows and any reflection.
- **Start:** two usable Pokémon, one, one plus an Egg, one plus a fainted one, and
  a party limit of one. Talk to each dragon.
- **Leaving:** drive off each dragon first, in both slots, with a direct hit, a
  multi-hit move, a one-hit KO move, a critical hit, Future Sight, poison, burn,
  sandstorm, Leech Seed, Perish Song, Destiny Bond and Bad Dreams. It leaves once,
  with no faint cry, no faint message and no experience. The other acts normally on
  that turn and the next.
- **Nothing extra:** with Battle Scene off, the sprite is gone as soon as it leaves.
  Moxie and Fell Stinger don't activate. A move that can burn never burns a dragon
  that is leaving.
- **Same turn:** a spread move that would drive off both. Then each of these right
  after the first one leaves: an attack from the player's second Pokémon, and
  end-of-turn damage. The other is at 1 HP and still there. The next turn, one more hit
  drives it off and ends the battle.
- **Balls:** refused while both are there, from the Bag and from the quick Ball
  button. Allowed right after either leaves. Catch from the left and from the
  right slot, with room in the party and with a full one.
- **Exits:** run, teleport, use Roar, and lose, both before and after one has left.
  Each dragon is where the PRD's table says, on the next visit and the next day.
- **Together at zero:** the player's last Pokémon faints on the same move that
  would drive a dragon off. It is a loss.
- **One left:** the remaining dragon gives a normal single battle, with one
  Pokémon in the party.
- **Fusion moves:** doubled when one follows the other directly, normal after one
  has left.
- **Saving:** save and reload after each result.
- **Regressions:** every existing legendary and roamer still ends its battle when
  driven off. Ordinary wild double battles still faint, give experience and allow
  Teleport and Emergency Exit.
- **The couple:** their lines below and at 120, with neither, one and both caught,
  and with a rematch ready.
- `make wayfarer-pokedex-audit` and `make check` pass.

## References

- [The flee](../../../game/src/battle_main.c), [HP writers and `setteleportoutcome`](../../../game/src/battle_script_commands.c) and [the faint check after a move](../../../game/src/battle_move_resolution.c)
- [Emergency Exit, the closest existing script](../../../game/data/battle_scripts_1.s)
- [Results and rest](../../../game/src/legendary_rest.c)
- [The room](../../../game/data/maps/MeteorFalls_B1F_2R/map.json) and [the couple](../../../game/data/maps/MeteorFalls_1F_2R/scripts.inc)
- [Battle tests to extend](../../../game/test/battle/legendary_survival.c)
