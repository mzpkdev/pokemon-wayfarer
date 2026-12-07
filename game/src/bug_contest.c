#include "global.h"
#include "challenge_menu.h"
#include "script.h"
#include "event_data.h"
#include "fieldmap.h"
#include "overworld.h"
#include "bug_contest.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "rtc.h"
#include "pokemon.h"
#include "item.h"
#include "battle.h"
#include "field_screen_effect.h"
#include "string_util.h"

#if IS_HNS

static u32 sBugContestStartTime;
static bool8 sBugContestTimerActive;

bool32 GetBugContestFlag(void)
{
    return FlagGet(FLAG_SYS_BUG_CONTEST_MODE);
}

// The contest is held on Tuesday, Thursday and Saturday, each with its own wild
// table, in that order. A day without a contest keeps the table of the most recent
// contest day, so a contest running past midnight does not change its table.
u32 GetBugContestTableIndex(void)
{
    switch (GetDayOfWeek())
    {
    case WEEKDAY_THU:
    case WEEKDAY_FRI:
        return 1;
    case WEEKDAY_SAT:
    case WEEKDAY_SUN:
    case WEEKDAY_MON:
        return 2;
    default:
        return 0;
    }
}

// TRUE when the contest is held today.
bool8 IsBugContestHeldToday(void)
{
    enum Weekday day = GetDayOfWeek();

    return day == WEEKDAY_TUE || day == WEEKDAY_THU || day == WEEKDAY_SAT;
}

// Script callnative: VAR_RESULT is TRUE when the contest is held today.
void BugContest_CheckHeldToday(struct ScriptContext *ctx)
{
    gSpecialVar_Result = IsBugContestHeldToday();
}

void BugContestRetirePrompt(void)
{
    ScriptContext_SetupScript(BugContest_EventScript_TimesUp);
}

void EnterBugContestMode(void)
{
    // The Nuzlocke's capture restriction is suspended for the contest by
    // IsNuzlockeCaptureSuspended(); FLAG_START_NUZLOCKE must stay set so deaths,
    // revive blocking and the PC rules keep applying.
    FlagSet(FLAG_SYS_BUG_CONTEST_MODE);
    sBugContestStartTime = gMain.vblankCounter1;
    sBugContestTimerActive = TRUE;
}

void ExitBugContestMode(void)
{
    FlagClear(FLAG_SYS_BUG_CONTEST_MODE);
    sBugContestTimerActive = FALSE;
}

bool8 BugContestCheckTimeLimit(void)
{
    if (!FlagGet(FLAG_SYS_BUG_CONTEST_MODE) || !sBugContestTimerActive)
        return FALSE;

    u32 elapsed = gMain.vblankCounter1 - sBugContestStartTime;
    if (elapsed >= BUG_CONTEST_TIME_LIMIT_FRAMES)
    {
        sBugContestTimerActive = FALSE;
        ScriptContext_SetupScript(BugContest_EventScript_TimesUp);
        return TRUE;
    }

    return FALSE;
}

bool8 TransferBugContestMon(void)
{
    u8 monIndex = VarGet(VAR_0x8004);
    struct Pokemon *mon = &gPlayerParty[monIndex];
    struct BoxPokemon *boxMon = &mon->box;
    u8 boxId, boxPos;

    if (StorePokemonInBox(boxMon, &boxId, &boxPos) != -1)
    {
        ZeroMonData(mon);
        CompactPartySlots();
        gSpecialVar_Result = MON_GIVEN_TO_PC;
    }
    else
    {
        gSpecialVar_Result = MON_CANT_GIVE;
    }

    return FALSE;
}

bool8 JudgeBugContestMon(void)
{
    u16 monIndex = VarGet(VAR_0x8004);
    u8 maxHP = GetMonData(&gPlayerParty[monIndex], MON_DATA_MAX_HP);
    u16 rand = Random() % 100;
    u16 placement;

    if (maxHP < 41)
    {
        gSpecialVar_Result = 3;
        placement = gSpecialVar_Result;
    }
    else if (maxHP <= 46)
    {
        gSpecialVar_Result = (rand < 50) ? 2 : 3;
        placement = gSpecialVar_Result;
    }
    else if (maxHP <= 47)
    {
        gSpecialVar_Result = (rand < 75) ? 1 : 2;
        placement = gSpecialVar_Result;
    }
    else
    {
        gSpecialVar_Result = 1;
        placement = gSpecialVar_Result;
    }

    static const u16 sFirstPlaceRewards[]  = { ITEM_MOON_STONE, ITEM_SUN_STONE, ITEM_LEAF_STONE };
    static const u16 sSecondPlaceRewards[] = { ITEM_FIRE_STONE, ITEM_THUNDER_STONE, ITEM_WATER_STONE };
    static const u16 sThirdPlaceRewards[]  = {
        ITEM_RED_APRICORN, ITEM_YELLOW_APRICORN, ITEM_BLUE_APRICORN, ITEM_GREEN_APRICORN,
        ITEM_PINK_APRICORN, ITEM_WHITE_APRICORN, ITEM_BLACK_APRICORN
    };

    switch (placement)
    {
    case 1:
        VarSet(VAR_0x8005, sFirstPlaceRewards[Random() % ARRAY_COUNT(sFirstPlaceRewards)]);
        break;
    case 2:
        VarSet(VAR_0x8005, sSecondPlaceRewards[Random() % ARRAY_COUNT(sSecondPlaceRewards)]);
        break;
    case 3:
        VarSet(VAR_0x8005, sThirdPlaceRewards[Random() % ARRAY_COUNT(sThirdPlaceRewards)]);
        break;
    default:
        VarSet(VAR_0x8005, ITEM_NONE);
        break;
    }

    return FALSE;
}

static bool32 IsPlayerDefeated(u32 battleOutcome)
{
    switch (battleOutcome)
    {
    case B_OUTCOME_LOST:
    case B_OUTCOME_DREW:
        return TRUE;
    case B_OUTCOME_WON:
    case B_OUTCOME_RAN:
    case B_OUTCOME_PLAYER_TELEPORTED:
    case B_OUTCOME_MON_FLED:
    case B_OUTCOME_CAUGHT:
        return FALSE;
    default:
        return FALSE;
    }
}

void CB2_EndBugContestBattle(void)
{
    CpuFill16(0, (void *)(BG_PLTT), BG_PLTT_SIZE);
    ResetOamRange(0, 128);
    u8 partyCount = 0;
    for (u8 i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE)
            partyCount++;
    }

    if (IsPlayerDefeated(gBattleOutcome) == TRUE)
    {
        SetMainCallback2(CB2_BugContestWhiteOut);
    }
    else if (gBattleOutcome == B_OUTCOME_CAUGHT)
    {
        if (partyCount == GetMaxPartySize())
            ScriptContext_SetupScript(BugContest_EventScript_TimesUp);
        SetMainCallback2(CB2_ReturnToField);
        gFieldCallback = FieldCB_ReturnToFieldNoScriptCheckMusic;
    }
    else
    {
        SetMainCallback2(CB2_ReturnToField);
        gFieldCallback = FieldCB_ReturnToFieldNoScriptCheckMusic;
    }
}

bool8 RemoveSportBalls(void)
{
    u16 count = CountTotalItemQuantityInBag(ITEM_SPORT_BALL);

    if (count > 0)
        RemoveBagItem(ITEM_SPORT_BALL, count);

    return FALSE;
}

bool8 ShowBugContestChosenMon(void)
{
    u16 monIndex = VarGet(VAR_0x8004);
    u16 species = GetMonData(&gPlayerParty[monIndex], MON_DATA_SPECIES);

    StringCopy(gStringVar1, GetSpeciesName(species));

    switch (species)
    {
    case SPECIES_CATERPIE:   gSpecialVar_Result = 22; break;
    case SPECIES_WEEDLE:     gSpecialVar_Result = 23; break;
    case SPECIES_METAPOD:    gSpecialVar_Result = 24; break;
    case SPECIES_KAKUNA:     gSpecialVar_Result = 25; break;
    case SPECIES_PARAS:      gSpecialVar_Result = 26; break;
    case SPECIES_VENONAT:    gSpecialVar_Result = 27; break;
    case SPECIES_BUTTERFREE: gSpecialVar_Result = 28; break;
    case SPECIES_BEEDRILL:   gSpecialVar_Result = 29; break;
    case SPECIES_SCYTHER:    gSpecialVar_Result = 30; break;
    case SPECIES_PINSIR:     gSpecialVar_Result = 31; break;
    default:                 gSpecialVar_Result = 0;  break;
    }

    return FALSE;
}

#else

void BugContestRetirePrompt(void) {}
void EnterBugContestMode(void) {}
void ExitBugContestMode(void) {}
bool8 TransferBugContestMon(void) { return FALSE; }
bool8 JudgeBugContestMon(void) { return FALSE; }
bool8 RemoveSportBalls(void) { return FALSE; }
bool8 ShowBugContestChosenMon(void) { return FALSE; }
bool32 GetBugContestFlag(void) { return FALSE; }
u32 GetBugContestTableIndex(void) { return 0; }
bool8 IsBugContestHeldToday(void) { return FALSE; }
void BugContest_CheckHeldToday(struct ScriptContext *ctx) { gSpecialVar_Result = FALSE; }
void CB2_EndBugContestBattle(void) {}
bool8 BugContestCheckTimeLimit(void) { return FALSE; }
const u8 BugContest_EventScript_WhiteOut[] = {0};
const u8 BugContest_EventScript_TimesUp[] = {0};

#endif