#include "global.h"
#include "chooseboxmon.h"
#include "daycare.h"
#include "event_data.h"
#include "event_scripts.h"
#include "field_weather.h"
#include "menu.h"
#include "move.h"
#include "move_relearner.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "pokemon_storage_system.h"
#include "script.h"
#include "string_util.h"
#include "strings.h"
#include "constants/party_menu.h"
#include "constants/songs.h"
#include "nuzlocke.h"
#include "notable_moves.h"
#include "notable_trainers.h"
#include "notable_trade.h"
#include "notable_wanted.h"

#define VALID_MON 0
#define INVALID_MON 1

struct PcMonSelection
{
    void      (*partyMonBackup)(void);
    u32       (*isMonInvalid)(struct BoxPokemon *);
    const u8* postSelectionScript;
    u32 isStrict:1;
    u32 padding:31; 
};

static EWRAM_DATA u8 sSelectionType = 0;

// All these filter functions return 0 when a mon is a valid or a number corresponding to the type of error
static u32 NoFilter(struct BoxPokemon *boxmon);
static u32 IsNotEgg(struct BoxPokemon *boxmon);
static u32 IsMatchingSpecies(struct BoxPokemon *boxmon);
static u32 CanMonDeleteMove(struct BoxPokemon *boxmon);
static u32 CanMonLearnMove(struct BoxPokemon *boxmon);
static u32 CanMonLearnPLAMove(struct BoxPokemon *boxmon);
static u32 CanRelearnMoves(struct BoxPokemon *boxmon);
#if IS_WAYFARER
static u32 IsMatchingSpeciesAnyForm(struct BoxPokemon *boxmon);
static u32 CanMonLearnHauntLesson(struct BoxPokemon *boxmon);
static u32 CanMonBeTradedToNotable(struct BoxPokemon *boxmon);
static u32 CanMonBeWantedByNotable(struct BoxPokemon *boxmon);
#endif

static const struct PcMonSelection sPcMonSelectionTypes[] =
{
    [SELECT_PC_MON_NORMAL] = {ChoosePartyMon, NoFilter, NULL, FALSE},
    [SELECT_PC_MON_TRADE] = {ChoosePartyMon, IsMatchingSpecies, NULL, FALSE},
    [SELECT_PC_MON_DAYCARE] = {ChooseSendDaycareMon, IsNotEgg, NULL, TRUE},
    [SELECT_PC_MON_MOVE_TUTOR] = {ChooseMonForMoveTutor, CanMonLearnMove, MoveTutor_AfterChooseBoxMon, FALSE},
    [SELECT_PC_MON_MOVE_DELETER] = {ChoosePartyMon, CanMonDeleteMove, NULL, FALSE},
    [SELECT_PC_MON_MOVE_RELEARNER] = {ChooseMonForMoveRelearner, CanRelearnMoves, NULL, FALSE},
    [SELECT_PC_MON_PLA_TUTOR] = {ChooseMonForMoveTutor, CanMonLearnPLAMove, MoveTutor_AfterChooseBoxMon, FALSE},
#if IS_WAYFARER
    // notable-haunts.md "Storage-screen modes". Wayfarer chooses from the PC and the party
    // (OW_CHOOSE_FROM_PC_AND_PARTY), so the party-only fallbacks never run.
    [SELECT_PC_MON_SPECIES_ANY_FORM] = {ChoosePartyMon, IsMatchingSpeciesAnyForm, NULL, FALSE},
    [SELECT_PC_MON_HAUNT_LESSON] = {ChoosePartyMon, CanMonLearnHauntLesson, Haunt_AfterChooseLessonMon, TRUE},
    // A trade is a commitment: boxed POKéMON never count, so the filter takes the party only, and strictly.
    [SELECT_PC_MON_NOTABLE_TRADE] = {ChoosePartyMon, CanMonBeTradedToNotable, NULL, TRUE},
    [SELECT_PC_MON_NOTABLE_WANTED] = {ChoosePartyMon, CanMonBeWantedByNotable, NULL, TRUE},
#endif
};

static u32 NoFilter(struct BoxPokemon *boxmon)
{
    return VALID_MON;
}

static u32 IsNotEgg(struct BoxPokemon *boxmon)
{
    if (GetBoxMonData(boxmon, MON_DATA_IS_EGG))
        return INVALID_MON;
    return VALID_MON;
}

static u32 CanRelearnMoves(struct BoxPokemon *boxmon)
{
    if (GetBoxMonData(boxmon, MON_DATA_IS_EGG))
        return INVALID_MON;
    if (CanBoxMonRelearnMoves(boxmon, gMoveRelearnerState))
        return VALID_MON;
    return INVALID_MON;
}

static u32 IsMatchingSpecies(struct BoxPokemon *boxmon)
{
    if (gSpecialVar_0x8009 == SPECIES_NONE)
        return VALID_MON;
    if (GetBoxMonData(boxmon, MON_DATA_SPECIES_OR_EGG) == gSpecialVar_0x8009)
        return VALID_MON;
    return INVALID_MON;
}

#if IS_WAYFARER
// Catch me one: any form of the species counts, an Egg never does. A species' forms share its
// National Dex number; regional forms have their own (P_SEPARATE_REGIONAL_FORMS), so they don't.
static u32 IsMatchingSpeciesAnyForm(struct BoxPokemon *boxmon)
{
    u32 species = GetBoxMonData(boxmon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_NONE || species == SPECIES_EGG || gSpecialVar_0x8009 == SPECIES_NONE)
        return INVALID_MON;
    if (SpeciesToNationalPokedexNum(species) == SpeciesToNationalPokedexNum(gSpecialVar_0x8009))
        return VALID_MON;
    return INVALID_MON;
}

// A trade or trade-back with the notable trainer in VAR_0x8006 (notable_trade.c has the rules).
static u32 CanMonBeTradedToNotable(struct BoxPokemon *boxmon)
{
    return NotableTrade_CanPick(boxmon, gSpecialVar_0x8006) ? VALID_MON : INVALID_MON;
}

// A Wanted trade: the wanted species in VAR_0x8009, or the trade-back's filler (notable_wanted.c has the rules).
static u32 CanMonBeWantedByNotable(struct BoxPokemon *boxmon)
{
    return NotableWanted_CanPick(boxmon) ? VALID_MON : INVALID_MON;
}

static u16 GetBoxMonHauntLessonMove(struct BoxPokemon *boxmon)
{
    u16 knownMoves[MAX_MON_MOVES];
    u32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
        knownMoves[i] = GetBoxMonData(boxmon, MON_DATA_MOVE1 + i);
    return GetNotableLessonMove(GetNotableTrainerById(gSpecialVar_0x8006),
                                GetBoxMonData(boxmon, MON_DATA_SPECIES), knownMoves);
}

// A lesson: only a POKéMON that can learn a move of the trainer's pool it doesn't know yet.
static u32 CanMonLearnHauntLesson(struct BoxPokemon *boxmon)
{
    if (GetBoxMonData(boxmon, MON_DATA_IS_EGG))
        return CANNOT_LEARN_MOVE_IS_EGG;
    if (GetBoxMonHauntLessonMove(boxmon) == MOVE_NONE)
        return CANNOT_LEARN_MOVE;
    return VALID_MON;
}

// After the lesson pick (Haunt_AfterChooseLessonMon): the move the picked POKéMON learns goes to
// VAR_0x8005 for CanTeachMoveBoxMon. With no pick or no move, VAR_0x8004 says nothing was chosen.
void Haunt_PrepareLessonMove(void)
{
    struct BoxPokemon *boxmon;
    u16 move = MOVE_NONE;

    if (gSpecialVar_0x8004 == PC_MON_CHOSEN)
        boxmon = GetBoxedMonPtr(gSpecialVar_MonBoxId, gSpecialVar_MonBoxPos);
    else if (gSpecialVar_0x8004 < PARTY_SIZE)
        boxmon = &gPlayerParty[gSpecialVar_0x8004].box;
    else
        boxmon = NULL;
    if (boxmon != NULL && !GetBoxMonData(boxmon, MON_DATA_IS_EGG))
        move = GetBoxMonHauntLessonMove(boxmon);
    gSpecialVar_0x8005 = move;
    if (move == MOVE_NONE)
    {
        gSpecialVar_0x8004 = PARTY_NOTHING_CHOSEN;
        gSpecialVar_Result = FALSE;
    }
}

// The none-to-show answer runs in one frame over the party and every box, so it reads each slot
// straight from its BoxPokemon: no BoxMonToMon or stat calculation, and for a lesson the learnsets
// are asked once per species, not once per POKéMON. A full PC of one species that can learn
// nothing (the common "not ready" answer) costs one species read a slot.
#define LESSON_MEMO_SIZE 8
#define LESSON_MEMO_BITS 32

struct HauntLessonMemo
{
    u16 species[LESSON_MEMO_SIZE];
    u32 learnable[LESSON_MEMO_SIZE]; // bit i: the species can learn pool entry i
    u8 count;
    u8 next;
};

static u32 GetLessonLearnableMask(struct HauntLessonMemo *memo, const struct NotableTrainer *trainer, u16 species)
{
    u32 i, mask = 0, slot;

    for (i = 0; i < memo->count; i++)
        if (memo->species[i] == species)
            return memo->learnable[i];
    for (i = 0; i < trainer->movePoolCount && i < LESSON_MEMO_BITS; i++)
        if (CanSpeciesLearnNotableLessonMove(species, trainer->movePool[i].move))
            mask |= 1u << i;
    if (memo->count < LESSON_MEMO_SIZE)
        slot = memo->count++;
    else
        slot = memo->next++ % LESSON_MEMO_SIZE;
    memo->species[slot] = species;
    memo->learnable[slot] = mask;
    return mask;
}

// The same answer as CanMonLearnHauntLesson: a pool move the species can learn that it doesn't know.
static bool32 CanBoxMonLearnHauntLessonMemo(struct BoxPokemon *boxmon, u16 species, const struct NotableTrainer *trainer,
                                            struct HauntLessonMemo *memo)
{
    u32 mask = GetLessonLearnableMask(memo, trainer, species);
    u16 knownMoves[MAX_MON_MOVES];
    u32 i, j;

    if (mask == 0 && trainer->movePoolCount <= LESSON_MEMO_BITS)
        return FALSE;
    for (i = 0; i < MAX_MON_MOVES; i++)
        knownMoves[i] = GetBoxMonData(boxmon, MON_DATA_MOVE1 + i);
    for (i = 0; i < trainer->movePoolCount; i++)
    {
        u16 move = trainer->movePool[i].move;
        bool32 known = FALSE;

        if (i < LESSON_MEMO_BITS ? !(mask & (1u << i)) : !CanSpeciesLearnNotableLessonMove(species, move))
            continue;
        for (j = 0; j < MAX_MON_MOVES; j++)
            if (knownMoves[j] == move)
                known = TRUE;
        if (!known)
            return TRUE;
    }
    return FALSE;
}

// IsBoxMonExcluded's Nuzlocke rule without the stat calculation for a POKéMON that hasn't lost HP.
static bool32 IsBoxMonFaintedInNuzlocke(struct BoxPokemon *boxmon)
{
    struct Pokemon mon;

    if (!(IsNuzlockeActive() || IsNuzlockeEasyActive()) || GetBoxMonData(boxmon, MON_DATA_HP_LOST) == 0)
        return FALSE;
    BoxMonToMon(boxmon, &mon);
    return GetMonData(&mon, MON_DATA_HP) == 0 && !GetMonData(&mon, MON_DATA_IS_EGG);
}

static bool32 IsSelectableSlot(struct BoxPokemon *boxmon, u32 selectionType, const struct NotableTrainer *trainer,
                               struct HauntLessonMemo *memo)
{
    u32 species = GetBoxMonData(boxmon, MON_DATA_SPECIES_OR_EGG);

    if (species == SPECIES_NONE)
        return FALSE;
    if (selectionType == SELECT_PC_MON_SPECIES_ANY_FORM)
    {
        if (species == SPECIES_EGG || gSpecialVar_0x8009 == SPECIES_NONE
         || SpeciesToNationalPokedexNum(species) != SpeciesToNationalPokedexNum(gSpecialVar_0x8009))
            return FALSE;
    }
    else if (selectionType == SELECT_PC_MON_HAUNT_LESSON)
    {
        if (species == SPECIES_EGG || trainer == NULL || trainer->movePool == NULL
         || !CanBoxMonLearnHauntLessonMemo(boxmon, species, trainer, memo))
            return FALSE;
    }
    else if (sPcMonSelectionTypes[selectionType].isMonInvalid(boxmon))
    {
        return FALSE;
    }
    return !IsBoxMonFaintedInNuzlocke(boxmon);
}

// Whether any POKéMON in the party or the boxes can be picked in a selection mode, so a script
// can answer the none-to-show case before the storage screen opens.
static bool32 HasSelectableMon(u32 selectionType)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(gSpecialVar_0x8006);
    struct HauntLessonMemo memo = {0};
    u32 savedType = sSelectionType;
    bool32 found = FALSE;
    u32 i, boxId;

    sSelectionType = selectionType;
    for (i = 0; i < PARTY_SIZE && !found; i++)
        found = IsSelectableSlot(&gPlayerParty[i].box, selectionType, trainer, &memo);
    for (boxId = 0; boxId < TOTAL_BOXES_COUNT && !found; boxId++)
        for (i = 0; i < IN_BOX_COUNT && !found; i++)
            found = IsSelectableSlot(GetBoxedMonPtr(boxId, i), selectionType, trainer, &memo);
    sSelectionType = savedType;
    return found;
}

bool32 HasHauntLessonPupil(u8 characterId)
{
    u16 savedTrainer = gSpecialVar_0x8006;
    bool32 found;

    gSpecialVar_0x8006 = characterId;
    found = HasSelectableMon(SELECT_PC_MON_HAUNT_LESSON);
    gSpecialVar_0x8006 = savedTrainer;
    return found;
}

// checkboxmonselectable SELECT_PC_MON_*: VAR_RESULT is TRUE if a POKéMON can be picked in that mode.
void CheckBoxMonSelectable(struct ScriptContext *ctx)
{
    u32 selectionType = ScriptReadByte(ctx);

    gSpecialVar_Result = selectionType < ARRAY_COUNT(sPcMonSelectionTypes) && HasSelectableMon(selectionType);
}
#endif

static u32 CanMonDeleteMove(struct BoxPokemon *boxmon)
{
    if (GetBoxMonData(boxmon, MON_DATA_IS_EGG))
        return INVALID_MON;
    if (GetBoxMonData(boxmon, MON_DATA_MOVE2) == MOVE_NONE) // Only has One move
        return INVALID_MON;
    return VALID_MON;
}

static u32 CanMonLearnMove(struct BoxPokemon *boxmon)
{
    if (GetBoxMonData(boxmon, MON_DATA_IS_EGG))
        return CANNOT_LEARN_MOVE_IS_EGG;
    if (BoxMonKnowsMove(boxmon, gSpecialVar_0x8005))
        return ALREADY_KNOWS_MOVE;
    if (CanLearnTeachableMove(GetBoxMonData(boxmon, MON_DATA_SPECIES), gSpecialVar_0x8005))
        return VALID_MON;
    return CANNOT_LEARN_MOVE;
}

static const u16 sPLATutorLearnsets[][2] =
{
    {SPECIES_HITMONTOP,         MOVE_VICTORY_DANCE},
    {SPECIES_BRELOOM,           MOVE_VICTORY_DANCE},
    {SPECIES_SPINDA,            MOVE_VICTORY_DANCE},
    {SPECIES_LUDICOLO,          MOVE_VICTORY_DANCE},
    {SPECIES_BELLOSSOM,         MOVE_VICTORY_DANCE},

    {SPECIES_GLALIE,            MOVE_MOUNTAIN_GALE},
    {SPECIES_MAMOSWINE,         MOVE_MOUNTAIN_GALE},
    {SPECIES_SANDSLASH_ALOLA,   MOVE_MOUNTAIN_GALE},
    {SPECIES_KINGLER,           MOVE_MOUNTAIN_GALE},
    {SPECIES_CRAWDAUNT,         MOVE_MOUNTAIN_GALE},
    {SPECIES_LAPRAS,            MOVE_MOUNTAIN_GALE},
    {SPECIES_FERALIGATR,        MOVE_MOUNTAIN_GALE},

    {SPECIES_BANETTE,           MOVE_BITTER_MALICE},
    {SPECIES_DUSCLOPS,          MOVE_BITTER_MALICE},
    {SPECIES_DUSKNOIR,          MOVE_BITTER_MALICE},
    {SPECIES_CORSOLA_GALAR,      MOVE_BITTER_MALICE},
    {SPECIES_CURSOLA,           MOVE_BITTER_MALICE},
    {SPECIES_GENGAR,            MOVE_BITTER_MALICE},
    {SPECIES_MOLTRES_GALAR,     MOVE_BITTER_MALICE},
    {SPECIES_MAROWAK_ALOLA,     MOVE_BITTER_MALICE},

    {SPECIES_RAPIDASH_GALAR,    MOVE_SPRINGTIDE_STORM},
    {SPECIES_MEGANIUM,          MOVE_SPRINGTIDE_STORM},
    {SPECIES_ALTARIA,           MOVE_SPRINGTIDE_STORM},
    {SPECIES_TOGETIC,           MOVE_SPRINGTIDE_STORM},
    {SPECIES_TOGEKISS,          MOVE_SPRINGTIDE_STORM},

    {SPECIES_CLEFABLE,          MOVE_LUNAR_BLESSING},
    {SPECIES_NIDOQUEEN,         MOVE_LUNAR_BLESSING},
    {SPECIES_LUNATONE,          MOVE_LUNAR_BLESSING},
    {SPECIES_URSARING,          MOVE_LUNAR_BLESSING},
    {SPECIES_URSALUNA,          MOVE_LUNAR_BLESSING},
    {SPECIES_URSALUNA_BLOODMOON, MOVE_LUNAR_BLESSING},
    {SPECIES_UMBREON,           MOVE_LUNAR_BLESSING},

    {SPECIES_ARTICUNO,          MOVE_BLEAKWIND_STORM},

    {SPECIES_ZAPDOS,            MOVE_WILDBOLT_STORM},

    {SPECIES_MOLTRES,           MOVE_SANDSEAR_STORM},

    {SPECIES_SHUCKLE,           MOVE_SHELTER},
    {SPECIES_BLASTOISE,         MOVE_SHELTER},
    {SPECIES_CLOYSTER,          MOVE_SHELTER},
    {SPECIES_TORKOAL,           MOVE_SHELTER},

    {SPECIES_XATU,              MOVE_ESPER_WING},
    {SPECIES_ARTICUNO_GALAR,    MOVE_ESPER_WING},
    {SPECIES_TOGETIC,           MOVE_ESPER_WING},
    {SPECIES_TOGEKISS,          MOVE_ESPER_WING},
    {SPECIES_LATIOS,            MOVE_ESPER_WING},
    {SPECIES_LATIAS,            MOVE_ESPER_WING},

    {SPECIES_GARDEVOIR,         MOVE_TAKE_HEART},
    {SPECIES_EEVEE,             MOVE_TAKE_HEART},
    {SPECIES_VAPOREON,          MOVE_TAKE_HEART},
    {SPECIES_JOLTEON,           MOVE_TAKE_HEART},
    {SPECIES_FLAREON,           MOVE_TAKE_HEART},
    {SPECIES_ESPEON,            MOVE_TAKE_HEART},
    {SPECIES_UMBREON,           MOVE_TAKE_HEART},
    {SPECIES_LEAFEON,           MOVE_TAKE_HEART},
    {SPECIES_GLACEON,           MOVE_TAKE_HEART},
    {SPECIES_SYLVEON,           MOVE_TAKE_HEART},
    {SPECIES_PICHU_SPIKY_EARED, MOVE_TAKE_HEART},
    {SPECIES_PIKACHU,           MOVE_TAKE_HEART},
    {SPECIES_RAICHU,            MOVE_TAKE_HEART},
    {SPECIES_RAICHU_ALOLA,      MOVE_TAKE_HEART},
    {SPECIES_CLEFAIRY,          MOVE_TAKE_HEART},
    {SPECIES_CLEFABLE,          MOVE_TAKE_HEART},
    {SPECIES_TOGEKISS,          MOVE_TAKE_HEART},
    {SPECIES_DRAGONITE,         MOVE_TAKE_HEART},
    {SPECIES_MEGANIUM,          MOVE_TAKE_HEART},
    {SPECIES_MEW ,              MOVE_TAKE_HEART},
    {SPECIES_CELEBI,            MOVE_TAKE_HEART},

    {SPECIES_ALAKAZAM,          MOVE_MYSTICAL_POWER},
    {SPECIES_MEDICHAM,          MOVE_MYSTICAL_POWER},
    {SPECIES_ESPEON,            MOVE_MYSTICAL_POWER},
    {SPECIES_XATU,              MOVE_MYSTICAL_POWER},
    {SPECIES_SLOWKING,          MOVE_MYSTICAL_POWER},
    {SPECIES_SLOWKING_GALAR,    MOVE_MYSTICAL_POWER},

    {SPECIES_SWAMPERT,          MOVE_WAVE_CRASH},
    {SPECIES_DRAGONAIR,          MOVE_WAVE_CRASH},
    {SPECIES_DRAGONITE,         MOVE_WAVE_CRASH},
    {SPECIES_KINGLER,           MOVE_WAVE_CRASH},
    {SPECIES_CRAWDAUNT,         MOVE_WAVE_CRASH},
    {SPECIES_SHARPEDO,          MOVE_WAVE_CRASH},
    {SPECIES_KABUTOPS,          MOVE_WAVE_CRASH},
    {SPECIES_FERALIGATR,        MOVE_WAVE_CRASH},
    {SPECIES_GYARADOS,          MOVE_WAVE_CRASH},
    {SPECIES_WALREIN,           MOVE_WAVE_CRASH},
    {SPECIES_QUAGSIRE,           MOVE_WAVE_CRASH},
    {SPECIES_MANTINE,            MOVE_WAVE_CRASH},
    {SPECIES_RELICANTH,         MOVE_WAVE_CRASH},

    {SPECIES_SHUCKLE,           MOVE_POWER_SHIFT},
    {SPECIES_ALAKAZAM,          MOVE_POWER_SHIFT},
    {SPECIES_GARDEVOIR,         MOVE_POWER_SHIFT},
    {SPECIES_GALLADE,            MOVE_POWER_SHIFT},
    {SPECIES_MEDICHAM,          MOVE_POWER_SHIFT},
    {SPECIES_SLOWBRO,           MOVE_POWER_SHIFT},
    {SPECIES_SLOWBRO_GALAR,     MOVE_POWER_SHIFT},
};

static u32 CanMonLearnPLAMove(struct BoxPokemon *boxmon)
{
    u16 species;
    u16 move;
    u32 i;

    if (GetBoxMonData(boxmon, MON_DATA_IS_EGG))
        return CANNOT_LEARN_MOVE_IS_EGG;
    if (BoxMonKnowsMove(boxmon, gSpecialVar_0x8005))
        return ALREADY_KNOWS_MOVE;

    species = GetBoxMonData(boxmon, MON_DATA_SPECIES);
    move = gSpecialVar_0x8005;

    for (i = 0; i < ARRAY_COUNT(sPLATutorLearnsets); i++)
    {
        if (sPLATutorLearnsets[i][0] == species && sPLATutorLearnsets[i][1] == move)
            return VALID_MON;
    }
    return CANNOT_LEARN_MOVE;
}

u32 IsBoxMonExcluded(struct BoxPokemon *boxmon)
{
#if IS_WAYFARER
    // The same rule, without a stat calculation for every box icon.
    if (IsBoxMonFaintedInNuzlocke(boxmon))
        return TRUE;
#else
    struct Pokemon mon = {0};
    BoxMonToMon(boxmon, &mon);

    if ((IsNuzlockeActive() || IsNuzlockeEasyActive()) && GetMonData(&mon, MON_DATA_HP) == 0 && GetMonData(&mon, MON_DATA_IS_EGG) == FALSE)
        return TRUE;
#endif

    return sPcMonSelectionTypes[sSelectionType].isMonInvalid(boxmon);
}

bool32 CanBoxMonBeSelected(struct BoxPokemon *boxmon)
{
    if (!sPcMonSelectionTypes[sSelectionType].isStrict)
        return TRUE;
    return !IsBoxMonExcluded(boxmon);
}

static void Task_ChooseBoxMon(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        ChooseMonFromStorage();
        DestroyTask(taskId);
    }
}

// Used as a script special for showing a box mon to various npcs (e.g. in-game trades, move deleter)
void ChooseBoxMon(struct ScriptContext *ctx)
{
    sSelectionType = ScriptReadByte(ctx);
    if (!OW_CHOOSE_FROM_PC_AND_PARTY)
    {
        sPcMonSelectionTypes[sSelectionType].partyMonBackup();
        return;
    }
    LockPlayerFieldControls();
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_ChooseBoxMon, 10);
    if (sPcMonSelectionTypes[sSelectionType].postSelectionScript)
    {
        ctx->scriptPtr++;
        ScriptCall(ctx, sPcMonSelectionTypes[sSelectionType].postSelectionScript);
    }
}

enum LearnMoveState
{
    LEARN_MOVE_END,

    MON_CAN_LEARN, //Start

    LEARN_MOVE,

    ASK_REPLACEMENT_1,
    ASK_REPLACEMENT_2,
    ASK_REPLACEMENT_3,

    REFUSE_REPLACE_1,
    REFUSE_REPLACE_2,
    REFUSE_REPLACE_3,

    WANT_REPLACE_1,
    WANT_REPLACE_2,
    WANT_REPLACE_3, //Return from Summary screen

    LEARNED_MOVE_1,
    LEARNED_MOVE_2,

    FORGOT_MOVE_1,

    REPLACE_MOVE_1,

    DID_NOT_LEARN_1,
};

static struct BoxPokemon *LearnMove_GetBoxMonFromTaskData(u8 partyIndex)
{
    struct BoxPokemon *boxmon;
    if (partyIndex == PC_MON_CHOSEN)
        boxmon = GetBoxedMonPtr(gSpecialVar_MonBoxId, gSpecialVar_MonBoxPos);
    else
        boxmon = &(gPlayerParty[partyIndex].box);
    return boxmon;
}

#define state         gTasks[taskId].data[0]
#define partyIndex    gTasks[taskId].data[1]
#define move          gTasks[taskId].data[2]
// MoveLearnUI does not contain a waitMessage function and LearnMove assumes the calling task will wait when a printer is active
// Remember to update Task_LearnMove is you wish to change to an explicit waitMessage system
s32 LearnMove(const struct MoveLearnUI *ui, u8 taskId)
{
    struct BoxPokemon *boxmon = LearnMove_GetBoxMonFromTaskData(partyIndex);
    switch (state)
    {
    case MON_CAN_LEARN:
        GetBoxMonNickname(boxmon, gStringVar1);
        StringCopy(gStringVar2, GetMoveName(move));
        gSpecialVar_Result = FALSE;
        switch (IsBoxMonExcluded(boxmon))
        {
        case VALID_MON:
            return LEARN_MOVE;
        case ALREADY_KNOWS_MOVE:
            ui->printMessage(gText_PkmnAlreadyKnows);
            return LEARN_MOVE_END;
        case CANNOT_LEARN_MOVE_IS_EGG:
        case CANNOT_LEARN_MOVE:
        default:
            ui->printMessage(gText_PkmnCantLearnMove);
            return LEARN_MOVE_END;
        }
    case LEARN_MOVE:
        if (GiveMoveToBoxMon(boxmon, move) != MON_HAS_MAX_MOVES)
            return LEARNED_MOVE_1;
        else
            return ASK_REPLACEMENT_1;
    case ASK_REPLACEMENT_1:
        GetBoxMonNickname(boxmon, gStringVar1);
        StringCopy(gStringVar2, GetMoveName(move));
        ui->printMessage(gText_PkmnNeedsToReplaceMove);
        return ASK_REPLACEMENT_2;
    case ASK_REPLACEMENT_2:
        ui->askConfirmation();
        return ASK_REPLACEMENT_3;
    case ASK_REPLACEMENT_3:
        switch (ui->waitConfirmation())
        {
        case 0: // Yes
            return WANT_REPLACE_1;
        case 1: // No
        case MENU_B_PRESSED:
            return REFUSE_REPLACE_1;
        }
        return state;
    case REFUSE_REPLACE_1:
        StringCopy(gStringVar2, GetMoveName(move));
        ui->printMessage(gText_StopLearningMove2);
        return REFUSE_REPLACE_2;
    case REFUSE_REPLACE_2:
        ui->askConfirmation();
        return REFUSE_REPLACE_3;
    case REFUSE_REPLACE_3:
        switch (ui->waitConfirmation())
        {
        case 0: // Yes
            return DID_NOT_LEARN_1;
        case 1: // No
        case MENU_B_PRESSED:
            return WANT_REPLACE_1;
        }
        return state;
    case WANT_REPLACE_1:
        ui->printMessage(gText_WhichMoveToForget);
        return WANT_REPLACE_2;
    case WANT_REPLACE_2:
        ui->showMoveList(taskId);
        return WANT_REPLACE_3;
    case WANT_REPLACE_3:
        if (GetMoveSlotToReplace() == MAX_MON_MOVES)
            return REFUSE_REPLACE_1;
        else
            return FORGOT_MOVE_1;
    case LEARNED_MOVE_1:
        GetBoxMonNickname(boxmon, gStringVar1);
        StringCopy(gStringVar2, GetMoveName(move));
        ui->printMessage(gText_PkmnLearnedMove4);
        return LEARNED_MOVE_2;
    case LEARNED_MOVE_2:
        gSpecialVar_Result = TRUE;
        ui->playFanfare(MUS_LEVEL_UP);
        return LEARN_MOVE_END;
    case FORGOT_MOVE_1:
        GetBoxMonNickname(boxmon, gStringVar1);
        StringCopy(gStringVar2, GetMoveName(GetBoxMonData(boxmon, MON_DATA_MOVE1 + GetMoveSlotToReplace())));
        ui->printMessage(gText_12PoofForgotMove);
        return REPLACE_MOVE_1;
    case REPLACE_MOVE_1:
    {
        u32 slot = GetMoveSlotToReplace();
        RemoveBoxMonPPBonus(boxmon, slot);
        u32 pp = GetMovePP(move);
        SetBoxMonData(boxmon, MON_DATA_MOVE1 + slot, &move);
        SetBoxMonData(boxmon, MON_DATA_PP1 + slot, &pp);
        GetBoxMonNickname(boxmon, gStringVar1);
        StringCopy(gStringVar2, GetMoveName(move));
        gSpecialVar_Result = TRUE;
        ui->printMessage(gText_PkmnLearnedMove4);
        return LEARN_MOVE_END;
    }
    case DID_NOT_LEARN_1:
        GetBoxMonNickname(boxmon, gStringVar1);
        StringCopy(gStringVar2, GetMoveName(move));
        gSpecialVar_Result = FALSE;
        ui->printMessage(gText_MoveNotLearned);
        return LEARN_MOVE_END;
    default:
        errorf("Unknown LearnMove state %d\nEnding move learning ...", state);
    case LEARN_MOVE_END:
        ui->endTask(taskId);
        return LEARN_MOVE_END;
    }
}

s32 GetLearnMoveStartState(void)
{
    return MON_CAN_LEARN;
}

//At the time of writing code for this, there was no prescribed way to make a task persist between scenes
//and I didn't want to implement one just for this, feel free to rewrite this if this has changed
s32 GetLearnMoveResumeAfterSummaryScreenState(void)
{
    return WANT_REPLACE_3;
}
#undef state
#undef partyIndex
#undef move
