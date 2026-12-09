# Item descriptions on pickup

PRD: [Quality of life](../roadmap/prds/quality-of-life.md#item-descriptions-on-pickup)
Implemented: Yes

## Scope

This spec makes the PRD's
[item descriptions on pickup](../roadmap/prds/quality-of-life.md#item-descriptions-on-pickup)
precise: when the item header box shows, what it holds and which item scripts
show it. It doesn't cover the bag's own item descriptions.

## Behavior

### The header box

- When the player gets an item, a box opens across the top of the screen with
  the item's icon on the left and its bag description beside it.
- The description is rewrapped to about 32 characters a line. A one-line
  description sits a few pixels lower, nearer the middle of the box.
- The box opens after the "found" or "obtained" message is printed and stays
  up through the "put away in the … POCKET" message. It closes when that
  message is dismissed.
- It shows **every time** an item is received, not only the first time.
  `OW_SHOW_ITEM_DESCRIPTIONS` is `OW_ITEM_DESCRIPTIONS_ALWAYS` in
  `include/config/overworld.h`.
- In a dark place lit by Flash, and in the Battle Pyramid, the icon is drawn a
  second time as an object window so the darkness doesn't hide it.
- The code is `ScriptShowItemDescription` and `ScriptHideItemDescription` in
  `src/overworld.c`, called by the `showitemdescription`,
  `showberrydescription` and `hideitemdescription` script macros.

### Where it shows

The box shows wherever the shared item scripts run:

- Item balls, including the daily world slots' dynamic finds (`finditem`,
  `Std_FindItem`).
- Hidden items (`EventScript_PutHiddenItemInPocket`).
- Items given by NPCs through `giveitem` (`Std_ObtainItem`).
- Berry trees and Apricorn trees, which use the berry variant of the box.

### Where it doesn't show

- Items handed over with `msgreceiveditem` (`Std_ReceivedItem`). This covers
  the Silph Co. floor pickups and other Wayfarer scripts that add the item
  themselves and print their own message.
- Decorations, which have no item description.

## Save and memory

- `OW_ITEM_DESCRIPTIONS_ALWAYS` keeps no per-item record, so the save layout
  and EWRAM use don't change. The first-time mode would add a bit per item to
  `SaveBlock3`.
