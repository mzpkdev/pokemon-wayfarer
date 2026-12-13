#ifndef GUARD_GYM_REMATCH_H
#define GUARD_GYM_REMATCH_H

// Gym Leader rematches (.product/specs/gym-leader-rematches.md): after their badge, each leader offers one rematch a
// day at their own Gym, at their rematch encounter, for prize money. IS_WAYFARER only.

#include "constants/gym_rematch.h"

#if IS_WAYFARER

// Whether a Nuzlocke run, either mode, is offered rematches. They are: a rematch is an opt-in battle with stakes,
// fought under the run's own rules, unlike a spar (spec "Challenge modes").
#define GYM_REMATCH_OFFERED_IN_NUZLOCKE TRUE

// One seat per rematch: the 23 Gym Leaders but Giovanni, and Blue at Viridian. Each has its own daily bit.
enum GymRematchSeat
{
    GYM_REMATCH_SEAT_BROCK,
    GYM_REMATCH_SEAT_MISTY,
    GYM_REMATCH_SEAT_LT_SURGE,
    GYM_REMATCH_SEAT_ERIKA,
    GYM_REMATCH_SEAT_JANINE,
    GYM_REMATCH_SEAT_SABRINA,
    GYM_REMATCH_SEAT_BLAINE,
    GYM_REMATCH_SEAT_BLUE,
    GYM_REMATCH_SEAT_FALKNER,
    GYM_REMATCH_SEAT_BUGSY,
    GYM_REMATCH_SEAT_WHITNEY,
    GYM_REMATCH_SEAT_MORTY,
    GYM_REMATCH_SEAT_CHUCK,
    GYM_REMATCH_SEAT_JASMINE,
    GYM_REMATCH_SEAT_PRYCE,
    GYM_REMATCH_SEAT_CLAIR,
    GYM_REMATCH_SEAT_ROXANNE,
    GYM_REMATCH_SEAT_BRAWLY,
    GYM_REMATCH_SEAT_WATTSON,
    GYM_REMATCH_SEAT_FLANNERY,
    GYM_REMATCH_SEAT_NORMAN,
    GYM_REMATCH_SEAT_WINONA,
    GYM_REMATCH_SEAT_TATE_LIZA,
    GYM_REMATCH_SEAT_JUAN,
    GYM_REMATCH_SEAT_COUNT,
    GYM_REMATCH_SEAT_NONE = 0xFF,
};

struct GymRematchSeatInfo
{
    u8 characterId;
    u16 trainerId;          // the rematch encounter; TRAINER_NONE while the seat's Gym isn't wired yet
    const u8 *offerText;    // the leader's own "want a rematch?" line, from their Gym's script
    const u8 *defeatText;   // the leader's rematch defeat line, from their Gym's script
    bool8 held;             // wired, but offered nowhere until its battle can be played (Tate & Liza's double)
};

// The facts the offer is decided from (spec "When it's offered").
struct GymRematchInputs
{
    bool8 wired;        // the seat has a rematch encounter and isn't held
    bool8 badgeHeld;
    bool8 atHome;       // really at home in their Gym (WayfarerWalkers_IsLeaderAtHome)
    bool8 placed;       // placed at a haunt today
    bool8 inLineup;     // in the accepted league event's lineup
    bool8 wonToday;     // the seat's daily bit
    bool8 nuzlocke;     // a Nuzlocke run, either mode
};

extern const struct GymRematchSeatInfo gGymRematchSeats[GYM_REMATCH_SEAT_COUNT];
extern const u16 gGymRematchDailyFlags[GYM_REMATCH_SEAT_COUNT];

bool8 GymRematch_OfferFor(const struct GymRematchInputs *inputs);
u8 GymRematch_SeatFor(u8 characterId);
// The offer's facts for this leader, read from the live state.
void GymRematch_GatherInputs(u8 characterId, struct GymRematchInputs *inputs);
// Whether this leader offers a rematch right now, from the live state.
bool8 GymRematch_CanOffer(u8 characterId);
bool8 GymRematch_IsWonToday(u8 seat);
// Whether the seat's rematch is a double battle (Tate & Liza's).
bool8 GymRematch_IsDoubleSeat(u8 seat);
// Whether the party can take on the seat's battle: one able POKéMON, two for a double.
bool8 GymRematch_CanBattleSeat(u8 seat);
// The seat's offer, whatever the day: GYM_REMATCH_OFFER_YES_NO with the offer line in gStringVar4, or
// GYM_REMATCH_OFFER_NEED_TWO with the ask for two when the party can't fill its double.
u16 GymRematch_BufferSeatOffer(u8 seat);
// The seat's offer line as the player hears it now (Norman's follows the household).
const u8 *GymRematch_OfferTextFor(u8 seat);
// The seat's own rematch decline line, or NULL where the leader's NO voice bit answers.
const u8 *GymRematch_DeclineTextFor(u8 seat);

// Specials. VAR_0x8004 is the leader's characterId.
u16 GymRematch_BufferOffer(void);       // GYM_REMATCH_OFFER_*: NONE when no offer, else as BufferSeatOffer
u16 GymRematch_SaysFarewell(void);
u16 GymRematch_SetUpBattle(void);       // FALSE, with nothing set up, when no battle can start
void GymRematch_EndBattle(void);        // after a won battle: the daily bit, and VAR_0x8004 back to the leader
void GymRematch_BufferDeclined(void);   // the leader's NO voice bit in gStringVar4

#endif // IS_WAYFARER

#endif // GUARD_GYM_REMATCH_H
