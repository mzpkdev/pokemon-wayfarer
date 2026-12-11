#include "global.h"
#include "battle.h"
#include "pokemon.h"
#include "notable_friendship.h"
#include "notable_interactions.h"
#include "notable_trainers.h"
#include "event_data.h"
#include "wayfarer_world_data.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/notable_trainers.h"
#include "constants/opponents.h"
#include "constants/species.h"

#if IS_WAYFARER

// .product/specs/notable-interactions.md#the-offer
static u8 Offer(u8 stage, u8 place, bool8 hurt, bool8 gifted, bool8 canWalk)
{
    struct NotableOfferInputs inputs = {
        .stage = stage, .place = place, .partyHurt = hurt, .giftGivenToday = gifted, .canWalk = canWalk,
    };
    return NotableInteractions_OfferFor(&inputs);
}

TEST("A friend at any spot heals a hurt party, and heals before anything else")
{
    EXPECT_EQ(Offer(NOTABLE_STAGE_FRIEND, NOTABLE_PLACE_SPOT, TRUE, FALSE, TRUE), NOTABLE_OFFER_HEAL);
    EXPECT_EQ(Offer(NOTABLE_STAGE_CLOSE, NOTABLE_PLACE_SHOP_SPOT, TRUE, FALSE, TRUE), NOTABLE_OFFER_HEAL);
    EXPECT_EQ(Offer(NOTABLE_STAGE_FRIEND, NOTABLE_PLACE_TRAIN_SPOT, TRUE, FALSE, TRUE), NOTABLE_OFFER_HEAL);
    // Never a stranger or someone only met, and never out walking.
    EXPECT_EQ(Offer(NOTABLE_STAGE_STRANGER, NOTABLE_PLACE_SPOT, TRUE, FALSE, TRUE), NOTABLE_OFFER_NONE);
    EXPECT_EQ(Offer(NOTABLE_STAGE_MET, NOTABLE_PLACE_SPOT, TRUE, FALSE, TRUE), NOTABLE_OFFER_NONE);
    EXPECT_EQ(Offer(NOTABLE_STAGE_FRIEND, NOTABLE_PLACE_WALKING, TRUE, FALSE, TRUE), NOTABLE_OFFER_WALK);
}

TEST("A friend out walking asks to walk with the player when nobody else does")
{
    EXPECT_EQ(Offer(NOTABLE_STAGE_FRIEND, NOTABLE_PLACE_WALKING, FALSE, FALSE, TRUE), NOTABLE_OFFER_WALK);
    EXPECT_EQ(Offer(NOTABLE_STAGE_CLOSE, NOTABLE_PLACE_WALKING, FALSE, FALSE, TRUE), NOTABLE_OFFER_WALK);
    EXPECT_EQ(Offer(NOTABLE_STAGE_FRIEND, NOTABLE_PLACE_WALKING, FALSE, FALSE, FALSE), NOTABLE_OFFER_NONE);
    EXPECT_EQ(Offer(NOTABLE_STAGE_MET, NOTABLE_PLACE_WALKING, FALSE, FALSE, TRUE), NOTABLE_OFFER_NONE);
    // At a spot there is no walk.
    EXPECT_EQ(Offer(NOTABLE_STAGE_FRIEND, NOTABLE_PLACE_SPOT, FALSE, FALSE, TRUE), NOTABLE_OFFER_NONE);
}

TEST("A friend at a shop spot gives a gift once a day")
{
    EXPECT_EQ(Offer(NOTABLE_STAGE_FRIEND, NOTABLE_PLACE_SHOP_SPOT, FALSE, FALSE, TRUE), NOTABLE_OFFER_GIFT);
    EXPECT_EQ(Offer(NOTABLE_STAGE_FRIEND, NOTABLE_PLACE_SHOP_SPOT, FALSE, TRUE, TRUE), NOTABLE_OFFER_NONE);
    EXPECT_EQ(Offer(NOTABLE_STAGE_MET, NOTABLE_PLACE_SHOP_SPOT, FALSE, FALSE, TRUE), NOTABLE_OFFER_NONE);
}

TEST("A trainer the player has met spars at a train spot")
{
    EXPECT_EQ(Offer(NOTABLE_STAGE_MET, NOTABLE_PLACE_TRAIN_SPOT, FALSE, FALSE, TRUE), NOTABLE_OFFER_SPAR);
    EXPECT_EQ(Offer(NOTABLE_STAGE_CLOSE, NOTABLE_PLACE_TRAIN_SPOT, FALSE, FALSE, TRUE), NOTABLE_OFFER_SPAR);
    EXPECT_EQ(Offer(NOTABLE_STAGE_STRANGER, NOTABLE_PLACE_TRAIN_SPOT, FALSE, FALSE, TRUE), NOTABLE_OFFER_NONE);
    EXPECT_EQ(Offer(NOTABLE_STAGE_MET, NOTABLE_PLACE_SPOT, FALSE, FALSE, TRUE), NOTABLE_OFFER_NONE);
}

TEST("A Nuzlocke run, either mode, is offered no spar, and a spar won't set up in one")
{
    struct NotableOfferInputs inputs = {
        .stage = NOTABLE_STAGE_MET, .place = NOTABLE_PLACE_TRAIN_SPOT, .canWalk = TRUE, .noSpar = TRUE,
    };
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;
    u32 easy;

    EXPECT_EQ(NotableInteractions_OfferFor(&inputs), NOTABLE_OFFER_NONE);
    inputs.noSpar = FALSE;
    EXPECT_EQ(NotableInteractions_OfferFor(&inputs), NOTABLE_OFFER_SPAR);

    for (easy = 0; easy < 2; easy++)
    {
        FlagSet(FLAG_SYS_POKEMON_GET);
        FlagSet(FLAG_START_NUZLOCKE);
        FlagClear(FLAG_END_NUZLOCKE);
        cs->tx_Challenges_Nuzlocke = !easy;
        cs->tx_Nuzlocke_EasyMode = easy;
        EXPECT(NotableInteractions_IsNuzlockeRun());
        gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
        EXPECT(!NotableInteractions_SetUpSpar());
        EXPECT(!NotableInteractions_IsSparBattle());
        EXPECT(!FlagGet(FLAG_NO_WHITEOUT));
    }
    FlagClear(FLAG_START_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = FALSE;
    cs->tx_Nuzlocke_EasyMode = FALSE;
    EXPECT(!NotableInteractions_IsNuzlockeRun());
}

TEST("After a spar, won or lost, each fainted party Pokémon gets up with 1 HP")
{
    u32 outcome;
    u16 zero = 0, hp = 9;

    for (outcome = B_OUTCOME_WON; outcome <= B_OUTCOME_LOST; outcome++)
    {
        ZeroPlayerPartyMons();
        CreateMon(&gPlayerParty[0], SPECIES_PIKACHU, 20, 0, OTID_STRUCT_PLAYER_ID);
        CreateMon(&gPlayerParty[1], SPECIES_ODDISH, 12, 0, OTID_STRUCT_PLAYER_ID);
        CalculateMonStats(&gPlayerParty[0]);
        CalculateMonStats(&gPlayerParty[1]);
        CalculatePlayerPartyCount();
        // Recoil or a Life Orb can faint the lead on a win.
        SetMonData(&gPlayerParty[0], MON_DATA_HP, &zero);
        SetMonData(&gPlayerParty[1], MON_DATA_HP, &hp);
        gBattleOutcome = outcome;
        EXPECT_EQ(NotableInteractions_EndSpar(), outcome == B_OUTCOME_WON);
        EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HP), 1);
        EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HP), 9);
        EXPECT(!NotableInteractions_IsSparBattle());
    }
}

TEST("Gifts come from the Friend or the Close list by character and day")
{
    EXPECT_EQ(NotableInteractions_GiftFor(NOTABLE_TRAINER_BROCK, NOTABLE_STAGE_FRIEND, 0), ITEM_POKE_BALL);
    EXPECT_EQ(NotableInteractions_GiftFor(NOTABLE_TRAINER_BROCK, NOTABLE_STAGE_FRIEND, 5), ITEM_POTION);
    EXPECT_EQ(NotableInteractions_GiftFor(NOTABLE_TRAINER_BROCK, NOTABLE_STAGE_CLOSE, 0), ITEM_GREAT_BALL);
    EXPECT_EQ(NotableInteractions_GiftFor(NOTABLE_TRAINER_MISTY, NOTABLE_STAGE_CLOSE, 1), ITEM_REVIVE);
}

TEST("Every notable trainer has an encounter that maps back to them, to spar or partner with")
{
    u32 characterId;
    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
        u16 encounter = GetNotableTrainerEncounterForCharacter(characterId);
        EXPECT_NE(encounter, TRAINER_NONE);
        EXPECT_EQ(GetNotableTrainerForEncounter(encounter), trainer);
    }
}

TEST("Every world trainer has their own sprite, so the walking partner is known by theirs")
{
    u32 i, j;
    for (i = 0; i < WORLD_SIM_TRAINER_COUNT; i++)
        for (j = i + 1; j < WORLD_SIM_TRAINER_COUNT; j++)
            EXPECT_NE(gWayfarerWorldTrainers[i].graphicsId, gWayfarerWorldTrainers[j].graphicsId);
}

#endif // IS_WAYFARER
