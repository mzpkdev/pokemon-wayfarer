# Home Pokédex lists and the National upgrade

Specification: [Home Pokédex lists](../specs/home-pokedex-lists.md)

Implemented: Yes

## Intent

The Pokédex shows what the player meets. Wayfarer's regions are not the
original games' regions: Kanto and Johto are one land where Gen I and Gen II
live, Hoenn holds Gen III and Gen V, the Safari Zones hold Kalos, Sevii holds
Galar, Sinjoh holds Hisui, and later evolutions live with their lines
([Wild encounters v2](wild-encounters-v2.md#natives)). Every player has a home
list that matches their home land, and a National upgrade that shows
everything, given by the first professor they meet in the other land. A
Hoenn-origin player who catches a Gen V Pokémon at home sees it at once, and a
Johto-origin player sees everything caught in Hoenn once upgraded.

## Design

### Two home lists

There are two lands and two home lists:

| Home list | Members | Who starts with it |
| --- | --- | --- |
| Kanto–Johto | Every Gen I and Gen II species | Pallet and New Bark origins |
| Hoenn | Every Gen III and Gen V species | Littleroot origin |

The origin chosen in Oak's introduction selects the home list. It never changes
afterwards.

A home list holds whole families. A species is on it when its evolutionary
family has a member of one of the home generations, which is the same rule
that decides where families live in the world. So the Hoenn list has Pawniard
and its later evolution Kingambit, Roselia and its baby Budew, and the
Kanto–Johto list has Magnemite with Magnezone and Snorlax with Munchlax. A
family that spans both lands, such as Marill's with its Gen III baby Azurill,
is on both lists. An evolution that exists only for a regional form, such as
Obstagoon from Galarian Linoone, is not part of the family: it is National-only,
because its form lives in Sevii or Sinjoh and a home list must be completable
at home. Everything that roams the home land is on its list, whichever origin
the player chose within that land.

Both lists are in National order: the home generations first, then the family
members from other generations. Bulbasaur opens the Kanto–Johto list and
Treecko opens Hoenn's, with Victini after Deoxys.

The lists hold species, not forms. Regional forms have their own entries and
appear in National mode only.

The Kanto–Johto list holds 279 species (251 of Gen I and II, then 28 from other
generations) and the Hoenn list 302 (291 of Gen III and V, then 11).

### The National upgrade shows everything

The Pokédex has two modes. Regional mode shows the home list.
National mode, once the upgrade is held, shows every species in the game: the
other land's generations, the Safari Zones' Kalos, Sevii's Galar, Sinjoh's
Hisui, Alola's, the Sinnoh species the world holds, and every later evolution.
Nothing is added region by region.

Seen and caught records are global. A Pokémon caught before it can
be shown is remembered and appears, already marked, the moment the player can
see it.

### The professors give the upgrade on first meeting

The upgrade comes from the first professor the player meets in the other land:

| Origin | Who upgrades the Pokédex | When |
| --- | --- | --- |
| Pallet or New Bark | Professor Birch | In his lab, right after the Route 101 rescue, when he thanks the player |
| Littleroot | Professor Elm or Professor Oak, whichever comes first | On the first talk in the New Bark lab or the Pallet lab |

No badge, League, or Hall of Fame is involved. A traveller's Pokédex catches up
the moment they meet the local professor, and everything they caught on the way
appears at once.

Each land's own professor gives the upgrade at a milestone, for a player who
never leaves home: Oak in Pallet at eight Kanto badges for a New
Bark origin, Oak at the Olivine port after the Johto Elite Four for a Pallet or
New Bark origin, and Birch after the Hoenn Hall of Fame for a Littleroot
origin. A professor who finds the Pokédex already upgraded says so briefly and
does not upgrade it again; the rest of his scene plays normally.

### Completion and rewards

Completion of the home list means every species on it that the game requires,
with the exception of mythical Pokémon. A species the game offers no way to
obtain is not required. Every enabled species is checked against what the
world offers, for the home lists and for the National list alike, since
completing National earns the Shiny Charm. Gen IV species and the species the
world has no source for are marked not required; the audit that records them is
in the [specification](../specs/home-pokedex-lists.md#obtainability).

Completing the Hoenn list earns Birch's Pokédex rating and nothing more: his
Johto starter reward is gone, and each land's starters come from its own gifter
([Regional starter gifts](regional-starter-gifts.md)). Completing the
Kanto–Johto list earns its diplomas and scenes. The Hoenn list includes Gen V.

In person, a professor rates the home list
and, once the Pokédex is National, also reports the National counts. By phone,
the home list is rated until it is complete, then the National count is. The
rating's wording stretches to the longer lists. The Trainer Card shows the same
counts the Pokédex shows.

### Critical captures

Critical-capture odds use the home list only, before and after the upgrade: the
number of home-list species caught over the home list's size. Travelling never
lowers a player's odds, and completing the home list reaches the best odds.

## Boundaries

- Home lists do not change which Pokémon live where, the encounter tables,
  trades, or the Pokédex screens' layout.
- There is no third home list. Sevii, Sinjoh, and the Safari Zones'
  Kalos are National-only, because nobody starts there. A later region with
  its own origin registers its own home list.
- Every upgrade scene is idempotent: a professor never upgrades a Pokédex
  twice.
- A saved Kanto or Johto active list is the Kanto–Johto home list; a saved
  Hoenn list is the Hoenn home list. Region grants recorded in a save are
  ignored, since the upgrade shows everything.

## Presentation

The regional mode's
heading names the home land: "KANTO–JOHTO" or "HOENN". Numbers in regional mode
run from 1 for the first species of the home list; National mode uses National
numbers.

Birch's upgrade uses his lab's "upgraded to the National mode" line, at the end
of his thanks after the rescue. Elm's and Oak's are short lines in their own
voices, at the end of the traveller's first talk in their labs, after whatever
else that talk has to say. A traveller who has no Pokédex yet
gets the upgrade on a later talk. In-game text writes the home land as
"KANTO-JOHTO" with a hyphen.

## Playtesting

- A Hoenn-origin player catches a Gen V Pokémon in Hoenn before any travel and
  sees it in regional mode at once.
- A Johto-origin player sails to Hoenn, catches ten Hoenn Pokémon, then rescues
  Birch: all ten appear in National mode, marked caught, right after his thanks.
- A Hoenn-origin player visits New Bark first and Pallet second: Elm upgrades,
  Oak notices it is done.
- A player who never leaves home still gets the upgrade from their own
  professor at their milestone.
- Critical-capture odds do not change when the National upgrade arrives.

## Rationale

1. **Two lists, not three.** Gen I and Gen II roam both Kanto and Johto, so a
   Kanto-only list of 151 would hide half of what a Kanto-origin player meets
   at home. One list for the land matches the world.
2. **Everything, not region by region.** Most of what a traveller meets is in
   no region's list at all (the Safari Zones' Kalos, Sevii's Galar, later
   evolutions). Only "everything" covers it.
3. **The professor, not arrival.** Meeting the professor is a scene the player
   can find and remember, and the Route 101 rescue brings every traveller to
   Birch.
4. **Home milestones stay.** A player who never travels still deserves a
   National mode for the Safari Zones and later evolutions.

## References

- [Regional and National Pokédex](regional-national-pokedex.md)
- [Wild encounters v2](wild-encounters-v2.md#natives), which decides what lives
  where
- [Johto, Hoenn, and Kanto starting regions](wayfarer-regional-start-choice.md)
- [Hoenn independent story beats](hoenn-independent-story-beats.md)
