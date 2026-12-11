#include "global.h"
#include "data.h"
#include "event_data.h"
#include "notable_quiz.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "battle_main.h"
#include "list_menu.h"
#include "malloc.h"
#include "script_menu.h"
#include "string_util.h"
#include "trainer_rating.h"
#include "test/test.h"
#include "constants/notable_trainers.h"
#include "constants/species.h"
#include "constants/trainers.h"

#if IS_WAYFARER

// Notable haunts spec, Quiz. Golden questions from the worked examples: each row is an ace, a
// template, the answer, and the four options in chart order.

struct QuizRow
{
    u16 species;
    u8 template;
    u8 answer;
    u8 options[NOTABLE_QUIZ_OPTIONS];
};

// New games start with the Fairy type on (new_game.c); a test save starts with it off.
static void UseFairyTypes(bool32 on)
{
    gSaveBlock3Ptr->challengeSettings.tx_Mode_Fairy_Types = on;
}

static void ExpectQuestion(const struct NotableQuiz *quiz, u32 i, const struct QuizRow *row)
{
    const struct NotableQuizQuestion *question = &quiz->questions[i];
    u32 j;

    EXPECT_EQ(question->species, row->species);
    EXPECT_EQ(question->template, row->template);
    EXPECT_EQ(question->answer, row->answer);
    for (j = 0; j < NOTABLE_QUIZ_OPTIONS; j++)
        EXPECT_EQ(question->options[j], row->options[j]);
    EXPECT_EQ(question->options[question->answerIndex], row->answer);
}

static void ExpectTrainerQuiz(u32 characterId, u32 worldProgress, const struct QuizRow rows[NOTABLE_QUIZ_QUESTIONS])
{
    struct NotableQuiz quiz;
    u32 i;

    EXPECT(BuildNotableQuiz(GetNotableTrainerById(characterId), worldProgress, &quiz));
    for (i = 0; i < NOTABLE_QUIZ_QUESTIONS; i++)
        ExpectQuestion(&quiz, i, &rows[i]);
}

TEST("Notable quiz: Pewter Museum, Brock at world progress 20 asks three ONIX templates")
{
    UseFairyTypes(TRUE);
    static const struct QuizRow rows[] =
    {
        {SPECIES_ONIX, NOTABLE_QUIZ_WEAKNESS, TYPE_FIGHTING, {TYPE_NORMAL, TYPE_FIGHTING, TYPE_FLYING, TYPE_POISON}},
        {SPECIES_ONIX, NOTABLE_QUIZ_RESISTANCE, TYPE_NORMAL, {TYPE_NORMAL, TYPE_FIGHTING, TYPE_GROUND, TYPE_STEEL}},
        {SPECIES_ONIX, NOTABLE_QUIZ_IMMUNITY, TYPE_ELECTRIC, {TYPE_FIGHTING, TYPE_GROUND, TYPE_STEEL, TYPE_ELECTRIC}},
    };
    ExpectTrainerQuiz(NOTABLE_TRAINER_BROCK, 20, rows);
}

TEST("Notable quiz: Blue at world progress 80 asks ARCANINE, KADABRA and UMBREON")
{
    UseFairyTypes(TRUE);
    static const struct QuizRow rows[] =
    {
        {SPECIES_ARCANINE, NOTABLE_QUIZ_WEAKNESS, TYPE_GROUND, {TYPE_GROUND, TYPE_BUG, TYPE_STEEL, TYPE_FIRE}},
        {SPECIES_KADABRA, NOTABLE_QUIZ_RESISTANCE, TYPE_FIGHTING, {TYPE_FIGHTING, TYPE_BUG, TYPE_GHOST, TYPE_DARK}},
        {SPECIES_UMBREON, NOTABLE_QUIZ_IMMUNITY, TYPE_PSYCHIC, {TYPE_FIGHTING, TYPE_BUG, TYPE_PSYCHIC, TYPE_FAIRY}},
    };
    ExpectTrainerQuiz(NOTABLE_TRAINER_BLUE, 80, rows);
}

TEST("Notable quiz: Dojo back room, Sabrina's ESPEON has no immunity so question 3 asks its resistance")
{
    UseFairyTypes(TRUE);
    static const struct QuizRow rows[] =
    {
        {SPECIES_ESPEON, NOTABLE_QUIZ_WEAKNESS, TYPE_BUG, {TYPE_NORMAL, TYPE_FIGHTING, TYPE_BUG, TYPE_PSYCHIC}},
        {SPECIES_KADABRA, NOTABLE_QUIZ_RESISTANCE, TYPE_FIGHTING, {TYPE_FIGHTING, TYPE_BUG, TYPE_GHOST, TYPE_DARK}},
        {SPECIES_ESPEON, NOTABLE_QUIZ_RESISTANCE, TYPE_FIGHTING, {TYPE_FIGHTING, TYPE_BUG, TYPE_GHOST, TYPE_DARK}},
    };
    ExpectTrainerQuiz(NOTABLE_TRAINER_SABRINA, 80, rows);
}

TEST("Notable quiz: Dojo back room, Will's dual-typed aces")
{
    UseFairyTypes(TRUE);
    static const struct QuizRow rows[] =
    {
        {SPECIES_GARDEVOIR, NOTABLE_QUIZ_WEAKNESS, TYPE_POISON, {TYPE_FIGHTING, TYPE_POISON, TYPE_PSYCHIC, TYPE_DRAGON}},
        {SPECIES_SLOWBRO, NOTABLE_QUIZ_RESISTANCE, TYPE_FIGHTING, {TYPE_FIGHTING, TYPE_BUG, TYPE_GHOST, TYPE_GRASS}},
        {SPECIES_XATU, NOTABLE_QUIZ_IMMUNITY, TYPE_GROUND, {TYPE_GROUND, TYPE_ROCK, TYPE_GHOST, TYPE_ELECTRIC}},
    };
    ExpectTrainerQuiz(NOTABLE_TRAINER_WILL, 80, rows);
}

TEST("Notable quiz: Indigo Plateau, Misty's GYARADOS returns for its immunity with a neutral filler")
{
    UseFairyTypes(TRUE);
    static const struct QuizRow rows[] =
    {
        {SPECIES_GYARADOS, NOTABLE_QUIZ_WEAKNESS, TYPE_ROCK, {TYPE_FIGHTING, TYPE_GROUND, TYPE_ROCK, TYPE_BUG}},
        {SPECIES_STARMIE, NOTABLE_QUIZ_RESISTANCE, TYPE_FIGHTING, {TYPE_FIGHTING, TYPE_BUG, TYPE_GHOST, TYPE_GRASS}},
        {SPECIES_GYARADOS, NOTABLE_QUIZ_IMMUNITY, TYPE_GROUND, {TYPE_NORMAL, TYPE_GROUND, TYPE_ROCK, TYPE_ELECTRIC}},
    };
    ExpectTrainerQuiz(NOTABLE_TRAINER_MISTY, 80, rows);
}

TEST("Notable quiz: the same aces always ask the same questions")
{
    UseFairyTypes(TRUE);
    struct NotableQuiz first, second;

    EXPECT(BuildNotableQuiz(GetNotableTrainerById(NOTABLE_TRAINER_BLUE), 80, &first));
    EXPECT(BuildNotableQuiz(GetNotableTrainerById(NOTABLE_TRAINER_BLUE), 80, &second));
    EXPECT_EQ(memcmp(&first, &second, sizeof(first)), 0);
}

TEST("Notable quiz: multipliers multiply both types and count a pure type once")
{
    UseFairyTypes(TRUE);
    EXPECT_EQ(GetNotableQuizMultiplier(SPECIES_ONIX, TYPE_WATER), UQ_4_12(4.0));
    EXPECT_EQ(GetNotableQuizMultiplier(SPECIES_ONIX, TYPE_ELECTRIC), 0);
    EXPECT_EQ(GetNotableQuizMultiplier(SPECIES_ONIX, TYPE_POISON), UQ_4_12(0.25));
    EXPECT_EQ(GetNotableQuizMultiplier(SPECIES_ESPEON, TYPE_BUG), UQ_4_12(2.0));
    EXPECT_EQ(GetNotableQuizMultiplier(SPECIES_GARDEVOIR, TYPE_DRAGON), 0);
}

TEST("Notable quiz: a lone pure Normal ace asks its weakness, its immunity, then repeats question 1")
{
    UseFairyTypes(TRUE);
    static const u16 aces[] = {SPECIES_RATTATA, SPECIES_RATTATA, SPECIES_RATTATA};
    struct NotableQuiz quiz;

    EXPECT(BuildNotableQuizFromAces(aces, &quiz));
    EXPECT_EQ(quiz.questions[0].template, NOTABLE_QUIZ_WEAKNESS);
    EXPECT_EQ(quiz.questions[0].answer, TYPE_FIGHTING);
    EXPECT_EQ(quiz.questions[1].template, NOTABLE_QUIZ_IMMUNITY);
    EXPECT_EQ(quiz.questions[1].answer, TYPE_GHOST);
    EXPECT_EQ(memcmp(&quiz.questions[2], &quiz.questions[0], sizeof(quiz.questions[0])), 0);
}

TEST("Notable quiz: a lone ace with no immunity takes its next unused weakness")
{
    UseFairyTypes(TRUE);
    static const u16 aces[] = {SPECIES_ESPEON, SPECIES_ESPEON, SPECIES_ESPEON};
    struct NotableQuiz quiz;

    EXPECT(BuildNotableQuizFromAces(aces, &quiz));
    EXPECT_EQ(quiz.questions[0].template, NOTABLE_QUIZ_WEAKNESS);
    EXPECT_EQ(quiz.questions[0].answer, TYPE_BUG);
    EXPECT_EQ(quiz.questions[1].template, NOTABLE_QUIZ_RESISTANCE);
    EXPECT_EQ(quiz.questions[1].answer, TYPE_FIGHTING);
    // Weakness is first in the order with an answer left: BUG is used, GHOST is next.
    EXPECT_EQ(quiz.questions[2].template, NOTABLE_QUIZ_WEAKNESS);
    EXPECT_EQ(quiz.questions[2].answer, TYPE_GHOST);
}

TEST("Notable quiz: with the Fairy type off, GARDEVOIR is pure Psychic and FAIRY is never offered")
{
    struct NotableQuiz quiz;
    u32 i, j;

    UseFairyTypes(FALSE);
    EXPECT(BuildNotableQuiz(GetNotableTrainerById(NOTABLE_TRAINER_WILL), 80, &quiz));
    EXPECT_EQ(quiz.questions[0].species, SPECIES_GARDEVOIR);
    EXPECT_EQ(quiz.questions[0].answer, TYPE_BUG);
    EXPECT(BuildNotableQuiz(GetNotableTrainerById(NOTABLE_TRAINER_BLUE), 80, &quiz));
    for (i = 0; i < NOTABLE_QUIZ_QUESTIONS; i++)
        for (j = 0; j < NOTABLE_QUIZ_OPTIONS; j++)
            EXPECT_NE(quiz.questions[i].options[j], TYPE_FAIRY);
}

TEST("Notable quiz: an invalid ace builds nothing")
{
    UseFairyTypes(TRUE);
    static const u16 aces[] = {SPECIES_NONE, SPECIES_ONIX, SPECIES_ONIX};
    struct NotableQuiz quiz;

    EXPECT(!BuildNotableQuizFromAces(aces, &quiz));
    EXPECT(!BuildNotableQuiz(NULL, 80, &quiz));
}

static bool32 IsQuizType(enum Type type)
{
    return type != TYPE_NONE && type != TYPE_MYSTERY && type != TYPE_STELLAR && type < NUMBER_OF_MON_TYPES;
}

static u32 ChartIndex(enum Type type)
{
    return type > TYPE_MYSTERY ? type - 1 : type;
}

// Every species: every question has an answer, four distinct options in chart order, and only
// clearly wrong options, topped up with neutral ones only when there are fewer than three.
TEST("Notable quiz: every species gets answerable questions with clearly wrong options")
{
    UseFairyTypes(TRUE);
    u32 species;

    for (species = 1; species < NUM_SPECIES; species++)
    {
        u16 aces[NOTABLE_QUIZ_QUESTIONS] = {species, species, species};
        struct NotableQuiz quiz;
        u32 i, j;

        if (!IsSpeciesEnabled(species) || !IsQuizType(GetSpeciesType(species, 0)) || !IsQuizType(GetSpeciesType(species, 1)))
            continue;
        EXPECT(BuildNotableQuizFromAces(aces, &quiz));
        for (i = 0; i < NOTABLE_QUIZ_QUESTIONS; i++)
        {
            const struct NotableQuizQuestion *q = &quiz.questions[i];
            uq4_12_t answer = GetNotableQuizMultiplier(species, q->answer);
            u32 neutral = 0, clearlyWrong = 0;

            if (q->template == NOTABLE_QUIZ_WEAKNESS)
                EXPECT_GE(answer, UQ_4_12(2.0));
            else if (q->template == NOTABLE_QUIZ_RESISTANCE)
                EXPECT(answer > 0 && answer < UQ_4_12(1.0));
            else
                EXPECT_EQ(answer, 0);
            EXPECT_EQ(q->options[q->answerIndex], q->answer);
            for (j = 0; j < NOTABLE_QUIZ_OPTIONS; j++)
            {
                uq4_12_t m = GetNotableQuizMultiplier(species, q->options[j]);

                EXPECT(IsQuizType(q->options[j]));
                if (j > 0)
                    EXPECT_LT(ChartIndex(q->options[j - 1]), ChartIndex(q->options[j]));
                if (j == q->answerIndex)
                    continue;
                if (m == UQ_4_12(1.0))
                {
                    neutral++;
                    continue;
                }
                if (q->template == NOTABLE_QUIZ_WEAKNESS)
                    EXPECT_LT(m, UQ_4_12(1.0));
                else
                    EXPECT_GE(m, UQ_4_12(2.0));
                clearlyWrong++;
            }
            if (neutral > 0)
            {
                u32 available = 0;
                for (j = TYPE_NORMAL; j < NUMBER_OF_MON_TYPES; j++)
                {
                    uq4_12_t m = GetNotableQuizMultiplier(species, j);
                    if (!IsQuizType(j))
                        continue;
                    if (q->template == NOTABLE_QUIZ_WEAKNESS ? m < UQ_4_12(1.0) : m >= UQ_4_12(2.0))
                        available++;
                }
                EXPECT_EQ(clearlyWrong, available);
            }
        }
    }
}

// The quest fallback pays what a win would pay right now: the level of the last POKéMON the trainer
// brings (their signature, at the team level) times 4 times their class's rate.
static u32 GetLastBattleMemberLevel(const struct NotableTrainer *trainer, u32 worldProgress)
{
    struct NotableTrainerSnapshot snapshot;

    if (!ResolveNotableTrainerSnapshot(trainer, worldProgress, TRUE, &snapshot))
        return 0;
    return snapshot.members[snapshot.battleOrder[snapshot.teamSize - 1]].lvl;
}

// The class's money rate, 5 when it has none. Test builds carry the test trainer table, not the game's
// (gTrainers under TESTING), so the rate is read through the same lookup the ROM uses.
static u32 GetClassRate(u32 characterId)
{
    u16 encounter = GetNotableTrainerEncounterForCharacter(characterId);
    u32 rate = encounter != TRAINER_NONE ? gTrainerClasses[GetTrainerClassFromId(encounter)].money : 0;

    return rate != 0 ? rate : 5;
}

TEST("Notable quiz: prize money is 4 x the last member's level x the class rate, doubled for a double battle")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    const struct NotableTrainer *tateLiza = GetNotableTrainerById(NOTABLE_TRAINER_TATE_LIZA);

    UseFairyTypes(TRUE);
    EXPECT(!brock->isDoubleBattle);
    EXPECT_EQ(NotableHaunts_GetPrizeMoney(brock, 20), 4 * GetLastBattleMemberLevel(brock, 20) * GetClassRate(NOTABLE_TRAINER_BROCK));
    EXPECT_EQ(NotableHaunts_GetPrizeMoney(brock, 80), 4 * GetLastBattleMemberLevel(brock, 80) * GetClassRate(NOTABLE_TRAINER_BROCK));
    EXPECT_GT(NotableHaunts_GetPrizeMoney(brock, 80), NotableHaunts_GetPrizeMoney(brock, 20));
    EXPECT(tateLiza->isDoubleBattle);
    EXPECT_EQ(NotableHaunts_GetPrizeMoney(tateLiza, 40),
              2 * 4 * GetLastBattleMemberLevel(tateLiza, 40) * GetClassRate(NOTABLE_TRAINER_TATE_LIZA));
    EXPECT_EQ(NotableHaunts_GetPrizeMoney(NULL, 20), 0);
}

TEST("Notable quiz: the script specials buffer the question and check the answer")
{
    UseFairyTypes(TRUE);
    struct NotableQuiz quiz;
    u32 i;

    EXPECT(BuildNotableQuiz(GetNotableTrainerById(NOTABLE_TRAINER_BROCK), GetTrainerRating(), &quiz));
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BROCK;
    for (gSpecialVar_0x8005 = 0; gSpecialVar_0x8005 < NOTABLE_QUIZ_QUESTIONS; gSpecialVar_0x8005++)
    {
        const struct NotableQuizQuestion *question = &quiz.questions[gSpecialVar_0x8005];
        for (i = 0; i < NOTABLE_QUIZ_OPTIONS; i++)
        {
            gSpecialVar_0x8006 = i;
            EXPECT_EQ(NotableQuiz_IsAnswerCorrect(), i == question->answerIndex);
        }
        NotableQuiz_PrepareQuestion();
        EXPECT_EQ(StringCompare(gStringVar3, GetSpeciesName(question->species)), 0);
        EXPECT_NE(gStringVar4[0], EOS);
        EXPECT_EQ(MultichoiceDynamic_StackSize(), NOTABLE_QUIZ_OPTIONS);
        for (i = 0; i < NOTABLE_QUIZ_OPTIONS; i++)
        {
            struct ListMenuItem *item = MultichoiceDynamic_PeekElementAt(i);
            EXPECT_EQ(item->id, i);
            EXPECT_EQ(StringCompare(item->name, gTypesInfo[question->options[i]].name), 0);
            Free((void *)item->name); // as the menu does once it closes
        }
        MultichoiceDynamic_DestroyStack();
    }
    // Out of range: nothing buffered, never correct.
    gSpecialVar_0x8005 = NOTABLE_QUIZ_QUESTIONS;
    EXPECT(!NotableQuiz_IsAnswerCorrect());
    NotableQuiz_PrepareQuestion();
    EXPECT_EQ(gStringVar4[0], EOS);
    gSpecialVar_0x8004 = NOTABLE_TRAINER_NONE;
    gSpecialVar_0x8005 = 0;
    EXPECT(!NotableQuiz_IsAnswerCorrect());
}

#endif // IS_WAYFARER
