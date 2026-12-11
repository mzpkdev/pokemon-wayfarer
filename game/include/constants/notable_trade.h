#ifndef GUARD_CONSTANTS_NOTABLE_TRADE_H
#define GUARD_CONSTANTS_NOTABLE_TRADE_H

// The haunts spec's Trade: what NotableTrade_GetOffer and NotableTrade_SetUp return to a script.

// NotableTrade_GetOffer: what the trainer in VAR_0x8006 proposes.
#define NOTABLE_TRADE_OFFER_NONE        0   // no trade: an unknown or double-battle trainer, a Nuzlocke or One-Type run
#define NOTABLE_TRADE_OFFER_TRADE       1   // a filler for one of the player's POKéMON; STR_VAR_2 is {FILLER}
#define NOTABLE_TRADE_OFFER_TRADE_BACK  2   // the player's POKéMON back for the filler; STR_VAR_2 is {TRADED}

// NotableTrade_SetUp, after YES: why the selection screen doesn't open.
#define NOTABLE_TRADE_REFUSAL_NONE      0
#define NOTABLE_TRADE_REFUSAL_NO_OFFER  1   // as NOTABLE_TRADE_OFFER_NONE
#define NOTABLE_TRADE_REFUSAL_POOL_FULL 2   // every traded-slot record is in use
#define NOTABLE_TRADE_REFUSAL_NOT_READY 3   // nothing in the party can be picked

// NotableTrade_CheckValue, after the pick.
#define NOTABLE_TRADE_PICK_ACCEPTED     0
#define NOTABLE_TRADE_PICK_UNFAIR       1   // its line value is below the offer's
#define NOTABLE_TRADE_PICK_FUSED        2   // a fused POKéMON, whose partner waits in storage

// NotableTrade_TakeHeldItem, before the scene.
#define NOTABLE_TRADE_ITEM_TAKEN        0   // none held, or it went to the Bag or the PC mailbox
#define NOTABLE_TRADE_ITEM_BAG_FULL     1
#define NOTABLE_TRADE_ITEM_MAILBOX_FULL 2

#endif // GUARD_CONSTANTS_NOTABLE_TRADE_H
