#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "event_data.h"
#include "gym_rematch.h"
#include "notable_haunts.h"
#include "pokemon.h"
#include "notable_trainers.h"
#include "wayfarer_world_data.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/notable_trainers.h"
#include "constants/opponents.h"
#include "constants/species.h"
#include "constants/wayfarer_persistence.h"

#if IS_WAYFARER

// .product/specs/gym-leader-rematches.md

static const struct GymRematchInputs sOffered = {
    .wired = TRUE, .badgeHeld = TRUE, .atHome = TRUE,
};

TEST("A leader at home after their badge offers a rematch")
{
    EXPECT(GymRematch_OfferFor(&sOffered));
}

TEST("No rematch without the badge, away from home, at a haunt, in the lineup, or after today's win")
{
    struct GymRematchInputs inputs;

    inputs = sOffered;
    inputs.wired = FALSE;
    EXPECT(!GymRematch_OfferFor(&inputs));
    inputs = sOffered;
    inputs.badgeHeld = FALSE;
    EXPECT(!GymRematch_OfferFor(&inputs));
    inputs = sOffered;
    inputs.atHome = FALSE;
    EXPECT(!GymRematch_OfferFor(&inputs));
    inputs = sOffered;
    inputs.placed = TRUE;
    EXPECT(!GymRematch_OfferFor(&inputs));
    inputs = sOffered;
    inputs.inLineup = TRUE;
    EXPECT(!GymRematch_OfferFor(&inputs));
    inputs = sOffered;
    inputs.wonToday = TRUE;
    EXPECT(!GymRematch_OfferFor(&inputs));
}

TEST("A Nuzlocke run is offered rematches, under the run's own rules")
{
    struct GymRematchInputs inputs = sOffered;

    inputs.nuzlocke = TRUE;
    EXPECT_EQ(GymRematch_OfferFor(&inputs), GYM_REMATCH_OFFERED_IN_NUZLOCKE);
    EXPECT(GYM_REMATCH_OFFERED_IN_NUZLOCKE);
}

TEST("Every Gym Leader but Giovanni has one seat, and Blue has Viridian's")
{
    u32 id;
    u32 seats = 0;

    for (id = 1; id <= NOTABLE_TRAINER_COUNT; id++)
    {
        u8 seat = GymRematch_SeatFor(id);
        // A hometown is the city of a Gym Leader's badge encounter: nobody else has one.
        bool32 isLeader = NotableHaunts_GetTrainerHometown(id) != HAUNT_HOMETOWN_NONE;
        bool32 wantsSeat = (isLeader && id != NOTABLE_TRAINER_GIOVANNI) || id == NOTABLE_TRAINER_BLUE;

        if (wantsSeat)
        {
            EXPECT_NE(seat, GYM_REMATCH_SEAT_NONE);
            seats++;
        }
        else
        {
            EXPECT_EQ(seat, GYM_REMATCH_SEAT_NONE);
        }
    }
    EXPECT_EQ(seats, GYM_REMATCH_SEAT_COUNT);
    EXPECT_EQ(GymRematch_SeatFor(NOTABLE_TRAINER_NONE), GYM_REMATCH_SEAT_NONE);
}

TEST("Each wired seat battles a rematch alias of its own leader, with both lines")
{
    u32 seat;
    u32 wired = 0;

    for (seat = 0; seat < GYM_REMATCH_SEAT_COUNT; seat++)
    {
        const struct GymRematchSeatInfo *info = &gGymRematchSeats[seat];
        const struct NotableTrainer *trainer;

        if (info->trainerId == TRAINER_NONE)
        {
            EXPECT(info->offerText == NULL && info->defeatText == NULL);
            continue;
        }
        wired++;
        trainer = GetNotableTrainerForEncounter(info->trainerId);
        EXPECT(trainer != NULL);
        EXPECT_EQ(trainer->characterId, info->characterId);
        // Not the badge encounter: that one is the leader's first alias.
        EXPECT_NE(info->trainerId, GetNotableTrainerEncounterForCharacter(info->characterId));
        EXPECT(info->offerText != NULL && info->defeatText != NULL);
    }
    // Kanto's six HNS Gyms and Johto's eight. Blaine, Blue and Hoenn are wired by later slices.
    EXPECT_EQ(wired, 14);
}

TEST("The daily bits are distinct, in the Hoenn bank's daily range, clear of the notable gifts, and reset daily")
{
    u32 seat, other;

    for (seat = 0; seat < GYM_REMATCH_SEAT_COUNT; seat++)
    {
        u16 flag = gGymRematchDailyFlags[seat];
        u16 source = flag & ~WAYFARER_HOENN_FLAG_NAMESPACE;

        EXPECT_EQ(flag, HOENN_FLAG_ID(source));
        EXPECT(source >= WAYFARER_HOENN_DAILY_FLAGS_START && source <= WAYFARER_HOENN_DAILY_FLAGS_END);
        EXPECT(source < WAYFARER_HOENN_NOTABLE_GIFT_SOURCE_FLAG_START
            || source >= WAYFARER_HOENN_NOTABLE_GIFT_SOURCE_FLAG_START + WORLD_SIM_TRAINER_COUNT);
        for (other = seat + 1; other < GYM_REMATCH_SEAT_COUNT; other++)
            EXPECT_NE(flag, gGymRematchDailyFlags[other]);
        FlagSet(flag);
    }
    ClearDailyFlags();
    for (seat = 0; seat < GYM_REMATCH_SEAT_COUNT; seat++)
        EXPECT(!GymRematch_IsWonToday(seat));
}

TEST("A won rematch sets the leader's daily bit; a lost one doesn't")
{
    u8 seat = GymRematch_SeatFor(NOTABLE_TRAINER_MISTY);
    u8 outcome = gBattleOutcome;

    ClearDailyFlags();
    ZeroPlayerPartyMons();
    // No Pokémon able to battle: nothing is set up.
    gSpecialVar_0x8004 = NOTABLE_TRAINER_MISTY;
    EXPECT(!GymRematch_SetUpBattle());
    CreateMon(&gPlayerParty[0], SPECIES_PIKACHU, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gPlayerParty[0]);
    EXPECT(GymRematch_SetUpBattle());
    {
        EXPECT_EQ(TRAINER_BATTLE_PARAM.opponentA, TRAINER_MISTY_DOJO_HNS);
        gBattleOutcome = B_OUTCOME_LOST;
        gSpecialVar_0x8004 = 0;
        GymRematch_EndBattle();
        EXPECT(!GymRematch_IsWonToday(seat));
        EXPECT_EQ(gSpecialVar_0x8004, NOTABLE_TRAINER_MISTY);
    }

    // The end without a set-up does nothing.
    gBattleOutcome = B_OUTCOME_WON;
    GymRematch_EndBattle();
    EXPECT(!GymRematch_IsWonToday(seat));

    gSpecialVar_0x8004 = NOTABLE_TRAINER_MISTY;
    EXPECT(GymRematch_SetUpBattle());
    {
        gSpecialVar_0x8004 = 0;
        GymRematch_EndBattle();
        EXPECT(GymRematch_IsWonToday(seat));
        EXPECT_EQ(gSpecialVar_0x8004, NOTABLE_TRAINER_MISTY);
        // Only Misty's bit.
        EXPECT(!GymRematch_IsWonToday(GymRematch_SeatFor(NOTABLE_TRAINER_BROCK)));
    }
    ClearDailyFlags();
    ZeroPlayerPartyMons();
    gBattleOutcome = outcome;
}

#endif // IS_WAYFARER
