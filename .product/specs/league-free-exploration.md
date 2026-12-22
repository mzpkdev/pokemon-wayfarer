# League-free exploration

PRD: [League-free exploration](../prds/league-free-exploration.md)
Implemented: Yes

## Scope

This spec removes the League-win check from four Hoenn places and from two
Easy Chat word groups in the Wayfarer build. Each change sits in an
`IS_WAYFARER` branch; standalone builds keep the original check. Nothing else
that waits for a League win changes (see the [PRD](../prds/league-free-exploration.md#what-stays-behind-a-league-win)).

In Hoenn map scripts `FLAG_SYS_GAME_CLEAR` is Hoenn's own League clear. Easy
Chat used `HasAnyRegionGameClear()`, a League clear in any region.

## Changes

| Place | Source | Before | Wayfarer |
| --- | --- | --- | --- |
| Altering Cave | `data/maps/Route103/scripts.inc`, `Route103_OnLoad` | Calls `Route103_EventScript_OpenAlteringCave` only with `FLAG_SYS_GAME_CLEAR`; otherwise the entrance at (45,6) is rock. | Always calls it. |
| Desert Underpass | `data/maps/Route114_FossilManiacsTunnel/scripts.inc`, `_OnTransition` and `_OnLoad` | Without `FLAG_SYS_GAME_CLEAR` the exit at (6,1)–(6,2) is walled and the Fossil Maniac stays at (5,3). | Never walls the exit. Always moves the Fossil Maniac to (6,5), facing down. |
| Safari Zone southeast expansion | `data/maps/SafariZone_South/scripts.inc`, `SafariZone_South_OnTransition` | The Hall of Fame (`data/scripts/hall_of_fame.inc`) sets `FLAG_HIDE_SAFARI_ZONE_SOUTH_CONSTRUCTION_WORKERS` and clears `FLAG_HIDE_SAFARI_ZONE_SOUTH_EAST_EXPANSION`. Until then the workers at (36,16) and (36,17) block the way east. | The map's on-transition script sets and clears the same two flags on every entry, before objects spawn. The only way into the Safari Zone lands in `SafariZone_South`, so the southeast attendant is visible by the time the player reaches it. This covers every save without touching new-game or Hoenn-entry setup. |
| Trick House puzzle 8 | `data/maps/Route110_TrickHouseEntrance/scripts.inc`, `_CheckReadyForPuzzle8` | Without `FLAG_SYS_GAME_CLEAR` sets `VAR_TRICK_HOUSE_ENTRANCE_STATE` to 3 (still making the puzzle). | Returns without a check, so state 0 stands and puzzle 8 is ready. Puzzle 7 (`_CheckReadyForPuzzle7`) still needs `FLAG_BADGE08_GET`. |
| Easy Chat Events, Moves 1 and Moves 2 groups | `src/easy_chat.c`, `AreEasyChatEventAndMoveWordsUnlocked` | `IsEasyChatGroupUnlocked` and `SetUnlockedEasyChatGroups` unlock them with `HasAnyRegionGameClear()`. | Both read `AreEasyChatEventAndMoveWordsUnlocked()`, which is `TRUE` in Wayfarer. |

The Hall of Fame keeps its own writes. A Hoenn League win still sets the
Safari flags (no change, since they are already set) and
`VAR_FOSSIL_MANIAC_STATE` 1, so the Fossil Maniac's one-time cave-in remark
(`Route114_FossilManiacsTunnel_EventScript_ManiacMentionCaveIn`) still plays
after a win.

Opening the Events words makes CHALLENGE CONTEST (Pamtre Berry) and SUPER
HUSTLE (Belue Berry) available to the Berry Master's wife on Route 123. GREAT
BATTLE (Spelon Berry) needed no unlock. OVERWHELMING LATIAS and COOL LATIOS
still need that species seen.

## Validation

- `test/wayfarer_league_free_exploration.c`: on a fresh save with no League
  clear, the Events and both Moves groups report words, and CONTEST, SUPER
  and HUSTLE are unlocked answers.
- `e2e/src/journeys/wayfarer-league-free-exploration.e2e.ts`, on a new save
  with no League win:
  - Walking up from Route 103 (45,7) enters Altering Cave.
  - Walking up from the tunnel at (6,3) enters the Desert Underpass.
  - Walking east from Safari Zone South (35,16) reaches the southeast area.
  - With `VAR_TRICK_HOUSE_LEVEL` 7 and the entrance state 5, entering the
    Trick House leaves the entrance state at 0 (ready), not 3.
