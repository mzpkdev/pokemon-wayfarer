#include "global.h"
#include "event_data.h"
#include "field_message_box.h"
#include "script.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/trade.h"
#include "constants/vars.h"

#if IS_WAYFARER

extern const u8 OlivineCity_Gym_EventScript_CheckRustyOffer[];
extern const u8 OlivineCity_Gym_EventScript_Jasmine_Defeated[];

#define MESSAGE_LINE_PIXELS 208

// The Lighthouse sets this once the medicine reaches AMPHY.
#define MEDICINE_DELIVERED 5

static void SetUpJasmine(bool32 badge, u16 olivineState, bool32 traded)
{
    if (badge)
        FlagSet(FLAG_DEFEATED_OLIVINE_CITY_GYM);
    else
        FlagClear(FLAG_DEFEATED_OLIVINE_CITY_GYM);
    VarSet(VAR_OLIVINE_CITY_STATE, olivineState);
    if (traded)
        FlagSet(FLAG_OLIVINE_GYM_NPC_TRADE_COMPLETED);
    else
        FlagClear(FLAG_OLIVINE_GYM_NPC_TRADE_COMPLETED);
}

static bool32 OffersRusty(void)
{
    VarSet(VAR_RESULT, 0xFFFF);
    RunScriptImmediately(OlivineCity_Gym_EventScript_CheckRustyOffer);
    return VarGet(VAR_RESULT) == TRUE;
}

// Runs a script up to its first wait, a message box here, and leaves the script context shut down. With no main
// loop the box never prints, so the script stops at its first line, expanded in gStringVar4.
static void RunToFirstWait(const u8 *script)
{
    static const struct WindowTemplate sNoWindows[] = { DUMMY_WIN_TEMPLATE };

    // The runner gives each test a fresh heap but keeps gWindows: a window an earlier test left on bg 0 would keep
    // the name plate's RemoveWindow from freeing the tilemap buffer its AddWindow allocates. Forget them; there is
    // nothing to free.
    InitWindows(sNoWindows);
    ScriptContext_SetupScript(script);
    ScriptContext_RunScript();
    ScriptContext_Init();
    UnlockPlayerFieldControls();
    // The box never draws: take it down with its name plate, and free its text printer.
    HideFieldMessageBox();
    DeactivateAllTextPrinters();
}

// Talks to Jasmine after her badge, up to her first line. TRUE when that line is the RUSTY offer.
static bool32 TalkOffersRusty(void)
{
    VarSet(VAR_0x8005, 0xFFFF);
    gStringVar4[0] = EOS;
    RunToFirstWait(OlivineCity_Gym_EventScript_Jasmine_Defeated);
    return VarGet(VAR_0x8005) == INGAME_TRADE_STEELIX;
}

static bool32 ContainsText(const u8 *text, const u8 *part)
{
    u32 i, j;

    for (i = 0; text[i] != EOS; i++)
    {
        for (j = 0; part[j] != EOS && text[i + j] == part[j]; j++)
            ;
        if (part[j] == EOS)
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

TEST("Jasmine offers RUSTY only once her badge is won and the medicine has reached AMPHY")
{
    SetUpJasmine(TRUE, MEDICINE_DELIVERED - 1, FALSE);
    EXPECT(!OffersRusty());
    SetUpJasmine(FALSE, MEDICINE_DELIVERED, FALSE);
    EXPECT(!OffersRusty());
    SetUpJasmine(FALSE, 0, FALSE);
    EXPECT(!OffersRusty());

    SetUpJasmine(TRUE, MEDICINE_DELIVERED, FALSE);
    EXPECT(OffersRusty());
    // Her badge sets the Olivine state to 8: the offer stays open past it.
    SetUpJasmine(TRUE, 8, FALSE);
    EXPECT(OffersRusty());
}

TEST("Jasmine never offers RUSTY again after the trade")
{
    SetUpJasmine(TRUE, 8, TRUE);
    EXPECT(!OffersRusty());
    EXPECT(!TalkOffersRusty());
}

TEST("Talking to Jasmine after her badge opens with the RUSTY offer only when it is open")
{
    static const u8 sAmphy[] = _("AMPHY");
    static const u8 sLongName[] = _("WWWWWWW");

    StringCopy(gSaveBlock2Ptr->playerName, sLongName);

    SetUpJasmine(TRUE, MEDICINE_DELIVERED - 1, FALSE);
    EXPECT(!TalkOffersRusty());
    EXPECT(!ContainsText(gStringVar4, sAmphy));

    SetUpJasmine(TRUE, 8, FALSE);
    EXPECT(TalkOffersRusty());
    // The offer opens with the thanks for AMPHY, and fits the box with the longest name.
    EXPECT(ContainsText(gStringVar4, sAmphy));
    EXPECT(FitsMessageBoxes(gStringVar4));
}

#endif // IS_WAYFARER
