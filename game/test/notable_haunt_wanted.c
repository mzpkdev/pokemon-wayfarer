#include "global.h"
#include "event_data.h"
#include "field_message_box.h"
#include "item.h"
#include "mail.h"
#include "notable_friendship.h"
#include "notable_haunt_talk.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "notable_trade.h"
#include "notable_trainers.h"
#include "notable_wanted.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "script.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "wayfarer_daily_slots.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/notable_haunt_talk.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/party_menu.h"
#include "constants/pokeball.h"
#include "constants/species.h"

#if IS_WAYFARER

// Wanted at a haunt (notable haunts spec "Wanted"): the talk step, the proposal, the no-offer line, and the script
// after YES up to the trade scene, which the journeys play. No catalog haunt is a Wanted haunt yet, so the test hook
// stands Wanted in: at Diglett's Cave Giovanni wants ZUBAT and offers his slot 3 NIDORAN♀ at 1 badge, and on Route 1
// Drake has nothing fair for PIDGEY at 5 badges (the spec's Wanted examples).

#define MESSAGE_LINE_PIXELS 208
#define BADGES(n) ((n) * 10)

extern const u8 NotableHaunt_EventScript_Wanted[];
extern const u8 NotableHaunt_EventScript_WantedPicked[];
extern const u8 NotableHaunt_EventScript_WantedNoOffer[];

static void Place(u32 i, u8 haunt, u8 characterId)
{
    struct NotableHauntSlot *slot = &gSaveBlock3Ptr->notableHaunts.slots[i];

    memset(slot, 0, sizeof(*slot));
    slot->haunt = haunt;
    slot->characterId = characterId;
}

static void GiveMon(u32 slot, u16 species, u8 level)
{
    CreateMon(&gPlayerParty[slot], species, level, 0x1234 + slot, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gPlayerParty[slot]);
    CalculatePlayerPartyCount();
}

// The trainer placed at the haunt, which the hook makes a Wanted haunt, at the talk: its vars as the talk script holds
// them before YES (VAR_0x8004 the character, VAR_0x8005 the haunt) and kept as KeepTalk keeps them.
static void ArrangeWanted(u8 haunt, u8 characterId, u32 worldProgress)
{
    NotableHaunts_Reset();
    NotableFriendship_Reset();
    NotableTrade_ResetRecords();
    ClearBag();
    ClearAllMail();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    gDailySlotsDebugWorldProgress = worldProgress;
    gDailySlotsDebugFlags |= DAILY_DEBUG_WORLD_PROGRESS;
    Place(0, haunt, characterId);
    gNotableHauntsDebugHaunt = haunt;
    gNotableHauntsDebugQuest = HAUNT_QUEST_WANTED;
    VarSet(VAR_HAUNT_CHARACTER, characterId);
    VarSet(VAR_HAUNT_NUMBER, haunt);
    gSpecialVar_0x8004 = characterId;
    gSpecialVar_0x8005 = haunt;
    gSpecialVar_0x8009 = SPECIES_NONE;
}

static void EndWanted(void)
{
    gNotableHauntsDebugQuest = 0;
    gNotableHauntsDebugHaunt = 0;
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
    NotableTrade_ResetRecords();
    ClearBag();
    ClearAllMail();
}

// Giovanni at Diglett's Cave, his talk step taken (VAR_0x8009 ZUBAT), with a ZUBAT in slot 0 and a RATTATA in slot 1.
static void ArrangeGiovanni(void)
{
    ArrangeWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    GiveMon(0, SPECIES_ZUBAT, 15);
    GiveMon(1, SPECIES_RATTATA, 15);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI), HAUNT_TALK_PROPOSAL);
    EXPECT_EQ(gSpecialVar_0x8009, SPECIES_ZUBAT);
}

// Nothing was traded: the party as arranged, no record, and the quest still open.
static void ExpectNothingTraded(u16 first)
{
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), first);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_RATTATA);
    EXPECT(NotableTrade_FindRecord(NOTABLE_TRAINER_GIOVANNI) == NULL);
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_DIGLETTS_CAVE));
    EXPECT(!NotableHaunts_IsOwed(NOTABLE_HAUNT_DIGLETTS_CAVE));
}

// A traded-slot record for the character: the player's POKéMON, named to fill the nickname.
static void PutTradeRecord(u8 characterId, u8 slot)
{
    struct NotableTradedSlot *record = &gPokemonStoragePtr->notableTradedSlots[0];
    u32 i;

    memset(record, 0, sizeof(*record));
    record->personality = 0xCAFE;
    record->otId = 0x12345678;
    record->species = SPECIES_ZUBAT;
    for (i = 0; i < POKEMON_NAME_LENGTH; i++)
        record->nickname[i] = CHAR_W;
    record->otName[0] = CHAR_R;
    record->otName[1] = EOS;
    record->characterId = characterId;
    record->slot = slot + 1;
    record->tradeLevel = 15;
    record->ball = BALL_POKE;
}

static const struct WindowTemplate sNoWindows[] = { DUMMY_WIN_TEMPLATE };

// Runs a haunt script up to its first wait, a message box here, and leaves the script context shut down. With no
// main loop the box never prints, so the script stops at its first line. The heap is fresh for each test but the
// window table isn't: a window an earlier test left on the message box's background would keep the namebox's tilemap
// buffer from being freed, so the table starts empty.
static void RunToFirstWait(const u8 *script)
{
    InitWindows(sNoWindows);
    ScriptContext_SetupScript(script);
    ScriptContext_RunScript();
    ScriptContext_Init();
    UnlockPlayerFieldControls();
    HideFieldMessageBox();
    DeactivateAllTextPrinters();
}

// The text the line would buffer now, with the string variables as they stand.
static void ExpectLine(const u8 *line)
{
    u8 expected[160];

    StringExpandPlaceholders(expected, line);
    EXPECT_EQ(StringCompare(expected, gStringVar4), 0);
}

static void ExpectTradeLine(u32 line)
{
    u8 shown[160];

    StringCopy(shown, gStringVar4);
    gSpecialVar_0x8006 = line;
    NotableHaunt_BufferTradeLine();
    EXPECT_EQ(StringCompare(shown, gStringVar4), 0);
}

static void ExpectVoice(u8 characterId, u8 bit)
{
    u8 shown[160];

    StringCopy(shown, gStringVar4);
    NotableHaunt_BufferVoiceText(characterId, bit);
    EXPECT_EQ(StringCompare(shown, gStringVar4), 0);
}

// Every line of an expanded message fits the field message box, and every box holds at most two lines.
static bool32 FitsMessageBoxes(const u8 *text)
{
    u8 line[128];
    u32 length = 0, lines = 1;

    for (;; text++)
    {
        if (*text == CHAR_NEWLINE || *text == CHAR_PROMPT_SCROLL || *text == CHAR_PROMPT_CLEAR || *text == EOS)
        {
            line[length] = EOS;
            if (GetStringWidth(FONT_NORMAL, line, 0) > MESSAGE_LINE_PIXELS)
                return FALSE;
            if (*text == EOS)
                return TRUE;
            if (*text == CHAR_NEWLINE && ++lines > 2)
                return FALSE;
            if (*text == CHAR_PROMPT_CLEAR)
                lines = 1;
            length = 0;
            continue;
        }
        if (length >= ARRAY_COUNT(line) - 1)
            return FALSE;
        line[length++] = *text;
    }
}

// --- The talk step and the proposal ---

TEST("Wanted at a haunt: the talk step derives the wanted species once, and the proposal names it")
{
    const u8 *line;

    ArrangeWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI), HAUNT_TALK_PROPOSAL);
    EXPECT_EQ(gSpecialVar_0x8009, SPECIES_ZUBAT);
    line = NotableHaunt_PrepareProposal(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI);
    EXPECT(line != NULL);
    NotableHaunt_BufferProposalText(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI);
    ExpectLine(COMPOUND_STRING("I'm looking for ZUBAT.\nGot one to trade?"));
    EXPECT(FitsMessageBoxes(gStringVar4));
    // The proposal reads the talk step's species: with none, there is no line.
    gSpecialVar_0x8009 = SPECIES_NONE;
    EXPECT(NotableHaunt_PrepareProposal(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI) == NULL);
    // Claimed: QUIRK, and the talk step derives nothing.
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_DIGLETTS_CAVE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI), HAUNT_TALK_QUIRK);
    EXPECT_EQ(gSpecialVar_0x8009, SPECIES_NONE);
    EndWanted();
}

TEST("Wanted's proposal is the trade-back's while the trainer holds the player's POKéMON, as at a Trade haunt")
{
    ArrangeWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    PutTradeRecord(NOTABLE_TRAINER_GIOVANNI, NotableWanted_OfferSlot(NOTABLE_TRAINER_GIOVANNI, SPECIES_ZUBAT));
    gSpecialVar_0x8009 = SPECIES_PIKACHU;
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI), HAUNT_TALK_PROPOSAL);
    EXPECT_EQ(gSpecialVar_0x8009, SPECIES_NONE);
    EXPECT(NotableHaunt_PrepareProposal(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI) != NULL);
    EXPECT_EQ(gStringVar2[0], CHAR_W);
    NotableHaunt_BufferProposalText(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI);
    EXPECT(FitsMessageBoxes(gStringVar4));
    // A Trade haunt's proposal is the same trade-back.
    {
        u8 wanted[160];

        StringCopy(wanted, gStringVar4);
        gNotableHauntsDebugQuest = HAUNT_QUEST_TRADE;
        NotableHaunt_BufferProposalText(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI);
        EXPECT_EQ(StringCompare(wanted, gStringVar4), 0);
    }
    EndWanted();
}

TEST("Wanted is QUIRK with no trade for the trainer: a double-battle trainer, a Nuzlocke run, or no local species")
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;
    bool32 hadPokemon, hadEnded;

    ArrangeWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_TATE_LIZA, BADGES(8));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_TATE_LIZA), HAUNT_TALK_QUIRK);
    // An indoor haunt's maps have no wild tables.
    ArrangeWanted(NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_BROCK, BADGES(1));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_BROCK), HAUNT_TALK_QUIRK);
    // A Nuzlocke run has no trade. The run's flags are put back as they were.
    ArrangeWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    hadPokemon = FlagGet(FLAG_SYS_POKEMON_GET);
    hadEnded = FlagGet(FLAG_END_NUZLOCKE);
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_START_NUZLOCKE);
    FlagClear(FLAG_END_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = TRUE;
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI), HAUNT_TALK_QUIRK);
    FlagClear(FLAG_START_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = FALSE;
    if (!hadPokemon)
        FlagClear(FLAG_SYS_POKEMON_GET);
    if (hadEnded)
        FlagSet(FLAG_END_NUZLOCKE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI), HAUNT_TALK_PROPOSAL);
    EndWanted();
}

TEST("Wanted with nothing fair to offer: the no-offer line, then NOT_READY, in the proposal's place, the claim clear")
{
    ArrangeWanted(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_DRAKE, BADGES(5));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_DRAKE), HAUNT_TALK_NO_OFFER);
    EXPECT_EQ(gSpecialVar_0x8009, SPECIES_PIDGEY);
    gStringVar4[0] = EOS;
    RunToFirstWait(NotableHaunt_EventScript_WantedNoOffer);
    ExpectLine(COMPOUND_STRING("I'm looking for PIDGEY, but\nI've nothing fair to trade for one."));
    EXPECT(FitsMessageBoxes(gStringVar4));
    EXPECT(!NotableHaunts_IsClaimed(NOTABLE_HAUNT_ROUTE_1));
    // It lasts the placement.
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_DRAKE), HAUNT_TALK_NO_OFFER);
    EndWanted();
}

TEST("A Wanted whose reward waited plays Trade's done flow at the next talk, ahead of the claim, until it is given")
{
    ArrangeWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    EXPECT(NotableHaunt_SetOwed());
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI), HAUNT_TALK_OWED);
    EXPECT_EQ(StringCompare(NotableHaunt_DoneLine(NOTABLE_HAUNT_DIGLETTS_CAVE),
                            COMPOUND_STRING("A fair trade.\nLook after that one.")), 0);
    NotableHaunts_OnQuestCompleted(NOTABLE_HAUNT_DIGLETTS_CAVE, TRUE);
    EXPECT(!NotableHaunts_IsOwed(NOTABLE_HAUNT_DIGLETTS_CAVE));
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI), HAUNT_TALK_QUIRK);
    EndWanted();
}

// --- After YES ---

TEST("Wanted's YES names the offer, the filler for the wanted species, before the pick")
{
    ArrangeGiovanni();
    gStringVar4[0] = EOS;
    RunToFirstWait(NotableHaunt_EventScript_Wanted);
    ExpectLine(COMPOUND_STRING("My NIDORAN♀ for\nyour ZUBAT, then."));
    EXPECT(FitsMessageBoxes(gStringVar4));
    ExpectNothingTraded(SPECIES_ZUBAT);
    EndWanted();
}

TEST("Wanted's YES with no wanted species in the party is NOT_READY before the pick")
{
    ArrangeGiovanni();
    GiveMon(0, SPECIES_GOLBAT, 25);
    gStringVar4[0] = EOS;
    RunToFirstWait(NotableHaunt_EventScript_Wanted);
    ExpectVoice(NOTABLE_TRAINER_GIOVANNI, HAUNT_VOICE_NOT_READY);
    ExpectNothingTraded(SPECIES_GOLBAT);
    EndWanted();
}

TEST("Wanted's YES with a species the talk step didn't derive for this haunt is NOT_READY before the pick")
{
    ArrangeGiovanni();
    GiveMon(1, SPECIES_PIKACHU, 15);
    gSpecialVar_0x8009 = SPECIES_PIKACHU;
    gStringVar4[0] = EOS;
    RunToFirstWait(NotableHaunt_EventScript_Wanted);
    ExpectVoice(NOTABLE_TRAINER_GIOVANNI, HAUNT_VOICE_NOT_READY);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_SPECIES), SPECIES_PIKACHU);
    EXPECT(NotableTrade_FindRecord(NOTABLE_TRAINER_GIOVANNI) == NULL);
    EndWanted();
}

TEST("Wanted's pick cancelled ends the talk with the party unchanged and the quest open")
{
    ArrangeGiovanni();
    gSpecialVar_0x8006 = NOTABLE_TRAINER_GIOVANNI;
    gSpecialVar_0x8004 = PARTY_NOTHING_CHOSEN;
    RunToFirstWait(NotableHaunt_EventScript_WantedPicked);
    ExpectNothingTraded(SPECIES_ZUBAT);
    EXPECT_EQ(gSpecialVar_0x8004, NOTABLE_TRAINER_GIOVANNI);
    EXPECT_EQ(gSpecialVar_0x8005, NOTABLE_HAUNT_DIGLETTS_CAVE);
    EndWanted();
}

TEST("Wanted's pick of anything but the wanted species, or with the talk's species lost, is refused and nothing traded")
{
    ArrangeGiovanni();
    gSpecialVar_0x8006 = NOTABLE_TRAINER_GIOVANNI;
    gSpecialVar_0x8004 = 1;
    RunToFirstWait(NotableHaunt_EventScript_WantedPicked);
    ExpectTradeLine(HAUNT_TRADE_LINE_UNFAIR);
    ExpectNothingTraded(SPECIES_ZUBAT);
    EndWanted();

    ArrangeGiovanni();
    gSpecialVar_0x8006 = NOTABLE_TRAINER_GIOVANNI;
    gSpecialVar_0x8004 = 0;
    gSpecialVar_0x8009 = SPECIES_NONE;
    RunToFirstWait(NotableHaunt_EventScript_WantedPicked);
    ExpectTradeLine(HAUNT_TRADE_LINE_UNFAIR);
    ExpectNothingTraded(SPECIES_ZUBAT);
    EXPECT_EQ(gSpecialVar_0x8005, NOTABLE_HAUNT_DIGLETTS_CAVE);
    EndWanted();
}

TEST("Wanted with no room in the Bag for the held item plays Trade's system line, and the POKéMON keeps it")
{
    u16 item;

    ArrangeGiovanni();
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &(u16){ITEM_POISON_BARB});
    for (item = ITEM_NONE + 1; item < ITEMS_COUNT && CheckBagHasSpace(ITEM_POISON_BARB, 1); item++)
    {
        if (item != ITEM_POISON_BARB && GetItemPocket(item) == GetItemPocket(ITEM_POISON_BARB))
            AddBagItem(item, 1);
    }
    EXPECT(!CheckBagHasSpace(ITEM_POISON_BARB, 1));
    gSpecialVar_0x8006 = NOTABLE_TRAINER_GIOVANNI;
    gSpecialVar_0x8004 = 0;
    RunToFirstWait(NotableHaunt_EventScript_WantedPicked);
    ExpectTradeLine(HAUNT_TRADE_LINE_BAG_FULL);
    ExpectNothingTraded(SPECIES_ZUBAT);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_POISON_BARB);
    EndWanted();
}

// --- Lines ---

TEST("Wanted's lines fit the message box at the widest species names")
{
    u32 species, width = 0, widest = SPECIES_NONE;

    for (species = 1; species < NUM_SPECIES; species++)
    {
        u32 w;

        if (!IsSpeciesEnabled(species))
            continue;
        w = GetStringWidth(FONT_NORMAL, GetSpeciesName(species), 0);
        if (w > width)
        {
            width = w;
            widest = species;
        }
    }
    // The proposal, as the talk step would leave the widest name.
    ArrangeWanted(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI, BADGES(1));
    gSpecialVar_0x8009 = widest;
    NotableHaunt_BufferProposalText(NOTABLE_HAUNT_DIGLETTS_CAVE, NOTABLE_TRAINER_GIOVANNI);
    EXPECT_NE(gStringVar4[0], EOS);
    EXPECT(FitsMessageBoxes(gStringVar4));
    StringCopy(gStringVar1, GetSpeciesName(widest));
    StringCopy(gStringVar2, GetSpeciesName(widest));
    gSpecialVar_0x8006 = HAUNT_TRADE_LINE_WANTED_OFFER;
    NotableHaunt_BufferTradeLine();
    EXPECT(FitsMessageBoxes(gStringVar4));
    gSpecialVar_0x8006 = HAUNT_TRADE_LINE_WANTED_NO_FAIR;
    NotableHaunt_BufferTradeLine();
    EXPECT(FitsMessageBoxes(gStringVar4));
    EndWanted();
}

#endif // IS_WAYFARER
