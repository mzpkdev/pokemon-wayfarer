# Gym Leader rematches: later

Implemented: No
Live doc: [Gym Leader rematches](../../specs/gym-leader-rematches.md)

The remaining seats follow the live rules unchanged; each already holds its
daily bit.

## Hoenn

The eight Hoenn leaders rematch at their Gyms like everyone else. Emerald's
Match Call leader rematches stay off: Wayfarer's rematch table has no leader
rows, and notable contacts have no rematches
([phone contacts](../../specs/notable-trainers.md#phone-contacts)).

- Rematch encounters `TRAINER_<LEADER>_2` (`TRAINER_TATE_AND_LIZA_2`, a double
  battle).
- Each Gym's `ShouldTryRematchBattle` branch gives way to the shared offer;
  Norman's map-load check goes too. In the native Hoenn household Norman's
  lines play without a greeting, as his Gym talk does.
- The face-only leaders (Roxanne, Brawly, Wattson, Flannery, Winona, Tate &
  Liza) are at home whenever their Gym object is shown; only that object
  offers, never Wattson's in Mauville.
- `UpdateGymLeaderRematch` stops writing its unread leader rows.
- Emerald's rematch lines are kept where they read true after one badge.

## Cinnabar

Blaine rematches at the FRLG Cinnabar Gym (`CinnabarIsland_Gym_Frlg`) at
`TRAINER_BLAINE_DOJO_HNS`, with a new hook and new lines.

## Viridian

Giovanni never rematches. Once he has departed **and** the player has a
committed first Indigo win, Blue takes the Viridian Gym:

- His home place becomes the Viridian Gym, at Giovanni's post; his home base
  stays Pallet Town.
- He rematches there at `TRAINER_BLUE_DOJO_HNS` under the live rules, and
  awards no badge.
- The Gym Guide names him.
- Before both conditions hold, Viridian has no rematch.

This changes the [Viridian finale](../../specs/frlg-kanto-viridian-finale.md)'s
rules on Blue and the home-place rule in
[Notable spots](../../specs/notable-spots.md#home-base).
