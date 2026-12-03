# Regional Pokédex catalogs

PRD: [Regional and National Pokédex](../prds/regional-national-pokedex.md)
Implemented: Yes

## Scope

This specification depends on
[Canonical National Pokédex foundation](canonical-national-pokedex.md). It
defines the catalog registry and the persistent active-catalog selection, the
regional and National membership facade, the script interface, trade
independence, and the catalog-dependent real critical-capture calculation.
[Home Pokédex lists](home-pokedex-lists.md) defines the lists the registry
holds, what National mode shows, and who gives the National upgrade.

## Behavior

### Catalog registry

`enum DexRegionId` is `DEX_REGION_NONE`, `DEX_REGION_KANTO`, `DEX_REGION_JOHTO`,
`DEX_REGION_HOENN`, and `DEX_REGION_COUNT`. It is the only region identifier.
Its nonzero values select a catalog in `sDexCatalogs` (`game/src/pokedex.c`),
which holds, for each region:

- the region ID;
- the entry count of its table of ordered local entries, each mapped to a
  National ID (local entries are numbered from 1; entry 0 is invalid); and
- the regional-mode display name and description text.

`DEX_REGION_KANTO` and `DEX_REGION_JOHTO` describe the same Kanto–Johto home
list and share its table, name, and title; `DEX_REGION_HOENN` describes the
Hoenn home list. A registered region ID is nonzero, below `DEX_REGION_COUNT`,
and below 32. `DEX_REGION_NONE`, `DEX_REGION_COUNT`, and unregistered values
are invalid for selection and for the script interface.

Catalog order is authored data (`game/src/pokemon.c`), not an arithmetic
assumption about National numbers. A local entry resolves only through its own
catalog. Every declared National ID passes `Dex_IsValidNationalId`; a
duplicate within one catalog, a zero, or an out-of-range ID fails a host-side
catalog validation test. The tables' terminal zero is not a local entry.
Adding a region means adding one `DexRegionId` value and one registry record,
with no new compile-time flag, active-catalog field, or UI path.

### Persistent state and initialization

`struct Pokedex` in `gSaveBlock2Ptr` carries:

```c
u8 activeRegion; // enum DexRegionId value
u32 nationalExtensionMask;
```

`ResetPokedex` initializes `activeRegion` to Johto. The
[starting-origin contract](wayfarer-regional-start-choice.md) then lets the
selected origin choose its home list: Kanto–Johto for Pallet and New Bark,
Hoenn for Littleroot. This runs once before play begins; travel, Continue, and
professor visits preserve the selection. `nationalExtensionMask` is not read
for visibility and not written; see
[Home Pokédex lists](home-pokedex-lists.md#persistent-state). A save-layout and
save/load test verifies both fields round-trip exactly.

The build supports no other save layout, and has no migration code or
compatibility branch for earlier Pokédex state. An invalid stored active-region
value is a safe initialization failure: regional and National queries return
an empty set, script mutation refuses it, and the UI shows an empty list that
can be exited. It never selects a different catalog, accesses arbitrary data,
or writes a fallback value during a query.

### Active regional facade

```c
enum DexRegionId Dex_GetActiveRegion(void);
bool8 Dex_SetActiveRegion(enum DexRegionId region);
u16 Dex_GetActiveRegionalEntryCount(void);
enum NationalDexOrder Dex_RegionalEntryToNational(u16 localEntry);
u16 Dex_NationalToRegionalEntry(enum NationalDexOrder id);
bool8 Dex_IsRegionalEntryVisible(enum NationalDexOrder id);
u16 Dex_GetRegionalVisibleProgress(u8 flagCase);
bool8 Dex_HasCompletedRegionalVisibleEntries(void);
```

`Dex_SetActiveRegion` accepts only a registered region and changes only the
active catalog. It does not clear global progress or touch the National
upgrade. For an invalid region it returns false with no state change.

`Dex_RegionalEntryToNational` accepts local entries 1 through the active
catalog's entry count; invalid entries return `NATIONAL_DEX_NONE`.
`Dex_NationalToRegionalEntry` returns the active catalog's unique local entry,
or zero when absent or invalid. Generic regional count, completion, UI list,
search filtering, area presentation, trainer-card count, rating, and number
formatting use this facade, never `IS_HNS`, `IS_FRLG` or `REGIONAL_DEX_COUNT`.
Kanto-, Johto- and Hoenn-specific count helpers remain for the named content
that asks for one land.

The standard renderer uses the generic `DEX_MODE_REGIONAL` mode and reads the
active catalog's display name for its mode label, title, and mode-selection
text.

### National facade

```c
bool8 Dex_GrantNationalExtension(enum DexRegionId region);
bool8 Dex_HasNationalExtension(enum DexRegionId region);
u32 Dex_GetNationalExtensionMask(void);
bool8 Dex_UpgradeToNational(void);
bool8 Dex_HasNationalUpgrade(void);
```

`Dex_UpgradeToNational` enables National mode through the existing mechanism,
is idempotent, and returns true. `Dex_HasNationalUpgrade` reflects the same
gate. `Dex_GrantNationalExtension` returns true for a registered region and
changes nothing; `Dex_HasNationalExtension` returns whether the upgrade is held.

Before the upgrade, player-facing Pokédex consumers use only the active
regional facade, and National mode, its list, and its progress are
unavailable. After it, `Dex_IsNationalEntryVisible` is true for every valid ID
whose species is enabled, and `Dex_GetNationalVisibleEntryCount`, first/next
iteration, progress, and completion operate on that set. National iteration
yields ascending National ID; a National sort order applies its canonical
order to the same predicate.

The general Pokédex possession flag remains the menu gate; the National flag
remains the National-mode gate. Neither a selected catalog nor the upgrade
makes the Pokédex menu available without the possession flag.

### Trade independence and received progress

Pokédex membership is presentation and progress-accounting policy, never trade
eligibility. None of `CheckValidityOfTradeMons`, `CanTradeSelectedMon`,
`GetUnionRoomTradeMessageId`, `CanRegisterMonForTradingBoard`, and
`CanSpinTradeMon` applies an active-regional, National-upgrade, extension, or
membership gate, and `GetGameProgressForLinkTrade` applies no origin-progress
gate to Wayfarer-to-Wayfarer trades. A player's or
partner's Wayfarer origin, active catalog, National state, extension mask, or
visible membership must not reject a valid trade offer, receipt, registration,
or spin-trade choice. None of these trade paths may call the regional or
National membership facade to decide whether a Pokémon can be traded.

Ordinary non-Pokédex restrictions still apply: `cannotBeTraded`, keeping one
usable party member, requested trade type or Egg pairing, and link protocol
compatibility. They are separate from catalog membership.

On a completed trade, `UpdatePokedexForReceivedMon` converts a valid received
non-Egg species to its canonical National ID, validates that ID, and records
seen and caught globally. It does not test regional or National membership.
Before the National upgrade, an entry outside the home list gets no temporary
row and does not affect visible progress or completion. When the upgrade makes
that ID visible, the ordinary National facade displays its existing progress
once. An invalid received species or canonical ID follows the existing safe
invalid-mon handling and never accesses a Pokédex flag. A trade neither selects
a catalog nor upgrades National mode.

### Critical-capture progress and real roll

`B_CRITICAL_CAPTURE` is `TRUE` and there is no `B_CRITICAL_CAPTURE_LOCAL_DEX`
switch. `B_CRITICAL_CAPTURE_IF_OWNED = GEN_LATEST` stays separate from the real
roll.

`Dex_GetCriticalCaptureProgress` returns one consistent snapshot of the home
list: `visibleCount` is `Dex_GetActiveRegionalEntryCount()` and `caughtCount`
is `Dex_GetRegionalVisibleProgress(FLAG_GET_CAUGHT)`, whether or not the
National upgrade is held. Travelling or upgrading never lowers a player's
odds. The function returns false and zeroes both outputs when the active region
is invalid, the catalog is malformed, or the visible set is empty. It does not
mutate Pokédex or battle state.

`CriticalCapture` consumes only this snapshot. If the facade returns false or
the denominator is zero, it returns false before calculating a band or reading
`RNG_BALLTHROW_CRITICAL`. Otherwise it uses the strict threshold comparison
`caughtCount > floor(visibleCount * threshold / 650)` in ascending bands of 30,
150, 300, 450, and 600, with base-odds multipliers of 50%, 100%, 150%, 200%,
and 250%; the 255 cap, divide by 6, and
`RandomUniform(RNG_BALLTHROW_CRITICAL, 0, MAX_u8) < rollThreshold` follow. A
real critical capture has the one-shake behavior and does not guarantee a
capture.

`B_CRITICAL_CAPTURE_IF_OWNED` applies only in successful-capture finalization.
At `GEN_LATEST`, an already globally caught target receives the critical-capture
throw presentation after a successful capture even if the real roll did not
succeed. An unowned target does not, unless the real roll succeeds. A failed
capture never receives the owned-species presentation. This rule does not change
the numerator, denominator, threshold, RNG roll, or capture success.

### Script interface

The script specials, with their numeric region constants documented beside the
command declarations (`game/data/specials.inc`, `game/src/event_data.c`):

| Special | Input | Output in `VAR_RESULT` |
| --- | --- | --- |
| `DexScript_SetActiveRegion` | `VAR_0x8004`: region ID | `TRUE` only for a registered region |
| `DexScript_GetActiveRegion` | none | active region ID, or `DEX_REGION_NONE` for invalid stored state |
| `DexScript_GrantNationalExtension` | `VAR_0x8004`: region ID | `TRUE` for a registered region |
| `DexScript_HasNationalExtension` | `VAR_0x8004`: region ID | `TRUE` only when the National upgrade is held |
| `DexScript_UpgradeToNational` | none | `TRUE` |
| `DexScript_HasNationalUpgrade` | none | `TRUE` only when National mode is enabled |

No special exposes the full `u32` mask. Mutating specials validate input before
touching persistent state; invalid input produces `FALSE`, and query specials
have no side effects. The National upgrade is given by the professors' scenes
described in [Home Pokédex lists](home-pokedex-lists.md#who-gives-the-upgrade).

### Failure handling

Catalog registry validation fails for a malformed record, duplicate local
mapping, invalid National ID, or an entry count that differs from its data.
Runtime query failures return safe empty or false values. Invalid script
arguments have no side effects. An empty regional catalog or National set
presents an empty but closable UI, reports zero progress, and is not complete,
and gives real critical capture no roll.

### Validation

The following hold:

1. Registry tests compare every local entry with the table sources, require
   contiguous local entries from 1 with valid National IDs and no internal
   duplicate, and reject a zero or any entry after the valid range.
2. A new save starts with Johto active, and a save/load round trip restores
   `activeRegion` and `nationalExtensionMask` exactly.
3. The active regional facade lists, numbers, counts, searches, and completes
   only the selected catalog; switching a valid catalog does not alter global
   seen/caught flags or the National upgrade.
4. Invalid active-catalog and local-entry values return the specified empty
   results, never access a Dex flag, and leave stored state unchanged.
5. Before the upgrade the UI exposes only the home list; after it, National
   mode shows every enabled species once.
6. Generic regional and National UI, search, area, trainer-card count, Summary
   display and shortcut, ratings, completion, start-menu, credits, television,
   Match Call, Hall of Fame, Easy Chat, and caught-mon battle consumers agree
   with the facade, with no generic `REGIONAL_DEX_COUNT`, build-identity
   regional choice, or duplicate union loop. Trade code is excluded and covered
   by tests 11 and 12.
7. Switching the active catalog among Kanto, Johto, and Hoenn updates the
   regional-mode label and list without selecting a name through `IS_HNS` or
   `IS_FRLG`.
8. Script tests cover every special, every invalid region ID, grant-before-
   upgrade and upgrade-before-grant, and query results; invalid calls preserve
   all persistent state.
9. The Wayfarer configuration has `B_CRITICAL_CAPTURE = TRUE`, no live
   `B_CRITICAL_CAPTURE_LOCAL_DEX` path, and `B_CRITICAL_CAPTURE_IF_OWNED =
   GEN_LATEST` as a presentation-only rule.
10. Critical-capture fixtures count only distinct caught entries in the home
    list over the home list's size, before and after the upgrade; empty,
    invalid, malformed, and zero-denominator fixtures return no real critical
    capture, perform no critical RNG read, and mutate nothing. Pure-helper
    tests cover equality and one-above boundaries for all five bands, every
    multiplier, the 255 cap, divide-by-6, and the Catching Charm; battle
    integration pins `RNG_BALLTHROW_CRITICAL` to 0 and `MAX_u8`. Owned-species
    visual tests cover successful and failed captures of owned and unowned
    species.
11. Parameterized trade tests cover every ordered pair of distinct Kanto,
    Johto, and Hoenn Wayfarer origins at local link setup and normal local
    link-trade offer and receipt, every National-upgrade state, and a valid
    species absent from the home list. Union Room offer and receipt,
    trading-board registration, and spin trade accept that species without a
    membership, origin, or National-mode rejection. Separate fixtures keep the
    `cannotBeTraded`, last-usable-party-member, requested-type or Egg-pairing,
    and link-protocol rejections.
12. A completed-trade fixture receives a valid canonical species absent from
    the home list before the upgrade. It records global seen and caught flags,
    contributes no hidden row or visible progress, then appears exactly once
    with both flags when the upgrade makes it visible. Invalid received
    species and converted IDs do not access Pokédex flags.

## References

- [Regional and National Pokédex](../prds/regional-national-pokedex.md)
- [Canonical National Pokédex foundation](canonical-national-pokedex.md)
- [Home Pokédex lists](home-pokedex-lists.md)
- `game/src/pokemon.c`: the regional tables and conversion helpers
- `game/src/pokedex.c`: `sDexCatalogs` and the facade
- `game/src/battle_script_commands.c`: `CriticalCapture`, `FinalizeCapture`;
  `game/test/battle/capture.c`: owned-species presentation tests
- `game/src/trade.c`, `game/src/link.c`: trade validity and received-Pokémon
  progress
