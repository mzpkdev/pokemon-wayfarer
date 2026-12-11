#ifndef GUARD_CONSTANTS_NOTABLE_COURIER_H
#define GUARD_CONSTANTS_NOTABLE_COURIER_H

// Which Courier follow-up a talk plays (NotableCourier_FollowUp; notable haunts spec, Courier). Plain defines, so
// event scripts can use them.
#define COURIER_FOLLOWUP_NONE     0
#define COURIER_FOLLOWUP_DELIVERY 1 // the talked-to trainer is the active parcel's recipient
#define COURIER_FOLLOWUP_TRAIL    2 // the talked-to trainer is its sender, and the trail hasn't been told since

#endif // GUARD_CONSTANTS_NOTABLE_COURIER_H
