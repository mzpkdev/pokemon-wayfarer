#include "global.h"
#include "battle.h"
#include "battle_ai_util.h"
#include "battle_main.h"
#include "data.h"
#include "event_data.h"
#include "item.h"
#include "mail.h"
#include "notable_haunts.h"
#include "notable_moves.h"
#include "notable_swap_battle.h"
#include "notable_trade.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "wayfarer_daily_slots.h"
#include "wayfarer_persistence.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/notable_trade.h"
#include "constants/notable_trainers.h"
#include "constants/party_menu.h"
#include "constants/pokeball.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"

// Trade engine (the Notable haunts roadmap spec: Trade, Trade-back, and Engine notes "Trade engine").

#if IS_WAYFARER

#define BROCK_OFFER_SLOT 4      // roster slot 5, Omastar: the highest-numbered slot that isn't an ace
#define ONE_TYPE_OFF 31         // challenge_menu.c's value for no One-Type challenge

static void SetWorldProgress(u32 worldProgress)
{
    gDailySlotsDebugWorldProgress = worldProgress;
    gDailySlotsDebugFlags |= DAILY_DEBUG_WORLD_PROGRESS;
}

static void SetNuzlocke(bool32 on, bool32 easy)
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    if (on)
    {
        FlagSet(FLAG_SYS_POKEMON_GET);
        FlagSet(FLAG_START_NUZLOCKE);
        FlagClear(FLAG_END_NUZLOCKE);
    }
    else
    {
        FlagClear(FLAG_START_NUZLOCKE);
    }
    cs->tx_Challenges_Nuzlocke = on && !easy;
    cs->tx_Nuzlocke_EasyMode = on && easy;
}

static void GiveMon(u32 slot, u16 species, u8 level)
{
    CreateMon(&gPlayerParty[slot], species, level, 0x1234 + slot, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gPlayerParty[slot]);
    CalculatePlayerPartyCount();
}

static void SetLevel(struct Pokemon *mon, u8 level)
{
    u32 exp = gExperienceTables[gSpeciesInfo[GetMonData(mon, MON_DATA_SPECIES)].growthRate][level];

    SetMonData(mon, MON_DATA_EXP, &exp);
    CalculateMonStats(mon);
}

static void ResetTrade(void)
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    NotableTrade_ResetRecords();
    NotableHaunts_Reset();
    SetNuzlocke(FALSE, FALSE);
    cs->tx_Challenges_OneTypeChallenge = ONE_TYPE_OFF;
    cs->tx_Challenges_MaxPartyIVs = 0;
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
    SetWorldProgress(0);
    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("RED"));
    ClearBag();
    ClearAllMail();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    gSpecialVar_0x8004 = 0;
    gSpecialVar_0x8005 = 0;
    gSpecialVar_0x8006 = NOTABLE_TRAINER_BROCK;
}

static void EndTrade(void)
{
    NotableTrade_ResetRecords();
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
    gSpecialVar_0x8005 = 0;
}

// The scene's swap (TradeMons): the player's POKéMON and gEnemyParty[0] change places.
static void PlayScene(void)
{
    struct Pokemon temp = gPlayerParty[gSpecialVar_0x8004];

    gPlayerParty[gSpecialVar_0x8004] = gEnemyParty[0];
    gEnemyParty[0] = temp;
}

static void RunTrade(void)
{
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_NONE);
    EXPECT_EQ(NotableTrade_CheckValue(), NOTABLE_TRADE_PICK_ACCEPTED);
    EXPECT_EQ(NotableTrade_TakeHeldItem(), NOTABLE_TRADE_ITEM_TAKEN);
    NotableTrade_Prepare();
    EXPECT_EQ(gSpecialVar_0x8005, NOTABLE_TRADE_SCENE + gSpecialVar_0x8006);
    PlayScene();
    NotableTrade_Finish();
}

static bool32 IsShiny(u32 otId, u32 personality)
{
    return GET_SHINY_VALUE(otId, personality) < SHINY_ODDS;
}

static void WriteName(u8 *field, u32 length, const u8 *name)
{
    u32 i;

    memset(field, EOS, length);
    for (i = 0; i < length && name[i] != EOS; i++)
        field[i] = name[i];
}

// A valid record for the character's offered slot.
static struct NotableTradedSlot *PutRecord(u32 index, u8 characterId)
{
    struct NotableTradedSlot *record = &gPokemonStoragePtr->notableTradedSlots[index];

    memset(record, 0, sizeof(*record));
    record->personality = 0xCAFE;
    record->otId = 0x12345678;
    record->species = SPECIES_GEODUDE;
    WriteName(record->otName, PLAYER_NAME_LENGTH, COMPOUND_STRING("RED"));
    WriteName(record->nickname, POKEMON_NAME_LENGTH, COMPOUND_STRING("GEODUDE"));
    record->characterId = characterId;
    record->slot = NotableTrade_OfferSlot(characterId) + 1;
    record->tradeLevel = 20;
    record->ball = BALL_POKE;
    return record;
}

// --- Line values ------------------------------------------------------------------------------------------------

TEST("Line values follow a species' strongest final form, and battle-only forms never count")
{
    EXPECT_EQ(GetSpeciesLineValue(SPECIES_OMANYTE), 495);       // Omastar
    EXPECT_EQ(GetSpeciesLineValue(SPECIES_OMASTAR), 495);
    EXPECT_EQ(GetSpeciesLineValue(SPECIES_GEODUDE), 495);       // Golem
    EXPECT_EQ(GetSpeciesLineValue(SPECIES_PIDGEY), 479);        // Pidgeot; Mega Pidgeot doesn't count
    EXPECT_EQ(GetSpeciesLineValue(SPECIES_ZUBAT), 535);         // Crobat
    EXPECT_EQ(GetSpeciesLineValue(SPECIES_SHUCKLE), 505);       // its own total
    EXPECT_EQ(GetSpeciesLineValue(SPECIES_VENUSAUR), GetTotalBaseStat(SPECIES_VENUSAUR));
    EXPECT_EQ(GetSpeciesLineValue(SPECIES_EEVEE), 525);         // every branch: the eeveelutions' 525
    // A regional form follows its own line.
    EXPECT_EQ(GetSpeciesLineValue(SPECIES_GEODUDE_ALOLA), GetTotalBaseStat(SPECIES_GOLEM_ALOLA));
    EXPECT_EQ(GetSpeciesLineValue(SPECIES_NONE), 0);
}

TEST("Every species' line value is at least each evolution's, and a final form's is its own total")
{
    u32 species, i;

    for (species = 1; species < NUM_SPECIES; species++)
    {
        const struct Evolution *evolutions;
        bool32 evolves = FALSE;
        u16 value;

        if (!IsSpeciesEnabled(species))
            continue;
        value = GetSpeciesLineValue(species);
        EXPECT_GT(value, 0);
        evolutions = GetSpeciesEvolutions(species);
        for (i = 0; evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
        {
            u16 target = evolutions[i].targetSpecies;
            const struct SpeciesInfo *info = &gSpeciesInfo[target];
            if (target == SPECIES_NONE || target >= NUM_SPECIES || !IsSpeciesEnabled(target)
             || info->isMegaEvolution || info->isPrimalReversion || info->isUltraBurst || info->isGigantamax
             || info->isTeraForm || info->isTotem)
                continue;
            evolves = TRUE;
            EXPECT_GE(value, GetSpeciesLineValue(target));
        }
        if (!evolves)
            EXPECT_EQ(value, GetTotalBaseStat(species));
    }
}

// Reports what a talk's value check costs, in scanlines (1,232 cycles; 228 a frame): the picked species' line value
// and the offer's. It runs once, after the pick, not every frame. Most species take a few scanlines; the slowest is
// Milcery, whose 63 Alcremie forms are each an evolution target.
#define TICKS_TO_SCANLINES(ticks) ((ticks) * 64 / 1232)

TEST("Line value cost per talk")
{
    struct Benchmark one;
    u32 species, worst = 0, worstSpecies = SPECIES_NONE, offer;

    // The slowest species to value, over the whole dex.
    for (species = 1; species < NUM_SPECIES; species++)
    {
        if (!IsSpeciesEnabled(species))
            continue;
        BENCHMARK(&one) { GetSpeciesLineValue(species); }
        if ((u32)one.ticks > worst)
        {
            worst = one.ticks;
            worstSpecies = species;
        }
    }
    // A value check values the picked species and the offer.
    BENCHMARK(&one) { GetSpeciesLineValue(SPECIES_OMANYTE); }
    offer = one.ticks;
    Test_MgbaPrintf("line value cost: Omanyte %d, slowest species %d (%S) %d, a value check at most %d scanlines",
                    TICKS_TO_SCANLINES(offer), worstSpecies, GetSpeciesName(worstSpecies), TICKS_TO_SCANLINES(worst),
                    TICKS_TO_SCANLINES(worst + offer));
    EXPECT_LT(TICKS_TO_SCANLINES(worst + offer), 114);  // half a frame, once per trade
}

// --- The offer --------------------------------------------------------------------------------------------------

TEST("Brock offers his slot 5 filler: OMANYTE at world progress 0, OMASTAR once its member level allows")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    u32 worldProgress;

    ResetTrade();
    EXPECT_EQ(NotableTrade_OfferSlot(NOTABLE_TRAINER_BROCK), BROCK_OFFER_SLOT);
    EXPECT_EQ(NotableTrade_OfferSpecies(NOTABLE_TRAINER_BROCK), SPECIES_OMANYTE);
    for (worldProgress = 0; worldProgress <= 200; worldProgress += 20)
    {
        u8 level = GetNotableTrainerSlotLevel(brock, BROCK_OFFER_SLOT, worldProgress);
        SetWorldProgress(worldProgress);
        EXPECT_EQ(NotableTrade_OfferSpecies(NOTABLE_TRAINER_BROCK), level >= 40 ? SPECIES_OMASTAR : SPECIES_OMANYTE);
    }
    EXPECT_EQ(NotableTrade_OfferSpecies(NOTABLE_TRAINER_BROCK), SPECIES_OMASTAR);
    EndTrade();
}

TEST("Every trainer but Tate & Liza offers a filler slot, never an ace")
{
    u32 characterId;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
        u8 slot = NotableTrade_OfferSlot(characterId);

        if (trainer->isDoubleBattle)
        {
            EXPECT_EQ(slot, 0);
            continue;
        }
        EXPECT_GT(slot, 0);
        EXPECT(!(trainer->aceMask & (1 << slot)));
        EXPECT_NE(trainer->roster[slot].species, SPECIES_NONE);
        EXPECT_NE(NotableTrade_OfferSpecies(characterId), SPECIES_NONE);
    }
    EXPECT_EQ(NotableTrade_OfferSlot(NOTABLE_TRAINER_TATE_LIZA), 0);
}

TEST("Nuzlocke and One-Type runs get no trade, and neither does an unknown trainer")
{
    ResetTrade();
    GiveMon(0, SPECIES_GEODUDE, 20);
    GiveMon(1, SPECIES_PIKACHU, 20);
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_NONE);
    SetNuzlocke(TRUE, FALSE);
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_NONE);
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_NO_OFFER);
    SetNuzlocke(TRUE, TRUE);
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_NONE);
    SetNuzlocke(FALSE, FALSE);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = 1;
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_NONE);
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_NO_OFFER);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = ONE_TYPE_OFF;
    gSpecialVar_0x8006 = NOTABLE_TRAINER_TATE_LIZA;
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_NONE);
    gSpecialVar_0x8006 = 0;
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_NONE);
    gSpecialVar_0x8006 = NOTABLE_TRAINER_COUNT + 1;
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_NO_OFFER);
    EndTrade();
}

TEST("The offer names the filler: STR_VAR_2 is {FILLER}, as in the talk flow")
{
    ResetTrade();
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    EXPECT_EQ(StringCompare(gStringVar2, GetSpeciesName(SPECIES_OMANYTE)), 0);
    EndTrade();
}

// --- The pick ---------------------------------------------------------------------------------------------------

TEST("The pick takes a party POKéMON of the trainer's type, never an Egg, the last able one, or a boxed one")
{
    u32 hp = 0;

    ResetTrade();
    GiveMon(0, SPECIES_GEODUDE, 20);    // Rock/Ground
    GiveMon(1, SPECIES_PIDGEY, 20);     // Flying: Aerodactyl's
    GiveMon(2, SPECIES_PIKACHU, 20);    // none of Brock's ace types (Steel, Ground, Rock, Flying)
    GiveMon(3, SPECIES_ONIX, 20);
    SetMonData(&gPlayerParty[3], MON_DATA_IS_EGG, &(bool32){TRUE});
    EXPECT(NotableTrade_CanPick(&gPlayerParty[0].box, NOTABLE_TRAINER_BROCK));
    EXPECT(NotableTrade_CanPick(&gPlayerParty[1].box, NOTABLE_TRAINER_BROCK));
    EXPECT(!NotableTrade_CanPick(&gPlayerParty[2].box, NOTABLE_TRAINER_BROCK));
    EXPECT(!NotableTrade_CanPick(&gPlayerParty[3].box, NOTABLE_TRAINER_BROCK));
    EXPECT(!NotableTrade_CanPick(&gPlayerParty[4].box, NOTABLE_TRAINER_BROCK));   // empty
    // A boxed POKéMON never counts.
    CreateBoxMon(&gPokemonStoragePtr->boxes[0][0], SPECIES_GEODUDE, 20, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(!NotableTrade_CanPick(&gPokemonStoragePtr->boxes[0][0], NOTABLE_TRAINER_BROCK));
    ZeroBoxMonData(&gPokemonStoragePtr->boxes[0][0]);
    // The last able POKéMON can't go; a fainted one can.
    ZeroPlayerPartyMons();
    GiveMon(0, SPECIES_GEODUDE, 20);
    GiveMon(1, SPECIES_PIKACHU, 20);
    SetMonData(&gPlayerParty[1], MON_DATA_HP, &hp);
    EXPECT(!NotableTrade_CanPick(&gPlayerParty[0].box, NOTABLE_TRAINER_BROCK));
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_NOT_READY);
    ZeroPlayerPartyMons();
    GiveMon(0, SPECIES_GEODUDE, 20);
    GiveMon(1, SPECIES_PIKACHU, 20);
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);
    EXPECT(NotableTrade_CanPick(&gPlayerParty[0].box, NOTABLE_TRAINER_BROCK));
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_NONE);
    EndTrade();
}

TEST("With nothing to pick, the trade is NOT_READY before the screen opens")
{
    ResetTrade();
    GiveMon(0, SPECIES_PIKACHU, 20);
    GiveMon(1, SPECIES_BULBASAUR, 20);
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_NOT_READY);
    EndTrade();
}

TEST("The Wanted pick takes any form of the wanted species, by the same party rules")
{
    ResetTrade();
    GiveMon(0, SPECIES_GEODUDE_ALOLA, 20);
    GiveMon(1, SPECIES_GEODUDE, 20);
    GiveMon(2, SPECIES_PIKACHU, 20);
    EXPECT(!NotableTrade_CanPickWanted(&gPlayerParty[0].box, SPECIES_GEODUDE));   // a regional form has its own number
    EXPECT(NotableTrade_CanPickWanted(&gPlayerParty[1].box, SPECIES_GEODUDE));
    EXPECT(!NotableTrade_CanPickWanted(&gPlayerParty[2].box, SPECIES_GEODUDE));
    EXPECT(!NotableTrade_CanPickWanted(&gPlayerParty[1].box, SPECIES_NONE));
    EndTrade();
}

// --- The value check and the held item ---------------------------------------------------------------------------

TEST("The value check accepts a line at least as strong as the offer's, and refuses a weaker one")
{
    ResetTrade();
    GiveMon(0, SPECIES_GEODUDE, 20);    // Golem's 495 against Omastar's 495
    GiveMon(1, SPECIES_PIDGEY, 20);     // Pidgeot's 479
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(NotableTrade_CheckValue(), NOTABLE_TRADE_PICK_ACCEPTED);
    gSpecialVar_0x8004 = 1;
    EXPECT_EQ(NotableTrade_CheckValue(), NOTABLE_TRADE_PICK_UNFAIR);
    // Nothing picked, or a boxed pick, is never accepted.
    gSpecialVar_0x8004 = PARTY_NOTHING_CHOSEN;
    EXPECT_EQ(NotableTrade_CheckValue(), NOTABLE_TRADE_PICK_UNFAIR);
    gSpecialVar_0x8004 = PC_MON_CHOSEN;
    EXPECT_EQ(NotableTrade_CheckValue(), NOTABLE_TRADE_PICK_UNFAIR);
    EndTrade();
}

TEST("An item-held form is picked and valued as it will be once its item is taken")
{
    u16 item = ITEM_STONE_PLATE;

    ResetTrade();
    GiveMon(0, SPECIES_ARCEUS_ROCK, 50);
    GiveMon(1, SPECIES_PIKACHU, 20);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &item);
    // A Rock Arceus is Rock only while it holds the Stone Plate; Brock would receive a Normal one.
    EXPECT(!NotableTrade_CanPick(&gPlayerParty[0].box, NOTABLE_TRAINER_BROCK));
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(NotableTrade_CheckValue(), NOTABLE_TRADE_PICK_UNFAIR);
    // Taking the plate turns it back, as the party menu does.
    EXPECT_EQ(NotableTrade_TakeHeldItem(), NOTABLE_TRADE_ITEM_TAKEN);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_ARCEUS_NORMAL);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_STONE_PLATE), 1);
    EndTrade();

    // Origin Giratina is Ghost/Dragon either way, so Agatha takes it, and receives the Altered Forme.
    ResetTrade();
    gSpecialVar_0x8006 = NOTABLE_TRAINER_AGATHA;
    GiveMon(0, SPECIES_GIRATINA_ORIGIN, 50);
    GiveMon(1, SPECIES_PIKACHU, 20);
    item = ITEM_GRISEOUS_CORE;
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &item);
    EXPECT(NotableTrade_CanPick(&gPlayerParty[0].box, NOTABLE_TRAINER_AGATHA));
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(NotableTrade_CheckValue(), NOTABLE_TRADE_PICK_ACCEPTED);
    EXPECT_EQ(NotableTrade_TakeHeldItem(), NOTABLE_TRADE_ITEM_TAKEN);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_GIRATINA_ALTERED);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_GRISEOUS_CORE), 1);
    EndTrade();
}

TEST("A fused POKéMON is refused after the pick, and no trainer's filler is one")
{
    u32 characterId;

    EXPECT(NotableTrade_IsFusedSpecies(SPECIES_KYUREM_BLACK));
    EXPECT(NotableTrade_IsFusedSpecies(SPECIES_KYUREM_WHITE));
    EXPECT(NotableTrade_IsFusedSpecies(SPECIES_NECROZMA_DUSK_MANE));
    EXPECT(NotableTrade_IsFusedSpecies(SPECIES_NECROZMA_DAWN_WINGS));
    EXPECT(NotableTrade_IsFusedSpecies(SPECIES_CALYREX_ICE));
    EXPECT(NotableTrade_IsFusedSpecies(SPECIES_CALYREX_SHADOW));
    EXPECT(!NotableTrade_IsFusedSpecies(SPECIES_KYUREM));
    EXPECT(!NotableTrade_IsFusedSpecies(SPECIES_ZEKROM));
    EXPECT(!NotableTrade_IsFusedSpecies(SPECIES_NECROZMA));
    EXPECT(!NotableTrade_IsFusedSpecies(SPECIES_CALYREX));
    EXPECT(!NotableTrade_IsFusedSpecies(SPECIES_GEODUDE));

    // Lance's aces are Dragon: a Kyurem-Black is his type and outvalues his filler, but its Zekrom waits in storage.
    ResetTrade();
    gSpecialVar_0x8006 = NOTABLE_TRAINER_LANCE;
    GiveMon(0, SPECIES_KYUREM_BLACK, 60);
    GiveMon(1, SPECIES_PIKACHU, 20);
    EXPECT(NotableTrade_CanPick(&gPlayerParty[0].box, NOTABLE_TRAINER_LANCE));
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(NotableTrade_CheckValue(), NOTABLE_TRADE_PICK_FUSED);
    EndTrade();

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
        if (trainer != NULL)
            EXPECT(!NotableTrade_IsFusedSpecies(trainer->roster[NotableTrade_OfferSlot(characterId)].species));
    }
}

TEST("The picked POKéMON's held item goes to the Bag, and with no room nothing changes")
{
    struct BagPocket *pocket = &gBagPockets[GetItemPocket(ITEM_QUICK_CLAW)];
    u16 item = ITEM_QUICK_CLAW;
    u32 i;

    ResetTrade();
    GiveMon(0, SPECIES_GEODUDE, 20);
    GiveMon(1, SPECIES_PIKACHU, 20);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &item);
    gSpecialVar_0x8004 = 0;
    for (i = 0; i < pocket->capacity; i++)
        BagPocket_SetSlotItemIdAndCount(pocket, i, ITEM_POTION, 1);
    EXPECT_EQ(NotableTrade_TakeHeldItem(), NOTABLE_TRADE_ITEM_BAG_FULL);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_QUICK_CLAW);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_QUICK_CLAW), 0);
    ClearBag();
    EXPECT_EQ(NotableTrade_TakeHeldItem(), NOTABLE_TRADE_ITEM_TAKEN);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_QUICK_CLAW), 1);
    // No held item: nothing to do.
    EXPECT_EQ(NotableTrade_TakeHeldItem(), NOTABLE_TRADE_ITEM_TAKEN);
    EndTrade();
}

TEST("The picked POKéMON's Mail goes to the PC mailbox, message and all, and with no room nothing changes")
{
    u32 i, mailId;

    ResetTrade();
    GiveMon(0, SPECIES_GEODUDE, 20);
    GiveMon(1, SPECIES_PIKACHU, 20);
    mailId = GiveMailToMonByItemId(&gPlayerParty[0], ITEM_ORANGE_MAIL);
    EXPECT_NE(mailId, MAIL_NONE);
    gSaveBlock1Ptr->mail[mailId].words[0] = 0x1234;
    gSpecialVar_0x8004 = 0;
    // A full mailbox refuses it, and the POKéMON keeps its Mail.
    for (i = PARTY_SIZE; i < MAIL_COUNT; i++)
        gSaveBlock1Ptr->mail[i].itemId = ITEM_WAVE_MAIL;
    EXPECT_EQ(NotableTrade_TakeHeldItem(), NOTABLE_TRADE_ITEM_MAILBOX_FULL);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_ORANGE_MAIL);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_MAIL), mailId);
    // With room, the letter goes to the mailbox, not the Bag.
    gSaveBlock1Ptr->mail[MAIL_COUNT - 1].itemId = ITEM_NONE;
    EXPECT_EQ(NotableTrade_TakeHeldItem(), NOTABLE_TRADE_ITEM_TAKEN);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_MAIL), MAIL_NONE);
    EXPECT_EQ(gSaveBlock1Ptr->mail[MAIL_COUNT - 1].itemId, ITEM_ORANGE_MAIL);
    EXPECT_EQ(gSaveBlock1Ptr->mail[MAIL_COUNT - 1].words[0], 0x1234);
    EXPECT_EQ(gSaveBlock1Ptr->mail[mailId].itemId, ITEM_NONE);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_ORANGE_MAIL), 0);
    ClearAllMail();
    EndTrade();
}

// --- The received filler ----------------------------------------------------------------------------------------

TEST("The received filler is the same individual every time: never shiny, the trainer's OT, the slot's ability")
{
    const struct NotableTrainer *surge = GetNotableTrainerById(NOTABLE_TRAINER_LT_SURGE);
    u8 surgeSlot = NotableTrade_OfferSlot(NOTABLE_TRAINER_LT_SURGE);
    u8 name[PLAYER_NAME_LENGTH + 1];
    struct Pokemon first;
    u32 ivs, i;

    ResetTrade();
    NotableTrade_BuildFiller(NOTABLE_TRAINER_LT_SURGE, 30, &first);
    NotableTrade_BuildFiller(NOTABLE_TRAINER_LT_SURGE, 30, &gEnemyParty[0]);
    EXPECT_EQ(GetMonData(&first, MON_DATA_PERSONALITY), GetMonData(&gEnemyParty[0], MON_DATA_PERSONALITY));
    EXPECT_EQ(GetMonData(&first, MON_DATA_PERSONALITY), NotableTrade_FillerPersonality(NOTABLE_TRAINER_LT_SURGE, surgeSlot));
    EXPECT_EQ(GetMonData(&first, MON_DATA_IVS), GetMonData(&gEnemyParty[0], MON_DATA_IVS));
    EXPECT(!GetMonData(&first, MON_DATA_IS_SHINY));
    EXPECT_EQ(GetMonData(&first, MON_DATA_OT_ID), NotableSwap_AceOtId(NOTABLE_TRAINER_LT_SURGE));
    GetMonData(&first, MON_DATA_OT_NAME, name);
    EXPECT_EQ(StringCompare(name, GetTrainerNameFromId(GetNotableTrainerEncounterForCharacter(NOTABLE_TRAINER_LT_SURGE))), 0);
    // A name longer than an OT name is cut to its seven characters.
    NotableTrade_BuildFiller(NOTABLE_TRAINER_GIOVANNI, 30, &gEnemyParty[0]);
    GetMonData(&gEnemyParty[0], MON_DATA_OT_NAME, name);
    EXPECT_EQ(StringCompare(name, COMPOUND_STRING("GIOVANN")), 0);
    EXPECT_EQ(GetMonData(&first, MON_DATA_LEVEL), 30);
    EXPECT_EQ(GetMonData(&first, MON_DATA_SPECIES),
              StepDownSpeciesToLevel(NotableTrade_OfferSpecies(NOTABLE_TRAINER_LT_SURGE), 30));
    EXPECT_EQ(GetMonData(&first, MON_DATA_ABILITY_NUM),
              GetNotableTrainerSlotAbilityNum(&surge->roster[surgeSlot], GetMonData(&first, MON_DATA_SPECIES)));
    EXPECT_EQ(GetMonData(&first, MON_DATA_HIDDEN_NATURE), surge->roster[surgeSlot].nature);
    EXPECT_EQ(GetMonData(&first, MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT_EQ(GetMonData(&first, MON_DATA_POKEBALL), BALL_POKE);
    EXPECT_EQ(GetMonData(&first, MON_DATA_MET_LOCATION), METLOC_IN_GAME_TRADE);
    for (i = 0; i < NUM_STATS; i++)
        EXPECT_EQ(GetMonData(&first, MON_DATA_HP_EV + i), 0);
    ivs = GetMonData(&first, MON_DATA_IVS);
    EXPECT_EQ(ivs, NotableTrade_FillerIVs(NOTABLE_TRAINER_LT_SURGE, surgeSlot));
    // The Max party IVs challenge applies over them, as for a gift.
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_MaxPartyIVs = 1;
    NotableTrade_BuildFiller(NOTABLE_TRAINER_LT_SURGE, 30, &first);
    for (i = 0; i < NUM_STATS; i++)
        EXPECT_EQ(GetMonData(&first, MON_DATA_HP_IV + i), MAX_PER_STAT_IVS);
    EndTrade();
}

TEST("Every trainer's received filler has IVs of 10 to 31, never all 31, and is never shiny")
{
    u32 characterId, i;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        u8 slot = NotableTrade_OfferSlot(characterId);
        u32 ivs = NotableTrade_FillerIVs(characterId, slot);
        bool32 allMax = TRUE;

        if (slot == 0)
            continue;
        for (i = 0; i < NUM_STATS; i++)
        {
            u32 iv = (ivs >> (5 * i)) & 0x1F;
            EXPECT_GE(iv, 10);
            EXPECT_LE(iv, MAX_PER_STAT_IVS);
            if (iv != MAX_PER_STAT_IVS)
                allMax = FALSE;
        }
        EXPECT(!allMax);
        EXPECT(!IsShiny(NotableSwap_AceOtId(characterId), NotableTrade_FillerPersonality(characterId, slot)));
    }
}

TEST("A received filler below its stage's evolution level steps down, and never goes above the offered stage")
{
    ResetTrade();
    SetWorldProgress(200);
    EXPECT_EQ(NotableTrade_OfferSpecies(NOTABLE_TRAINER_BROCK), SPECIES_OMASTAR);
    NotableTrade_BuildFiller(NOTABLE_TRAINER_BROCK, 10, &gEnemyParty[0]);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), SPECIES_OMANYTE);
    NotableTrade_BuildFiller(NOTABLE_TRAINER_BROCK, 60, &gEnemyParty[0]);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), SPECIES_OMASTAR);
    SetWorldProgress(0);
    NotableTrade_BuildFiller(NOTABLE_TRAINER_BROCK, 60, &gEnemyParty[0]);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES), SPECIES_OMANYTE);
    EndTrade();
}

// --- The forward rule -------------------------------------------------------------------------------------------

TEST("A traded POKéMON evolves forward by level, takes the branch its gender meets, and never steps down")
{
    u32 male = 0, female = 0;

    // Combee and Salandit: one in eight is female, so personalities of each gender exist.
    while (GetGenderFromSpeciesAndPersonality(SPECIES_COMBEE, male) != MON_MALE)
        male++;
    while (GetGenderFromSpeciesAndPersonality(SPECIES_COMBEE, female) != MON_FEMALE)
        female++;
    EXPECT_EQ(EvolveSpeciesForwardToLevel(SPECIES_GEODUDE, 24, 0), SPECIES_GEODUDE);
    EXPECT_EQ(EvolveSpeciesForwardToLevel(SPECIES_GEODUDE, 25, 0), SPECIES_GRAVELER);
    EXPECT_EQ(EvolveSpeciesForwardToLevel(SPECIES_GOLEM, 5, 0), SPECIES_GOLEM);
    EXPECT_EQ(EvolveSpeciesForwardToLevel(SPECIES_COMBEE, 21, female), SPECIES_VESPIQUEN);
    EXPECT_EQ(EvolveSpeciesForwardToLevel(SPECIES_COMBEE, 100, male), SPECIES_COMBEE);
    male = female = 0;
    while (GetGenderFromSpeciesAndPersonality(SPECIES_SALANDIT, male) != MON_MALE)
        male++;
    while (GetGenderFromSpeciesAndPersonality(SPECIES_SALANDIT, female) != MON_FEMALE)
        female++;
    EXPECT_EQ(EvolveSpeciesForwardToLevel(SPECIES_SALANDIT, 33, female), SPECIES_SALAZZLE);
    EXPECT_EQ(EvolveSpeciesForwardToLevel(SPECIES_SALANDIT, 100, male), SPECIES_SALANDIT);
    EXPECT_EQ(EvolveSpeciesForwardToLevel(SPECIES_CHARMANDER, 36, 0), SPECIES_CHARIZARD);
}

// --- A trade and its trade-back ---------------------------------------------------------------------------------

TEST("A trade records the player's POKéMON, and the trade-back returns it with everything the record holds")
{
    struct NotableTradedSlot *record;
    struct Pokemon given;
    u8 name[POKEMON_NAME_BUFFER_SIZE];
    u32 data;

    ResetTrade();
    GiveMon(0, SPECIES_GEODUDE, 20);
    GiveMon(1, SPECIES_PIKACHU, 20);
    SetMonData(&gPlayerParty[0], MON_DATA_NICKNAME, COMPOUND_STRING("ROCKY"));
    data = 5;
    SetMonData(&gPlayerParty[0], MON_DATA_HIDDEN_NATURE, &data);
    data = BALL_ULTRA;
    SetMonData(&gPlayerParty[0], MON_DATA_POKEBALL, &data);
    data = 1;
    SetMonData(&gPlayerParty[0], MON_DATA_ABILITY_NUM, &data);
    given = gPlayerParty[0];
    gSpecialVar_0x8004 = 0;

    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    RunTrade();
    // The player has Brock's filler; Brock's record holds the Geodude.
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_OMANYTE);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_LEVEL), 20);
    record = NotableTrade_FindRecord(NOTABLE_TRAINER_BROCK);
    EXPECT(record != NULL);
    EXPECT_EQ(NotableTrade_CountRecords(), 1);
    EXPECT_EQ((u32)record->slot, BROCK_OFFER_SLOT + 1);
    EXPECT_EQ(record->species, SPECIES_GEODUDE);
    EXPECT_EQ((u32)record->tradeLevel, 20);
    EXPECT_EQ(record->personality, GetMonData(&given, MON_DATA_PERSONALITY));
    EXPECT(NotableTrade_AreRecordsValid());

    // The filler grows to Lv 30; the trade-back is offered for it, and only it can be picked.
    SetLevel(&gPlayerParty[0], 30);
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_TRADE_BACK);
    EXPECT_EQ(StringCompare(gStringVar2, COMPOUND_STRING("ROCKY")), 0);
    EXPECT(NotableTrade_CanPick(&gPlayerParty[0].box, NOTABLE_TRAINER_BROCK));
    EXPECT(!NotableTrade_CanPick(&gPlayerParty[1].box, NOTABLE_TRAINER_BROCK));
    RunTrade();
    EXPECT(NotableTrade_FindRecord(NOTABLE_TRAINER_BROCK) == NULL);
    EXPECT_EQ(NotableTrade_CountRecords(), 0);
    // Back at the filler's level, at the stage the forward rule reaches, as the same individual.
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_GRAVELER);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_LEVEL), 30);
    EXPECT_EQ(GetMonData(&gEnemyParty[0], MON_DATA_PERSONALITY), NotableTrade_FillerPersonality(NOTABLE_TRAINER_BROCK, BROCK_OFFER_SLOT));
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_PERSONALITY), GetMonData(&given, MON_DATA_PERSONALITY));
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_OT_ID), GetMonData(&given, MON_DATA_OT_ID));
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_IVS), GetMonData(&given, MON_DATA_IVS));
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HIDDEN_NATURE), 5);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_ABILITY_NUM), 1);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_POKEBALL), BALL_ULTRA);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_IS_SHINY), GetMonData(&given, MON_DATA_IS_SHINY));
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_OT_GENDER), GetMonData(&given, MON_DATA_OT_GENDER));
    GetMonData(&gPlayerParty[0], MON_DATA_NICKNAME, name);
    EXPECT_EQ(StringCompare(name, COMPOUND_STRING("ROCKY")), 0);
    GetMonData(&gPlayerParty[0], MON_DATA_OT_NAME, name);
    EXPECT_EQ(StringCompare(name, COMPOUND_STRING("RED")), 0);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_NONE);
    // The trainer offers a trade again.
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    EndTrade();
}

TEST("A POKéMON never nicknamed comes back under its new species' name, and a traded Golem never steps down")
{
    u8 name[POKEMON_NAME_BUFFER_SIZE];

    ResetTrade();
    GiveMon(0, SPECIES_GEODUDE, 20);
    GiveMon(1, SPECIES_PIKACHU, 20);
    gSpecialVar_0x8004 = 0;
    RunTrade();
    SetLevel(&gPlayerParty[0], 26);
    RunTrade();
    GetMonData(&gPlayerParty[0], MON_DATA_NICKNAME, name);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_GRAVELER);
    EXPECT_EQ(StringCompare(name, GetSpeciesName(SPECIES_GRAVELER)), 0);

    ZeroPlayerPartyMons();
    GiveMon(0, SPECIES_GOLEM, 20);
    GiveMon(1, SPECIES_PIKACHU, 20);
    RunTrade();
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_LEVEL), 20);
    RunTrade();
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_GOLEM);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_LEVEL), 20);
    EndTrade();
}

TEST("A player who no longer has the received filler gets NOT_READY, and the trainer keeps the POKéMON")
{
    ResetTrade();
    GiveMon(0, SPECIES_GEODUDE, 20);
    GiveMon(1, SPECIES_PIKACHU, 20);
    gSpecialVar_0x8004 = 0;
    RunTrade();
    // Release the filler: put another Geodude in its place.
    GiveMon(0, SPECIES_GEODUDE, 20);
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_TRADE_BACK);
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_NOT_READY);
    EXPECT(NotableTrade_FindRecord(NOTABLE_TRAINER_BROCK) != NULL);
    EndTrade();
}

// --- The record pool --------------------------------------------------------------------------------------------

TEST("With every record in use, a new trade is refused before the pick, and a trade-back still runs")
{
    u32 characterId, index = 0;

    ResetTrade();
    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT && index < NOTABLE_TRADE_RECORD_COUNT; characterId++)
    {
        if (characterId == NOTABLE_TRAINER_BROCK || NotableTrade_OfferSlot(characterId) == 0)
            continue;
        PutRecord(index++, characterId);
    }
    EXPECT_EQ(index, NOTABLE_TRADE_RECORD_COUNT);
    EXPECT(NotableTrade_AreRecordsValid());
    GiveMon(0, SPECIES_GEODUDE, 20);
    GiveMon(1, SPECIES_PIKACHU, 20);
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_TRADE);
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_POOL_FULL);
    // The trainer of the first record is offered the trade-back, which a full pool doesn't stop.
    gSpecialVar_0x8006 = gPokemonStoragePtr->notableTradedSlots[0].characterId;
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_TRADE_BACK);
    EXPECT_NE(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_POOL_FULL);
    EndTrade();
}

TEST("Load validation frees records the registry, the species or the slot no longer allow")
{
    struct NotableTradedSlot *kept, *gone;

    ResetTrade();
    kept = PutRecord(0, NOTABLE_TRAINER_BROCK);
    gone = PutRecord(1, NOTABLE_TRAINER_LT_SURGE);
    gone->species = SPECIES_VENUSAUR_MEGA;      // now a battle-only form
    gone = PutRecord(2, NOTABLE_TRAINER_ERIKA);
    gone->species = SPECIES_EGG;
    gone = PutRecord(3, NOTABLE_TRAINER_MISTY);
    gone->slot = 6;                             // Misty's slot 6 is an ace, no longer a filler
    gone = PutRecord(4, NOTABLE_TRAINER_TATE_LIZA);     // never a trade partner
    gone->slot = 5;
    gone = PutRecord(5, NOTABLE_TRAINER_COUNT + 1);     // gone from the registry
    gone->slot = 5;
    EXPECT(NotableHaunts_OnLoad());
    EXPECT_EQ(NotableTrade_CountRecords(), 1);
    EXPECT(NotableTrade_FindRecord(NOTABLE_TRAINER_BROCK) == kept);
    EXPECT_EQ(kept->species, SPECIES_GEODUDE);
    EndTrade();
}

TEST("Load validation rejects a malformed record")
{
    u32 rule;

    for (rule = 0; rule < 13; rule++)
    {
        struct NotableTradedSlot *record;

        ResetTrade();
        record = PutRecord(0, NOTABLE_TRAINER_BROCK);
        EXPECT(NotableTrade_AreRecordsValid());
        switch (rule)
        {
        case 0: PutRecord(1, NOTABLE_TRAINER_BROCK); break;     // a second record for the character
        case 1: record->slot = 7; break;
        case 2: record->tradeLevel = 0; break;
        case 3: record->tradeLevel = MAX_LEVEL + 1; break;
        case 4: record->nature = NUM_NATURES; break;
        case 5: record->abilityNum = NUM_ABILITY_SLOTS; break;
        case 6: record->ball = POKEBALL_COUNT; break;
        case 7: record->nickname[0] = EOS; break;               // empty
        case 8: record->nickname[POKEMON_NAME_LENGTH - 1] = CHAR_A; break;  // a character after the EOS
        case 9: record->otName[PLAYER_NAME_LENGTH - 1] = CHAR_A; break;
        case 10: record->reserved[1] = 1; break;
        case 11: gPokemonStoragePtr->notableTradedSlots[5].otId = 1; break;    // a free record not all zero
        case 12: record->slot = 1; break;                       // the signature slot, always an ace
        }
        EXPECT(!NotableTrade_AreRecordsValid());
        NotableHaunts_Reset();
        EXPECT(!NotableHaunts_OnLoad());
    }
    EndTrade();
}

TEST("An old save's zeroed pool reads every record free, and New Game frees them all")
{
    ResetTrade();
    memset(gPokemonStoragePtr->notableTradedSlots, 0, sizeof(gPokemonStoragePtr->notableTradedSlots));
    EXPECT_EQ(NotableTrade_CountRecords(), 0);
    EXPECT(NotableTrade_AreRecordsValid());
    EXPECT(NotableTrade_FindRecord(NOTABLE_TRAINER_BROCK) == NULL);
    PutRecord(3, NOTABLE_TRAINER_BROCK);
    WayfarerInitPersistentState();
    EXPECT_EQ(NotableTrade_CountRecords(), 0);
    EXPECT(NotableTrade_AreRecordsValid());
    EndTrade();
}

TEST("The trade scene names the trainer, cut to the field it fills")
{
    u8 name[TRAINER_NAME_LENGTH + 1];

    gSpecialVar_0x8005 = NOTABLE_TRADE_SCENE + NOTABLE_TRAINER_GIOVANNI;
    NotableTrade_BufferScenePartner(name, PLAYER_NAME_LENGTH);
    EXPECT_EQ(StringCompare(name, COMPOUND_STRING("GIOVANN")), 0);
    NotableTrade_BufferScenePartner(name, TRAINER_NAME_LENGTH);
    EXPECT_EQ(StringCompare(name, COMPOUND_STRING("GIOVANNI")), 0);
    gSpecialVar_0x8005 = 0;
}

#endif // IS_WAYFARER
