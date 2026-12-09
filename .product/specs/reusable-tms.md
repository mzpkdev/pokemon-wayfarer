# Reusable TMs

PRD: [Quality of life](../roadmap/prds/quality-of-life.md)
Implemented: Yes

## Scope

This spec makes the PRD's [reusable TMs](../roadmap/prds/quality-of-life.md#reusable-tms)
precise. It covers what a TM does when taught, how a TM shows in the Bag and
shops, and how the FRLG move tutors behave. It does not change which TMs the
world, givers or marts hand out.

## Behavior

### TMs are reusable

- `I_REUSABLE_TMS` is `TRUE` (`include/config/item.h`). Every TM has importance
  1, like an HM, so teaching one never removes it from the Bag
  (`src/data/items.h`).
- The challenge screen has no REUSABLE TMS row, and nothing switches TMs back
  to single-use. Its saved bit stays in place, renamed `unusedInfiniteTMs`, so
  the save layout doesn't change. Nothing reads it.
- Because a TM has importance, the Bag treats it like a machine, not a stack:
  - No quantity is shown beside it.
  - It cannot be sold, given to a Pokémon to hold, or deposited in the PC.
  - It cannot be Flung in battle.
- A shop that stocks a TM the player already owns, in the Bag or the PC, lists
  it as SOLD OUT and refuses the purchase. A shop never offers a second copy.
- Generated marts (`src/wayfarer_marts.c`) never stock an item with importance,
  so they carry no TMs.

### Duplicate TMs

Picking up or being given a TM the player already owns adds a copy to the
Bag. Nothing blocks or replaces it, and it shows no quantity, so a duplicate
looks like nothing happened. This applies to world item spots, daily world
slots, and item givers alike.

### Move tutors

- Move relearner TM moves are not removed from the Bag.
- The FRLG move tutors (`data/scripts/move_tutors_frlg.inc`) can be used again
  and again. They no longer set their one-time flag, and they skip the "This
  move can be learned only once" confirmation.
- The Sevii tutors keep their own one-time rule.
