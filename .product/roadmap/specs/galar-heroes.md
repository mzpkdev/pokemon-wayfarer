# The two heroes and Eternatus

PRD: [The two heroes and Eternatus](../prds/galar-heroes.md)
Implemented: No

## Scope

This specification defines the Zacian and Zamazenta encounter in Ruin Valley, the
change that lets a walking partner fight beside the player against legendaries,
and the Eternatus encounter in Mt. Ember. Wayfarer only. No `map.bin` changes.

It builds on three others:

- [Legendaries never faint](../../specs/legendaries-never-faint.md): the hold at
  1 HP, the flee and the rest.
- [Reshiram and Zekrom](reshiram-zekrom.md): two legendaries in one battle, one
  leaving at a time, and `legendarypairresult`. **That work must ship first.**
- [Puzzle legendaries](puzzle-legendaries.md): the shared rating check, readiness
  text and "vanished" line, and the [Sevii manifest](puzzle-legendaries.md#sevii-content-manifest)
  and [Pokédex audit](puzzle-legendaries.md#pokédex) work. Whichever ships first
  adds them.

### Current Wayfarer behavior

- `DoStandardWildBattle` adds `MULTI | INGAME_PARTNER | DOUBLE` when someone walks
  with the player. The scripted and legendary start functions never do.
- `Task_BattleStart` calls `PrepareForFollowerNPCBattle`, which saves the party,
  reduces it to the first three able Pokémon and loads the partner's. It only
  looks at the battle type, so it works for any battle that sets the flag.
- `CB2_EndWildBattle` restores the party afterwards. `CB2_EndScriptedWildBattle`,
  where legendary battles end, does not.
- In a partner battle, `NoAliveMonsForPlayer` gives a loss when the player has no
  usable Pokémon left, counting those that stayed out. If some stayed out, the
  partner fights on alone. Once the partner's team has fallen too, it is also a loss.

### Fix first: catching beside a partner

These problems are live today. They were found by reading the code and have not been
reproduced in play. The first two are in `Cmd_givecaughtmon`.

1. **An old party comes back.** It calls `LoadPlayerParty` whenever
   `IsNPCFollowerWildBattle` is true. That checks only that someone is walking with
   the player, not that they fought. Roamer and scripted battles are single and
   never save the party first. A catch in one loads whatever party was saved last,
   which undoes any change since. Haunt walks count too. Both the load at the start
   and the save at the end must also require `BATTLE_TYPE_INGAME_PARTNER`.
2. **A Pokémon is overwritten.** After a catch in a partner battle, the party is
   back in its full order. The end of the battle then copies slots 1 to 3 into the
   slots the three fighters came from. If the first three Pokémon were not the
   fighters, for example because the lead had fainted, one is duplicated and another
   is lost. On every such catch, the fighters' HP, PP and experience from that battle
   are lost too.
3. **The Ball check reads the wrong party.** `IsPlayerPartyAndPokemonStorageFull`
   looks at the battle party, which is the player's three plus the partner's. With the
   real party and the PC full, a Ball can be thrown, the catch counts and the Pokémon
   is thrown away. With the PC full and room in the real party, a Ball can be refused.

The rules for a catch beside a partner:

- The Ball check uses the saved party and the PC.
- The caught Pokémon goes straight into the saved party's first free slot, or to the
  PC. Choosing to swap one out also works on the saved party. A fighter sent to the PC
  goes as the battle left it, and its slot is not written again afterwards.
- The battle party stays in place until the battle's end callback restores it. Until
  then, held items, form changes, level-ups and evolutions still use its slot numbers,
  and slots 4 to 6 belong to the partner.

Afterwards every Pokémon is there once, in its own slot, as the battle left it.

This can ship as its own fix, before anything else here.

## Behavior

### State

| Flag | Where | Set | Cleared |
| --- | --- | --- | --- |
| `FLAG_WAYFARER_SEVII_<SPECIES>_RESOLVED`, three | Sevii bank, free slots from 208 to 255 | On capture | Never |
| `FLAG_WAYFARER_SEVII_HIDE_<SPECIES>`, three | The same | See below | See below |
| `FLAG_REST_<SPECIES>`, three | After the last used rest bit | When driven off | By the daily update |

The species are Zacian, Zamazenta and Eternatus. The puzzle plan takes eight slots
from the same part of the Sevii bank.

Each hide flag is worked out again by the map's transition script on every entry.

### Objects

| Species | Level | Map | Tile | Elevation | Visible while |
| --- | ---: | --- | --- | ---: | --- |
| `SPECIES_ZACIAN_HERO` | 70 | `SixIsland_RuinValley_Frlg` | 24,5 | 3 | Not resolved and not resting |
| `SPECIES_ZAMAZENTA_HERO` | 70 | `SixIsland_RuinValley_Frlg` | 26,5 | 3 | Not resolved and not resting |
| `SPECIES_ETERNATUS` | 80 | `MtEmber_RubyPath_B5F_Frlg` | 7,5 | 3 | Both others resolved, itself not resolved and not resting |

Each is a `wayfarer_only` object at the end of its map's `object_events`, facing down
and not moving. By the collision data, none closes off a tile. All three are
`exploration` content in the Sevii manifest. Neither map has a transition row there
today, so each needs a new one for its hide flags. Ruin Valley keeps its load row.

The rating doesn't affect visibility. The statues are there from the first visit.

**Statue graphics.** Add two object graphics that use the two species' existing
overworld pictures with a grey palette. No new picture is drawn. When they wake, the
script swaps them for `OBJ_EVENT_GFX_SPECIES`. On every map entry they are stone
again.

### Touching a statue

Use the first row that applies:

| Order | Condition | Result |
| ---: | --- | --- |
| 1 | Rating below `WAYFARER_LEGENDARY_TR` | The "cold" line |
| 2 | Only one statue is there | It wakes. A single battle, without the partner |
| 3 | `NotableInteractions_PartnerSlot` names a partner | Both wake. The battle with the partner |
| 4 | `IsNuzlockeActive` or `IsOneTypeChallengeActive`, and `GetMaxPartySize()` is 1 | The one touched wakes. A single battle |
| 5 | The same runs, with two usable Pokémon | Both wake. A double battle without a partner |
| 6 | The same runs, with fewer | "You need two POKéMON able to battle!" |
| 7 | Otherwise | The "side by side" line |

- Row 4's two checks are the ones that decide whether a trainer can offer to walk.
  Keep them in one shared function, so the two can't drift apart.
- `NotableInteractions_PartnerSlot` is empty during a haunt walk, so that trainer
  doesn't count. In row 7, `NotableHaunts_GetWalkHaunt` picks the PRD's "guide" line
  instead. `HasEnoughMonsForDoubleBattle` accepts any follower, so it must not
  be used for row 3.
- With a partner, one usable Pokémon is enough.

Waking shows the PRD's lines, swaps the graphics and plays both cries. Single battles
use `BattleSetup_StartLegendaryBattle`.

Preparing and restoring the partner's battle overwrites `VAR_0x8004` and `VAR_0x8005`.
The script must not keep which statue was touched there.

**Challenge runs.** Every battle here, Eternatus included, is prepared with
`setwildbattle`, as Mt. Ember's Moltres is. Unlike `seteventmon`, it doesn't run
`SetNuzlockeChecks`, so no area, species or type rule blocks the catch. An off-type
Pokémon goes to the PC in a One-Type run, as `GiveCapturedMonToPlayer` already does.
Eternatus needs both others caught, so a type rule would otherwise put it out of reach.

### The battle with a partner

`BattleSetup_StartLegendaryDoubleBattle` comes from the Reshiram and Zekrom work, and
is started with
`setwildbattle SPECIES_ZACIAN_HERO, 70, ITEM_NONE, SPECIES_ZAMAZENTA_HERO, 70, ITEM_NONE`.

1. In row 3 it also sets `BATTLE_TYPE_MULTI | BATTLE_TYPE_INGAME_PARTNER`. In row 5
   it doesn't. The script chooses. The function must not add the partner just
   because someone is following.
2. `CB2_EndScriptedWildBattle` restores the party when
   `BATTLE_TYPE_INGAME_PARTNER` is set, before it checks for a loss, as
   `CB2_EndWildBattle` does.
3. The intro names both Pokémon, as in the Reshiram and Zekrom specification.

**The partner never drives one off.** This is checked before the other leaving
rules. When damage from the partner's move would drive a legendary off, hold it at
1 HP and print only the cling line, once per turn. It stays and acts normally.

- It applies to both legendaries, and to the last one left.
- It covers the partner's moves only. Poison, weather and other damage at the end of
  the turn follow the normal rules, whoever caused them.
- It stops applying once all of the player's Pokémon in the battle have fainted.
  Then nobody could throw a Ball or finish the battle, so the partner may drive off
  what is left.

The one-per-turn rule, the leaving script and the results are unchanged. With a
partner, "the player's second Pokémon" in that specification is the partner's.

The partner's moves are chosen by the trainer AI, as in other partner battles.

### After the battle

`legendarypairresult FLAG_REST_ZACIAN, FLAG_REST_ZAMAZENTA` and that specification's
messages handle the pair. Single battles use `legendaryresult` and the usual three
results. Here "vanished" replaces "flew away".

A loss runs the normal blackout. The partner stays with the player, as today.

When a catch leaves both resolved, show the Mt. Ember line once, right after that
catch.

### Eternatus

Interacting:

1. Run the shared rating check. If it fails, show the readiness text and stop.
2. Show the PRD's line, play the cry and start
   `BattleSetup_StartLegendaryBattle`. It is always single, even with a partner.

| Outcome | Result |
| --- | --- |
| Caught | Set the resolved flag and remove the object |
| Driven off | Start the rest, remove the object and show the shared rest line |
| Ran or teleported | Remove the object and show the shared "vanished" line. It is back on the next map entry |
| Lost or drew | The normal blackout runs. It is there on the next visit |

At level 80 with the current learnset it knows Dynamax Cannon, Cosmic Power, Recover
and Hyper Beam.

Change `SPECIES_ETERNATUS`'s catch rate from 255 to 3, in Wayfarer only.

The Ruby at 7,7, the Braille at 7,2 and the warp at 11,7 stay usable. Eternatus
doesn't depend on the Ruby or on Celio's story.

### Pokédex

- Remove `dexNotRequired` from Zacian, Zamazenta and Eternatus, with their forms.
- Run `game/tools/wayfarer_pokedex/obtainability.py --write`, and update the counts
  pinned in `test_obtainability.py`.

### Content check

`tools/johto_story/test_legendary_results.py` must accept both ways of starting the
pair battle, and require `legendarypairresult` after each.

### Live documents to update when this ships

- [Notable interactions](../../specs/notable-interactions.md): the partner also
  fights in this battle. Single scripted battles stay without them.
- [Legendaries never faint](../../specs/legendaries-never-faint.md): the partner's
  moves never drive one off.
- [Sevii encounters](../../specs/sevii-encounters.md): its Scope leaves legendaries to
  a later spec. Link this one.

## Validation

- **Catch fix:** with a partner walking, change the party, then catch a roamer and a
  scripted legendary. Nothing is undone. In a partner battle, catch with a fainted
  lead, with an Egg first, with three, four and six Pokémon, and swapping one
  out of a full party. Every Pokémon is there once, with its HP, PP, item and
  experience, and the partner's items stay the partner's.
- **Room:** with the party and PC full, no Ball can be thrown, whatever the partner
  brought. With the PC full and one party slot free, one can.
- **Statues:** visible at any rating. Check each mix of caught, resting and free.
- **Each row of the touch table,** including 119 and 120, a haunt walk, and one
  usable Pokémon with a partner.
- **Getting there:** bring a partner from the mainland by ferry, then by Seagallop to
  Six Island, and by Fly. Surf with them.
- **Partner teams:** one, two and three Pokémon.
- **The partner's hits:** a direct hit, a multi-hit move, a critical hit and a spread
  move that would drive off one or both. Both stay at 1 HP and act next turn. The
  player's next hit drives one off.
- **All of the player's three down:** with others left out of the battle, the partner
  fights on and can drive them off. With none left, or once the partner's team falls
  too, it is a loss.
- **Balls:** refused while both are there. Allowed after one leaves, from either side,
  on a turn the partner also acts.
- **Exits:** run, teleport and lose, before and after one has left. The party is whole
  and in order after each, and the partner is still there.
- **Challenge runs:** a Normal and a Hardcore Nuzlocke and a One-Type run, with a
  party limit of one, and with one Pokémon. An Easy Nuzlocke can bring a partner. Catch all three in a
  One-Type run they don't fit, and in a Nuzlocke whose Ruin Valley encounter is used.
- **Eternatus:** absent with neither and one caught, present with both, with and
  without the Ruby taken. Every outcome, then re-enter, save and reload. A Poké Ball
  on the first turn rarely catches it.
- **Regressions:** ordinary wild, trainer and spar battles with a partner. Reshiram
  and Zekrom with a partner walking stay without them.
- `make wayfarer-pokedex-audit`, the Sevii content checks and `make check` pass.

## References

- [Battle starts and ends](../../../game/src/battle_setup.c)
- [The partner's party](../../../game/src/follower_npc.c) and [who is walking](../../../game/src/notable_interactions.c)
- [Giving a caught Pokémon](../../../game/src/battle_script_commands.c)
- [Ruin Valley](../../../game/data/maps/SixIsland_RuinValley_Frlg/map.json) and [the Ruby's room](../../../game/data/maps/MtEmber_RubyPath_B5F_Frlg/map.json)
- [Mt. Ember Moltres, the script to follow](../../../game/data/scripts/wayfarer_sevii/story/celio_network.inc)
