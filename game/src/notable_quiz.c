#include "global.h"
#include "battle_main.h"
#include "data.h"
#include "event_data.h"
#include "generational_changes.h"
#include "list_menu.h"
#include "malloc.h"
#include "notable_quiz.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "script_menu.h"
#include "string_util.h"
#include "trainer_party_scaling.h"
#include "trainer_rating.h"
#include "constants/abilities.h"
#include "constants/trainers.h"

#if IS_WAYFARER

// The eighteen battle types in the chart's order; TYPE_NONE, TYPE_MYSTERY and TYPE_STELLAR never appear.
static const u8 sQuizTypes[] =
{
    TYPE_NORMAL, TYPE_FIGHTING, TYPE_FLYING, TYPE_POISON, TYPE_GROUND, TYPE_ROCK,
    TYPE_BUG, TYPE_GHOST, TYPE_STEEL, TYPE_FIRE, TYPE_WATER, TYPE_GRASS,
    TYPE_ELECTRIC, TYPE_PSYCHIC, TYPE_ICE, TYPE_DRAGON, TYPE_DARK, TYPE_FAIRY,
};

// With the Fairy type turned off (the challenge settings), no POKéMON or move is Fairy, so it is
// never an answer or an option.
static bool32 IsQuizTypeInPlay(u32 type)
{
    return type != TYPE_FAIRY || gSaveBlock3Ptr->challengeSettings.tx_Mode_Fairy_Types != 0;
}

static const u8 sText_QuizWeakness[] = _("What type hits {STR_VAR_3}\nsuper effectively?");
static const u8 sText_QuizResistance[] = _("What does {STR_VAR_3}'s type\nresist?");
static const u8 sText_QuizImmunity[] = _("Which move type can't touch\n{STR_VAR_3}?");

static const u8 *const sQuizTemplateTexts[NOTABLE_QUIZ_TEMPLATE_COUNT] =
{
    [NOTABLE_QUIZ_WEAKNESS] = sText_QuizWeakness,
    [NOTABLE_QUIZ_RESISTANCE] = sText_QuizResistance,
    [NOTABLE_QUIZ_IMMUNITY] = sText_QuizImmunity,
};

// Abilities that make a POKéMON immune to every move of one type, as CanAbilityAbsorbMove and the
// grounding check (Levitate) apply them in battle.
static bool32 DoesAbilityBlockType(u16 ability, enum Type type)
{
    switch (ability)
    {
    case ABILITY_LEVITATE:
    case ABILITY_EARTH_EATER:
        return type == TYPE_GROUND;
    case ABILITY_VOLT_ABSORB:
    case ABILITY_MOTOR_DRIVE:
        return type == TYPE_ELECTRIC;
    case ABILITY_LIGHTNING_ROD:
        return type == TYPE_ELECTRIC && GetConfig(B_REDIRECT_ABILITY_IMMUNITY) >= GEN_5;
    case ABILITY_WATER_ABSORB:
    case ABILITY_DRY_SKIN:
        return type == TYPE_WATER;
    case ABILITY_STORM_DRAIN:
        return type == TYPE_WATER && GetConfig(B_REDIRECT_ABILITY_IMMUNITY) >= GEN_5;
    case ABILITY_SAP_SIPPER:
        return type == TYPE_GRASS;
    case ABILITY_FLASH_FIRE:
    case ABILITY_WELL_BAKED_BODY:
        return type == TYPE_FIRE;
    default:
        return FALSE;
    }
}

uq4_12_t GetNotableQuizMultiplier(u16 species, u16 ability, enum Type attackType)
{
    enum Type type1 = GetSpeciesType(species, 0);
    enum Type type2 = GetSpeciesType(species, 1);
    uq4_12_t multiplier = gTypeEffectivenessTable[attackType][type1];

    if (type2 != type1)
        multiplier = uq4_12_multiply(multiplier, gTypeEffectivenessTable[attackType][type2]);
    if (DoesAbilityBlockType(ability, attackType))
        return 0;
    // Wonder Guard: only a super-effective move lands.
    if (ability == ABILITY_WONDER_GUARD && multiplier < UQ_4_12(2.0))
        return 0;
    return multiplier;
}

u16 GetNotableQuizAceAbility(u16 species, u16 authoredAbility)
{
    // The ability a notable battle gives the POKéMON (the scaled party path in battle_main.c):
    // the authored one when the species can have it, otherwise its first ability.
    return gSpeciesInfo[species].abilities[GetTrainerScalingAbility(species, authoredAbility, 0)];
}

static bool32 IsQuizAnswer(uq4_12_t multiplier, u32 template)
{
    switch (template)
    {
    case NOTABLE_QUIZ_WEAKNESS:
        return multiplier >= UQ_4_12(2.0);
    case NOTABLE_QUIZ_RESISTANCE:
        return multiplier > 0 && multiplier < UQ_4_12(1.0);
    case NOTABLE_QUIZ_IMMUNITY:
        return multiplier == 0;
    }
    return FALSE;
}

// Clearly wrong under the chart: resisted or immune for a weakness question, 2 or more otherwise.
// Immune types are never offered on a resistance question, nor resisted ones on an immunity one.
static bool32 IsClearlyWrongOption(uq4_12_t multiplier, u32 template)
{
    if (template == NOTABLE_QUIZ_WEAKNESS)
        return multiplier < UQ_4_12(1.0);
    return multiplier >= UQ_4_12(2.0);
}

// The first qualifying type in chart order whose bit isn't in usedMask; TYPE_NONE if none.
static u8 GetFirstQuizAnswer(const struct NotableQuizAce *ace, u32 template, u32 usedMask)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sQuizTypes); i++)
        if (IsQuizTypeInPlay(sQuizTypes[i]) && !(usedMask & (1u << sQuizTypes[i]))
         && IsQuizAnswer(GetNotableQuizMultiplier(ace->species, ace->ability, sQuizTypes[i]), template))
            return sQuizTypes[i];
    return TYPE_NONE;
}

static bool32 IsSameAce(const struct NotableQuizQuestion *question, const struct NotableQuizAce *ace)
{
    return question->species == ace->species && question->ability == ace->ability;
}

static bool32 WasAskedAbout(const struct NotableQuiz *quiz, u32 count, const struct NotableQuizAce *ace, u32 template)
{
    u32 i;

    for (i = 0; i < count; i++)
        if (IsSameAce(&quiz->questions[i], ace) && quiz->questions[i].template == template)
            return TRUE;
    return FALSE;
}

static u32 GetUsedAnswers(const struct NotableQuiz *quiz, u32 count, const struct NotableQuizAce *ace, u32 template)
{
    u32 i, mask = 0;

    for (i = 0; i < count; i++)
        if (IsSameAce(&quiz->questions[i], ace) && quiz->questions[i].template == template)
            mask |= 1u << quiz->questions[i].answer;
    return mask;
}

// Steps 5 and 6: three clearly wrong types in chart order, topped up with neutral ones, then the
// four options in chart order.
static void FillQuizOptions(struct NotableQuizQuestion *question)
{
    u32 i, chosen = 1u << question->answer, wrong = 0, count = 0;

    for (i = 0; i < ARRAY_COUNT(sQuizTypes) && wrong < NOTABLE_QUIZ_OPTIONS - 1; i++)
    {
        if (IsQuizTypeInPlay(sQuizTypes[i])
         && IsClearlyWrongOption(GetNotableQuizMultiplier(question->species, question->ability, sQuizTypes[i]), question->template))
        {
            chosen |= 1u << sQuizTypes[i];
            wrong++;
        }
    }
    for (i = 0; i < ARRAY_COUNT(sQuizTypes) && wrong < NOTABLE_QUIZ_OPTIONS - 1; i++)
    {
        if (IsQuizTypeInPlay(sQuizTypes[i]) && !(chosen & (1u << sQuizTypes[i]))
         && GetNotableQuizMultiplier(question->species, question->ability, sQuizTypes[i]) == UQ_4_12(1.0))
        {
            chosen |= 1u << sQuizTypes[i];
            wrong++;
        }
    }
    for (i = 0; i < ARRAY_COUNT(sQuizTypes) && count < NOTABLE_QUIZ_OPTIONS; i++)
    {
        if (chosen & (1u << sQuizTypes[i]))
        {
            if (sQuizTypes[i] == question->answer)
                question->answerIndex = count;
            question->options[count++] = sQuizTypes[i];
        }
    }
}

bool32 BuildNotableQuizFromAces(const struct NotableQuizAce aces[NOTABLE_QUIZ_QUESTIONS], struct NotableQuiz *quiz)
{
    u32 i, j;

    if (quiz == NULL)
        return FALSE;
    *quiz = (struct NotableQuiz){0};
    for (i = 0; i < NOTABLE_QUIZ_QUESTIONS; i++)
    {
        struct NotableQuizQuestion *question = &quiz->questions[i];
        const struct NotableQuizAce *ace = &aces[i];
        u8 order[NOTABLE_QUIZ_TEMPLATE_COUNT];
        u32 count = 0;
        bool32 found = FALSE;

        if (ace->species == SPECIES_NONE || ace->species >= NUM_SPECIES)
            return FALSE;
        // Step 3: the preferred template, then the others in the order 1, 2, 3.
        order[count++] = i;
        for (j = 0; j < NOTABLE_QUIZ_TEMPLATE_COUNT; j++)
            if (j != i)
                order[count++] = j;
        question->species = ace->species;
        question->ability = ace->ability;
        for (j = 0; j < NOTABLE_QUIZ_TEMPLATE_COUNT && !found; j++)
        {
            u8 answer = GetFirstQuizAnswer(ace, order[j], 0);
            if (answer != TYPE_NONE && !WasAskedAbout(quiz, i, ace, order[j]))
            {
                question->template = order[j];
                question->answer = answer;
                found = TRUE;
            }
        }
        // Every template with an answer was asked about this species: the first one in the same
        // order with an answer not used yet.
        for (j = 0; j < NOTABLE_QUIZ_TEMPLATE_COUNT && !found; j++)
        {
            u8 answer = GetFirstQuizAnswer(ace, order[j], GetUsedAnswers(quiz, i, ace, order[j]));
            if (answer != TYPE_NONE)
            {
                question->template = order[j];
                question->answer = answer;
                found = TRUE;
            }
        }
        if (!found)
        {
            // Only a lone ace with one weakness, one immunity and no resistance (a pure Normal type)
            // gets here: the question repeats question 1.
            if (i == 0)
                return FALSE;
            *question = quiz->questions[0];
            continue;
        }
        FillQuizOptions(question);
    }
    return TRUE;
}

bool32 GetNotableQuizAces(const struct NotableTrainer *trainer, u32 worldProgress, struct NotableQuizAce aces[NOTABLE_QUIZ_QUESTIONS])
{
    struct NotableTrainerSnapshot snapshot;
    u8 list[PARTY_SIZE];
    u32 i, count = 0;

    if (!ResolveNotableTrainerSnapshot(trainer, worldProgress, TRUE, &snapshot))
        return FALSE;
    for (i = 0; i < snapshot.teamSize; i++)
    {
        u32 slot = snapshot.battleOrder[i];
        if (trainer->aceMask & (1 << slot))
            list[count++] = slot;
    }
    if (count == 0)
        list[count++] = 0;
    for (i = 0; i < NOTABLE_QUIZ_QUESTIONS; i++)
    {
        const struct TrainerMon *member = &snapshot.members[list[i % count]];
        aces[i].species = member->species;
        aces[i].ability = GetNotableQuizAceAbility(member->species, member->ability);
    }
    return TRUE;
}

bool32 BuildNotableQuiz(const struct NotableTrainer *trainer, u32 worldProgress, struct NotableQuiz *quiz)
{
    struct NotableQuizAce aces[NOTABLE_QUIZ_QUESTIONS];

    if (!GetNotableQuizAces(trainer, worldProgress, aces))
        return FALSE;
    return BuildNotableQuizFromAces(aces, quiz);
}

const u8 *GetNotableQuizTemplateText(u32 template)
{
    if (template >= NOTABLE_QUIZ_TEMPLATE_COUNT)
        return NULL;
    return sQuizTemplateTexts[template];
}

u32 NotableHaunts_GetPrizeMoney(const struct NotableTrainer *trainer, u32 worldProgress)
{
    u16 encounter;
    s32 level;
    u32 rate;

    if (trainer == NULL || GetNotableTrainerById(trainer->characterId) != trainer)
        return 0;
    // The signature POKéMON is roster slot 1, always last in battle order.
    level = GetNotableTrainerTeamLevel(GetNotableTrainerRating(trainer, worldProgress)) + trainer->levelOffsets[0];
    if (level < 1)
        level = 1;
    if (level > MAX_LEVEL)
        level = MAX_LEVEL;
    encounter = GetNotableTrainerEncounterForCharacter(trainer->characterId);
    rate = encounter != TRAINER_NONE ? gTrainerClasses[GetTrainerClassFromId(encounter)].money : 0;
    if (rate == 0)
        rate = 5; // the engine's default for a class with no rate
    return 4 * level * rate * (trainer->isDoubleBattle ? 2 : 1);
}

static bool32 BuildScriptQuiz(struct NotableQuiz *quiz)
{
    return BuildNotableQuiz(GetNotableTrainerById(gSpecialVar_0x8004), GetTrainerRating(), quiz);
}

void NotableQuiz_PrepareQuestion(void)
{
    struct NotableQuiz quiz;
    const struct NotableQuizQuestion *question;
    u8 *names[NOTABLE_QUIZ_OPTIONS];
    u32 i;

    gStringVar4[0] = EOS;
    gSpecialVar_Result = FALSE;
    if (gSpecialVar_0x8005 >= NOTABLE_QUIZ_QUESTIONS || !BuildScriptQuiz(&quiz))
        return;
    question = &quiz.questions[gSpecialVar_0x8005];
    // The menu frees each name once it closes, so each is a heap copy, as dynmultipush makes. All
    // four or none: a short menu would shift the answer's place.
    for (i = 0; i < NOTABLE_QUIZ_OPTIONS; i++)
    {
        names[i] = Alloc(TYPE_NAME_LENGTH + 1);
        if (names[i] == NULL)
        {
            while (i-- > 0)
                Free(names[i]);
            return;
        }
        StringCopy(names[i], gTypesInfo[question->options[i]].name);
    }
    for (i = 0; i < NOTABLE_QUIZ_OPTIONS; i++)
    {
        struct ListMenuItem item = {.name = names[i], .id = i};
        MultichoiceDynamic_PushElement(item);
    }
    StringCopy(gStringVar3, GetSpeciesName(question->species));
    StringExpandPlaceholders(gStringVar4, sQuizTemplateTexts[question->template]);
    gSpecialVar_Result = TRUE;
}

bool8 NotableQuiz_IsAnswerCorrect(void)
{
    struct NotableQuiz quiz;

    if (gSpecialVar_0x8005 >= NOTABLE_QUIZ_QUESTIONS || !BuildScriptQuiz(&quiz))
        return FALSE;
    return gSpecialVar_0x8006 == quiz.questions[gSpecialVar_0x8005].answerIndex;
}

void NotableHaunts_BufferPrizeMoney(void)
{
    ConvertIntToDecimalStringN(gStringVar1, NotableHaunts_GetPrizeMoney(GetNotableTrainerById(gSpecialVar_0x8004), GetTrainerRating()),
                               STR_CONV_MODE_LEFT_ALIGN, 6);
}

#endif // IS_WAYFARER
