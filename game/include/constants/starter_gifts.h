#ifndef GUARD_CONSTANTS_STARTER_GIFTS_H
#define GUARD_CONSTANTS_STARTER_GIFTS_H

// Regional starter gifts: each land's gifter offers one pick of three starters, once per game,
// for a local deed (.product/specs/regional-starter-gifts.md). Scripts pass the gifter in VAR_0x8004.
#define STARTER_GIFT_OAK        0 // Kanto, Pallet lab: beat Blue
#define STARTER_GIFT_ELM        1 // Johto, New Bark lab: show him a hatched Pokémon
#define STARTER_GIFT_BIRCH      2 // Hoenn, wherever Birch stands: beat Norman
#define STARTER_GIFT_COZMO      3 // Unova, Fallarbor: return the Meteorite
#define STARTER_GIFT_BAOBA      4 // Kalos, Safari Zone Gate: finish his challenge
#define STARTER_GIFT_SAMSON_OAK 5 // Alola, Melemele villa: report the Melemele survey
#define STARTER_GIFT_CELIO      6 // Galar, One Island: repair the Network Machine
#define STARTER_GIFT_COUNT      7

#define STARTER_GIFT_SLOT_COUNT 3
#define STARTER_GIFT_LEVEL      5

// StarterGift_GetStatus
#define STARTER_GIFT_STATUS_NONE     0 // never offered to this origin, or already taken
#define STARTER_GIFT_STATUS_UNEARNED 1 // open to this player, deed not done (Elm's deed is shown at the talk)
#define STARTER_GIFT_STATUS_OFFERED  2 // earned and not taken: the gifter offers it

// StarterGift_BufferLine, in VAR_0x8005
#define STARTER_GIFT_LINE_OFFER    0
#define STARTER_GIFT_LINE_FAREWELL 1

#endif // GUARD_CONSTANTS_STARTER_GIFTS_H
