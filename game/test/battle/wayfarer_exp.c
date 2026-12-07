#include "global.h"
#include "event_data.h"
#include "item.h"
#include "test/battle.h"
#include "trainer_rating.h"

// Wayfarer's experience rules (.product/specs/trainer-rating-party-progression.md): every award is three quarters
// of the Gen 3 base award and scaled by the level gap, and the EXP. SHARE splits one award between the Pokémon that
// fought and the benched party instead of adding experience.

#if IS_WAYFARER

#define WOBBUFFET_EXP_AT(level) (gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][level])

static void SeedWayfarerExp(bool32 expShareOn)
{
    SetTrainerRating(0);
    RemoveBagItem(ITEM_EXP_CHARM, 99);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_ExpMultiplier = OPTIONS_EXP_MULTIPLIER_1X;
    if (expShareOn)
        FlagSet(I_EXP_SHARE_FLAG);
    else
        FlagClear(I_EXP_SHARE_FLAG);
}

// Scaled experience adds 1 to every award; at equal levels the scaling factor is exactly 1.
static u32 EqualLevelAward(u32 baseShare)
{
    return baseShare + 1;
}

static u32 WildCaterpieBase(u32 level)
{
    return (gSpeciesInfo[SPECIES_CATERPIE].expYield * level / 7) * B_WAYFARER_BASE_EXP_NUM / B_WAYFARER_BASE_EXP_DEN;
}

WILD_BATTLE_TEST("Wayfarer experience is three quarters of the base award at equal levels")
{
    GIVEN {
        ASSUME(B_SCALED_EXP >= GEN_7);
        SeedWayfarerExp(FALSE);
        PLAYER(SPECIES_WOBBUFFET) { Level(10); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_EXP) - WOBBUFFET_EXP_AT(10), EqualLevelAward(WildCaterpieBase(10)));
    }
}

WILD_BATTLE_TEST("Wayfarer experience pays less for a weaker opponent and more for a stronger one", s32 exp)
{
    u32 opponentLevel = 0;

    PARAMETRIZE { opponentLevel = 5; }
    PARAMETRIZE { opponentLevel = 10; }
    PARAMETRIZE { opponentLevel = 14; }

    GIVEN {
        SeedWayfarerExp(FALSE);
        PLAYER(SPECIES_WOBBUFFET) { Level(10); }
        OPPONENT(SPECIES_CATERPIE) { Level(opponentLevel); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        results[i].exp = GetMonData(&gPlayerParty[0], MON_DATA_EXP) - WOBBUFFET_EXP_AT(10);
    } FINALLY {
        // Per opponent level, a weaker Caterpie pays below its level's share and a stronger one above it.
        EXPECT_LT(results[0].exp * 10, results[1].exp * 5);
        EXPECT_GT(results[2].exp * 10, results[1].exp * 14);
    }
}

WILD_BATTLE_TEST("Wayfarer EXP. SHARE splits the award in half between the fighter and the bench")
{
    bool32 expShareOn = FALSE;

    PARAMETRIZE { expShareOn = FALSE; }
    PARAMETRIZE { expShareOn = TRUE; }

    GIVEN {
        SeedWayfarerExp(expShareOn);
        PLAYER(SPECIES_WOBBUFFET) { Level(10); }
        PLAYER(SPECIES_WOBBUFFET) { Level(10); }
        PLAYER(SPECIES_WOBBUFFET) { Level(10); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        u32 base = WildCaterpieBase(10);
        u32 fighter = GetMonData(&gPlayerParty[0], MON_DATA_EXP) - WOBBUFFET_EXP_AT(10);
        u32 bench1 = GetMonData(&gPlayerParty[1], MON_DATA_EXP) - WOBBUFFET_EXP_AT(10);
        u32 bench2 = GetMonData(&gPlayerParty[2], MON_DATA_EXP) - WOBBUFFET_EXP_AT(10);
        if (expShareOn)
        {
            EXPECT_EQ(fighter, EqualLevelAward(base / 2));
            EXPECT_EQ(bench1, EqualLevelAward(base / 2 / 2));
            EXPECT_EQ(bench2, EqualLevelAward(base / 2 / 2));
        }
        else
        {
            EXPECT_EQ(fighter, EqualLevelAward(base));
            EXPECT_EQ(bench1, 0);
            EXPECT_EQ(bench2, 0);
        }
    }
}

WILD_BATTLE_TEST("Wayfarer EXP. SHARE with nobody on the bench leaves the whole award to the fighter")
{
    GIVEN {
        SeedWayfarerExp(TRUE);
        PLAYER(SPECIES_WOBBUFFET) { Level(10); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_EXP) - WOBBUFFET_EXP_AT(10), EqualLevelAward(WildCaterpieBase(10)));
    }
}

#endif
