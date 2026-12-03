# Regional and National Pokédex

Implemented: Yes

Specification: [Canonical National Pokédex foundation](../specs/canonical-national-pokedex.md),
[Regional Pokédex catalogs](../specs/regional-pokedex-catalogs.md)

The lists themselves, the National upgrade and who gives it are in
[Home Pokédex lists and the National upgrade](home-pokedex-lists.md). This
document covers what stays constant underneath: one canonical identity for every
species, one global progress record, trades that ignore the Pokédex, critical
captures and the Pokédex interface.

## Intent

Wayfarer has one Pokédex that describes the Pokémon the player can pursue
without losing the canonical National identity of every supported species. The
player sees a home list matched to their home land and, once upgraded, a
National list of every species. Seen and caught records are one global record,
so discovering a Pokémon before it becomes visible still counts when it later
appears.

It is a catalog and progression feature, not an encounter-selection feature.

## Design

### Catalogs and identifiers

The game has exactly one active regional Pokédex catalog, the player's home
list. A catalog is an ordered list of local entry keys, each of which resolves
to one canonical National ID. It controls the regional mode's list, numbers,
progress totals, and completion check. It does not create a second seen or
caught record.

Canonical National IDs cover every enabled official National entry through Gen
9, ending at official National ID 1025. The enabled registry also has separate
regional-form entry keys above the official range, through 1080. Those keys
appear in National mode only and are not renumbered into the official sequence.
UI, sorting, storage, and bounds checks use `NATIONAL_DEX_COUNT`, rather than
a literal 1025 or 1080.

One region ID identifies a catalog everywhere. Kanto and Johto share one
catalog, the Kanto–Johto home list; Hoenn has its own.

### Progress and completion

Seen and caught state is global and keyed by canonical National ID. Catalog
membership only determines whether an entry is displayed and counted in the
current regional or National view. It never clears, copies, or reassigns
progress when the visible set changes.

For every visible list, the seen and caught totals count distinct visible
entries with the corresponding global flag. Completion evaluates the same
visible set, applying the `dexNotRequired` and mythical requirement rules.

### Trading and global progress

Pokédex membership never limits a trade. Players may offer and receive a valid
Pokémon across Wayfarer origins regardless of the active regional catalog,
National-upgrade state, or whether either species is currently visible in a
Pokédex list. A trade never selects an active catalog or upgrades the
Pokédex.

When a player receives a valid non-Egg Pokémon, the game records its seen and
caught state globally by canonical National ID even if that ID is outside the
current visible set. The entry stays absent from the Pokédex until the
National upgrade makes it visible. It then appears once with the progress
already recorded. Non-Pokédex trade restrictions still apply: a Pokémon's
`cannotBeTraded` status, the last usable party member, requested trade type or
Egg pairing, and link protocol compatibility.

### Critical captures

Wayfarer has real critical captures. The probability uses the home list only,
before and after the National upgrade: the number of home-list species caught
over the home list's size. Travelling or upgrading never lowers a player's
odds, and completing the home list reaches the best odds. An empty or invalid
visible set never produces a critical capture. The Catching Charm multiplier
is part of the probability calculation.

Separately, a successful capture of an already caught species can appear
critical under `B_CRITICAL_CAPTURE_IF_OWNED = GEN_LATEST`, even when the real
roll did not succeed. It does not change that roll's probability.

### Interface

The Pokédex uses the standard pokeemerald-expansion-style interface, with its
list, search, information, area, cry, size, and sorting flows. The HNS-specific
HGSS renderer is not part of the build. A future renderer replacement would
consume the same catalog facade.

## Boundaries

- The player's origin selects the home list; see
  [Johto, Hoenn, and Kanto starting regions](wayfarer-regional-start-choice.md).
- Catalog membership does not change wild encounters, randomizer species
  availability, species data, encounter selection, or battle mechanics other
  than the real critical-capture behavior defined here.
- Pokédex catalog membership, origin and National mode are never a trade
  restriction.
- The build supports one save layout; the Pokédex has no compatibility branch
  for earlier layouts.

## Presentation

The player sees regional and National modes. Regional mode means the one home
list; National mode means every enabled species. The interface calls the home
list a "regional Pokédex catalog".

Unknown, out-of-range, disabled, or malformed catalog entries are never shown
as a Pokémon. A failed script call leaves the player's catalog, National-upgrade
state, and global progress unchanged. Repeating a valid call is successful and
leaves the same state in place.

## Interactions

The general Pokédex possession flag is the start-menu gate. The National
upgrade is the mode gate. The active-catalog selection decides regional
membership behind common APIs. The standard UI, Summary screen, ratings,
completion checks, start menu, credits, trainer-card counts, search, and any
future renderer use those APIs and do not reimplement membership logic.
Trade eligibility deliberately does not consume the membership facade; trade
receipt uses the canonical ID only to record global progress.

Critical-capture code obtains its caught and total values from the same common
facade, not from the build identity or a local-versus-National switch.

Randomizer policy is independent. A randomizer may choose an enabled species
that is absent from the current Pokédex membership, and a visible Pokédex
entry does not make that species randomizer-eligible.

## Constraints

- Persistent state is one active regional catalog identifier and one `u32`
  National-extension mask, plus the base Pokédex state; the mask is unused for
  visibility. No per-region seen or caught arrays exist.
- Every use of a Pokédex flag validates a canonical ID first. Valid canonical
  IDs are inclusive from 1 through `NATIONAL_DEX_COUNT`; 0, sentinels, and
  values above the count are invalid.
- Catalog, sort, list, and completion iteration use inclusive canonical bounds
  and preserve the end entry.
- The canonical alphabetical, height, and weight tables contain each enabled
  canonical ID exactly once and no invalid or duplicate ID.
- The standard renderer's National-sized allocations fit the EWRAM heap with
  its normal graphics, windows, sprites, and task allocations, and a test
  demonstrates it.
- `B_CRITICAL_CAPTURE` is `TRUE`. `B_CRITICAL_CAPTURE_IF_OWNED` is
  `GEN_LATEST`, a successful-capture presentation rule that is not an input to
  the real critical-capture roll.

## Playtesting

Playtesting verifies that the home list is understandable before the upgrade,
that the National list shows every species once upgraded, and that an entry
seen before it became visible appears with its existing progress. The
standard UI's search, sort, information, area, cry, and size screens stay
usable with four-digit National numbers and regional-form entry keys.

## References

- [Canonical National Pokédex foundation](../specs/canonical-national-pokedex.md)
- [Regional Pokédex catalogs](../specs/regional-pokedex-catalogs.md)
- [Home Pokédex lists and the National upgrade](home-pokedex-lists.md)
