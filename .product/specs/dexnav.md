# DexNav

PRD: [Quality of life](../roadmap/prds/quality-of-life.md)
Implemented: Yes

## Scope

This spec makes the PRD's [DexNav](../roadmap/prds/quality-of-life.md#dexnav)
precise: the switch, its flags and variables, how the player gets it, and what
the player sees. The [Researcher Rating](../roadmap/prds/researcher-rating.md#the-dexnav)
PRD plans a Pokégear app that would replace the Start menu entry.

## Behavior

- `DEXNAV_ENABLED` is `TRUE` and `USE_DEXNAV_SEARCH_LEVELS` is `FALSE`
  (`include/config/dexnav.h`). Search levels need a byte per species of save
  space, so they stay off.
- The DexNav keeps its state in the Kanto coast bank
  (`include/constants/wayfarer_persistence.h`), so it survives warps and saves:

| Setting | Id | Meaning |
| --- | --- | --- |
| `DN_FLAG_SEARCHING` | `FLAG_WAYFARER_DEXNAV_SEARCHING` (flag 163) | A search is running |
| `DN_FLAG_DEXNAV_GET` | `FLAG_WAYFARER_DEXNAV_GET` (flag 164) | The Start menu lists DEXNAV |
| `DN_FLAG_DETECTOR_MODE` | `FLAG_WAYFARER_DEXNAV_DETECTOR_MODE` (flag 165) | Hidden Pokémon can turn up while walking |
| `DN_VAR_SPECIES` | `VAR_WAYFARER_DEXNAV_SPECIES` (var 10) | The registered species |
| `DN_VAR_STEP_COUNTER` | `VAR_WAYFARER_DEXNAV_STEP_COUNTER` (var 11) | Steps toward a hidden Pokémon |

- Every new game sets `DN_FLAG_DEXNAV_GET`, for every origin, in
  `NewGameInitData` (`src/new_game.c`). DEXNAV is in the Start menu from the
  first moment, above POKéMON.
- The other flags and both variables are clear or zero in a new game. Detector
  mode and the registered species are saved and stay as the player left them.
- DEXNAV opens the screen for the current map: its grass, water and hidden
  Pokémon, with caught species shown by icon, seen ones as silhouettes and
  unmet ones as "?". A on a species starts a search for it. R registers it.
- In the field, R starts a search for the registered species, or reveals a
  hidden one during a search (`src/field_control_avatar.c`). On a bike R still
  switches between the Mach Bike and the Acro Bike, so it doesn't search there.
- With DEXNAV the full Start menu has nine entries. With nine, the menu drops its
  top margin and padding row so its frame stays on screen (`START_MENU_WINDOW_HEIGHT`
  in `include/menu.h`). Eight or fewer keep the usual layout.
