#ifndef GUARD_E2E_TEST_H
#define GUARD_E2E_TEST_H

#ifdef E2E_TESTING

#include "constants/field_move.h"

#define E2E_TEST_MAX_VARS 8
#define E2E_TEST_MAX_FLAGS 8
#define E2E_TEST_MAX_PARTY PARTY_SIZE
#define E2E_TEST_MAX_BAG_ITEMS 8
#define E2E_TEST_MAX_PC_SLOTS 8
#define E2E_TEST_MAX_PARTY_MENU_ACTIONS 8
#define E2E_TEST_LEAGUE_COUNT 3
#define E2E_TEST_LEAGUE_LINEUP_SIZE 5
#define E2E_TEST_FIELD_MESSAGE_TEXT_LENGTH 32
// Expanded field messages can span several text boxes. Keep the original short
// observation for ABI consumers that only need a prefix and expose this larger,
// finite buffer for exact dialogue contract tests.
#define E2E_TEST_FULL_FIELD_MESSAGE_TEXT_LENGTH 512
#define E2E_TEST_BATTLE_MESSAGE_TEXT_LENGTH 512
#define E2E_TEST_MAX_OBJECT_EVENTS OBJECT_EVENTS_COUNT
#define E2E_TEST_KEEP_MAP 0xFFFF
#define E2E_TEST_KEEP_COORDINATE INT16_MIN
#define E2E_TEST_KEEP_TEXT_SPEED 0xFF
// battleSpeed on the wire: 0 is the new game's default (2x), 1-3 set 1x-3x.
#define E2E_TEST_DEFAULT_BATTLE_SPEED 0

#define E2E_TEST_FULL_POCKET_ITEMS     (1 << 0)
#define E2E_TEST_FULL_POCKET_KEY_ITEMS (1 << 1)
#define E2E_TEST_FULL_POCKET_TM_HM     (1 << 2)
#define E2E_TEST_FULL_POCKET_BALLS     (1 << 3)
#define E2E_TEST_FULL_POCKET_MASK      (E2E_TEST_FULL_POCKET_ITEMS | E2E_TEST_FULL_POCKET_KEY_ITEMS | E2E_TEST_FULL_POCKET_TM_HM | E2E_TEST_FULL_POCKET_BALLS)

enum E2ETestStatus
{
    E2E_TEST_STATUS_IDLE,
    E2E_TEST_STATUS_PENDING,
    E2E_TEST_STATUS_RUNNING,
    E2E_TEST_STATUS_SUCCESS,
    E2E_TEST_STATUS_ERROR,
};

enum E2ETestCommand
{
    E2E_TEST_COMMAND_NONE,
    E2E_TEST_COMMAND_ARRANGE,
    E2E_TEST_COMMAND_START_WILD_BATTLE,
    E2E_TEST_COMMAND_SAVE,
    E2E_TEST_COMMAND_OBSERVE_REGION_MAP,
    E2E_TEST_COMMAND_OBSERVE_REGION_MAP_SECTION,
    E2E_TEST_COMMAND_WIN_BATTLE,
    E2E_TEST_COMMAND_OBSERVE_FLAG,
    E2E_TEST_COMMAND_WARP,
    E2E_TEST_COMMAND_LOSE_BATTLE,
    E2E_TEST_COMMAND_GIFT_STORAGE_CAPACITY,
    E2E_TEST_COMMAND_OBSERVE_VAR,
    E2E_TEST_COMMAND_SET_VAR,
    E2E_TEST_COMMAND_SET_TRAINER_RATING,
};

enum E2ETestCheckpoint
{
    E2E_TEST_CHECKPOINT_NONE,
    E2E_TEST_CHECKPOINT_BEDROOM_BEFORE_CLOCK,
    E2E_TEST_CHECKPOINT_NEW_BARK_AFTER_INTRO,
    E2E_TEST_CHECKPOINT_ELM_LAB_BEFORE_INTRO,
    E2E_TEST_CHECKPOINT_HOENN_BEFORE_RESCUE,
    E2E_TEST_CHECKPOINT_HOENN_FEMALE_BEFORE_RESCUE,
    E2E_TEST_CHECKPOINT_HOENN_BEFORE_POISON_WHITEOUT,
};

enum E2ETestArrangePhase
{
    E2E_TEST_ARRANGE_PHASE_NONE,
    E2E_TEST_ARRANGE_PHASE_VALIDATE,
    E2E_TEST_ARRANGE_PHASE_NEW_GAME,
    E2E_TEST_ARRANGE_PHASE_STATE,
    E2E_TEST_ARRANGE_PHASE_WARP,
    E2E_TEST_ARRANGE_PHASE_FIELD_READY,
};

enum E2ETestError
{
    E2E_TEST_ERROR_NONE,
    E2E_TEST_ERROR_COMMAND,
    E2E_TEST_ERROR_CHECKPOINT,
    E2E_TEST_ERROR_MAP,
    E2E_TEST_ERROR_COORDINATES,
    E2E_TEST_ERROR_FACING,
    E2E_TEST_ERROR_TEXT_SPEED,
    E2E_TEST_ERROR_VAR_COUNT,
    E2E_TEST_ERROR_VAR,
    E2E_TEST_ERROR_FLAG_COUNT,
    E2E_TEST_ERROR_FLAG,
    E2E_TEST_ERROR_PARTY_COUNT,
    E2E_TEST_ERROR_PARTY,
    E2E_TEST_ERROR_MOVE,
    E2E_TEST_ERROR_BAG_ITEM_COUNT,
    E2E_TEST_ERROR_BAG_ITEM,
    E2E_TEST_ERROR_SPECIES,
    E2E_TEST_ERROR_LEVEL,
    E2E_TEST_ERROR_ITEM_QUANTITY,
    E2E_TEST_ERROR_PC_SLOT_COUNT,
    E2E_TEST_ERROR_PC_BOX,
    E2E_TEST_ERROR_PC_SLOT,
    E2E_TEST_ERROR_BUSY,
    E2E_TEST_ERROR_FULL_POCKET_MASK,
    E2E_TEST_ERROR_SAVE,
    E2E_TEST_ERROR_CIRCUIT,
    E2E_TEST_ERROR_APPEARANCE,
    E2E_TEST_ERROR_BATTLE_SPEED,
};

enum E2ETestGamePhase
{
    E2E_TEST_GAME_PHASE_BOOT,
    E2E_TEST_GAME_PHASE_OVERWORLD,
    E2E_TEST_GAME_PHASE_DIALOGUE,
    E2E_TEST_GAME_PHASE_BATTLE,
};

enum E2ETestDialogueMessage
{
    E2E_TEST_DIALOGUE_NONE,
    E2E_TEST_DIALOGUE_UNKNOWN,
    E2E_TEST_DIALOGUE_FIELD_MOVE_USED,
    E2E_TEST_DIALOGUE_FIELD_MOVE_NEEDS_HM,
    E2E_TEST_DIALOGUE_FIELD_MOVE_NO_ELIGIBLE_MON,
    E2E_TEST_DIALOGUE_WANT_TO_USE_SURF,
    E2E_TEST_DIALOGUE_PLAYER_USED_SURF,
};

enum E2ETestFieldMoveResult
{
    E2E_TEST_FIELD_MOVE_SELECTED = FIELD_MOVE_USER_NO_ELIGIBLE_MON + 1,
};

enum E2ETestUiMode
{
    E2E_TEST_UI_OVERWORLD,
    E2E_TEST_UI_PAUSE_MENU,
    E2E_TEST_UI_DIALOGUE,
    E2E_TEST_UI_PARTY_MENU,
    E2E_TEST_UI_SUMMARY,
    E2E_TEST_UI_BATTLE,
    E2E_TEST_UI_CATCH_SWAP,
    E2E_TEST_UI_STORAGE,
    E2E_TEST_UI_TRAINER_CARD,
};

enum E2ETestLeagueStatus
{
    E2E_TEST_LEAGUE_LOCKED,
    E2E_TEST_LEAGUE_AVAILABLE,
    E2E_TEST_LEAGUE_CLEARED,
};

enum E2ETestTrainerCardState
{
    E2E_TEST_TRAINER_CARD_NONE,
    E2E_TEST_TRAINER_CARD_LOADING,
    E2E_TEST_TRAINER_CARD_FRONT,
    E2E_TEST_TRAINER_CARD_BACK,
    E2E_TEST_TRAINER_CARD_CIRCUIT,
};

enum E2ETestCatchSwapState
{
    E2E_TEST_CATCH_SWAP_NONE,
    E2E_TEST_CATCH_SWAP_PROMPT,
    E2E_TEST_CATCH_SWAP_CHOOSE_PARTY,
    E2E_TEST_CATCH_SWAP_RESOLVED,
};

enum E2ETestStorageUiState
{
    E2E_TEST_STORAGE_UI_NONE,
    E2E_TEST_STORAGE_UI_INITIALIZING,
    E2E_TEST_STORAGE_UI_PC_MENU,
    E2E_TEST_STORAGE_UI_READY,
    E2E_TEST_STORAGE_UI_MON_MENU,
    E2E_TEST_STORAGE_UI_DEPOSIT_BOX,
    E2E_TEST_STORAGE_UI_WITHDRAWING,
    E2E_TEST_STORAGE_UI_MOVING,
    E2E_TEST_STORAGE_UI_RELEASE_CONFIRM,
    E2E_TEST_STORAGE_UI_RELEASE_CHECK,
    E2E_TEST_STORAGE_UI_RELEASED,
    E2E_TEST_STORAGE_UI_RELEASE_BLOCKED,
    E2E_TEST_STORAGE_UI_EXIT_CONFIRM,
    E2E_TEST_STORAGE_UI_BUSY,
};

enum E2ETestStorageMode
{
    E2E_TEST_STORAGE_MODE_NONE,
    E2E_TEST_STORAGE_MODE_MOVE,
    E2E_TEST_STORAGE_MODE_DEPOSIT,
    E2E_TEST_STORAGE_MODE_WITHDRAW,
};

enum E2ETestBattleUiState
{
    E2E_TEST_BATTLE_UI_NONE,
    E2E_TEST_BATTLE_UI_STARTING,
    E2E_TEST_BATTLE_UI_ACTION_MENU,
    E2E_TEST_BATTLE_UI_BAG,
    E2E_TEST_BATTLE_UI_BAG_CONTEXT,
    E2E_TEST_BATTLE_UI_CAUGHT_DEX,
    E2E_TEST_BATTLE_UI_NICKNAME,
    E2E_TEST_BATTLE_UI_CATCH_SWAP_PROMPT,
    E2E_TEST_BATTLE_UI_CATCH_SWAP_PARTY,
    E2E_TEST_BATTLE_UI_OTHER,
    E2E_TEST_BATTLE_UI_TEXT,
    E2E_TEST_BATTLE_UI_MOVE_MENU,
};

enum E2ETestChoiceKind
{
    E2E_TEST_CHOICE_NONE,
    E2E_TEST_CHOICE_YES_NO,
    E2E_TEST_CHOICE_MULTICHOICE,
    E2E_TEST_CHOICE_STARTER,
};

struct E2ETestVarPatch
{
    u16 id;
    u16 value;
};

struct E2ETestFlagPatch
{
    u16 id;
    u8 value;
    u8 reserved;
};

// E2ETestMonFixture.isEgg: an Egg, or a Pokémon that hatched from one (met level 0).
#define E2E_TEST_FIXTURE_HATCHED 2

struct E2ETestMonFixture
{
    u16 species;
    u16 moves[MAX_MON_MOVES];
    u8 level;
    u8 isEgg; // FALSE, TRUE, or E2E_TEST_FIXTURE_HATCHED
};

struct E2ETestPartyMonFixture
{
    struct E2ETestMonFixture mon;
    u8 fainted;
    u8 reserved[3];
};

struct E2ETestBagItem
{
    u16 item;
    u16 quantity;
};

struct E2ETestPcSlot
{
    struct E2ETestMonFixture mon;
    u8 boxId;
    u8 boxPosition;
    u8 reserved[2];
};

struct E2ETestRequest
{
    u32 requestId;
    u16 mapGroup;
    u16 mapNum;
    s16 x;
    s16 y;
    u32 rngSeed;
    struct E2ETestVarPatch vars[E2E_TEST_MAX_VARS];
    struct E2ETestFlagPatch flags[E2E_TEST_MAX_FLAGS];
    u8 checkpoint;
    u8 facing;
    u8 varCount;
    u8 flagCount;
    u8 textSpeed;
    u8 useRngSeed;
    u8 command;
    u8 status;
    struct E2ETestPartyMonFixture party[E2E_TEST_MAX_PARTY];
    struct E2ETestBagItem bagItems[E2E_TEST_MAX_BAG_ITEMS];
    struct E2ETestPcSlot pcSlots[E2E_TEST_MAX_PC_SLOTS];
    struct E2ETestMonFixture wildMon;
    u8 partyCount;
    u8 bagItemCount;
    u8 pcSlotCount;
    u8 currentBox;
    u8 hmsOverwrite;
    u8 fullPocketMask;
    u8 regionalBadgeCounts[E2E_TEST_LEAGUE_COUNT];
    // Circuit stages: Indigo, Masters, Hoenn. Badge counts remain regional.
    u8 leagueClears[E2E_TEST_LEAGUE_COUNT];
    u8 applyLeagueCircuit;
    u8 appearanceId;
    u8 decoratedSecretBase;
    u8 battleSpeed;
    u32 trainerRating;
    bool8 applyTrainerRating;
    u8 reserved2[3];
};

struct E2ETestObservedPcSlot
{
    u16 species;
    u16 moves[MAX_MON_MOVES];
    u8 level;
    u8 isEgg;
    u8 boxId;
    u8 boxPosition;
    u16 reserved;
};

struct E2ETestObservedObjectEvent
{
    s16 x;
    s16 y;
    u8 localId;
    u8 mapGroup;
    u8 mapNum;
    u8 movementType;
    u8 movementDirection;
    u8 facingDirection;
    u8 visible;
    u8 moving;
};

struct E2ETestResult
{
    u32 requestId;
    u16 mapGroup;
    u16 mapNum;
    s16 x;
    s16 y;
    u16 error;
    u8 status;
    u8 phase;
};

struct E2ETestState
{
    u32 frame;
    u16 mapGroup;
    u16 mapNum;
    s16 x;
    s16 y;
    u16 avatarFlags;
    u16 fieldMoveMove;
    u16 fieldMoveUserSpecies;
    u16 partySpecies[E2E_TEST_MAX_PARTY];
    u16 partyMoves[E2E_TEST_MAX_PARTY][MAX_MON_MOVES];
    u16 bagItemCounts[E2E_TEST_MAX_BAG_ITEMS];
    u8 phase;
    u8 ready;
    u8 controlsLocked;
    u8 scriptActive;
    u8 dialogueOpen;
    u8 facing;
    u8 avatarSurfing;
    u8 surfBlobCount;
    u8 surfEffectActive;
    u8 fieldMoveUser;
    u8 fieldMoveResult;
    u8 partyCount;
    u8 hmsOverwrite;
    u8 uiMode;
    u8 partyMenuActionCount;
    u8 dialogueMessage;
    u8 partyEggMask;
    u8 partyFaintedMask;
    u8 partyMenuActions[E2E_TEST_MAX_PARTY_MENU_ACTIONS];
    u32 dialogueSequence;
    u8 dialogueText[E2E_TEST_FIELD_MESSAGE_TEXT_LENGTH];
    u8 fieldMoveUnlocked;
    u16 bagItemIds[E2E_TEST_MAX_BAG_ITEMS];
    struct E2ETestObservedPcSlot pcSlots[E2E_TEST_MAX_PC_SLOTS];
    u16 battleEnemySpecies;
    u16 battleEnemyMoves[MAX_MON_MOVES];
    u16 caughtSpecies;
    u16 lastUsedItem;
    u8 battleEnemyLevel;
    u8 battleActive;
    u8 catchSwapState;
    u8 catchSwapCursor;
    u8 catchSwapSelectedParty;
    u8 catchSwapBox;
    u8 catchSwapSlot;
    u8 storageUiState;
    u8 storageOpen;
    u8 storageReady;
    u8 storageCursorArea;
    u8 storageCursorPosition;
    u8 storageMovingMon;
    u8 storageCurrentBox;
    u8 pcSlotCount;
    u8 battleUiState;
    u8 battleCursor;
    u8 battleBagPocket;
    u8 storageMode;
    u16 battleBagItem;
    u8 regionalBadgeCounts[E2E_TEST_LEAGUE_COUNT];
    u8 leagueClears[E2E_TEST_LEAGUE_COUNT];
    u8 leagueStatuses[E2E_TEST_LEAGUE_COUNT];
    u8 globalBadgeCount;
    u8 reservedTrainerRating;
    u8 trainerCardState;
    bool8 leagueRunActive;
    u8 leagueRunStage;
    u8 reservedLeagueRunRating;
    u8 originIntroStage;
    u16 startingOriginId;
    u16 johtoStarterChoice;
    u16 hoennStarterChoice;
    u16 maidenVoyageState;
    u8 originCurrentRegion;
    u8 originVisitedRegions;
    bool8 originHoennInitialized;
    bool8 johtoStarterCommitted;
    bool8 johtoStarterReceived;
    bool8 hoennStarterReceived;
    s8 lastHealMapGroup;
    s8 lastHealMapNum;
    s8 lastHealWarpId;
    u8 starterChooseStage;
    s16 lastHealX;
    s16 lastHealY;
    u8 playerGender;
    u8 originEquipment;
    u16 littlerootTownState;
    u8 playerAppearanceId;
    u8 appearanceCandidate;
    u8 appearanceConfirmed;
    u8 appearanceIntroStage;
    u8 trainerOnlyState[12];
    u32 money;
    u16 partyHp[E2E_TEST_MAX_PARTY];
    u32 partyStatus[E2E_TEST_MAX_PARTY];
    u8 secretBaseDecorationCount;
    bool8 leagueRunReplay;
    u8 regionalChampionMask;
    u8 reserved;
    u32 secretBaseDecorationFingerprint;
    u8 palletOpeningPhase;
    u8 palletStarterSlot;
    u16 palletOpeningReceipts;
    u8 fullDialogueText[E2E_TEST_FULL_FIELD_MESSAGE_TEXT_LENGTH];
    u8 objectEventCount;
    u8 choiceKind;
    u8 choiceCursor;
    u8 choiceOptionCount;
    u16 choiceResult;
    u16 displayedMonSpecies;
    struct E2ETestObservedObjectEvent objectEvents[E2E_TEST_MAX_OBJECT_EVENTS];
    u32 battleDialogueSequence;
    u8 battleDialogueText[E2E_TEST_BATTLE_MESSAGE_TEXT_LENGTH];
    // A finished message box still waits here for A/B before its script
    // continues; dialogueOpen alone cannot distinguish that from "done".
    u8 awaitingButton;
    u8 reserved2[3];
    u32 trainerRating;
    u32 leagueRunRating;
    u32 leagueEventId;
    u32 leagueEventWorldProgress;
    u8 leagueEventAcceptedLeague;
    u8 leagueEventInvitationState;
    u16 leagueEventCharacterIds[E2E_TEST_LEAGUE_LINEUP_SIZE];
    u16 leagueEventLeadSpecies[E2E_TEST_LEAGUE_LINEUP_SIZE];
    u8 leagueEventTeamSizes[E2E_TEST_LEAGUE_LINEUP_SIZE];
    u8 leagueEventLeadLevels[E2E_TEST_LEAGUE_LINEUP_SIZE];
    u32 battleFieldStatuses;
    u32 battleSideStatuses[2];
    u16 battleWeather;
    u8 overworldWeather;
    u8 battleHazardMasks[2]; // Bit 0 Sticky Web, bit 1 Stealth Rock.
    u8 leagueInvitedLeague; // the league whose invitation call waits for an answer
    u8 leagueDaysRemaining; // the invitation countdown's days remaining
    u8 leagueResultCall; // the owed result call (LEAGUE_RESULT_CALL_* bits), or 0
    // Written last, after every other field. A host that pauses emulation
    // mid-update sees committedFrame != frame and must re-read later.
    u32 committedFrame;
};

struct E2ETestAbi
{
    u16 version;
    u16 requestSize;
    u16 resultSize;
    u16 stateSize;
    u16 requestStatusOffset;
    u16 resultStatusOffset;
    u16 flagsOffset;
    u16 varsOffset;
};

extern volatile struct E2ETestRequest gE2ETestRequest;
extern volatile struct E2ETestResult gE2ETestResult;
extern volatile struct E2ETestState gE2ETestState;
extern const struct E2ETestAbi gE2ETestAbi;

void E2ETest_Update(void);
void E2ETest_RecordFieldMove(enum Move move, u8 partyIndex, u8 result);
void E2ETest_RecordFieldMessage(const u8 *str);
void E2ETest_RecordExpandedFieldMessage(const u8 *str);
void E2ETest_RecordBattleMessage(const u8 *str);
bool8 E2ETest_IsScriptWaitingForButton(void);
void E2ETest_RecordCapture(u16 species);
void E2ETest_RecordCatchSwap(u8 state, u8 cursor, u8 selectedParty, u8 boxId, u8 boxPosition);
void E2ETest_RecordNicknamePrompt(bool32 active, u8 cursor);
void E2ETest_RecordChoice(u8 kind, u8 cursor, u8 optionCount);
void E2ETest_RecordChoiceResult(u16 result);
void E2ETest_ClearChoice(void);
void E2ETest_RecordDisplayedMonPic(u16 species);
bool32 E2ETest_IsPartyMenuOpen(void);
void E2ETest_GetPartyMenuActions(u8 *actions, u8 *count);
bool32 E2ETest_IsSummaryScreenOpen(void);
void E2ETest_SetStorageCurrentBox(u8 boxId);
void E2ETest_GetStorageUiState(u8 *uiState, u8 *mode, u8 *cursorArea, u8 *cursorPosition, bool8 *movingMon);
bool32 E2ETest_GetBattleActionMenuState(u8 *cursor);
bool32 E2ETest_GetBattleMoveMenuState(u8 *cursor);
bool32 E2ETest_GetTrainerOnlyActionMenuState(u8 *cursor);
bool32 E2ETest_IsBattleTextReady(void);
bool32 E2ETest_GetBattleBagState(u8 *state, u8 *pocket, u16 *item);
bool32 E2ETest_IsCaughtDexReady(void);
bool32 E2ETest_GetCatchSwapPartyState(u8 *cursor);
u8 E2ETest_GetTrainerCardState(void);

#endif // E2E_TESTING

#endif // GUARD_E2E_TEST_H
