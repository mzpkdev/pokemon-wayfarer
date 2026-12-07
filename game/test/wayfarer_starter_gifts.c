#include "global.h"
#include "challenge_menu.h"
#include "event_data.h"
#include "notable_friendship.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "randomizer.h"
#include "string_util.h"
#include "text.h"
#include "wayfarer_persistence.h"
#include "wayfarer_starter_gifts.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/pokemon.h"
#include "constants/party_menu.h"
#include "constants/notable_trainers.h"
#include "constants/species.h"
#include "constants/starter_gifts.h"
#include "constants/vars.h"
#include "constants/wayfarer_origin.h"

#if IS_WAYFARER

// Regional starter gifts: .product/specs/regional-starter-gifts.md#validation (mechanics tests).

static const u16 sTrios[STARTER_GIFT_COUNT][STARTER_GIFT_SLOT_COUNT] =
{
    [STARTER_GIFT_OAK] = {SPECIES_BULBASAUR, SPECIES_CHARMANDER, SPECIES_SQUIRTLE},
    [STARTER_GIFT_ELM] = {SPECIES_CHIKORITA, SPECIES_CYNDAQUIL, SPECIES_TOTODILE},
    [STARTER_GIFT_BIRCH] = {SPECIES_TREECKO, SPECIES_TORCHIC, SPECIES_MUDKIP},
    [STARTER_GIFT_COZMO] = {SPECIES_SNIVY, SPECIES_TEPIG, SPECIES_OSHAWOTT},
    [STARTER_GIFT_BAOBA] = {SPECIES_CHESPIN, SPECIES_FENNEKIN, SPECIES_FROAKIE},
    [STARTER_GIFT_SAMSON_OAK] = {SPECIES_ROWLET, SPECIES_LITTEN, SPECIES_POPPLIO},
    [STARTER_GIFT_CELIO] = {SPECIES_GROOKEY, SPECIES_SCORBUNNY, SPECIES_SOBBLE},
};

static void ClearParty(void)
{
    ZeroPlayerPartyMons();
    gPlayerPartyCount = 0;
}

static void ClearPC(void)
{
    memset(gPokemonStoragePtr->boxes, 0, sizeof(gPokemonStoragePtr->boxes));
    VarSet(VAR_PC_BOX_TO_SEND_MON, 0);
}

static void FillParty(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
        CreateMon(&gPlayerParty[i], SPECIES_RATTATA, 10, 0, OTID_STRUCT_PLAYER_ID);
    gPlayerPartyCount = PARTY_SIZE;
}

static void FillPC(void)
{
    struct Pokemon mon;
    u32 box, pos;

    CreateMon(&mon, SPECIES_PIDGEY, 10, 0, OTID_STRUCT_PLAYER_ID);
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
            CopyMon(GetBoxedMonPtr(box, pos), &mon.box, sizeof(mon.box));
}

static u32 CountPCSpecies(u16 species)
{
    u32 box, pos, count = 0;

    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
            if (GetBoxMonData(GetBoxedMonPtr(box, pos), MON_DATA_SPECIES) == species)
                count++;
    return count;
}

// Every deed done, no gift taken, a Littleroot player (Oak and Elm open to them) with an empty party and PC.
static void ResetGifts(u16 origin)
{
    WayfarerInitPersistentState();
    NotableFriendship_Reset();
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = origin;
    memset(&gSaveBlock3Ptr->challengeSettings, 0, sizeof(gSaveBlock3Ptr->challengeSettings));
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = 31; // off (challenge_menu.c ONE_TYPE_OFF)
    ClearParty();
    ClearPC();
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagClear(FLAG_WAYFARER_STARTER_GIFT_OAK_TAKEN);
    FlagClear(FLAG_WAYFARER_STARTER_GIFT_ELM_TAKEN);
    FlagClear(FLAG_WAYFARER_STARTER_GIFT_BIRCH_TAKEN);
    FlagClear(FLAG_WAYFARER_STARTER_GIFT_COZMO_TAKEN);
    FlagClear(FLAG_WAYFARER_STARTER_GIFT_BAOBA_TAKEN);
    FlagClear(FLAG_WAYFARER_STARTER_GIFT_SAMSON_OAK_TAKEN);
    FlagClear(FLAG_WAYFARER_SEVII_STARTER_GIFT_TAKEN);
    NotableFriendship_CountFirstWin(NOTABLE_TRAINER_BLUE);
    FlagSet(HOENN_FLAG_ID(WAYFARER_HOENN_PETALBURG_GYM_DEFEATED_FLAG));
    VarSet(WAYFARER_HOENN_BIRCH_LAB_STATE_VAR, 5);
    FlagSet(HOENN_FLAG_ID(WAYFARER_HOENN_TM_RETURN_RECEIVED_FLAG));
    VarSet(VAR_BAOBA_QUEST_STATE, 5);
    FlagSet(FLAG_CAUGHT_ALL_MELEMELE);
    FlagSet(FLAG_WAYFARER_SEVII_CELIO_REPAIR_COMPLETE);
}

TEST("Starter gifts: each gifter's trio resolves to its three species")
{
    u32 gifter, slot;

    ResetGifts(ORIGIN_LITTLEROOT);
    for (gifter = 0; gifter < STARTER_GIFT_COUNT; gifter++)
    {
        for (slot = 0; slot < STARTER_GIFT_SLOT_COUNT; slot++)
            EXPECT_EQ(StarterGift_GetSpeciesOf(gifter, slot), sTrios[gifter][slot]);
        EXPECT_EQ(StarterGift_GetSpeciesOf(gifter, STARTER_GIFT_SLOT_COUNT), SPECIES_NONE);
    }
    EXPECT_EQ(StarterGift_GetSpeciesOf(STARTER_GIFT_COUNT, 0), SPECIES_NONE);
}

TEST("Starter gifts: the taken bits are distinct and survive a gift from every gifter")
{
    u32 gifter, other;

    ResetGifts(ORIGIN_LITTLEROOT);
    for (gifter = 0; gifter < STARTER_GIFT_COUNT; gifter++)
    {
        if (gifter == STARTER_GIFT_BIRCH)
            continue; // a Littleroot player gets no Birch gift
        if (gifter == STARTER_GIFT_ELM)
            EXPECT_EQ(StarterGift_GetStatusOf(gifter), STARTER_GIFT_STATUS_UNEARNED);
        else
            EXPECT_EQ(StarterGift_GetStatusOf(gifter), STARTER_GIFT_STATUS_OFFERED);
        ClearParty();
        EXPECT_EQ(StarterGift_GiveOf(gifter, 1), MON_GIVEN_TO_PARTY);
        EXPECT(StarterGift_IsTaken(gifter));
        EXPECT_EQ(StarterGift_GetStatusOf(gifter), STARTER_GIFT_STATUS_NONE);
        for (other = gifter + 1; other < STARTER_GIFT_COUNT; other++)
            EXPECT(!StarterGift_IsTaken(other));
    }
}

TEST("Starter gifts: the origin's own professor never offers its trio")
{
    ResetGifts(ORIGIN_PALLET);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_OAK), STARTER_GIFT_STATUS_NONE);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_ELM), STARTER_GIFT_STATUS_UNEARNED);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_BIRCH), STARTER_GIFT_STATUS_OFFERED);
    EXPECT_EQ(StarterGift_GiveOf(STARTER_GIFT_OAK, 0), MON_CANT_GIVE);
    EXPECT_EQ(gPlayerPartyCount, 0);
    EXPECT(!StarterGift_IsTaken(STARTER_GIFT_OAK));

    ResetGifts(ORIGIN_NEW_BARK);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_OAK), STARTER_GIFT_STATUS_OFFERED);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_ELM), STARTER_GIFT_STATUS_NONE);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_BIRCH), STARTER_GIFT_STATUS_OFFERED);

    ResetGifts(ORIGIN_LITTLEROOT);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_OAK), STARTER_GIFT_STATUS_OFFERED);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_ELM), STARTER_GIFT_STATUS_UNEARNED);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_BIRCH), STARTER_GIFT_STATUS_NONE);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_COZMO), STARTER_GIFT_STATUS_OFFERED);
}

TEST("Starter gifts: each deed earns its gift")
{
    ResetGifts(ORIGIN_NEW_BARK);
    NotableFriendship_Reset();
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_OAK), STARTER_GIFT_STATUS_UNEARNED);
    NotableFriendship_CountFirstWin(NOTABLE_TRAINER_BLUE);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_OAK), STARTER_GIFT_STATUS_OFFERED);

    FlagClear(HOENN_FLAG_ID(WAYFARER_HOENN_PETALBURG_GYM_DEFEATED_FLAG));
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_BIRCH), STARTER_GIFT_STATUS_UNEARNED);
    FlagSet(HOENN_FLAG_ID(WAYFARER_HOENN_PETALBURG_GYM_DEFEATED_FLAG));
    // Norman beaten before Birch's own opening for this player is over (the visitor thanks).
    VarSet(WAYFARER_HOENN_BIRCH_LAB_STATE_VAR, 0);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_BIRCH), STARTER_GIFT_STATUS_UNEARNED);
    VarSet(WAYFARER_HOENN_BIRCH_LAB_STATE_VAR, 5);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_BIRCH), STARTER_GIFT_STATUS_OFFERED);

    FlagClear(HOENN_FLAG_ID(WAYFARER_HOENN_TM_RETURN_RECEIVED_FLAG));
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_COZMO), STARTER_GIFT_STATUS_UNEARNED);

    VarSet(VAR_BAOBA_QUEST_STATE, 4);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_BAOBA), STARTER_GIFT_STATUS_UNEARNED);
    VarSet(VAR_BAOBA_QUEST_STATE, 6);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_BAOBA), STARTER_GIFT_STATUS_OFFERED);

    FlagClear(FLAG_CAUGHT_ALL_MELEMELE);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_SAMSON_OAK), STARTER_GIFT_STATUS_UNEARNED);

    FlagClear(FLAG_WAYFARER_SEVII_CELIO_REPAIR_COMPLETE);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_CELIO), STARTER_GIFT_STATUS_UNEARNED);
}

TEST("Starter gifts: the taken bit is set only after the Pokemon is added, and a repeat gives nothing")
{
    u16 species = SPECIES_TEPIG;

    ResetGifts(ORIGIN_PALLET);
    FillParty();
    FillPC();
    EXPECT_EQ(StarterGift_GiveOf(STARTER_GIFT_COZMO, 1), MON_CANT_GIVE);
    EXPECT(!StarterGift_IsTaken(STARTER_GIFT_COZMO));
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_COZMO), STARTER_GIFT_STATUS_OFFERED);
    EXPECT_EQ(CountPCSpecies(species), 0);

    // A full party sends the gift to the PC.
    ClearPC();
    EXPECT_EQ(StarterGift_GiveOf(STARTER_GIFT_COZMO, 1), MON_GIVEN_TO_PC);
    EXPECT(StarterGift_IsTaken(STARTER_GIFT_COZMO));
    EXPECT_EQ(CountPCSpecies(species), 1);
    EXPECT(GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT));

    EXPECT_EQ(StarterGift_GiveOf(STARTER_GIFT_COZMO, 0), MON_CANT_GIVE);
    EXPECT_EQ(CountPCSpecies(SPECIES_SNIVY), 0);
    EXPECT_EQ(CountPCSpecies(species), 1);
}

TEST("Starter gifts: a gift arrives at level 5 with no held item in the party")
{
    ResetGifts(ORIGIN_PALLET);
    EXPECT_EQ(StarterGift_GiveOf(STARTER_GIFT_CELIO, 2), MON_GIVEN_TO_PARTY);
    EXPECT_EQ(gPlayerPartyCount, 1);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_SOBBLE);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_LEVEL), STARTER_GIFT_LEVEL);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT(GetMonData(&gPlayerParty[0], MON_DATA_HP) > 0);
}

TEST("Starter gifts: the one-type challenge neither replaces a gift nor turns it away")
{
    ResetGifts(ORIGIN_PALLET);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = TYPE_FIRE;
    // Rowlet is outside the type: it keeps its species and goes to the PC, as any gift does.
    EXPECT_EQ(StarterGift_GetSpeciesOf(STARTER_GIFT_SAMSON_OAK, 0), SPECIES_ROWLET);
    EXPECT_EQ(StarterGift_GiveOf(STARTER_GIFT_SAMSON_OAK, 0), MON_GIVEN_TO_PC);
    EXPECT_EQ(CountPCSpecies(SPECIES_ROWLET), 1);
    EXPECT(StarterGift_IsTaken(STARTER_GIFT_SAMSON_OAK));
    // Fennekin is inside it and joins the party.
    EXPECT_EQ(StarterGift_GiveOf(STARTER_GIFT_BAOBA, 1), MON_GIVEN_TO_PARTY);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_FENNEKIN);
}

#if RANDOMIZER_AVAILABLE
TEST("Starter gifts: the randomizer rerolls a gift once, under the starter-and-gift reason")
{
    u32 gifter, slot;
    u16 expected;

    ResetGifts(ORIGIN_PALLET);
    gSaveBlock3Ptr->challengeSettings.tx_Random_Starter = TRUE;
    // The fixed-encounter option must not roll the gift a second time.
    gSaveBlock3Ptr->challengeSettings.tx_Random_Static = TRUE;
    for (gifter = 0; gifter < STARTER_GIFT_COUNT; gifter++)
    {
        for (slot = 0; slot < STARTER_GIFT_SLOT_COUNT; slot++)
        {
            expected = RandomizeMon(RANDOMIZER_REASON_STARTER_AND_GIFT_MON,
                                    GetRandomizerOption(RANDOMIZER_OPTION_SPECIES_MODE),
                                    GetRandomizerSeed() ^ sTrios[gifter][slot], sTrios[gifter][slot]);
            EXPECT_EQ(StarterGift_GetSpeciesOf(gifter, slot), expected);
            EXPECT_EQ(StarterGift_GetSpeciesOf(gifter, slot), expected);
        }
    }

    slot = 2;
    expected = StarterGift_GetSpeciesOf(STARTER_GIFT_BAOBA, slot);
    EXPECT_EQ(StarterGift_GiveOf(STARTER_GIFT_BAOBA, slot), MON_GIVEN_TO_PARTY);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), expected);
}
#endif

TEST("Starter gifts: IsPartyMonHatched is true for met level 0 only")
{
    u16 metLevel = 0;
    bool8 isEgg = TRUE;

    ResetGifts(ORIGIN_PALLET);
    CreateMon(&gPlayerParty[0], SPECIES_TOGEPI, 5, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_RATTATA, 5, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[2], SPECIES_TOGEPI, 5, 0, OTID_STRUCT_PLAYER_ID);
    gPlayerPartyCount = 3;
    SetMonData(&gPlayerParty[0], MON_DATA_MET_LEVEL, &metLevel); // hatched
    SetMonData(&gPlayerParty[2], MON_DATA_MET_LEVEL, &metLevel);
    SetMonData(&gPlayerParty[2], MON_DATA_IS_EGG, &isEgg);       // still an Egg

    gSpecialVar_0x8004 = 0;
    EXPECT(IsPartyMonHatched());
    gSpecialVar_0x8004 = 1; // a wild catch keeps its met level
    EXPECT(!IsPartyMonHatched());
    gSpecialVar_0x8004 = 2;
    EXPECT(!IsPartyMonHatched());
    gSpecialVar_0x8004 = 3; // an empty slot
    EXPECT(!IsPartyMonHatched());
    gSpecialVar_0x8004 = PARTY_NOTHING_CHOSEN;
    EXPECT(!IsPartyMonHatched());
}

TEST("Starter gifts: NotableFriendship_HasFirstWin follows the first-win bit")
{
    NotableFriendship_Reset();
    EXPECT(!NotableFriendship_HasFirstWin(NOTABLE_TRAINER_BLUE));
    EXPECT(NotableFriendship_CountFirstWin(NOTABLE_TRAINER_BLUE));
    EXPECT(NotableFriendship_HasFirstWin(NOTABLE_TRAINER_BLUE));
    EXPECT(!NotableFriendship_HasFirstWin(NOTABLE_TRAINER_STEVEN));
    EXPECT(!NotableFriendship_HasFirstWin(0));
}

TEST("Starter gifts: the shared script buffers the trio and each gifter's lines")
{
    ResetGifts(ORIGIN_PALLET);
    gSpecialVar_0x8004 = STARTER_GIFT_SAMSON_OAK;
    StarterGift_BufferTrio();
    EXPECT_EQ(StringCompare(gStringVar1, GetSpeciesName(SPECIES_ROWLET)), 0);
    EXPECT_EQ(StringCompare(gStringVar2, GetSpeciesName(SPECIES_LITTEN)), 0);
    EXPECT_EQ(StringCompare(gStringVar3, GetSpeciesName(SPECIES_POPPLIO)), 0);
    for (gSpecialVar_0x8004 = 0; gSpecialVar_0x8004 < STARTER_GIFT_COUNT; gSpecialVar_0x8004++)
    {
        gSpecialVar_0x8005 = STARTER_GIFT_LINE_OFFER;
        StarterGift_BufferLine();
        EXPECT(gStringVar4[0] != EOS);
        gSpecialVar_0x8005 = STARTER_GIFT_LINE_FAREWELL;
        StarterGift_BufferLine();
        EXPECT(gStringVar4[0] != EOS);
    }
}

// Mentions (.product/specs/regional-starter-gifts.md#mentions). The land each gifter lives in: no
// gifter mentions a colleague from their own land.
enum { LAND_KANTO, LAND_JOHTO, LAND_HOENN, LAND_ALOLA, LAND_SEVII };
static const u8 sGifterLands[STARTER_GIFT_COUNT] =
{
    [STARTER_GIFT_OAK] = LAND_KANTO,
    [STARTER_GIFT_ELM] = LAND_JOHTO,
    [STARTER_GIFT_BIRCH] = LAND_HOENN,
    [STARTER_GIFT_COZMO] = LAND_HOENN,
    [STARTER_GIFT_BAOBA] = LAND_JOHTO,
    [STARTER_GIFT_SAMSON_OAK] = LAND_ALOLA,
    [STARTER_GIFT_CELIO] = LAND_SEVII,
};

// The standard text box is the 27-tile window, 216 pixels wide.
#define MENTION_BOX_PIXELS 216

static void ExpectEveryLineFits(const u8 *text)
{
    u8 line[64];
    const u8 *p;
    u32 length = 0;

    for (p = text; ; p++)
    {
        if (*p == EOS || *p == CHAR_NEWLINE || *p == CHAR_PROMPT_SCROLL || *p == CHAR_PROMPT_CLEAR)
        {
            line[length] = EOS;
            EXPECT_LE(GetStringWidth(FONT_NORMAL, line, 0), MENTION_BOX_PIXELS);
            length = 0;
            if (*p == EOS)
                break;
        }
        else
        {
            EXPECT_LT(length, ARRAY_COUNT(line) - 1);
            line[length++] = *p;
        }
    }
}

TEST("Starter gift mentions: every speaker has two colleagues in other lands, each with a line that fits")
{
    u32 speaker, i, j;

    for (speaker = 0; speaker < STARTER_GIFT_COUNT; speaker++)
    {
        for (i = 0; i < 2; i++)
        {
            u8 colleague = StarterGift_GetColleagueOf(speaker, i);
            const u8 *line = StarterGift_GetMentionLineOf(speaker, colleague);

            EXPECT_LT(colleague, STARTER_GIFT_COUNT);
            EXPECT_NE(sGifterLands[colleague], sGifterLands[speaker]);
            for (j = 0; j < i; j++)
                EXPECT_NE(StarterGift_GetColleagueOf(speaker, j), colleague);
            EXPECT(line != NULL);
            ExpectEveryLineFits(line);
        }
        EXPECT_EQ(StarterGift_GetColleagueOf(speaker, 2), STARTER_GIFT_COUNT);
    }
    EXPECT_EQ(StarterGift_GetMentionOf(STARTER_GIFT_COUNT), STARTER_GIFT_COUNT);
    EXPECT(StarterGift_GetMentionLineOf(STARTER_GIFT_OAK, STARTER_GIFT_BIRCH) == NULL);
}

TEST("Starter gift mentions: a speaker names the first colleague still open, earned or not")
{
    ResetGifts(ORIGIN_LITTLEROOT);
    EXPECT_EQ(StarterGift_GetMentionOf(STARTER_GIFT_OAK), STARTER_GIFT_SAMSON_OAK);
    // Unearned still counts: the mention is how the player hears of the deed.
    FlagClear(FLAG_CAUGHT_ALL_MELEMELE);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_SAMSON_OAK), STARTER_GIFT_STATUS_UNEARNED);
    EXPECT_EQ(StarterGift_GetMentionOf(STARTER_GIFT_OAK), STARTER_GIFT_SAMSON_OAK);
    // Taken: the second colleague.
    FlagSet(FLAG_WAYFARER_STARTER_GIFT_SAMSON_OAK_TAKEN);
    EXPECT_EQ(StarterGift_GetMentionOf(STARTER_GIFT_OAK), STARTER_GIFT_ELM);
    // Both taken: no mention, and the special buffers nothing.
    FlagSet(FLAG_WAYFARER_STARTER_GIFT_ELM_TAKEN);
    EXPECT_EQ(StarterGift_GetMentionOf(STARTER_GIFT_OAK), STARTER_GIFT_COUNT);
    gSpecialVar_0x8004 = STARTER_GIFT_OAK;
    EXPECT(!StarterGift_BufferMention());
    EXPECT_EQ(gStringVar4[0], EOS);
    gSpecialVar_0x8004 = STARTER_GIFT_BIRCH;
    EXPECT(StarterGift_BufferMention());
    EXPECT(gStringVar4[0] != EOS);
}

TEST("Starter gift mentions: the origin's own trio is never named")
{
    // A Pallet player's ELM skips OAK (their opening) and names BIRCH.
    ResetGifts(ORIGIN_PALLET);
    EXPECT_EQ(StarterGift_GetMentionOf(STARTER_GIFT_ELM), STARTER_GIFT_BIRCH);
    EXPECT_EQ(StarterGift_GetMentionOf(STARTER_GIFT_SAMSON_OAK), STARTER_GIFT_CELIO);

    // A New Bark player's BIRCH names OAK; with OAK taken, ELM (their opening) is skipped too.
    ResetGifts(ORIGIN_NEW_BARK);
    EXPECT_EQ(StarterGift_GetMentionOf(STARTER_GIFT_BIRCH), STARTER_GIFT_OAK);
    FlagSet(FLAG_WAYFARER_STARTER_GIFT_OAK_TAKEN);
    EXPECT_EQ(StarterGift_GetMentionOf(STARTER_GIFT_BIRCH), STARTER_GIFT_COUNT);

    // A Littleroot player's own BIRCH, whose gift is never theirs, still points them to OAK.
    ResetGifts(ORIGIN_LITTLEROOT);
    EXPECT_EQ(StarterGift_GetStatusOf(STARTER_GIFT_BIRCH), STARTER_GIFT_STATUS_NONE);
    EXPECT_EQ(StarterGift_GetMentionOf(STARTER_GIFT_BIRCH), STARTER_GIFT_OAK);
    EXPECT_EQ(StarterGift_GetMentionOf(STARTER_GIFT_ELM), STARTER_GIFT_OAK);
}
#endif
