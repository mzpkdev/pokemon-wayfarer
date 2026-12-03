# Canonical National Pokédex foundation

PRD: [Regional and National Pokédex](../prds/regional-national-pokedex.md)
Implemented: Yes

## Scope

This is the foundation of the Pokédex: the standard Pokéemerald Expansion
style renderer and one safe canonical National-ID facade. Home lists, the
National upgrade and the catalog registry are in
[Regional Pokédex catalogs](regional-pokedex-catalogs.md) and
[Home Pokédex lists](home-pokedex-lists.md).

It also defines the common critical-capture progress snapshot; the catalogs
spec says which visible set that snapshot describes.

Trade eligibility is not a consumer of this facade.
[Regional Pokédex catalogs](regional-pokedex-catalogs.md) defines trade
independence and the receipt of catalog-hidden Pokémon.

## Behavior

### Renderer

`POKEDEX_PLUS_HGSS` is `FALSE`, so `CB2_OpenPokedex` and new-entry display take
the standard renderer in `game/src/pokedex.c`, with its normal list, search,
information, area, cry, and size flows. The start-menu Pokédex action always
enters the standard renderer, and the Summary shortcut opens the standard
renderer at the selected canonical National ID. The build has no HGSS renderer.
A renderer replacement consumes the facade defined here.

### Canonical identifiers and bounds

The Pokédex has one identifier domain, `enum NationalDexOrder`, with
`NATIONAL_DEX_COUNT` as its count. The build has no separate Obtainable Dex.

`NATIONAL_DEX_COUNT` is the inclusive maximum valid canonical ID. All loops
over canonical IDs use `for (id = 1; id <= NATIONAL_DEX_COUNT; id++)` or an
equivalent inclusive iterator. No code may use `< NATIONAL_DEX_COUNT` when it
means to cover the canonical ID domain. Buffers use `NATIONAL_DEX_COUNT + 1`
only where slot 0 is deliberately unused.

One validation helper guards every public facade function before it reads or
writes a Dex flag. It accepts only `1 <= id <=
NATIONAL_DEX_COUNT`. Invalid IDs, `NATIONAL_DEX_NONE`, zero, sentinels, and
IDs above the configured count return false or zero for queries and do nothing
for flag writes. They must not index a flag array, a species table, or a sort
table.

The first executable operation in `GetSetPokedexFlag` is
`if (!Dex_IsValidNationalId(nationalDexNo)) return 0;`. It occurs before any
decrement, index, bit, mask, switch, or Dex-flag pointer access. Caller-side
validation is additional defense, not a substitute. For an invalid ID it
returns zero, makes no flag write, and leaves both seen and caught arrays
unchanged for every get, set, or unknown case value. This prevents ID zero from
underflowing before the bit-array access.

All species-to-Dex conversion consumers validate their result before flag
access. No code assumes that a species conversion, a
catalog conversion, or a sort table always produced a valid ID.

### Common National visibility facade

The public, renderer-independent interface lives in `include/pokedex.h`.
Consumers use it rather than their own membership loops.

```c
bool8 Dex_IsValidNationalId(enum NationalDexOrder id);
bool8 Dex_IsNationalEntryVisible(enum NationalDexOrder id);
u16 Dex_GetNationalVisibleEntryCount(void);
enum NationalDexOrder Dex_GetFirstVisibleNationalEntry(void);
enum NationalDexOrder Dex_GetNextVisibleNationalEntry(enum NationalDexOrder after);
u16 Dex_GetNationalVisibleProgress(u8 flagCase);
bool8 Dex_HasCompletedNationalVisibleEntries(void);
```

`Dex_GetFirstVisibleNationalEntry` returns `NATIONAL_DEX_NONE` for an empty
set. `Dex_GetNextVisibleNationalEntry(NATIONAL_DEX_NONE)` returns the first
visible ID and is the only restart operation. For a valid nonzero `after`, it
returns the least visible ID strictly greater than `after`, or
`NATIONAL_DEX_NONE` when none exists. Any nonzero invalid `after`, including a
value above `NATIONAL_DEX_COUNT` or a sentinel, returns `NATIONAL_DEX_NONE`.
It never restarts, wraps, or returns the first entry for an invalid iterator.
This rule also applies when the cursor came from a malformed catalog conversion
or sort-table value. All current and future common-facade iterators use only
`NATIONAL_DEX_NONE` as their explicit restart token.

`Dex_IsNationalEntryVisible` is true for every valid canonical ID whose species
is enabled in the build; the count and iteration functions use that predicate.

`Dex_GetNationalVisibleProgress` accepts only `FLAG_GET_SEEN` and
`FLAG_GET_CAUGHT`; any other case returns zero. It counts each visible ID once.
`Dex_HasCompletedNationalVisibleEntries` evaluates precisely the visible set
and uses the existing `dexNotRequired` and mythical requirement exceptions.
The empty set is not a completion result.

### Critical-capture foundation

The real critical-capture calculation takes its denominator from the common
facade, not from a compile-time regional, National or Obtainable count:

```c
bool8 Dex_GetCriticalCaptureProgress(u16 *caughtCount, u16 *visibleCount);
```

It takes one consistent caught and visible-count snapshot. It returns `FALSE`
and writes zero to both outputs when the relevant visible set is invalid or
empty, and `TRUE` only when both values describe the same valid visible set.
[Regional Pokédex catalogs](regional-pokedex-catalogs.md#critical-capture-progress-and-real-roll)
defines that set. The battle code treats `FALSE` as no real critical capture,
with no threshold calculation or random roll.

A pure, test-visible helper receives the caught count, visible count, base
catch odds, and Catching Charm state, and returns whether a real critical roll
is possible plus the final roll threshold. It uses strict bands at `30`,
`150`, `300`, `450`, and `600` over `650`; multipliers of `50%`, `100%`,
`150%`, `200%`, and `250%`; the 255 cap; and a division by 6. The Catching
Charm uses `(100 + B_CATCHING_CHARM_BOOST) / 100`.

`B_CRITICAL_CAPTURE_IF_OWNED = GEN_LATEST` is not an input to the helper or the
real probability roll. `FinalizeCapture` uses it as the separate Gen 9 rule
that gives a successful capture of an already caught species the critical
presentation.

All National list creation, National search filtering, progress displays,
trainer-card count, ratings, completion logic, Summary display and shortcut
handling, credits, and National completion consumers go through this facade.
Trade eligibility never queries it or a replacement membership predicate.
Trade receipt validates a converted canonical ID and records its global flags.

### Lists, sort tables, and UI capacity

The standard UI uses `NATIONAL_DEX_COUNT` and the common iterator for every
National list order. Numerical order lists visible entries in increasing
canonical ID. Alphabetical, weight, and height order walk their canonical
tables, discard invalid table values, and include an ID only when the common
visibility predicate permits it. Seen and caught filters still apply to the
corresponding sorted list operation.

`gPokedexOrder_Alphabetical`, `gPokedexOrder_Height`, and
`gPokedexOrder_Weight` in `game/src/data/pokemon/pokedex_orders.h` each have
exactly `NATIONAL_DEX_COUNT` entries, contain every valid canonical
valid canonical ID once, with no zero, out-of-range entry, or duplicate. A table
error fails a host-side validation test rather than silently producing a
missing, repeated, or unsafe UI row. Host tests under `game/test/` cover flag
bounds, canonical iteration, sort-table validation, progress, completion, and
randomizer separation.

Use `NATIONAL_DEX_COUNT` for every list allocation, sentinel initialization,
scroll boundary, digit-width decision, and Summary display. A four-digit
display is required when the count exceeds 999. The Summary screen must use
canonical IDs and `NATIONAL_DEX_COUNT`, never an Obtainable count.

The standard renderer's National-sized list (`NATIONAL_DEX_COUNT + 1` entries)
fits the EWRAM heap (`0x1C500` bytes, `game/include/malloc.h`) alongside its
normal graphics, windows, sprites, tasks, and search state. A memory-capacity
test with an instrumented allocator opens National mode, navigates, enters and
exits an entry page and search, and closes the Pokédex without allocation
failure, memory corruption, or a leaked allocation, and keeps peak heap use
within the limit.

### Randomizer separation

Randomizer candidate selection is governed by its own enabled-species and
randomizer policy, not by Pokédex visibility. A test proves that altering the
visible-membership predicate cannot alter randomizer candidate eligibility.

### Failure handling

Malformed sort data is a build or host-test failure. A runtime invalid ID is a
safe empty result as specified above. A UI list that receives no visible entry
must render an empty list and remain navigable to exit; it must not calculate a
negative last selection, dereference a sentinel, or open an information page.

### Validation

The following hold:

1. The Wayfarer build compiles with `POKEDEX_PLUS_HGSS` false and has no
   `SEPARATE_OBTAINABLE_DEX`, `OBTAINABLE_DEX_COUNT`, `ObtainableDexOrder` or
   other Obtainable-Dex symbol, and no `pokedex_plus_hgss.c`.
2. Opening the start-menu Pokédex and a caught-entry page reaches the standard
   renderer; no Summary shortcut calls another renderer.
3. Numerical National iteration contains IDs 1 and `NATIONAL_DEX_COUNT` in
   order, exactly once, and neither zero nor an ID above the count.
4. The three canonical sort tables each contain exactly the valid canonical
   domain once; a fixture with a zero, duplicate, missing final ID, or
   out-of-range ID fails the table validator.
5. `Dex_IsValidNationalId`, flag access, first/next iteration, visible count,
   progress, and completion reject 0, `NATIONAL_DEX_NONE`, a sentinel, and
   `NATIONAL_DEX_COUNT + 1` without reading or writing a Dex flag. Direct
   `GetSetPokedexFlag` tests verify this for every get, set, and unknown case,
   comparing the seen and caught arrays byte-for-byte before and after.
6. Search and each numerical, alphabetical, height, and weight list include
   only visible entries and preserve the seen/caught filter. The last enabled
   canonical entry and a configured entry above official 1025 display safely.
7. Summary displays the canonical number with the correct width and question
   marks for an invalid conversion, without accessing a Dex flag.
8. Trainer-card National count and National completion agree with the common
   facade for fixtures with required, exempt, mythical, seen, and caught
   entries. Ratings, completion, credits, and trainer-card fixtures use
   canonical IDs and the facade, with no build-identity regional rule.
9. Randomizer candidate tests pass unchanged when a test seam suppresses a
   visible Pokédex entry.
10. The memory-capacity test passes within the heap limit.
11. `CriticalCapture` and its helper name no `OBTAINABLE_*`, `Obtainable*`,
    `GetNationalPokedexCount`, or `REGIONAL_DEX_COUNT` symbol, and an invalid
    or zero visible count returns no roll without division or RNG use.
12. Pure-helper fixtures preserve every strict threshold boundary, multiplier,
    Catching Charm result, the 255 cap, and the divide-by-6 result for a
    supplied snapshot, without uncontrolled RNG.
13. Iterator tests verify that `NATIONAL_DEX_NONE` returns the first visible
    entry, a valid last entry returns none, and every nonzero invalid iterator
    value (`NATIONAL_DEX_COUNT + 1`, sentinels, malformed catalog or sort-table
    values) returns none without restarting; a valid penultimate entry still
    returns the last entry.

## References

- [Regional and National Pokédex](../prds/regional-national-pokedex.md)
- [Regional Pokédex catalogs](regional-pokedex-catalogs.md)
- `game/src/pokedex.c`: flag, count, completion, list and renderer paths
- `game/src/pokemon_summary_screen.c`: Summary number width
- `game/src/battle_script_commands.c`: `CriticalCapture`, `FinalizeCapture`;
  `game/include/config/battle.h`: critical-capture configuration
- `game/include/malloc.h`: the heap size
