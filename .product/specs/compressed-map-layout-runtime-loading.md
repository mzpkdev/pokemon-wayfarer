# Compressed map layout runtime loading

PRD: [Content-preserving map layout compression](../prds/compressed-map-layouts.md)
Implemented: Yes

## Scope

This specification owns the runtime descriptor boundary, decompression lifetime, map
and connection copying, special consumers, and failure behavior.

## Invariant

`gBackupMapLayout` and `sBackupMapData` remain the mutable field-gameplay map. ROM
payloads are immutable inputs only. Consumers do not inspect codecs, LZ headers, or
payload addresses.

Both raw and hybrid Wayfarer builds use the same 16-byte descriptor contract. Standalone
games keep their existing raw layout representation.

## Validation boundary

Before use, the Wayfarer loader checks:

- non-null, aligned descriptor and payload pointers;
- payload containment in the generated linker section;
- known codec and nonzero, bounded sizes;
- decoded size sufficient for the layout geometry; and
- for LZ77, a bounded token walk that cannot read past stored bytes or produce past the
  declared decoded size.

The preflight accepts alignment padding only after the decoded stream. It runs before
the BIOS-compatible decompressor. The loader does not calculate CRCs or retain a
verification cache because linked ROM is trusted and immutable.

## Memory lifetime

A map load first determines the largest decoded payload needed by the current layout or
any connected layout. It allocates one scratch buffer of that size, reuses it
sequentially, and releases it after the current map and connection strips have been
copied.

Raw layouts require no decode buffer. Short-lived view APIs used by special consumers
may allocate and release a buffer around one operation. No decompressed layout remains
resident during ordinary field play.

Hybrid loading may produce a brief visible hitch when the player crosses a connected-map
boundary without a fade. This is accepted. The loader does
not preload adjacent layouts or retain a decoded-layout cache to remove that pause;
those would extend memory lifetimes and add state the feature does not otherwise need. Faded warps use the same bounded loading model.

## Layouts picked on entry

A map's transition script can pick another layout with `setmaplayoutindex`: Shoal Cave's
tides, the night roofs, Sky Pillar's floors. Trainer Tower picks each floor's layout
for its battle mode the same way. The first load happens before that script
runs. When the script picked a different layout, both load paths (warp and connected-map
crossing) load the map again from it, before the load script and anything else that reads
the terrain. The player sees the picked terrain on arrival.

The second load uses the same bounded memory and the same failure behavior as the first.
A map whose script keeps its layout loads once.

## Access API

Production code uses the map-layout module for:

- full copies into a caller-owned grid;
- rectangular copies with source and destination bounds;
- one-tile reads; and
- scoped read-only views for consumers that need several source reads.

The field loader, all four connection directions, Battle Pyramid, Trainer Hill, Secret
Bases, decorations, origin/persistence helpers, and any other direct consumer use this
boundary. The source audit prevents new direct payload dereferences.

## Failure behavior

Invalid geometry, descriptor ranges, sizes, streams, bounds, allocation failures, and
invalid view lifetime return a small `MapLayoutLoadError`. A field-load failure clears
the partial backup grid, stops scripts and player input, and enters a terminal blank
screen rather than exposing a partially decoded map.

Failures are fail-stop. There is no fallback from compressed bytes to unrelated raw
bytes in the same image, and no elaborate diagnostic UI.

## Save compatibility

Storage mode is not saved. Layout IDs, map IDs, coordinates, tiles, and persistent world
state are unchanged, so a save created by hybrid must continue under raw and vice versa.
