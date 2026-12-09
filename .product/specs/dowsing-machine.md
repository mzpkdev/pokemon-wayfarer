# Dowsing Machine

PRD: [Quality of life](../roadmap/prds/quality-of-life.md)
Implemented: Yes

## Scope

This spec makes the PRD's [Dowsing Machine](../roadmap/prds/quality-of-life.md#dowsing-machine)
precise. It covers how the Dowsing Machine finds hidden items and the flag it
keeps. Which hidden items exist today is owned by
[Daily world slots](daily-world-slots.md).

## Behavior

### Using it

- The Dowsing Machine is the key item that was the Itemfinder. Using it from the
  Bag outside water (not while surfing or diving) puts the player into the
  Omega Ruby and Alpha Sapphire dowsing pose. Surfing or diving shows Dad's
  advice instead.
- While dowsing, the player walks and turns freely. When the player faces
  a hidden item that is within range, the machine's colour changes and a tone
  plays. It plays faster the closer the item is. The colour clears when the
  item is out of range or not faced.
- `I_ORAS_DOWSING_FLAG` is `FLAG_WAYFARER_DOWSING_ACTIVE`
  (`include/config/item.h`). It is set while a dowse is in progress and cleared
  when it ends.
- It is a saved flag. A dowse keeps running through a battle, and a game saved
  mid-dowse resumes it on Continue.
- A warp, a door, Escape Rope, Teleport, field moves and fishing end a dowse.
  A whiteout ends it too (`CB2_WhiteOut` in `src/overworld.c`), so no flag is
  left behind without its sprite.
- The flag is clear in a new game.
- `I_ORAS_DOWSING_SOUNDS` stays `TRUE`.

### What it finds

It finds the same hidden items the old Itemfinder did: only the items that are
resolved today and not yet picked up, including connected maps. See
[Daily world slots](daily-world-slots.md).

## References

- `src/oras_dowse.c`, `src/item_use.c`
- `FLAG_WAYFARER_DOWSING_ACTIVE` in `include/constants/flags.h`, in the coast
  bank (`include/constants/wayfarer_persistence.h`).
