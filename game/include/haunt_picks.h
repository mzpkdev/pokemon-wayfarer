#ifndef GUARD_HAUNT_PICKS_H
#define GUARD_HAUNT_PICKS_H

#include "item.h"

// The pick screens haunt quests use (notable-haunts.md "Engine notes"): the Bag kind
// screen for Bring me, and the kind table behind it. The storage-screen variants live
// in chooseboxmon.c (SELECT_PC_MON_SPECIES_ANY_FORM, SELECT_PC_MON_HAUNT_LESSON).
// Wayfarer only.

// An item belongs to a kind when it sits in the kind's pocket, passes its match, and
// is not important (importance 0). FALSE for an unknown kind or item.
bool32 IsItemOfHauntKind(enum Item itemId, u32 kind);
// The one Bag pocket a kind's items sit in; POCKETS_COUNT for an unknown kind.
enum Pocket GetHauntItemKindPocket(u32 kind);
// The {KIND} text: "BERRY", "healing item", ... NULL for an unknown kind.
const u8 *GetHauntItemKindName(u32 kind);
// Whether the Bag holds at least one item of the kind.
bool32 HasItemOfHauntKind(u32 kind);
// Buffers "That's not a {KIND}." into gStringVar4 for the Bag kind screen's refusal.
void BufferHauntItemKindRefusal(u32 kind);

// Script specials. The kind is read from VAR_0x8005.
// specialvar VAR_RESULT, HasItemOfKind: TRUE if the Bag holds an item of the kind.
bool8 HasItemOfKind(void);
// special Bag_ChooseItemOfKind + waitstate: opens the Bag on the kind's pocket with pocket
// switching off; closes only on an item of the kind (VAR_ITEM_ID) or a cancel (ITEM_NONE).
void Bag_ChooseItemOfKind(void);

#endif // GUARD_HAUNT_PICKS_H
