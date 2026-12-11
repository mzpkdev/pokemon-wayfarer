#ifndef GUARD_NOTABLE_QUIZ_H
#define GUARD_NOTABLE_QUIZ_H

#include "fpmath.h"
#include "notable_trainers.h"
#include "constants/pokemon.h"

// The haunt Quiz (notable haunts spec, Quiz): three type-matchup questions about the trainer's
// aces at their current stage, built from the engine's type chart without randomness. Pure:
// the same aces always give the same questions, so a script rebuilds the quiz on every call
// and nothing is held in RAM between talks. Wayfarer only.

#define NOTABLE_QUIZ_QUESTIONS 3
#define NOTABLE_QUIZ_OPTIONS   4

enum NotableQuizTemplate
{
    NOTABLE_QUIZ_WEAKNESS,   // "What type hits {ACE} super effectively?" (2 or more)
    NOTABLE_QUIZ_RESISTANCE, // "What does {ACE}'s type resist?" (above 0, below 1)
    NOTABLE_QUIZ_IMMUNITY,   // "Which move type can't touch {ACE}?" (0)
    NOTABLE_QUIZ_TEMPLATE_COUNT,
};

// An ace as the quiz sees it: its current species and the ability a notable battle gives it.
struct NotableQuizAce
{
    u16 species;
    u16 ability;
};

struct NotableQuizQuestion
{
    u16 species;                              // the question's ace, at its current species
    u16 ability;                              // and its ability in battle
    u8 template;                              // enum NotableQuizTemplate
    u8 answer;                                // enum Type
    u8 options[NOTABLE_QUIZ_OPTIONS];         // enum Type, in chart order, the answer among them
    u8 answerIndex;                           // the answer's place in options
};

struct NotableQuiz
{
    struct NotableQuizQuestion questions[NOTABLE_QUIZ_QUESTIONS];
};

// An attacking type's multiplier against an ace: the chart's entries for each of its types,
// multiplied (a pure type counts once), then 0 when its ability makes it immune to the type
// (Levitate, Flash Fire, Volt Absorb, Water Absorb, Sap Sipper and the like; Wonder Guard to every
// type that isn't super effective), so every question is true in battle. ABILITY_NONE reads the
// chart alone. Held items and moves with special matchups play no part. Types are the species'
// in-game ones, so with the Fairy type turned off (challenge settings) the pre-Fairy typings apply
// and FAIRY is never an answer or an option.
uq4_12_t GetNotableQuizMultiplier(u16 species, u16 ability, enum Type attackType);
// The ability a notable battle gives the species: the authored one if it can have it, else its first.
u16 GetNotableQuizAceAbility(u16 species, u16 authoredAbility);
// Builds the quiz from three aces (the ace list repeated to three, step 1). FALSE on an invalid
// species.
bool32 BuildNotableQuizFromAces(const struct NotableQuizAce aces[NOTABLE_QUIZ_QUESTIONS], struct NotableQuiz *quiz);
// The trainer's aces on their current team at world progress, in battle order, repeated to three,
// each with its battle ability. With no ace on the team, the signature POKéMON. FALSE if the
// snapshot can't be resolved.
bool32 GetNotableQuizAces(const struct NotableTrainer *trainer, u32 worldProgress, struct NotableQuizAce aces[NOTABLE_QUIZ_QUESTIONS]);
bool32 BuildNotableQuiz(const struct NotableTrainer *trainer, u32 worldProgress, struct NotableQuiz *quiz);
// The question template's line, with {STR_VAR_3} for {ACE}.
const u8 *GetNotableQuizTemplateText(u32 template);

// The quest fallback (notable haunts spec, Rewards and claims and Prize money): what a win over the
// trainer would pay right now, 4 x their signature POKéMON's level (the team level at their
// current TR) x the money rate of their own League encounter's class (their first encounter
// alias), doubled for a double-battle trainer, on the snapshot basis. 0 for an unknown trainer.
u32 NotableHaunts_GetPrizeMoney(const struct NotableTrainer *trainer, u32 worldProgress);

// Script specials. The trainer is the character in VAR_0x8004 (the talk's convention) and the
// world progress is GetTrainerRating().
// special NotableQuiz_PrepareQuestion: question VAR_0x8005 (0-2). Buffers its line into
// gStringVar4 ({ACE} in STR_VAR_3) and pushes its four options, in chart order with ids 0-3,
// onto the dynamic multichoice stack for dynmultistack (shouldSort FALSE), which frees them.
// VAR_RESULT is TRUE when the question is ready; FALSE (nothing pushed, gStringVar4 empty) for an
// unknown trainer or question, or no memory for the options, and the script ends the quiz.
void NotableQuiz_PrepareQuestion(void);
// specialvar VAR_RESULT, NotableQuiz_IsAnswerCorrect: TRUE if option VAR_0x8006 of question
// VAR_0x8005 is the answer.
bool8 NotableQuiz_IsAnswerCorrect(void);
// special NotableHaunts_BufferPrizeMoney: the fallback for the character in VAR_0x8004, as
// digits into STR_VAR_1, for the system line that names the amount.
void NotableHaunts_BufferPrizeMoney(void);

#endif // GUARD_NOTABLE_QUIZ_H
