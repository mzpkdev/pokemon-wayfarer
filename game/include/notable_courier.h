#ifndef GUARD_NOTABLE_COURIER_H
#define GUARD_NOTABLE_COURIER_H

#include "constants/notable_courier.h"

// Courier's engine (notable haunts spec, Courier and Courier engine): the PARCEL, the saved courier state, the
// sender's trail, and the delivery to the recipient. The recipient's reward is the calling script's:
// NotableHaunt_EventScript_Reward with no haunt pays the recipient.

// Which follow-up a talk with this trainer plays now: COURIER_FOLLOWUP_*. Pure: it changes nothing.
u8 GetNotableCourierFollowUp(u8 characterId);
// The trail line for the active parcel's sender into gStringVar4: the recipient's haunt or Gym town, else the away
// line, checked partner, league lineup, Gym town, then haunt. FALSE, with nothing buffered, when the trainer isn't
// the sender of an active parcel.
bool8 BufferNotableCourierTrail(u8 characterId);

// Script specials. Each takes the talked-to character in VAR_0x8004.
bool8 NotableCourier_Give(void);           // VAR_0x8005 = haunt. VAR_RESULT: TRUE once given and the haunt claimed
u16 NotableCourier_FollowUp(void);         // VAR_RESULT: a COURIER_FOLLOWUP_* value
bool8 NotableCourier_BufferTrail(void);    // the trail into gStringVar4, and the trail bit set
bool8 NotableCourier_BufferDelivery(void); // the recipient's delivery line into gStringVar4
void NotableCourier_Settle(void);          // after the recipient's reward: the PARCEL goes, the sender gets +10

#endif // GUARD_NOTABLE_COURIER_H
