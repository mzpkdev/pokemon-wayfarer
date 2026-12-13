# Gym Leader rematches: later

Implemented: No
Live doc: [Gym Leader rematches](../../specs/gym-leader-rematches.md)

The remaining seats follow the live rules unchanged; each already holds its
daily bit.

## Mossdeep

Tate & Liza's seat is wired (`TRAINER_TATE_AND_LIZA_2`, their double, and the
two-Pokémon rule) but held, so it offers nothing: on the live build their
double runs out of sprite slots once the player's Pokémon are sent out. Once
that is fixed, the seat is un-held, and an E2E journey plays the double to its
end.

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
