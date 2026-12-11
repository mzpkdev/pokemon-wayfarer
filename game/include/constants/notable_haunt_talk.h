#ifndef GUARD_CONSTANTS_NOTABLE_HAUNT_TALK_H
#define GUARD_CONSTANTS_NOTABLE_HAUNT_TALK_H

// The talk flow at a haunt (notable haunts spec, Talk flow). Plain defines, so event scripts can use them.

// The runtime objects of the haunt on the current map: the placed trainer and their buddy POKéMON. They sit in the
// free local ids between the walkers' talk ace (0xFA) and the NPC follower (0xFD); see wayfarer_walkers.h.
#define LOCALID_NOTABLE_HAUNT_TRAINER 0xFB
#define LOCALID_NOTABLE_HAUNT_BUDDY   0xFC

// What a talk's second step is (NotableHaunt_PrepareTalk's result).
#define HAUNT_TALK_NONE     0   // no placed trainer here: the script ends
#define HAUNT_TALK_PROPOSAL 1   // the quest is open this placement: ASK, the proposal, YES / NO
#define HAUNT_TALK_QUIRK    2   // the quest has paid out (or can't be given now): QUIRK
#define HAUNT_TALK_SHOW     3   // Catch me one, asked: the showing (or NOT_READY with none to show)

// The voice bits a haunt script buffers with NotableHaunt_BufferVoice (in VAR_0x8006).
#define HAUNT_VOICE_ASK       0
#define HAUNT_VOICE_YES       1
#define HAUNT_VOICE_NO        2
#define HAUNT_VOICE_NOT_READY 3
#define HAUNT_VOICE_PRAISE    4
#define HAUNT_VOICE_QUIRK     5
#define HAUNT_VOICE_GIFT      6   // {ITEM}: the reward item the trainer gives next
#define HAUNT_VOICE_COUNT     7

// What a completed quest pays next (NotableHaunt_PrepareReward's result; spec "Rewards and claims").
#define HAUNT_REWARD_ITEM   0   // the next reward-pool entry, an item, through GIFT
#define HAUNT_REWARD_LESSON 1   // the next reward-pool entry, a lesson from the trainer's move pool
#define HAUNT_REWARD_MONEY  2   // the fallback: the pool is used up or its next entry is still gated

// The Quiz's questions (NOTABLE_QUIZ_QUESTIONS in notable_quiz.h).
#define HAUNT_QUIZ_QUESTIONS 3

// Where a haunt quest keeps the talk's trainer and haunt (VAR_0x8004 and VAR_0x8005) while a pick screen, a battle
// or the reward borrows those.
#define VAR_HAUNT_CHARACTER VAR_0x800A
#define VAR_HAUNT_NUMBER    VAR_0x800B

#endif // GUARD_CONSTANTS_NOTABLE_HAUNT_TALK_H
