#include "global.h"
#include "item.h"
#include "notable_haunt_talk.h"
#include "notable_haunts.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "sprite.h"
#include "string_util.h"
#include "wayfarer_walkers.h"
#include "text.h"
#include "wayfarer_daily_slots.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/notable_haunt_talk.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/species.h"

#if IS_WAYFARER

// A haunt's placed trainer on the map and the talk flow (notable haunts spec: "Talk flow", "Dialogue",
// "Presentation", Engine notes "On the map").

#define MESSAGE_LINE_PIXELS 208

static void ResetHaunts(u32 worldProgress)
{
    NotableHaunts_Reset();
    gDailySlotsDebugWorldProgress = worldProgress;
    gDailySlotsDebugFlags |= DAILY_DEBUG_WORLD_PROGRESS;
}

static void EndHaunts(void)
{
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
}

static void Place(u32 i, u8 haunt, u8 characterId)
{
    struct NotableHauntSlot *slot = &gSaveBlock3Ptr->notableHaunts.slots[i];

    memset(slot, 0, sizeof(*slot));
    slot->haunt = haunt;
    slot->characterId = characterId;
}

static bool32 SameString(const u8 *a, const u8 *b)
{
    return StringCompare(a, b) == 0;
}

static bool32 Contains(const u8 *text, const u8 *part)
{
    u32 n = StringLength(part);
    for (; *text != EOS; text++)
    {
        if (StringCompareN(text, part, n) == 0)
            return TRUE;
    }
    return FALSE;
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

TEST("A haunt's trainer and buddy spawn together or not at all, leaving the walkers' reserve")
{
    // Two objects plus the reserve of three.
    EXPECT(NotableHaunt_PairFits(5, 3, 2, TRUE));
    EXPECT(!NotableHaunt_PairFits(4, 3, 2, TRUE));
    // Each palette the pair loads must be free, with one to spare; without them, neither spawns.
    EXPECT(!NotableHaunt_PairFits(5, 2, 2, TRUE));
    EXPECT(!NotableHaunt_PairFits(5, 1, 1, TRUE));
    EXPECT(NotableHaunt_PairFits(5, 2, 1, TRUE));
    // Palettes already loaded cost nothing.
    EXPECT(NotableHaunt_PairFits(5, 0, 0, TRUE));
    // A haunt without a buddy tile shows the trainer alone.
    EXPECT(NotableHaunt_PairFits(4, 0, 0, FALSE));
    EXPECT(!NotableHaunt_PairFits(3, 0, 0, FALSE));
    EXPECT(!NotableHaunt_PairFits(0, 0, 0, FALSE));
}

TEST("A full sprite palette table spawns no haunt pair")
{
    static const u16 sPalette[16] = {0};
    u32 i;

    ResetHaunts(0);
    FreeAllSpritePalettes();
    // Neither Giovanni's sprite palette nor his buddy's is loaded: the pair needs two.
    EXPECT_EQ(NotableHaunt_PalettesNeeded(NOTABLE_TRAINER_GIOVANNI, TRUE), 2);
    EXPECT_EQ(NotableHaunt_PalettesNeeded(NOTABLE_TRAINER_GIOVANNI, FALSE), 1);
    // Fill every free palette with other tags.
    for (i = 0; WayfarerWalkers_FreeSpritePalettes() > 0 && i < 16; i++)
    {
        struct SpritePalette palette = {sPalette, 0x7F00 + i};
        LoadSpritePalette(&palette);
    }
    EXPECT_EQ(WayfarerWalkers_FreeSpritePalettes(), 0);
    EXPECT(!NotableHaunt_PairFits(OBJECT_EVENTS_COUNT, WayfarerWalkers_FreeSpritePalettes(),
                                  NotableHaunt_PalettesNeeded(NOTABLE_TRAINER_GIOVANNI, TRUE), TRUE));
    // With the buddy's palette loaded already, only the trainer's counts.
    FreeAllSpritePalettes();
    {
        struct SpritePalette buddy = {sPalette, NotableHaunt_BuddyGraphics(NOTABLE_TRAINER_GIOVANNI)};
        LoadSpritePalette(&buddy);
    }
    EXPECT_EQ(NotableHaunt_PalettesNeeded(NOTABLE_TRAINER_GIOVANNI, TRUE), 1);
    FreeAllSpritePalettes();
    EndHaunts();
}

TEST("A haunt talk proposes the open quest, then gives QUIRK once it has paid out")
{
    ResetHaunts(20);
    Place(0, NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_BROCK), HAUNT_TALK_PROPOSAL);
    // Only the placed trainer talks there, and a closed haunt holds no one.
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_MISTY), HAUNT_TALK_NONE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_BROCK), HAUNT_TALK_NONE);
    NotableHaunts_SetClaimed(NOTABLE_HAUNT_PEWTER_MUSEUM);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_PEWTER_MUSEUM, NOTABLE_TRAINER_BROCK), HAUNT_TALK_QUIRK);
    EndHaunts();
}

TEST("Egg sitting gives QUIRK while the trainer's egg is out or their eggs are used up")
{
    ResetHaunts(40);
    Place(0, NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_ERIKA);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_ERIKA), HAUNT_TALK_PROPOSAL);
    // Outstanding: the follow-up takes the meeting's first talk, then QUIRK.
    NotableHaunts_SetEggOutstanding(NOTABLE_TRAINER_ERIKA, TRUE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_ERIKA), HAUNT_TALK_FOLLOW_UP);
    NotableHaunts_SetFollowUp(NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, TRUE);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_ERIKA), HAUNT_TALK_QUIRK);
    NotableHaunts_SetEggOutstanding(NOTABLE_TRAINER_ERIKA, FALSE);
    NotableHaunts_SetEggsGiven(NOTABLE_TRAINER_ERIKA, NOTABLE_HAUNT_COUNTER_MAX);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_LAVENDER_SOUL_HOUSE, NOTABLE_TRAINER_ERIKA), HAUNT_TALK_QUIRK);
    EndHaunts();
}

TEST("Voice bits name the buddy at its current stage and the ace")
{
    ResetHaunts(0);
    NotableHaunt_BufferVoiceText(NOTABLE_TRAINER_BROCK, HAUNT_VOICE_QUIRK);
    EXPECT(SameString(gStringVar1, GetSpeciesName(SPECIES_ONIX)));
    EXPECT(Contains(gStringVar4, GetSpeciesName(SPECIES_ONIX)));
    gDailySlotsDebugWorldProgress = 200;
    NotableHaunt_BufferVoiceText(NOTABLE_TRAINER_BROCK, HAUNT_VOICE_QUIRK);
    EXPECT(SameString(gStringVar1, GetSpeciesName(SPECIES_STEELIX)));
    // The buddy resolves before the slot joins the team (Giovanni's slot 4).
    gDailySlotsDebugWorldProgress = 10;
    NotableHaunt_BufferVoiceText(NOTABLE_TRAINER_GIOVANNI, HAUNT_VOICE_YES);
    EXPECT(SameString(gStringVar1, GetSpeciesName(SPECIES_MEOWTH)));
    gDailySlotsDebugWorldProgress = 40;
    NotableHaunt_BufferVoiceText(NOTABLE_TRAINER_GIOVANNI, HAUNT_VOICE_YES);
    EXPECT(SameString(gStringVar1, GetSpeciesName(SPECIES_PERSIAN)));
    EndHaunts();
}

TEST("Every haunt voice bit of every trainer prints")
{
    u32 id, bit;
    ResetHaunts(60);
    // The widest name the player can have: {PLAYER} prints at its full width.
    memset(gSaveBlock2Ptr->playerName, CHAR_W, PLAYER_NAME_LENGTH);
    gSaveBlock2Ptr->playerName[PLAYER_NAME_LENGTH] = EOS;
    for (id = 1; id <= NOTABLE_TRAINER_COUNT; id++)
    {
        for (bit = 0; bit < HAUNT_VOICE_COUNT; bit++)
        {
            NotableHaunt_BufferVoiceText(id, bit);
            EXPECT(gStringVar4[0] != EOS);
            EXPECT(FitsMessageBoxes(gStringVar4));
        }
    }
    NotableHaunt_BufferVoiceText(NOTABLE_TRAINER_BROCK, HAUNT_VOICE_COUNT);
    EXPECT_EQ(gStringVar4[0], EOS);
    NotableHaunt_BufferVoiceText(NOTABLE_TRAINER_NONE, HAUNT_VOICE_ASK);
    EXPECT_EQ(gStringVar4[0], EOS);
    EndHaunts();
}

TEST("Proposals fill the haunt's slots: the catch species, the kind, the hint, the ace and the filler")
{
    const struct NotableHaunt *mtMoon = NotableHaunt_Get(NOTABLE_HAUNT_MT_MOON_OUTSIDE);

    ResetHaunts(0);
    Place(0, NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_BROCK);
    NotableHaunt_BufferProposalText(NOTABLE_HAUNT_VIRIDIAN_FOREST, NOTABLE_TRAINER_BROCK);
    EXPECT(Contains(gStringVar4, GetSpeciesName(SPECIES_PIKACHU)));

    Place(0, NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_JANINE);
    NotableHaunt_BufferProposalText(NOTABLE_HAUNT_ROUTE_1, NOTABLE_TRAINER_JANINE);
    EXPECT(Contains(gStringVar4, COMPOUND_STRING("healing item")));

    // Lost something's active spot is i mod k for the trainer's place in catalog order.
    EXPECT(NotableHaunt_ActiveLostSpot(mtMoon, NOTABLE_TRAINER_BROCK) == &mtMoon->lostSpots[0]);
    EXPECT(NotableHaunt_ActiveLostSpot(mtMoon, NOTABLE_TRAINER_MISTY) == &mtMoon->lostSpots[1]);
    EXPECT(NotableHaunt_ActiveLostSpot(mtMoon, NOTABLE_TRAINER_LT_SURGE) == &mtMoon->lostSpots[0]);
    Place(0, NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_MISTY);
    NotableHaunt_BufferProposalText(NOTABLE_HAUNT_MT_MOON_OUTSIDE, NOTABLE_TRAINER_MISTY);
    EXPECT(Contains(gStringVar4, mtMoon->lostSpots[1].hint));

    // The Game Corner's own line names the ace.
    Place(0, NOTABLE_HAUNT_CELADON_GAME_CORNER, NOTABLE_TRAINER_BROCK);
    NotableHaunt_BufferProposalText(NOTABLE_HAUNT_CELADON_GAME_CORNER, NOTABLE_TRAINER_BROCK);
    EXPECT(Contains(gStringVar4, GetSpeciesName(SPECIES_ONIX)));

    // Trade offers the highest non-ace slot: Brock's slot 5, Omastar stepped down to OMANYTE.
    EXPECT_EQ(NotableHaunt_FillerSlot(GetNotableTrainerById(NOTABLE_TRAINER_BROCK)), 4);
    Place(0, NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BROCK);
    NotableHaunt_BufferProposalText(NOTABLE_HAUNT_CINNABAR_SHORE, NOTABLE_TRAINER_BROCK);
    EXPECT(Contains(gStringVar4, GetSpeciesName(SPECIES_OMANYTE)));
    EndHaunts();
}

TEST("Courier's proposal names the recipient and their haunt, and with no one it gives QUIRK")
{
    ResetHaunts(20);
    Place(0, NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK), HAUNT_TALK_QUIRK);
    Place(1, NOTABLE_HAUNT_CERULEAN_CAPE, NOTABLE_TRAINER_MISTY);
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK), HAUNT_TALK_PROPOSAL);
    NotableHaunt_BufferProposalText(NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK);
    EXPECT(Contains(gStringVar4, NotableHaunt_TrainerName(NOTABLE_TRAINER_MISTY)));
    EXPECT(Contains(gStringVar4, NotableHaunt_Get(NOTABLE_HAUNT_CERULEAN_CAPE)->name));
    // One parcel at a time: while one is out, every Courier haunt gives QUIRK.
    gSaveBlock3Ptr->notableHaunts.courier.active = TRUE;
    EXPECT_EQ(NotableHaunt_TalkStep(NOTABLE_HAUNT_VIRIDIAN_CITY, NOTABLE_TRAINER_BROCK), HAUNT_TALK_QUIRK);
    EndHaunts();
}

TEST("Courier's recipient: the sender's region first, then anyone placed, rotating with world progress")
{
    struct NotableHauntPlacement placement = {0};
    const struct NotableHaunt *kanto = NotableHaunt_Get(NOTABLE_HAUNT_VIRIDIAN_CITY);

    placement.count = 4;
    placement.haunt[0] = NOTABLE_HAUNT_VIRIDIAN_CITY;   placement.characterId[0] = NOTABLE_TRAINER_BROCK;
    placement.haunt[1] = NOTABLE_HAUNT_CERULEAN_CAPE;   placement.characterId[1] = NOTABLE_TRAINER_MISTY;
    placement.haunt[2] = NOTABLE_HAUNT_ROUTE_1;         placement.characterId[2] = NOTABLE_TRAINER_ERIKA;
    placement.haunt[3] = NOTABLE_HAUNT_PEWTER_MUSEUM;   placement.characterId[3] = NOTABLE_TRAINER_FALKNER;

    // Kanto senders pick among the Kanto trainers, from the one after the sender.
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_BROCK, kanto, &placement, 0, FALSE, 0), NOTABLE_TRAINER_MISTY);
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_BROCK, kanto, &placement, 1, FALSE, 0), NOTABLE_TRAINER_ERIKA);
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_BROCK, kanto, &placement, 2, FALSE, 0), NOTABLE_TRAINER_MISTY);
    // Wrapping: after Erika come Brock and Misty again.
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_ERIKA, kanto, &placement, 0, FALSE, 0), NOTABLE_TRAINER_BROCK);
    // A Johto sender away in Kanto with no Johto trainer placed falls back to everyone placed.
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_FALKNER, kanto, &placement, 0, FALSE, 0), NOTABLE_TRAINER_BROCK);
    // With the S.S. Ticket, their region's Gym Leaders at home count.
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_FALKNER, kanto, &placement, 0, TRUE,
                                         1ull << (NOTABLE_TRAINER_BUGSY - 1)), NOTABLE_TRAINER_BUGSY);
    // Without it, the home Gyms don't count.
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_FALKNER, kanto, &placement, 0, FALSE,
                                         1ull << (NOTABLE_TRAINER_BUGSY - 1)), NOTABLE_TRAINER_BROCK);
    // A Sevii haunt counts as Kanto: a Kanto sender there is home, so the home Gyms don't count.
    {
        struct NotableHaunt sevii = *kanto, alola = *kanto;
        sevii.region = HAUNT_REGION_SEVII;
        alola.region = HAUNT_REGION_ALOLA;
        // Only Brock and Misty placed; Erika is at home in her Gym.
        placement.count = 2;
        EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_LT_SURGE, &sevii, &placement, 0, TRUE,
                                             1ull << (NOTABLE_TRAINER_ERIKA - 1)), NOTABLE_TRAINER_BROCK);
        // Alola is nobody's home: there the sender is away and, with the ticket, the home Gyms count.
        EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_LT_SURGE, &alola, &placement, 0, TRUE,
                                             1ull << (NOTABLE_TRAINER_ERIKA - 1)), NOTABLE_TRAINER_ERIKA);
        placement.count = 4;
    }
    // No one else placed: no recipient.
    placement.count = 1;
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_BROCK, kanto, &placement, 0, FALSE, 0), NOTABLE_TRAINER_NONE);
}

TEST("Courier never names a recipient the player can't reach yet: without the Ticket, only one in the haunt's region")
{
    struct NotableHauntPlacement placement = {0};
    const struct NotableHaunt *t = NotableHaunt_Get(NOTABLE_HAUNT_TRAINER_TOWER);

    placement.count = 4;
    placement.haunt[0] = NOTABLE_HAUNT_TRAINER_TOWER;   placement.characterId[0] = NOTABLE_TRAINER_BRAWLY;
    placement.haunt[1] = NOTABLE_HAUNT_OLDALE_TOWN;     placement.characterId[1] = NOTABLE_TRAINER_NORMAN;
    placement.haunt[2] = NOTABLE_HAUNT_VIRIDIAN_CITY;   placement.characterId[2] = NOTABLE_TRAINER_BROCK;
    placement.haunt[3] = NOTABLE_HAUNT_LAKE_OF_RAGE;    placement.characterId[3] = NOTABLE_TRAINER_MISTY;

    // A Hoenn traveller on Sevii names Norman in Hoenn only with the Ticket.
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_BRAWLY, t, &placement, 0, TRUE, 0), NOTABLE_TRAINER_NORMAN);
    // Without it, no Hoenn recipient: the fallback takes only those placed in Kanto or Sevii, so Brock, never Misty
    // at the Lake of Rage.
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_BRAWLY, t, &placement, 0, FALSE, 0), NOTABLE_TRAINER_BROCK);
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_BRAWLY, t, &placement, 1, FALSE, 0), NOTABLE_TRAINER_BROCK);
    // A Kanto sender's region list drops a Kanto trainer placed abroad, too.
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_GIOVANNI, t, &placement, 1, TRUE, 0), NOTABLE_TRAINER_MISTY);
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_GIOVANNI, t, &placement, 1, FALSE, 0), NOTABLE_TRAINER_BROCK);
    // With no one in reach, there is no recipient, and the haunt offers no parcel.
    placement.count = 2;
    EXPECT_EQ(NotableHaunt_PickRecipient(NOTABLE_TRAINER_BRAWLY, t, &placement, 0, FALSE, 0), NOTABLE_TRAINER_NONE);
}

TEST("Every haunt's proposal fits its message boxes for every trainer")
{
    u32 haunt, id, i;
    static const u16 sProgress[] = {0, 60, 200};

    // With the S.S. Ticket, a Courier can name a recipient in any region.
    EXPECT(AddBagItem(ITEM_SS_TICKET, 1));
    for (i = 0; i < ARRAY_COUNT(sProgress); i++)
    {
        for (haunt = 1; haunt <= NOTABLE_HAUNT_COUNT; haunt++)
        {
            for (id = 1; id <= NOTABLE_TRAINER_COUNT; id++)
            {
                const u8 *line;
                if (id == NOTABLE_TRAINER_TATE_LIZA)
                    continue;
                ResetHaunts(sProgress[i]);
                Place(0, haunt, id);
                // A Courier sender needs someone to send to: the longest haunt name, anywhere.
                Place(1, haunt == NOTABLE_HAUNT_CELADON_GAME_CORNER ? NOTABLE_HAUNT_INDIGO_PLATEAU : NOTABLE_HAUNT_CELADON_GAME_CORNER,
                      id == NOTABLE_TRAINER_LT_SURGE ? NOTABLE_TRAINER_BROCK : NOTABLE_TRAINER_LT_SURGE);
                line = NotableHaunt_PrepareProposal(haunt, id);
                if (NotableHaunt_Get(haunt)->quest == HAUNT_QUEST_WANTED)
                    continue;
                EXPECT(line != NULL);
                NotableHaunt_BufferProposalText(haunt, id);
                EXPECT(gStringVar4[0] != EOS);
                EXPECT(FitsMessageBoxes(gStringVar4));
            }
        }
    }
    RemoveBagItem(ITEM_SS_TICKET, 1);
    EndHaunts();
}

#endif // IS_WAYFARER
