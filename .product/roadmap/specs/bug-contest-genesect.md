# Genesect in the Bug-Catching Contest

PRD: [Genesect in the Bug-Catching Contest](../prds/bug-contest-genesect.md)
Implemented: No

## Scope

This specification defines the Genesect encounter in
`NationalPark_BugContest_hns`, the once-a-day fix and the judging stage fix. The
hold at 1 HP and the flee belong to
[Legendaries never faint](legendaries-never-faint.md), which ships first.
Wayfarer only, and no `map.bin` changes.

### Current Wayfarer behavior

- Both gate attendants refuse entry when `FLAG_DAILY_BUG_CONTEST_COMPLETED` is
  set. Nothing sets it.
- `VAR_BUG_CONTEST_STATE` is 1 or 5 on entry (by gate), 2 while the contest
  runs, and 3 for the judging, which reloads the map at warp 5.
- `JudgeBugContestMon` looks only at maximum HP. At 48 or more the catch always
  wins. No win is saved.
- `ShowBugContestChosenMon` knows ten species, one placed object for each. Any
  other catch shows nothing on stage.
- `TransferBugContestMon` can fail when the PC is full. The script ignores that
  and the catch is lost.

## Behavior

### State

| State | Where | Set when | Cleared |
| --- | --- | --- | --- |
| `FLAG_WAYFARER_BUG_CONTEST_WON` | Coast bank, a free slot from 166 to 191 | The player takes first place | Never |
| `FLAG_WAYFARER_GENESECT_RESOLVED` | Coast bank, as above | Genesect is stored in the PC | Never |
| The object's hide flag | A temporary flag | See below | On every map load |
| `FLAG_DAILY_BUG_CONTEST_COMPLETED` | Existing | The contest is entered | By the daily update |

Genesect needs no rest bit. The contest days space out its returns.

### Once a day

Set `FLAG_DAILY_BUG_CONTEST_COMPLETED` in all four entry paths: each attendant,
with one Pokémon or several. Set it just before the warp, so declining or having
a fainted first Pokémon does not use up the day.

A contest entered before midnight and finished after it leaves the flag clear.
That is harmless, because the day after a contest day never has one.

### The attendants' line

Both attendants show it before their normal dialogue, on any day, while
`FLAG_WAYFARER_BUG_CONTEST_WON` is set and `FLAG_WAYFARER_GENESECT_RESOLVED` is
clear:

> Something big has been scaring the bugs.
>
> It keeps to the tall grass on the far west side.

It does not depend on Trainer Rating.

### The object

Append one object to the end of `object_events`, with a local ID, so the
hard-coded object numbers do not move.

| Property | Value |
| --- | --- |
| Graphics | `OBJ_EVENT_GFX_MON_BASE+SPECIES_GENESECT` (32x32) |
| Position | 7,23, elevation 3: near the north-west corner of the western tall grass |
| Movement | Faces down, does not move |
| Presence | `wayfarer_only` |

The transition script hides it unless the won flag is set, the resolved flag is
clear and `VAR_BUG_CONTEST_STATE` is not 3.

### Interaction

1. Check `GetTrainerRating() >= WAYFARER_LEGENDARY_TR` through the special that
   the other legendaries share. If it fails, show the usual readiness text:

   > GENESECT watches you warily.
   >
   > You need more experience before you can challenge it.

2. Otherwise play the cry and start the battle at level 50, with no held item.

The battle uses a new function beside `DoBugContestBattle`. It sets
`BATTLE_TYPE_LEGENDARY`, so the never-faint rule applies, and uses the mythical
transition and music (`B_TRANSITION_GRID_SQUARES`, `MUS_VS_MEW`). It does not use
`BattleSetup_StartLegendaryBattle`, whose ending sends a losing player to a
Pokémon Center with the contest still running. Its own ending does this:

| Result | What happens |
| --- | --- |
| Caught | Continue the script at "Caught" below |
| Driven off | Remove the object, show the shared rest line, and return to the contest |
| Ran, or either side teleported | Return to the contest. Genesect stays where it is, and a new battle starts it at full HP |
| Lost or drew | `CB2_BugContestWhiteOut`, as in any contest battle |

The time limit is checked on the next step after the battle, as now.

### Caught

Catching Genesect ends the contest at once. This also means it can't be lost
afterwards, by losing a later battle or by choosing another catch.

1. Show no "Time's up!" line and no choice of Pokémon.
2. Find Genesect in the party, store its slot in `VAR_0x8004` and `VAR_0x800A`
   as the normal choice does, set state 3 and use warp 5.
   If it is not in the party, a challenge setting sent it straight to the PC. Set
   the resolved flag and end the contest without a judging.
3. Judge it normally. At level 50 its maximum HP is far above 48, so it always
   wins and earns a normal first prize.
4. Use the Genesect lines in place of `BugContest_Text_First3`:

   > In all my years of judging, I've never seen anything like it…
   >
   > The winner is {PLAYER}, with GENESECT!

   After the fanfare:

   > SHAUN: That's the rarest one I've ever seen!

5. Set the resolved flag only when `TransferBugContestMon` returns
   `MON_GIVEN_TO_PC`. If the PC is full, leave it clear and show the line below.
   Genesect is back at the next contest.

   > Your PC is full! GENESECT slipped away…

### The judging stage

Replace the ten hidden stage objects with one that uses `OBJ_EVENT_GFX_VAR_0`.
Before it spawns, `ShowBugContestChosenMon` sets `VAR_OBJ_GFX_ID_0` to the
catch's species graphics, as the Alola maps already do. It keeps filling the
name buffer. Every contest species then shows, with Vivillon in its own pattern.

### Winning

Set `FLAG_WAYFARER_BUG_CONTEST_WON` in `BugContest_EventScript_First`.

### Pokédex

Genesect is mythical and carries no `dexNotRequired` mark to remove. Run
`game/tools/wayfarer_pokedex/obtainability.py --write` and lower the count
pinned in `test_obtainability.py`. The script names the species in `seteventmon`
so that the audit finds it.

### Live document to update when this ships

[Safari Zones and the Bug-Catching Contest](../../specs/safari-zones.md#the-bug-catching-contest):
the once-a-day rule and Genesect.

## Validation

- **Once a day:** for each gate, with one Pokémon and with several, a second
  entry the same day is refused. Declining at the prompt does not use up the
  day. The next contest day works.
- **Visibility:** Genesect is absent before the first win and during the judging,
  and present on Tuesday, Thursday and Saturday after it. It can be reached on
  foot from both gates well within the time limit.
- **Rating:** at `WAYFARER_LEGENDARY_TR - 1` only the text shows. At the
  threshold the battle starts at level 50.
- **Outcomes:** catch, driven off, run, teleport and loss. Check the party, the
  Sport Balls, the contest state and the experience switch afterwards.
- **Catch cases:** Genesect as the first catch, and as the one that fills the
  party. Both go straight to the judging, win, and put it in the PC. With a
  party-limit challenge, it is kept and the contest ends cleanly.
- **Full PC:** nothing is marked resolved and Genesect returns.
- **Time:** let the limit pass during the battle, then run, drive it off, and
  catch it. The contest ends once in each case.
- **Stage:** enter a catch from each contest day and see it on stage.
- **Regressions:** ordinary second and third places, retiring, catching nothing,
  and a Nuzlocke save.

## References

- [Contest code](../../../game/src/bug_contest.c) and [scripts](../../../game/data/scripts/bug_contest.inc)
- [Contest map](../../../game/data/maps/NationalPark_BugContest_hns/scripts.inc) and [gate](../../../game/data/maps/Gate_NationalPark_hns/scripts.inc)
- [Puzzle legendaries](puzzle-legendaries.md), for the shared rating check
