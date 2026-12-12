#ifndef GUARD_CONSTANTS_NOTABLE_HAUNT_TALK_H
#define GUARD_CONSTANTS_NOTABLE_HAUNT_TALK_H

// The talk flow at a haunt (notable haunts spec, Talk flow). Plain defines, so event scripts can use them.

// Egg sitting's NOTABLE_EGG_* results, which the haunt scripts read.
#include "constants/notable_egg.h"
#include "constants/notable_trade.h"

// The runtime objects of the haunt on the current map: the placed trainer and their buddy POKéMON. They sit in the
// free local ids between the walkers' talk ace (0xFA) and the NPC follower (0xFD); see wayfarer_walkers.h.
#define LOCALID_NOTABLE_HAUNT_TRAINER 0xFB
#define LOCALID_NOTABLE_HAUNT_BUDDY   0xFC

// What a talk's second step is (NotableHaunt_PrepareTalk's result).
#define HAUNT_TALK_NONE     0   // no placed trainer here: the script ends
#define HAUNT_TALK_PROPOSAL 1   // the quest is open this placement: ASK, the proposal, YES / NO
#define HAUNT_TALK_QUIRK    2   // the quest has paid out (or can't be given now): QUIRK
#define HAUNT_TALK_SHOW     3   // Catch me one, asked: the showing (or NOT_READY with none to show)
#define HAUNT_TALK_DONE     4   // the quest is done and its reward due (Lost something's find): the done line
#define HAUNT_TALK_GATE     5   // Handicap, the trainer no longer far enough ahead: the gate line, then QUIRK
#define HAUNT_TALK_CALLBACK 6   // Handicap, the trainer's one attempt spent: the callback, which sets the claim
#define HAUNT_TALK_OWED     7   // a reward that waited after the outcome: the outcome line again, then the reward
#define HAUNT_TALK_FOLLOW_UP 8  // a quest from an earlier meeting: NotableHaunt_GetFollowUp says which
#define HAUNT_TALK_NO_OFFER 9   // Wanted, nothing fair to offer: the no-offer line, NOT_READY, then BYE

// The follow-ups, in the order they take a talk (spec "Talk flow"; NotableHaunt_GetFollowUp's result).
#define HAUNT_FOLLOW_UP_NONE     0
#define HAUNT_FOLLOW_UP_DELIVERY 1   // Courier: the trainer is the active parcel's recipient, and their reward is ready
#define HAUNT_FOLLOW_UP_EGG      2   // Egg sitting: the trainer's egg is outstanding
#define HAUNT_FOLLOW_UP_TRAIL    3   // Courier: the trainer sent the active parcel, and its trail is unsaid

// Egg sitting's lines (NotableHaunt_BufferEggLine, VAR_0x8006).
#define HAUNT_EGG_LINE_RECEIVED   0   // system: {PLAYER} received an EGG.
#define HAUNT_EGG_LINE_TO_PC      1   // system: the party was full
#define HAUNT_EGG_LINE_ASK        2
#define HAUNT_EGG_LINE_HATCHED    3
#define HAUNT_EGG_LINE_STILL      4   // with YES / NO
#define HAUNT_EGG_LINE_TAKEN_BACK 5
#define HAUNT_EGG_LINE_EXPLAINED  6   // system
#define HAUNT_EGG_LINE_WHAT       7
#define HAUNT_EGG_LINE_GOOD_HANDS 8
#define HAUNT_EGG_LINE_COUNT      9

// Trade's own lines (spec "Trade"), by NotableHaunt_BufferTradeLine from VAR_0x8006.
#define HAUNT_TRADE_LINE_UNFAIR       0   // the trainer's: the value check refused the pick
#define HAUNT_TRADE_LINE_FUSED        1   // system: a fused POKéMON
#define HAUNT_TRADE_LINE_BAG_FULL     2   // system: no room in the Bag for its held item
#define HAUNT_TRADE_LINE_MAILBOX_FULL 3   // system: no room in the PC mailbox for its MAIL
#define HAUNT_TRADE_LINE_WANTED_OFFER 4   // Wanted's, after YES: the offer, {FILLER} for {WANTED}
#define HAUNT_TRADE_LINE_WANTED_NO_FAIR 5 // Wanted's, in the proposal's place: nothing fair to offer for {WANTED}
#define HAUNT_TRADE_LINE_COUNT        6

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

// Where a haunt quest keeps the talk's trainer and haunt: VAR_HAUNT_CHARACTER and VAR_HAUNT_NUMBER (constants/vars.h).

// Haunt walks and Lost something's search (notable haunts spec, "Walk with me", "By sea", "Lost something").

// What YES to a proposal does (NotableHaunt_AcceptQuest's result).
#define HAUNT_ACCEPT_ANSWERED  0   // the trainer's YES, then BYE
#define HAUNT_ACCEPT_WALK      1   // the trainer's YES, and the walk starts: no BYE
#define HAUNT_ACCEPT_NOT_READY 2   // a walk with no able POKéMON: the trainer's NOT_READY, then BYE

// What a warp or a map edge is to the walk in progress.
#define HAUNT_WALK_EXIT_NONE  0
#define HAUNT_WALK_EXIT_DONE  1   // the exit: the walk completes
#define HAUNT_WALK_EXIT_WRONG 2   // a wrong exit: "Giving up on the walk?"

// Talking to the walk's follower (NotableHaunt_PrepareWalkerTalk's result).
#define HAUNT_WALKER_NONE    0   // no haunt walk: the script ends
#define HAUNT_WALKER_GIVE_UP 1   // "Giving up on the walk?"
#define HAUNT_WALKER_SLEEP   2   // aboard at sea: the bed's question

// The exit sailor aboard, during a walk by sea (NotableHaunt_GetWalkAshore's result).
#define HAUNT_ASHORE_NONE    0   // no walk by sea, or nothing to it: going ashore as usual
#define HAUNT_ASHORE_DONE    1   // the ship's next port: the walk completes, then ashore
#define HAUNT_ASHORE_GIVE_UP 2   // the port the walk started from: "Giving up on the walk?"

#endif // GUARD_CONSTANTS_NOTABLE_HAUNT_TALK_H
