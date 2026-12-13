#include "global.h"
#include "gym_rematch.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "league_event_types.h"
#include "league_events.h"
#include "notable_haunt_talk.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "pokemon.h"
#include "string_util.h"
#include "wayfarer_local_adventures.h"
#include "wayfarer_persistence.h"
#include "wayfarer_walkers.h"
#include "wayfarer_world.h"
#include "wayfarer_origin.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/notable_haunt_talk.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/opponents.h"
#include "constants/pokemon.h"
#include "constants/wayfarer_persistence.h"

#if IS_WAYFARER

// Gym Leader rematches (.product/specs/gym-leader-rematches.md).

// The leaders' lines live in their Gyms' scripts.
extern const u8 PewterCity_Gym_Text_BrockRematch[];
extern const u8 PewterCity_Gym_Text_BrockRematchDefeat[];
extern const u8 CeruleanGym_Text_MistyRematch[];
extern const u8 CeruleanGym_Text_MistyRematchDefeat[];
extern const u8 VermilionGym_Text_SurgeRematch[];
extern const u8 VermilionGym_Text_SurgeRematchDefeat[];
extern const u8 CeladonCity_Gym_Text_ErikaRematch[];
extern const u8 CeladonCity_Gym_Text_ErikaRematchDefeat[];
extern const u8 FuchsiaCity_Gym_Text_JanineRematch[];
extern const u8 FuchsiaCity_Gym_Text_JanineRematchDefeat[];
extern const u8 SaffronCity_Gym_Text_SabrinaRematch[];
extern const u8 SaffronCity_Gym_Text_SabrinaRematchDefeat[];
extern const u8 VioletGym_Text_Falkner_Rematch[];
extern const u8 VioletGym_Text_Falkner_RematchLoss[];
extern const u8 AzaleaTown_Gym_Text_BugsyRematch[];
extern const u8 AzaleaTown_Gym_Text_BugsyRematchDefeat[];
extern const u8 GoldenrodCity_Gym_Text_WhitneyRematch[];
extern const u8 GoldenrodCity_Gym_Text_WhitneyRematchDefeat[];
extern const u8 CinnabarIsland_Gym_Text_BlaineRematch[];
extern const u8 CinnabarIsland_Gym_Text_BlaineRematchDefeat[];
extern const u8 MortyRematchText[];
extern const u8 Morty_RematchDefeatText[];
extern const u8 CianwoodGym_Text_ChuckRematch[];
extern const u8 CianwoodGym_Text_ChuckRematchDefeat[];
extern const u8 OlivineCity_Gym_Text_JasmineRematchText[];
extern const u8 OlivineCity_Gym_Text_JasmineRematchDefeatText[];
extern const u8 MahoganyTown_Gym_Text_PryceRematch[];
extern const u8 MahoganyTown_Gym_Text_PryceRematchDefeat[];
extern const u8 BlackthornGym_Text_ClairRematchText[];
extern const u8 BlackthornGym_Text_ClairRematchDefeatText[];
extern const u8 RustboroCity_Gym_Text_RoxanneRematchOffer[];
extern const u8 RustboroCity_Gym_Text_RoxanneRematchDefeat[];
extern const u8 DewfordTown_Gym_Text_BrawlyRematchOffer[];
extern const u8 DewfordTown_Gym_Text_BrawlyRematchDefeat[];
extern const u8 MauvilleCity_Gym_Text_WattsonRematchOffer[];
extern const u8 MauvilleCity_Gym_Text_WattsonRematchDefeat[];
extern const u8 LavaridgeTown_Gym_1F_Text_FlanneryRematchOffer[];
extern const u8 LavaridgeTown_Gym_1F_Text_FlanneryRematchDefeat[];
extern const u8 PetalburgCity_Gym_Text_VisitorNormanRematchOffer[];
extern const u8 PetalburgCity_Gym_Text_NormanRematchOffer[];
extern const u8 PetalburgCity_Gym_Text_NormanRematchDefeat[];
extern const u8 FortreeCity_Gym_Text_WinonaRematchOffer[];
extern const u8 FortreeCity_Gym_Text_WinonaRematchDefeat[];
extern const u8 MossdeepCity_Gym_Text_TateAndLizaRematchOffer[];
extern const u8 MossdeepCity_Gym_Text_TateAndLizaRematchDefeat[];
extern const u8 MossdeepCity_Gym_Text_TateAndLizaRematchNeedTwoMons[];
extern const u8 SootopolisCity_Gym_1F_Text_JuanRematchOffer[];
extern const u8 SootopolisCity_Gym_1F_Text_JuanRematchDefeat[];
extern const u8 ViridianCity_Gym_Text_BlueRematch[];
extern const u8 ViridianCity_Gym_Text_BlueRematchDefeat[];

#define SEAT(seat, character, trainer, offer, defeat) \
    [GYM_REMATCH_SEAT_##seat] = { NOTABLE_TRAINER_##character, trainer, offer, defeat }

// Kanto's rematch encounters are the retired Dojo room's, Johto's the HNS second battles, Hoenn's Emerald's second
// battles (singles, but for Tate & Liza's double): catalog aliases of the leader, so each battle resolves from the
// leader's own TR and roster; Blue's is his Dojo battle too, once he holds the Viridian Gym. Norman's offer is the
// visitor's; in the native Hoenn household his father's line replaces it (GymRematch_BufferOffer).
const struct GymRematchSeatInfo gGymRematchSeats[GYM_REMATCH_SEAT_COUNT] =
{
    SEAT(BROCK, BROCK, TRAINER_BROCK_DOJO_HNS, PewterCity_Gym_Text_BrockRematch, PewterCity_Gym_Text_BrockRematchDefeat),
    SEAT(MISTY, MISTY, TRAINER_MISTY_DOJO_HNS, CeruleanGym_Text_MistyRematch, CeruleanGym_Text_MistyRematchDefeat),
    SEAT(LT_SURGE, LT_SURGE, TRAINER_LTSURGE_DOJO_HNS, VermilionGym_Text_SurgeRematch, VermilionGym_Text_SurgeRematchDefeat),
    SEAT(ERIKA, ERIKA, TRAINER_ERIKA_DOJO_HNS, CeladonCity_Gym_Text_ErikaRematch, CeladonCity_Gym_Text_ErikaRematchDefeat),
    SEAT(JANINE, JANINE, TRAINER_JANINE_DOJO_HNS, FuchsiaCity_Gym_Text_JanineRematch, FuchsiaCity_Gym_Text_JanineRematchDefeat),
    SEAT(SABRINA, SABRINA, TRAINER_SABRINA_DOJO_HNS, SaffronCity_Gym_Text_SabrinaRematch, SaffronCity_Gym_Text_SabrinaRematchDefeat),
    SEAT(BLAINE, BLAINE, TRAINER_BLAINE_DOJO_HNS, CinnabarIsland_Gym_Text_BlaineRematch, CinnabarIsland_Gym_Text_BlaineRematchDefeat),
    SEAT(BLUE, BLUE, TRAINER_BLUE_DOJO_HNS, ViridianCity_Gym_Text_BlueRematch, ViridianCity_Gym_Text_BlueRematchDefeat),
    SEAT(FALKNER, FALKNER, TRAINER_FALKNER_2_HNS, VioletGym_Text_Falkner_Rematch, VioletGym_Text_Falkner_RematchLoss),
    SEAT(BUGSY, BUGSY, TRAINER_BUGSY_2_HNS, AzaleaTown_Gym_Text_BugsyRematch, AzaleaTown_Gym_Text_BugsyRematchDefeat),
    SEAT(WHITNEY, WHITNEY, TRAINER_WHITNEY_2_HNS, GoldenrodCity_Gym_Text_WhitneyRematch, GoldenrodCity_Gym_Text_WhitneyRematchDefeat),
    SEAT(MORTY, MORTY, TRAINER_MORTY_2_HNS, MortyRematchText, Morty_RematchDefeatText),
    SEAT(CHUCK, CHUCK, TRAINER_CHUCK_2_HNS, CianwoodGym_Text_ChuckRematch, CianwoodGym_Text_ChuckRematchDefeat),
    SEAT(JASMINE, JASMINE, TRAINER_JASMINE_2_HNS, OlivineCity_Gym_Text_JasmineRematchText, OlivineCity_Gym_Text_JasmineRematchDefeatText),
    SEAT(PRYCE, PRYCE, TRAINER_PRYCE_2_HNS, MahoganyTown_Gym_Text_PryceRematch, MahoganyTown_Gym_Text_PryceRematchDefeat),
    SEAT(CLAIR, CLAIR, TRAINER_CLAIR_2_HNS, BlackthornGym_Text_ClairRematchText, BlackthornGym_Text_ClairRematchDefeatText),
    SEAT(ROXANNE, ROXANNE, TRAINER_ROXANNE_2, RustboroCity_Gym_Text_RoxanneRematchOffer, RustboroCity_Gym_Text_RoxanneRematchDefeat),
    SEAT(BRAWLY, BRAWLY, TRAINER_BRAWLY_2, DewfordTown_Gym_Text_BrawlyRematchOffer, DewfordTown_Gym_Text_BrawlyRematchDefeat),
    SEAT(WATTSON, WATTSON, TRAINER_WATTSON_2, MauvilleCity_Gym_Text_WattsonRematchOffer, MauvilleCity_Gym_Text_WattsonRematchDefeat),
    SEAT(FLANNERY, FLANNERY, TRAINER_FLANNERY_2, LavaridgeTown_Gym_1F_Text_FlanneryRematchOffer, LavaridgeTown_Gym_1F_Text_FlanneryRematchDefeat),
    SEAT(NORMAN, NORMAN, TRAINER_NORMAN_2, PetalburgCity_Gym_Text_VisitorNormanRematchOffer, PetalburgCity_Gym_Text_NormanRematchDefeat),
    SEAT(WINONA, WINONA, TRAINER_WINONA_2, FortreeCity_Gym_Text_WinonaRematchOffer, FortreeCity_Gym_Text_WinonaRematchDefeat),
    SEAT(TATE_LIZA, TATE_LIZA, TRAINER_TATE_AND_LIZA_2, MossdeepCity_Gym_Text_TateAndLizaRematchOffer, MossdeepCity_Gym_Text_TateAndLizaRematchDefeat),
    SEAT(JUAN, JUAN, TRAINER_JUAN_2, SootopolisCity_Gym_1F_Text_JuanRematchOffer, SootopolisCity_Gym_1F_Text_JuanRematchDefeat),
};

#undef SEAT

// One daily bit per seat, in the Hoenn bank's daily range (0x920-0x95F), which the daily reset clears. They take the
// bits Emerald leaves unused outside the notable gifts' 0x93A-0x952: 0x953-0x95F, then 0x923-0x929, then 0x935-0x938.
// Free after them: 0x920, 0x933 and 0x939.
const u16 gGymRematchDailyFlags[GYM_REMATCH_SEAT_COUNT] =
{
    [GYM_REMATCH_SEAT_BROCK]     = HOENN_FLAG_ID(0x953),
    [GYM_REMATCH_SEAT_MISTY]     = HOENN_FLAG_ID(0x954),
    [GYM_REMATCH_SEAT_LT_SURGE]  = HOENN_FLAG_ID(0x955),
    [GYM_REMATCH_SEAT_ERIKA]     = HOENN_FLAG_ID(0x956),
    [GYM_REMATCH_SEAT_JANINE]    = HOENN_FLAG_ID(0x957),
    [GYM_REMATCH_SEAT_SABRINA]   = HOENN_FLAG_ID(0x958),
    [GYM_REMATCH_SEAT_BLAINE]    = HOENN_FLAG_ID(0x959),
    [GYM_REMATCH_SEAT_BLUE]      = HOENN_FLAG_ID(0x95A),
    [GYM_REMATCH_SEAT_FALKNER]   = HOENN_FLAG_ID(0x95B),
    [GYM_REMATCH_SEAT_BUGSY]     = HOENN_FLAG_ID(0x95C),
    [GYM_REMATCH_SEAT_WHITNEY]   = HOENN_FLAG_ID(0x95D),
    [GYM_REMATCH_SEAT_MORTY]     = HOENN_FLAG_ID(0x95E),
    [GYM_REMATCH_SEAT_CHUCK]     = HOENN_FLAG_ID(0x95F),
    [GYM_REMATCH_SEAT_JASMINE]   = HOENN_FLAG_ID(0x923),
    [GYM_REMATCH_SEAT_PRYCE]     = HOENN_FLAG_ID(0x924),
    [GYM_REMATCH_SEAT_CLAIR]     = HOENN_FLAG_ID(0x925),
    [GYM_REMATCH_SEAT_ROXANNE]   = HOENN_FLAG_ID(0x926),
    [GYM_REMATCH_SEAT_BRAWLY]    = HOENN_FLAG_ID(0x927),
    [GYM_REMATCH_SEAT_WATTSON]   = HOENN_FLAG_ID(0x928),
    [GYM_REMATCH_SEAT_FLANNERY]  = HOENN_FLAG_ID(0x929),
    [GYM_REMATCH_SEAT_NORMAN]    = HOENN_FLAG_ID(0x935),
    [GYM_REMATCH_SEAT_WINONA]    = HOENN_FLAG_ID(0x936),
    [GYM_REMATCH_SEAT_TATE_LIZA] = HOENN_FLAG_ID(0x937),
    [GYM_REMATCH_SEAT_JUAN]      = HOENN_FLAG_ID(0x938),
};

// The seat of the battle set up last plus one (0: none), so its end marks the right leader. EWRAM: a battle resets
// the heap.
EWRAM_DATA static u8 sBattleSeatPlusOne = 0;

bool8 GymRematch_OfferFor(const struct GymRematchInputs *inputs)
{
    if (!inputs->wired || !inputs->badgeHeld || !inputs->atHome || inputs->placed || inputs->inLineup
     || inputs->wonToday)
        return FALSE;
    if (inputs->nuzlocke && !GYM_REMATCH_OFFERED_IN_NUZLOCKE)
        return FALSE;
    return TRUE;
}

u8 GymRematch_SeatFor(u8 characterId)
{
    u32 seat;

    if (characterId == NOTABLE_TRAINER_NONE)
        return GYM_REMATCH_SEAT_NONE;
    for (seat = 0; seat < GYM_REMATCH_SEAT_COUNT; seat++)
    {
        if (gGymRematchSeats[seat].characterId == characterId)
            return seat;
    }
    return GYM_REMATCH_SEAT_NONE;
}

bool8 GymRematch_IsWonToday(u8 seat)
{
    return seat < GYM_REMATCH_SEAT_COUNT && FlagGet(gGymRematchDailyFlags[seat]);
}

static bool8 HoldsBadge(u8 characterId)
{
    u8 hometown = NotableHaunts_GetTrainerHometown(characterId);
    const struct NotableHauntBadge *badge;

    // Blue awards no badge: his seat opens once he holds the Viridian Gym (gym-leader-rematches.md, Viridian).
    if (characterId == NOTABLE_TRAINER_BLUE)
        return WayfarerWorld_IsBlueSeated();
    if (hometown == HAUNT_HOMETOWN_NONE)
        return FALSE;
    badge = &gNotableHauntHometownBadges[hometown];
    return GetBadgeStateForRegion(badge->region, badge->index);
}

// A walker in the lineup is away at the league and hidden from their Gym; a face-only leader's object still stands.
static bool8 IsInAcceptedLineup(u8 characterId)
{
    const struct LeagueSavedTeam *team;
    u32 match;

    for (match = 0; match < LEAGUE_EVENT_LINEUP_SIZE; match++)
    {
        if (GetAcceptedLeagueEventMember(match, &team) && team->characterId == characterId)
            return TRUE;
    }
    return FALSE;
}

void GymRematch_GatherInputs(u8 characterId, struct GymRematchInputs *inputs)
{
    u8 seat = GymRematch_SeatFor(characterId);

    inputs->wired = seat != GYM_REMATCH_SEAT_NONE && gGymRematchSeats[seat].trainerId != TRAINER_NONE;
    inputs->badgeHeld = HoldsBadge(characterId);
    inputs->atHome = WayfarerWalkers_IsLeaderAtHome(characterId);
    inputs->placed = NotableHaunts_GetCharacterHaunt(characterId) != 0;
    inputs->inLineup = IsInAcceptedLineup(characterId);
    inputs->wonToday = GymRematch_IsWonToday(seat);
    inputs->nuzlocke = NotableInteractions_IsNuzlockeRun();
}

bool8 GymRematch_CanOffer(u8 characterId)
{
    struct GymRematchInputs inputs;

    GymRematch_GatherInputs(characterId, &inputs);
    return GymRematch_OfferFor(&inputs);
}

bool8 GymRematch_IsDoubleSeat(u8 seat)
{
    return seat < GYM_REMATCH_SEAT_COUNT && gGymRematchSeats[seat].trainerId != TRAINER_NONE
        && GetTrainerBattleType(gGymRematchSeats[seat].trainerId) == TRAINER_BATTLE_TYPE_DOUBLES;
}

bool8 GymRematch_CanBattleSeat(u8 seat)
{
    if (GymRematch_IsDoubleSeat(seat))
        return GetMonsStateToDoubles() == PLAYER_HAS_TWO_USABLE_MONS;
    return WayfarerCanStartOrdinaryBattleForScript();
}

const u8 *GymRematch_OfferTextFor(u8 seat)
{
    if (seat >= GYM_REMATCH_SEAT_COUNT)
        return NULL;
    if (seat == GYM_REMATCH_SEAT_NORMAN && WayfarerUsesNativeHoennHousehold())
        return PetalburgCity_Gym_Text_NormanRematchOffer;
    return gGymRematchSeats[seat].offerText;
}

u16 GymRematch_BufferSeatOffer(u8 seat)
{
    // A double the party can't fill: the leaders ask the player to come back with two, with nothing to answer.
    if (GymRematch_IsDoubleSeat(seat) && !GymRematch_CanBattleSeat(seat))
    {
        StringExpandPlaceholders(gStringVar4, MossdeepCity_Gym_Text_TateAndLizaRematchNeedTwoMons);
        return GYM_REMATCH_OFFER_NEED_TWO;
    }
    StringExpandPlaceholders(gStringVar4, GymRematch_OfferTextFor(seat));
    return GYM_REMATCH_OFFER_YES_NO;
}

u16 GymRematch_BufferOffer(void)
{
    if (!GymRematch_CanOffer(gSpecialVar_0x8004))
        return GYM_REMATCH_OFFER_NONE;
    return GymRematch_BufferSeatOffer(GymRematch_SeatFor(gSpecialVar_0x8004));
}

u16 GymRematch_SaysFarewell(void)
{
    return !(gSpecialVar_0x8004 == NOTABLE_TRAINER_NORMAN && WayfarerUsesNativeHoennHousehold());
}

u16 GymRematch_SetUpBattle(void)
{
    u8 seat = GymRematch_SeatFor(gSpecialVar_0x8004);

    sBattleSeatPlusOne = 0;
    if (seat == GYM_REMATCH_SEAT_NONE || gGymRematchSeats[seat].trainerId == TRAINER_NONE
     || !GymRematch_CanBattleSeat(seat))
        return FALSE;
    InitTrainerBattleParameter();
    TRAINER_BATTLE_PARAM.opponentA = gGymRematchSeats[seat].trainerId;
    TRAINER_BATTLE_PARAM.defeatTextA = (u8 *)gGymRematchSeats[seat].defeatText;
    sBattleSeatPlusOne = seat + 1;
    return TRUE;
}

// Reached only after a win: a loss whites out and ends the script. A draw or fleeing can't happen in a trainer
// battle, but leaves the bit clear all the same.
void GymRematch_EndBattle(void)
{
    u8 seat = sBattleSeatPlusOne - 1;

    if (sBattleSeatPlusOne == 0)
        return;
    sBattleSeatPlusOne = 0;
    if (gBattleOutcome == B_OUTCOME_WON)
        FlagSet(gGymRematchDailyFlags[seat]);
    gSpecialVar_0x8004 = gGymRematchSeats[seat].characterId;
}

// A NO to the offer plays the leader's NO voice bit, except where that bit answers a request for help rather than a
// battle: those leaders turn the rematch down in their own words.
static const u8 sDecline_Brock[] = _("No? All right. My rock-solid team\nwill be here when you're ready.");
static const u8 sDecline_Janine[] = _("Hmph! Then I'll keep training\nuntil you come back!");
static const u8 sDecline_Falkner[] = _("Very well. My bird POKéMON and I\nwill keep honing our skills.");
static const u8 sDecline_Bugsy[] = _("Aww, okay. I'll keep researching\nuntil next time!");

static const u8 *const sRematchDeclines[GYM_REMATCH_SEAT_COUNT] =
{
    [GYM_REMATCH_SEAT_BROCK] = sDecline_Brock,
    [GYM_REMATCH_SEAT_JANINE] = sDecline_Janine,
    [GYM_REMATCH_SEAT_FALKNER] = sDecline_Falkner,
    [GYM_REMATCH_SEAT_BUGSY] = sDecline_Bugsy,
};

const u8 *GymRematch_DeclineTextFor(u8 seat)
{
    return seat < GYM_REMATCH_SEAT_COUNT ? sRematchDeclines[seat] : NULL;
}

void GymRematch_BufferDeclined(void)
{
    const u8 *text = GymRematch_DeclineTextFor(GymRematch_SeatFor(gSpecialVar_0x8004));

    if (text != NULL)
        StringExpandPlaceholders(gStringVar4, text);
    else
        NotableHaunt_BufferVoiceText(gSpecialVar_0x8004, HAUNT_VOICE_NO);
}

#endif // IS_WAYFARER
