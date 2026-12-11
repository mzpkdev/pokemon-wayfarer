#include "global.h"
#include "daycare.h"
#include "egg_hatch.h"
#include "event_data.h"
#include "notable_egg.h"
#include "notable_haunts.h"
#include "notable_trainers.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/flags.h"
#include "constants/moves.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/pokeball.h"
#include "constants/species.h"

#if IS_WAYFARER

// Notable haunts spec, Egg sitting: the egg, recognition, the follow-up, and egg limits.

// challenge_menu.c's "no One-Type challenge": a zeroed test save reads as a One-Type run.
#define ONE_TYPE_OFF 31

static const struct NotableMovePoolEntry sOnixPool[] =
{
    {MOVE_EARTHQUAKE, 0}, // not an Onix egg move
    {MOVE_ROCK_BLAST, 60}, // an egg move whatever its from level
    {MOVE_FLAIL, 0},
};

// A trainer whose only filler is slot 6: enough for the egg's species and move.
static struct NotableTrainer MakeTrainer(u16 fillerSpecies, const struct NotableMovePoolEntry *pool, u8 poolCount)
{
    struct NotableTrainer trainer = {0};
    u32 slot;

    trainer.characterId = NOTABLE_TRAINER_BROCK;
    for (slot = 0; slot < PARTY_SIZE; slot++)
        trainer.roster[slot].species = SPECIES_STEELIX;
    trainer.roster[PARTY_SIZE - 1].species = fillerSpecies;
    trainer.aceMask = (1 << (PARTY_SIZE - 1)) - 1;
    trainer.movePool = pool;
    trainer.movePoolCount = poolCount;
    return trainer;
}

static void ResetEggState(void)
{
    u32 characterId, box, position;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        NotableHaunts_SetEggOutstanding(characterId, FALSE);
        NotableHaunts_SetEggsGiven(characterId, 0);
    }
    ZeroPlayerPartyMons();
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (position = 0; position < IN_BOX_COUNT; position++)
            ZeroBoxMonAt(box, position);
    ZeroBoxMonData(&gSaveBlock1Ptr->daycare.mons[0].mon);
    ZeroBoxMonData(&gSaveBlock1Ptr->daycare.mons[1].mon);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_PartyLimit = 0;
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = 0;
    gSaveBlock3Ptr->challengeSettings.tx_Nuzlocke_EasyMode = 0;
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = ONE_TYPE_OFF;
    FlagClear(FLAG_START_NUZLOCKE);
    FlagClear(FLAG_END_NUZLOCKE);
    FlagSet(FLAG_SYS_POKEMON_GET);
}

static void SetPlayerOtId(u32 otId)
{
    gSaveBlock2Ptr->playerTrainerId[0] = otId;
    gSaveBlock2Ptr->playerTrainerId[1] = otId >> 8;
    gSaveBlock2Ptr->playerTrainerId[2] = otId >> 16;
    gSaveBlock2Ptr->playerTrainerId[3] = otId >> 24;
}

static void FillParty(u32 count)
{
    u32 i;

    for (i = 0; i < count; i++)
        CreateMon(&gPlayerParty[i], SPECIES_GEODUDE, 10, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
}

static void FillBoxes(void)
{
    struct Pokemon mon;
    u32 box, position;

    CreateMon(&mon, SPECIES_GEODUDE, 10, 0, OTID_STRUCT_PLAYER_ID);
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (position = 0; position < IN_BOX_COUNT; position++)
            *GetBoxedMonPtr(box, position) = mon.box;
}

static u16 GiveEgg(u8 characterId)
{
    gSpecialVar_0x8004 = characterId;
    return NotableEgg_Give();
}

static u32 FindEgg(u8 characterId)
{
    gSpecialVar_0x8004 = characterId;
    return NotableEgg_Find();
}

TEST("Notable egg: Brock's egg is an OMANYTE with its level-up moveset only")
{
    struct Pokemon egg;

    ResetEggState();
    // His highest filler is slot 5 (Omastar); nothing in his move pool is an Omanyte egg move.
    EXPECT_EQ(GetNotableEggSpecies(GetNotableTrainerById(NOTABLE_TRAINER_BROCK)), SPECIES_OMANYTE);
    EXPECT(CreateNotableEgg(&egg, NOTABLE_TRAINER_BROCK, 1));
    EXPECT_EQ(GetMonData(&egg, MON_DATA_SPECIES), SPECIES_OMANYTE);
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE1), MOVE_CONSTRICT);
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE2), MOVE_WITHDRAW);
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE3), MOVE_NONE);
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE4), MOVE_NONE);
}

TEST("Notable egg: the egg species is the filler's line walked back, never an incense baby")
{
    static const u16 cases[][2] =
    {
        {SPECIES_RAICHU, SPECIES_PICHU},     // a baby that needs no incense hatches
        {SPECIES_CLEFABLE, SPECIES_CLEFFA},
        {SPECIES_SNORLAX, SPECIES_SNORLAX},  // an incense baby doesn't
        {SPECIES_AZUMARILL, SPECIES_MARILL},
        {SPECIES_OMASTAR, SPECIES_OMANYTE},
        {SPECIES_STEELIX, SPECIES_ONIX},
        {SPECIES_GEODUDE, SPECIES_GEODUDE},
        {SPECIES_SHEDINJA, SPECIES_NINCADA}, // can't breed: the line it walks back to
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(cases); i++)
    {
        struct NotableTrainer trainer = MakeTrainer(cases[i][0], sOnixPool, ARRAY_COUNT(sOnixPool));
        EXPECT_EQ(GetNotableEggSpecies(&trainer), cases[i][1]);
    }
}

TEST("Notable egg: a trainer with no filler slot has no egg")
{
    struct NotableTrainer trainer = MakeTrainer(SPECIES_GEODUDE, sOnixPool, ARRAY_COUNT(sOnixPool));
    struct Pokemon egg;

    trainer.aceMask = (1 << PARTY_SIZE) - 1;
    EXPECT_EQ(GetNotableEggSpecies(&trainer), SPECIES_NONE);
    EXPECT(!CreateNotableEggFrom(&egg, &trainer, 1));
    EXPECT_EQ(GetNotableEggSpecies(NULL), SPECIES_NONE);
}

TEST("Notable egg: every catalog trainer gives an egg, from a filler slot")
{
    u32 characterId, slot;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
        u16 species = GetNotableEggSpecies(trainer);
        bool32 sharesAceLine = FALSE;

        EXPECT_NE(species, SPECIES_NONE);
        EXPECT_GT(gSpeciesInfo[species].eggCycles, 0);
        for (slot = 0; slot < PARTY_SIZE; slot++)
        {
            if ((trainer->aceMask & (1 << slot)) && GetBreedingOffspringSpecies(trainer->roster[slot].species) == species)
                sharesAceLine = TRUE;
        }
        // The slot is never an ace's, but Erika's filler Bellossom shares the Oddish line with her ace Vileplume.
        EXPECT_EQ(sharesAceLine, characterId == NOTABLE_TRAINER_ERIKA);
    }
    EXPECT_EQ(GetNotableEggSpecies(GetNotableTrainerById(NOTABLE_TRAINER_ERIKA)), SPECIES_ODDISH);
}

TEST("Notable egg: the egg move is the first pool move the egg can inherit and doesn't know")
{
    struct NotableTrainer trainer = MakeTrainer(SPECIES_STEELIX, sOnixPool, ARRAY_COUNT(sOnixPool));
    struct NotableTrainer noEggMove = MakeTrainer(SPECIES_STEELIX, sOnixPool, 1);
    struct Pokemon egg;

    CreateEggWithPersonality(&egg, SPECIES_ONIX, 1);
    EXPECT_EQ(GetNotableEggMove(&trainer, &egg), MOVE_ROCK_BLAST);
    SetMonMoveSlot(&egg, MOVE_ROCK_BLAST, 0);
    EXPECT_EQ(GetNotableEggMove(&trainer, &egg), MOVE_FLAIL);
    EXPECT_EQ(GetNotableEggMove(&noEggMove, &egg), MOVE_NONE);
}

TEST("Notable egg: the egg move pushes out the first move when four are known")
{
    struct NotableTrainer trainer = MakeTrainer(SPECIES_STEELIX, sOnixPool, ARRAY_COUNT(sOnixPool));
    struct Pokemon egg;

    // An Onix egg knows Mud Sport, Tackle, Harden, and Bind at Lv 1.
    EXPECT(CreateNotableEggFrom(&egg, &trainer, 1));
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE1), MOVE_TACKLE);
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE2), MOVE_HARDEN);
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE3), MOVE_BIND);
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE4), MOVE_ROCK_BLAST);
}

TEST("Notable egg: the egg move goes into a free slot when fewer than four moves are known")
{
    struct NotableTrainer trainer = MakeTrainer(SPECIES_RAICHU, sOnixPool, ARRAY_COUNT(sOnixPool));
    struct Pokemon egg;

    // A Pichu egg knows Thunder Shock and Charm; Rock Blast isn't a Pichu egg move, Flail is.
    EXPECT(CreateNotableEggFrom(&egg, &trainer, 1));
    EXPECT_EQ(GetMonData(&egg, MON_DATA_SPECIES), SPECIES_PICHU);
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE1), MOVE_THUNDER_SHOCK);
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE2), MOVE_CHARM);
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE3), MOVE_FLAIL);
    EXPECT_EQ(GetMonData(&egg, MON_DATA_MOVE4), MOVE_NONE);
}

TEST("Notable egg: the egg is a Lv 1 Egg in a POKe BALL, with the player as OT, never shiny")
{
    u32 personality = GetNotableEggPersonality(NOTABLE_TRAINER_BROCK, 1);
    u32 shinyHalf = HIHALF(personality) ^ LOHALF(personality);
    // The last OT ID would make this personality shiny.
    u32 otIds[] = {0, 0x12345678, 0xFFFFFFFF, (0xBEEF << 16) | (0xBEEF ^ shinyHalf)};
    u32 i;

    ResetEggState();
    for (i = 0; i < ARRAY_COUNT(otIds); i++)
    {
        struct Pokemon egg;

        SetPlayerOtId(otIds[i]);
        EXPECT(CreateNotableEgg(&egg, NOTABLE_TRAINER_BROCK, 1));
        EXPECT_EQ(GetMonData(&egg, MON_DATA_PERSONALITY), personality);
        EXPECT_EQ(GetMonData(&egg, MON_DATA_OT_ID), otIds[i]);
        EXPECT(!GetMonData(&egg, MON_DATA_IS_SHINY));
        EXPECT(GetMonData(&egg, MON_DATA_IS_EGG));
        EXPECT_EQ(GetMonData(&egg, MON_DATA_LEVEL), 1);
        EXPECT_EQ(GetMonData(&egg, MON_DATA_MET_LEVEL), 0);
        EXPECT_EQ(GetMonData(&egg, MON_DATA_POKEBALL), BALL_POKE);
        EXPECT_EQ(GetMonData(&egg, MON_DATA_FRIENDSHIP), gSpeciesInfo[SPECIES_OMANYTE].eggCycles);
    }
    EXPECT_EQ(GET_SHINY_VALUE(otIds[3], personality), 0);
}

TEST("Notable egg: the personality is fixed per trainer and count, and every egg's differs")
{
    u32 a, b, countA, countB;

    EXPECT_EQ(GetNotableEggPersonality(NOTABLE_TRAINER_MISTY, 3), GetNotableEggPersonality(NOTABLE_TRAINER_MISTY, 3));
    for (a = 1; a <= NOTABLE_TRAINER_COUNT; a++)
        for (countA = 1; countA <= NOTABLE_HAUNT_EGG_CAP; countA++)
            for (b = a; b <= NOTABLE_TRAINER_COUNT; b++)
                for (countB = (b == a ? countA + 1 : 1); countB <= NOTABLE_HAUNT_EGG_CAP; countB++)
                    EXPECT_NE(GetNotableEggPersonality(a, countA), GetNotableEggPersonality(b, countB));
}

TEST("Notable egg: Give puts the egg in the party and counts it")
{
    ResetEggState();
    SetPlayerOtId(0x12345678);
    FillParty(1);
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT(NotableEgg_CanPropose());
    EXPECT_EQ(GiveEgg(NOTABLE_TRAINER_BROCK), MON_GIVEN_TO_PARTY);
    EXPECT_EQ(gPlayerPartyCount, 2);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_PERSONALITY), GetNotableEggPersonality(NOTABLE_TRAINER_BROCK, 1));
    EXPECT(!GetMonData(&gPlayerParty[1], MON_DATA_IS_SHINY));
    EXPECT_EQ(NotableHaunts_GetEggsGiven(NOTABLE_TRAINER_BROCK), 1);
    EXPECT(NotableHaunts_IsEggOutstanding(NOTABLE_TRAINER_BROCK));
    EXPECT_EQ(FindEgg(NOTABLE_TRAINER_BROCK), NOTABLE_EGG_EGG);
    // One outstanding egg per trainer.
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT(!NotableEgg_CanPropose());
    EXPECT_EQ(GiveEgg(NOTABLE_TRAINER_BROCK), MON_CANT_GIVE);
    EXPECT_EQ(gPlayerPartyCount, 2);
    EXPECT_EQ(NotableHaunts_GetEggsGiven(NOTABLE_TRAINER_BROCK), 1);
}

TEST("Notable egg: a full party sends the egg to the PC, where it is found")
{
    struct NotableEggLocation where;

    ResetEggState();
    FillParty(PARTY_SIZE);
    EXPECT_EQ(GiveEgg(NOTABLE_TRAINER_MISTY), MON_GIVEN_TO_PC);
    EXPECT_EQ(FindNotableEgg(NOTABLE_TRAINER_MISTY, &where), NOTABLE_EGG_EGG);
    EXPECT_LT(where.box, TOTAL_BOXES_COUNT);
    EXPECT(GetBoxMonData(GetBoxedMonPtr(where.box, where.position), MON_DATA_IS_EGG));
    EXPECT(NotableHaunts_IsEggOutstanding(NOTABLE_TRAINER_MISTY));
}

TEST("Notable egg: with a party limit of 1 the egg goes to the PC")
{
    struct NotableEggLocation where;

    ResetEggState();
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_PartyLimit = PARTY_SIZE - 1;
    FillParty(1);
    EXPECT_EQ(GiveEgg(NOTABLE_TRAINER_MISTY), MON_GIVEN_TO_PC);
    EXPECT_EQ(gPlayerPartyCount, 1);
    EXPECT_EQ(FindNotableEgg(NOTABLE_TRAINER_MISTY, &where), NOTABLE_EGG_EGG);
    EXPECT_LT(where.box, TOTAL_BOXES_COUNT);
}

TEST("Notable egg: with the party and the PC full nothing is given or counted")
{
    ResetEggState();
    FillParty(PARTY_SIZE);
    FillBoxes();
    EXPECT_EQ(GiveEgg(NOTABLE_TRAINER_MISTY), MON_CANT_GIVE);
    EXPECT_EQ(NotableHaunts_GetEggsGiven(NOTABLE_TRAINER_MISTY), 0);
    EXPECT(!NotableHaunts_IsEggOutstanding(NOTABLE_TRAINER_MISTY));
    gSpecialVar_0x8004 = NOTABLE_TRAINER_MISTY;
    EXPECT(NotableEgg_CanPropose());
}

TEST("Notable egg: no egg past fifteen, or in a Nuzlocke or One-Type run")
{
    ResetEggState();
    FillParty(1);
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    NotableHaunts_SetEggsGiven(NOTABLE_TRAINER_BROCK, NOTABLE_HAUNT_EGG_CAP - 1);
    EXPECT(NotableEgg_CanPropose());
    NotableHaunts_SetEggsGiven(NOTABLE_TRAINER_BROCK, NOTABLE_HAUNT_EGG_CAP);
    EXPECT(!NotableEgg_CanPropose());
    EXPECT_EQ(GiveEgg(NOTABLE_TRAINER_BROCK), MON_CANT_GIVE);
    EXPECT_EQ(gPlayerPartyCount, 1);

    NotableHaunts_SetEggsGiven(NOTABLE_TRAINER_BROCK, 0);
    FlagSet(FLAG_START_NUZLOCKE);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = 1;
    EXPECT(!NotableEgg_CanPropose());
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = 0;
    gSaveBlock3Ptr->challengeSettings.tx_Nuzlocke_EasyMode = 1;
    EXPECT(!NotableEgg_CanPropose());
    EXPECT_EQ(GiveEgg(NOTABLE_TRAINER_BROCK), MON_CANT_GIVE);
    gSaveBlock3Ptr->challengeSettings.tx_Nuzlocke_EasyMode = 0;
    EXPECT(NotableEgg_CanPropose());
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = TYPE_ROCK;
    EXPECT(!NotableEgg_CanPropose());
    EXPECT_EQ(gPlayerPartyCount, 1);
    EXPECT_EQ(NotableHaunts_GetEggsGiven(NOTABLE_TRAINER_BROCK), 0);
}

TEST("Notable egg: recognition tells the egg, the hatchling, and gone apart")
{
    struct NotableEggLocation where;
    struct BoxPokemon hatchling;
    bool8 isEgg = FALSE;
    u8 metLevel = 12;

    ResetEggState();
    SetPlayerOtId(0x12345678);
    FillParty(1);
    EXPECT_EQ(FindEgg(NOTABLE_TRAINER_BROCK), NOTABLE_EGG_GONE); // nothing outstanding
    GiveEgg(NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(FindEgg(NOTABLE_TRAINER_BROCK), NOTABLE_EGG_EGG);

    // Hatched: the same personality and OT ID, no longer an Egg, met level still 0.
    SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    EXPECT_EQ(FindNotableEgg(NOTABLE_TRAINER_BROCK, &where), NOTABLE_EGG_HATCHLING);
    EXPECT_EQ(where.box, NOTABLE_EGG_IN_PARTY);
    EXPECT_EQ(where.position, 1);
    hatchling = gPlayerParty[1].box;

    // In a box, or left at the Day Care.
    ZeroMonData(&gPlayerParty[1]);
    CalculatePlayerPartyCount();
    EXPECT_EQ(FindEgg(NOTABLE_TRAINER_BROCK), NOTABLE_EGG_GONE);
    *GetBoxedMonPtr(3, 7) = hatchling;
    EXPECT_EQ(FindNotableEgg(NOTABLE_TRAINER_BROCK, &where), NOTABLE_EGG_HATCHLING);
    EXPECT_EQ(where.box, 3);
    EXPECT_EQ(where.position, 7);
    ZeroBoxMonAt(3, 7);
    gSaveBlock1Ptr->daycare.mons[1].mon = hatchling;
    EXPECT_EQ(FindNotableEgg(NOTABLE_TRAINER_BROCK, &where), NOTABLE_EGG_HATCHLING);
    EXPECT_EQ(where.box, NOTABLE_EGG_IN_DAYCARE);
    EXPECT_EQ(where.position, 1);

    // A met level means it wasn't hatched by the player; another OT ID isn't the player's.
    SetBoxMonData(&gSaveBlock1Ptr->daycare.mons[1].mon, MON_DATA_MET_LEVEL, &metLevel);
    EXPECT_EQ(FindEgg(NOTABLE_TRAINER_BROCK), NOTABLE_EGG_GONE);
    ZeroBoxMonData(&gSaveBlock1Ptr->daycare.mons[1].mon);
    *GetBoxedMonPtr(0, 0) = hatchling;
    SetPlayerOtId(0x87654321);
    EXPECT_EQ(FindEgg(NOTABLE_TRAINER_BROCK), NOTABLE_EGG_GONE);
}

TEST("Notable egg: hatching keeps the egg's identity and moves, so the hatchling is recognised")
{
    struct NotableTrainer trainer = MakeTrainer(SPECIES_RAICHU, sOnixPool, ARRAY_COUNT(sOnixPool));
    u32 personality = GetNotableEggPersonality(NOTABLE_TRAINER_BROCK, 1);
    u32 otId = (0xBEEF << 16) | (0xBEEF ^ HIHALF(personality) ^ LOHALF(personality));

    ResetEggState();
    SetPlayerOtId(otId); // would make the egg shiny if its shininess weren't cleared
    FillParty(1);
    EXPECT(CreateNotableEggFrom(&gPlayerParty[1], &trainer, 1));
    CalculatePlayerPartyCount();
    NotableHaunts_SetEggsGiven(NOTABLE_TRAINER_BROCK, 1);
    NotableHaunts_SetEggOutstanding(NOTABLE_TRAINER_BROCK, TRUE);
    gSpecialVar_0x8004 = 1;
    ScriptHatchMon();
    EXPECT(!GetMonData(&gPlayerParty[1], MON_DATA_IS_EGG));
    EXPECT(!GetMonData(&gPlayerParty[1], MON_DATA_IS_SHINY));
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_PICHU);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_LEVEL), 1);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_MOVE3), MOVE_FLAIL);
    EXPECT_EQ(FindEgg(NOTABLE_TRAINER_BROCK), NOTABLE_EGG_HATCHLING);
}

TEST("Notable egg: giving the egg back removes it from the party and settles it")
{
    ResetEggState();
    FillParty(1);
    GiveEgg(NOTABLE_TRAINER_BROCK);
    CreateMon(&gPlayerParty[2], SPECIES_ZUBAT, 10, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    EXPECT_EQ(gPlayerPartyCount, 3);

    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT(NotableEgg_TakeBack());
    EXPECT_EQ(gPlayerPartyCount, 2);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_GEODUDE);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_ZUBAT);
    EXPECT(!NotableHaunts_IsEggOutstanding(NOTABLE_TRAINER_BROCK));
    EXPECT_EQ(NotableHaunts_GetEggsGiven(NOTABLE_TRAINER_BROCK), 1);
    EXPECT(!NotableEgg_TakeBack());
}

TEST("Notable egg: giving the egg back removes it from its box")
{
    struct NotableEggLocation where;

    ResetEggState();
    FillParty(PARTY_SIZE);
    GiveEgg(NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(FindNotableEgg(NOTABLE_TRAINER_BROCK, &where), NOTABLE_EGG_EGG);
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT(NotableEgg_TakeBack());
    EXPECT_EQ(GetBoxMonData(GetBoxedMonPtr(where.box, where.position), MON_DATA_SPECIES), SPECIES_NONE);
    EXPECT_EQ(gPlayerPartyCount, PARTY_SIZE);
    EXPECT(!NotableHaunts_IsEggOutstanding(NOTABLE_TRAINER_BROCK));
}

TEST("Notable egg: a hatchling is never taken back")
{
    bool8 isEgg = FALSE;

    ResetEggState();
    FillParty(1);
    GiveEgg(NOTABLE_TRAINER_BROCK);
    SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    EXPECT(!NotableEgg_TakeBack());
    EXPECT_EQ(gPlayerPartyCount, 2);
    EXPECT(NotableHaunts_IsEggOutstanding(NOTABLE_TRAINER_BROCK));
}

TEST("Notable egg: a settled egg keeps the count, and the next egg is a new one")
{
    ResetEggState();
    FillParty(1);
    GiveEgg(NOTABLE_TRAINER_BROCK);
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    NotableEgg_Settle();
    EXPECT(!NotableHaunts_IsEggOutstanding(NOTABLE_TRAINER_BROCK));
    EXPECT_EQ(NotableHaunts_GetEggsGiven(NOTABLE_TRAINER_BROCK), 1);
    EXPECT_EQ(FindEgg(NOTABLE_TRAINER_BROCK), NOTABLE_EGG_GONE);

    EXPECT_EQ(GiveEgg(NOTABLE_TRAINER_BROCK), MON_GIVEN_TO_PARTY);
    EXPECT_EQ(NotableHaunts_GetEggsGiven(NOTABLE_TRAINER_BROCK), 2);
    EXPECT_EQ(GetMonData(&gPlayerParty[2], MON_DATA_PERSONALITY), GetNotableEggPersonality(NOTABLE_TRAINER_BROCK, 2));
    EXPECT_NE(GetNotableEggPersonality(NOTABLE_TRAINER_BROCK, 2), GetNotableEggPersonality(NOTABLE_TRAINER_BROCK, 1));
    // The first egg, still in the party, is no longer the trainer's outstanding egg; the second is.
    EXPECT_EQ(FindEgg(NOTABLE_TRAINER_BROCK), NOTABLE_EGG_EGG);
}

TEST("Notable egg: the specials run from a script")
{
    ResetEggState();
    FillParty(1);
    RUN_OVERWORLD_SCRIPT(
        setvar VAR_0x8004, NOTABLE_TRAINER_ERIKA;
        specialvar VAR_RESULT, NotableEgg_CanPropose;
    );
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    RUN_OVERWORLD_SCRIPT(
        setvar VAR_0x8004, NOTABLE_TRAINER_ERIKA;
        specialvar VAR_RESULT, NotableEgg_Give;
    );
    EXPECT_EQ(gSpecialVar_Result, MON_GIVEN_TO_PARTY);
    RUN_OVERWORLD_SCRIPT(
        setvar VAR_0x8004, NOTABLE_TRAINER_ERIKA;
        specialvar VAR_RESULT, NotableEgg_Find;
    );
    EXPECT_EQ(gSpecialVar_Result, NOTABLE_EGG_EGG);
    RUN_OVERWORLD_SCRIPT(
        setvar VAR_0x8004, NOTABLE_TRAINER_ERIKA;
        specialvar VAR_RESULT, NotableEgg_TakeBack;
    );
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(gPlayerPartyCount, 1);
    RUN_OVERWORLD_SCRIPT(
        setvar VAR_0x8004, NOTABLE_TRAINER_ERIKA;
        special NotableEgg_Settle;
        specialvar VAR_RESULT, NotableEgg_Find;
    );
    EXPECT_EQ(gSpecialVar_Result, NOTABLE_EGG_GONE);
}

#endif // IS_WAYFARER
