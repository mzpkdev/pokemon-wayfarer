#include "global.h"
#include "easy_chat.h"
#include "wayfarer_persistence.h"
#include "test/test.h"
#include "constants/easy_chat.h"

#if IS_WAYFARER

// .product/specs/league-free-exploration.md: the Easy Chat Events and Moves words are there from the
// start, so the Berry Master's wife's CHALLENGE CONTEST and SUPER HUSTLE phrases need no League win
// (CHALLENGE, HUSTLE and GREAT BATTLE's words were never gated).
TEST("League-free exploration: the Easy Chat Events and Moves words are unlocked before any League win")
{
    WayfarerInitPersistentState();
    EXPECT(!HasAnyRegionGameClear());

    EXPECT_GT(EasyChat_GetNumWordsInGroup(EC_GROUP_EVENTS), 0);
    EXPECT_GT(EasyChat_GetNumWordsInGroup(EC_GROUP_MOVE_1), 0);
    EXPECT_GT(EasyChat_GetNumWordsInGroup(EC_GROUP_MOVE_2), 0);
    EXPECT(IsEasyChatAnswerUnlocked(EC_WORD_CONTEST));
    EXPECT(IsEasyChatAnswerUnlocked(EC_WORD_SUPER));
}

#endif
