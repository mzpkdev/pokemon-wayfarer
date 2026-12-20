#ifdef E2E_TESTING

#include "global.h"
#include "battle_speed.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "e2e_test.h"
#include "challenge_menu.h"
#include "event_data.h"
#include "field_move.h"
#include "field_effect.h"
#include "field_message_box.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "item.h"
#include "league_circuit.h"
#include "config/league_circuit.h"
#if WAYFARER_LEAGUE_EVENTS
#include "league_events.h"
#endif
#include "load_save.h"
#include "main.h"
#include "menu.h"
#include "new_game.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "region_map.h"
#include "save.h"
#include "script.h"
#include "sprite.h"
#include "string_util.h"
#include "trainer_rating.h"
#include "wayfarer_persistence.h"
#include "wayfarer_origin.h"
#include "wayfarer_appearance.h"
#include "wayfarer_world_data.h"
#include "oak_speech_hns.h"
#include "starter_choose.h"
#include "wild_encounter.h"
#include "money.h"
#include "trainer_only_encounter.h"
#include "constants/field_effects.h"
#include "constants/decorations.h"
#include "constants/flags.h"
#include "constants/global.h"
#include "constants/maps.h"
#include "constants/vars.h"
#include "constants/vars_hns.h"
#include "constants/wayfarer_persistence.h"
#include "data/map_group_count.h"

EWRAM_DATA volatile struct E2ETestRequest gE2ETestRequest;
EWRAM_DATA volatile struct E2ETestResult gE2ETestResult;
EWRAM_DATA volatile struct E2ETestState gE2ETestState;

const struct E2ETestAbi gE2ETestAbi =
{
    .version = 28,
    .requestSize = sizeof(struct E2ETestRequest),
    .resultSize = sizeof(struct E2ETestResult),
    .stateSize = sizeof(struct E2ETestState),
    .requestStatusOffset = offsetof(struct E2ETestRequest, status),
    .resultStatusOffset = offsetof(struct E2ETestResult, status),
    .flagsOffset = offsetof(struct SaveBlock1, flags),
    .varsOffset = offsetof(struct SaveBlock1, vars),
};

// Where the saved in-game clock (SaveBlock3's fake RTC) sits, so a journey can read and set it
// (e2e/src/harness/game-session/features/clock.ts).
const u16 gE2EInGameClockOffset = offsetof(struct SaveBlock3, fakeRTC);

// What the battle speed journey reads (e2e/src/journeys/wayfarer-battle-speed.e2e.ts): a battler's
// HP in gBattleMons, and the saved BATTLE SPEED option through a mask of its bits.
const u16 gE2EBattleMonHpOffset = offsetof(struct BattlePokemon, hp);
const u16 gE2EBattleMonMaxHpOffset = offsetof(struct BattlePokemon, maxHP);
const u16 gE2EBattleMonSize = sizeof(struct BattlePokemon);
const u16 gE2EChallengeSettingsOffset = offsetof(struct SaveBlock3, challengeSettings);
const struct ChallengeSettings gE2EBattleSpeedMask = { .battleSpeed = 3 };
// The retired FAST BATTLES bit (1 was Off), so a journey can check that old saves skip pauses too.
const struct ChallengeSettings gE2ERetiredFastBattlesMask = { .unusedFastBattle = 1 };

#if IS_WAYFARER
// Gabby and Ty's last interview, so a journey can have their programme on the air: e2e/src/journeys/wayfarer-daily-swarms.e2e.ts.
const u32 gE2EGabbyAndTyOffset = offsetof(struct SaveBlock1, gabbyAndTyData);
// Where the notable friendship scores and number-shown bits sit, so a journey can make a phone contact directly
// (so a journey needn't earn Friend): e2e/src/journeys/wayfarer-notable-phone-contacts.e2e.ts.
const u16 gE2ENotableFriendshipScoreOffset = offsetof(struct SaveBlock3, notableFriendship.score);
const u16 gE2ENotableNumberShownOffset = offsetof(struct SaveBlock3, notableFriendship.numberShown);
const u16 gE2ENotableIntroducedOffset = offsetof(struct SaveBlock3, notableFriendship.introduced);
const u16 gE2ENotableFirstWinOffset = offsetof(struct SaveBlock3, notableFriendship.firstWin);
// The haunts' saved state: today's open slots (haunt, trainer, per-placement bits) and the per-trainer counters.
const u16 gE2ENotableHauntsOffset = offsetof(struct SaveBlock3, notableHaunts);
// Where the traded-slot records sit in PC storage, so a journey can read the record a haunt trade writes.
const u32 gE2ENotableTradedSlotsOffset = offsetof(struct PokemonStorage, notableTradedSlots);
STATIC_ASSERT(offsetof(struct NotableTradedSlot, species) == 8, E2ENotableTradedSlotSpeciesOffset);
// Where the Kanto opening's receipts sit, so a journey can stand in for a save from before Mom's
// Pokégear and Running Shoes handoff: e2e/src/journeys/wayfarer-origin-home-parity.e2e.ts.
const u16 gE2EPalletOpeningReceiptsOffset = offsetof(struct SaveBlock3, wayfarerPalletOpening.receipts);
// The world records in PC storage, and where a trainer row (gWayfarerWorldTrainers) keeps its character and Gym
// node, so a journey can stand a seated successor at home in his Gym:
// e2e/src/journeys/wayfarer-gym-rematches-viridian.e2e.ts.
const u32 gE2EWayfarerWorldRecordsOffset = offsetof(struct PokemonStorage, wayfarerWorld.records);
const u16 gE2EWayfarerWorldTrainerSize = sizeof(struct WayfarerWorldTrainer);
const u16 gE2EWayfarerWorldTrainerCharacterOffset = offsetof(struct WayfarerWorldTrainer, characterId);
const u16 gE2EWayfarerWorldTrainerGymNodeOffset = offsetof(struct WayfarerWorldTrainer, gymNode);
STATIC_ASSERT(sizeof(struct WayfarerWorldRecord) == 8, E2EWayfarerWorldRecordSize);
#endif

STATIC_ASSERT(sizeof(struct E2ETestRequest) == 380, E2ETestRequestSize);
STATIC_ASSERT(offsetof(struct E2ETestRequest, trainerRating) == 372, E2ETestRequestTrainerRatingOffset);
STATIC_ASSERT(offsetof(struct E2ETestRequest, appearanceId) == 369, E2ETestRequestAppearanceOffset);
STATIC_ASSERT(offsetof(struct E2ETestRequest, decoratedSecretBase) == 370, E2ETestRequestSecretBaseOffset);
STATIC_ASSERT(offsetof(struct E2ETestRequest, battleSpeed) == 371, E2ETestRequestBattleSpeedOffset);
STATIC_ASSERT(offsetof(struct E2ETestRequest, status) == 87, E2ETestRequestStatusOffset);
STATIC_ASSERT(sizeof(struct E2ETestResult) == 16, E2ETestResultSize);
STATIC_ASSERT(offsetof(struct E2ETestResult, status) == 14, E2ETestResultStatusOffset);
STATIC_ASSERT(sizeof(struct E2ETestObservedObjectEvent) == 12, E2ETestObservedObjectEventSize);
STATIC_ASSERT(sizeof(struct E2ETestState) == 1756, E2ETestStateSize);
STATIC_ASSERT(offsetof(struct E2ETestState, committedFrame) == 1752, E2ETestStateCommittedFrameOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, trainerRating) == 1684, E2ETestStateTrainerRatingOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, leagueRunRating) == 1688, E2ETestStateLeagueRunRatingOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, leagueEventId) == 1692, E2ETestLeagueEventIdOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, leagueEventCharacterIds) == 1702, E2ETestLeagueEventLineupOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, playerAppearanceId) == 382, E2ETestAppearanceIdOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, appearanceCandidate) == 383, E2ETestAppearanceCandidateOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, appearanceConfirmed) == 384, E2ETestAppearanceConfirmedOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, appearanceIntroStage) == 385, E2ETestAppearanceIntroStageOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, trainerOnlyState) == 386, E2ETestTrainerOnlyStateOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, money) == 400, E2ETestMoneyOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, partyHp) == 404, E2ETestPartyHpOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, partyStatus) == 416, E2ETestPartyStatusOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, leagueRunReplay) == 441, E2ETestLeagueRunReplayOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, regionalChampionMask) == 442, E2ETestRegionalChampionMaskOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, fullDialogueText) == 452, E2ETestFullDialogueTextOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, objectEvents) == 972, E2ETestObjectEventsOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, battleDialogueSequence) == 1164, E2ETestBattleDialogueSequenceOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, battleDialogueText) == 1168, E2ETestBattleDialogueTextOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, awaitingButton) == 1680, E2ETestAwaitingButtonOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, battleFieldStatuses) == 1732, E2ETestBattleFieldStatusesOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, battleWeather) == 1744, E2ETestBattleWeatherOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, overworldWeather) == 1746, E2ETestOverworldWeatherOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, battleHazardMasks) == 1747, E2ETestBattleHazardMasksOffset);
STATIC_ASSERT(offsetof(struct E2ETestState, leagueInvitedLeague) == 1749, E2ETestLeagueInvitedLeagueOffset);
STATIC_ASSERT(sizeof(struct E2ETestAbi) == 16, E2ETestAbiSize);

enum E2ETestInternalStage
{
    E2E_TEST_STAGE_IDLE,
    E2E_TEST_STAGE_WAIT_NEW_GAME,
    E2E_TEST_STAGE_WAIT_FIELD,
    E2E_TEST_STAGE_WAIT_FACING,
    E2E_TEST_STAGE_WAIT_BATTLE,
};

static const u8 sDefaultPlayerName[] = COMPOUND_STRING("ETHAN");
static const enum Region sCircuitRegions[E2E_TEST_LEAGUE_COUNT] =
{
    REGION_KANTO,
    REGION_JOHTO,
    REGION_HOENN,
};

static EWRAM_DATA struct E2ETestRequest sRequest;
static EWRAM_DATA enum E2ETestInternalStage sStage;
static EWRAM_DATA u16 sMapGroup;
static EWRAM_DATA u16 sMapNum;
static EWRAM_DATA s16 sX;
static EWRAM_DATA s16 sY;
static EWRAM_DATA u16 sLastFieldMove = MOVE_NONE;
static EWRAM_DATA u8 sLastFieldMoveUser;
static EWRAM_DATA u8 sLastFieldMoveResult;
static EWRAM_DATA bool32 sLastFieldMoveUnlocked;
static EWRAM_DATA u8 sLastDialogueMessage;
static EWRAM_DATA u32 sDialogueSequence;
static EWRAM_DATA u8 sLastDialogueText[E2E_TEST_FIELD_MESSAGE_TEXT_LENGTH];
static EWRAM_DATA u8 sLastFullDialogueText[E2E_TEST_FULL_FIELD_MESSAGE_TEXT_LENGTH];
static EWRAM_DATA u32 sBattleDialogueSequence;
static EWRAM_DATA u8 sLastBattleDialogueText[E2E_TEST_BATTLE_MESSAGE_TEXT_LENGTH];
static EWRAM_DATA u8 sChoiceKind;
static EWRAM_DATA u8 sChoiceCursor;
static EWRAM_DATA u8 sChoiceOptionCount;
static EWRAM_DATA u16 sChoiceResult;
static EWRAM_DATA u16 sDisplayedMonSpecies;
static EWRAM_DATA struct E2ETestBagItem sObservedBagItems[E2E_TEST_MAX_BAG_ITEMS];
static EWRAM_DATA struct E2ETestPcSlot sObservedPcSlots[E2E_TEST_MAX_PC_SLOTS];
static EWRAM_DATA u8 sObservedBagItemCount;
static EWRAM_DATA u8 sObservedPcSlotCount;
static EWRAM_DATA u16 sCaughtSpecies;
static EWRAM_DATA u8 sCatchSwapState;
static EWRAM_DATA u8 sCatchSwapCursor;
static EWRAM_DATA u8 sCatchSwapSelectedParty;
static EWRAM_DATA u8 sCatchSwapBox;
static EWRAM_DATA u8 sCatchSwapSlot;
static EWRAM_DATA bool32 sNicknamePrompt;
static EWRAM_DATA u8 sNicknameCursor;
static EWRAM_DATA u8 sRejectedResultFrames;
static EWRAM_DATA struct RegionMap sObservedPokedexRegionMap;

extern void UpdateSurfBlobFieldEffect(struct Sprite *sprite);

static const u8 sTextFieldMoveUsed[] = _("{STR_VAR_1} used {STR_VAR_2}!");
static const u8 sTextFieldMoveNeedsHm[] = _("You need the matching HM to use\nthat move.");
static const u8 sTextFieldMoveNoEligibleMon[] = _("None of your party POKéMON can use\nthat move.");
static const u8 sTextWantToUseSurf[] = _("The water is dyed a deep blue…\nWould you like to SURF?");
static const u8 sTextPlayerUsedSurf[] = _("{STR_VAR_1} used SURF!");

static bool32 IsSettledOverworld(void)
{
    return gSaveBlock1Ptr != NULL
        && gSaveBlock2Ptr != NULL
        && gMain.callback1 == CB1_Overworld
        && gMain.callback2 == CB2_Overworld
        && gMain.state == 0
        && !gMain.inBattle
        && !gLinkTransferringData
        && !ArePlayerFieldControlsLocked()
        && IsFieldMessageBoxHidden();
}

void E2ETest_RecordFieldMove(enum Move move, u8 partyIndex, u8 result)
{
    enum FieldMove fieldMove;

    sLastFieldMove = move;
    sLastFieldMoveUser = partyIndex;
    sLastFieldMoveResult = result;
    sLastFieldMoveUnlocked = FALSE;
    for (fieldMove = 0; fieldMove < FIELD_MOVES_COUNT; fieldMove++)
    {
        if (FieldMove_GetMoveId(fieldMove) == move)
        {
            sLastFieldMoveUnlocked = IsFieldMoveUnlocked(fieldMove);
            break;
        }
    }
}

void E2ETest_RecordFieldMessage(const u8 *str)
{
    if (StringCompare(str, sTextFieldMoveUsed) == 0)
        sLastDialogueMessage = E2E_TEST_DIALOGUE_FIELD_MOVE_USED;
    else if (StringCompare(str, sTextFieldMoveNeedsHm) == 0)
        sLastDialogueMessage = E2E_TEST_DIALOGUE_FIELD_MOVE_NEEDS_HM;
    else if (StringCompare(str, sTextFieldMoveNoEligibleMon) == 0)
        sLastDialogueMessage = E2E_TEST_DIALOGUE_FIELD_MOVE_NO_ELIGIBLE_MON;
    else if (StringCompare(str, sTextWantToUseSurf) == 0)
        sLastDialogueMessage = E2E_TEST_DIALOGUE_WANT_TO_USE_SURF;
    else if (StringCompare(str, sTextPlayerUsedSurf) == 0)
        sLastDialogueMessage = E2E_TEST_DIALOGUE_PLAYER_USED_SURF;
    else
        sLastDialogueMessage = E2E_TEST_DIALOGUE_UNKNOWN;

    sDialogueSequence++;
}

void E2ETest_RecordExpandedFieldMessage(const u8 *str)
{
    u32 i;

    for (i = 0; i < E2E_TEST_FIELD_MESSAGE_TEXT_LENGTH - 1 && str[i] != EOS; i++)
        sLastDialogueText[i] = str[i];
    sLastDialogueText[i] = EOS;
    for (i++; i < E2E_TEST_FIELD_MESSAGE_TEXT_LENGTH; i++)
        sLastDialogueText[i] = EOS;

    for (i = 0; i < E2E_TEST_FULL_FIELD_MESSAGE_TEXT_LENGTH - 1 && str[i] != EOS; i++)
        sLastFullDialogueText[i] = str[i];
    sLastFullDialogueText[i] = EOS;
    for (i++; i < E2E_TEST_FULL_FIELD_MESSAGE_TEXT_LENGTH; i++)
        sLastFullDialogueText[i] = EOS;
}

void E2ETest_RecordBattleMessage(const u8 *str)
{
    u32 i;

    if (str[0] == EOS)
        return;

    sBattleDialogueSequence++;
    for (i = 0; i < E2E_TEST_BATTLE_MESSAGE_TEXT_LENGTH - 1 && str[i] != EOS; i++)
        sLastBattleDialogueText[i] = str[i];
    sLastBattleDialogueText[i] = EOS;
    for (i++; i < E2E_TEST_BATTLE_MESSAGE_TEXT_LENGTH; i++)
        sLastBattleDialogueText[i] = EOS;
}

void E2ETest_RecordChoice(u8 kind, u8 cursor, u8 optionCount)
{
    sChoiceKind = kind;
    sChoiceCursor = cursor;
    sChoiceOptionCount = optionCount;
    sChoiceResult = 0xFFFF;
}

void E2ETest_RecordChoiceResult(u16 result)
{
    sChoiceResult = result;
}

void E2ETest_ClearChoice(void)
{
    sChoiceKind = E2E_TEST_CHOICE_NONE;
    sChoiceCursor = 0xFF;
    sChoiceOptionCount = 0;
}

void E2ETest_RecordDisplayedMonPic(u16 species)
{
    sDisplayedMonSpecies = species;
}

void E2ETest_RecordCapture(u16 species)
{
    sCaughtSpecies = species;
}

void E2ETest_RecordCatchSwap(u8 state, u8 cursor, u8 selectedParty, u8 boxId, u8 boxPosition)
{
    sCatchSwapState = state;
    sCatchSwapCursor = cursor;
    sCatchSwapSelectedParty = selectedParty;
    sCatchSwapBox = boxId;
    sCatchSwapSlot = boxPosition;
}

void E2ETest_RecordNicknamePrompt(bool32 active, u8 cursor)
{
    sNicknamePrompt = active;
    sNicknameCursor = cursor;
}

static void ResetObservations(void)
{
    sLastFieldMove = MOVE_NONE;
    sLastFieldMoveUser = PARTY_SIZE;
    sLastFieldMoveResult = 0xFF;
    sLastFieldMoveUnlocked = FALSE;
    sLastDialogueMessage = E2E_TEST_DIALOGUE_NONE;
    sDialogueSequence = 0;
    memset(sLastDialogueText, EOS, sizeof(sLastDialogueText));
    memset(sLastFullDialogueText, EOS, sizeof(sLastFullDialogueText));
    sBattleDialogueSequence = 0;
    memset(sLastBattleDialogueText, EOS, sizeof(sLastBattleDialogueText));
    E2ETest_ClearChoice();
    sChoiceResult = 0xFFFF;
    sDisplayedMonSpecies = SPECIES_NONE;
    sCaughtSpecies = SPECIES_NONE;
    sCatchSwapState = E2E_TEST_CATCH_SWAP_NONE;
    sCatchSwapCursor = 0;
    sCatchSwapSelectedParty = PARTY_SIZE;
    sCatchSwapBox = TOTAL_BOXES_COUNT;
    sCatchSwapSlot = IN_BOX_COUNT;
    sNicknamePrompt = FALSE;
    sNicknameCursor = 0;
}

static void CreateFixtureMon(struct Pokemon *mon, const struct E2ETestMonFixture *fixture, u32 personality, bool32 fainted)
{
    u32 move;

    CreateMonWithIVs(mon, fixture->species, fixture->level, personality, OTID_STRUCT_PRESET(0), 0);
    for (move = 0; move < MAX_MON_MOVES; move++)
        SetMonMoveSlot(mon, fixture->moves[move], move);
    if (fixture->isEgg == E2E_TEST_FIXTURE_HATCHED)
    {
        u8 metLevel = 0;

        SetMonData(mon, MON_DATA_MET_LEVEL, &metLevel);
    }
    else if (fixture->isEgg)
    {
        bool8 isEgg = TRUE;

        SetMonData(mon, MON_DATA_IS_EGG, &isEgg);
    }
    if (fainted)
    {
        u16 hp = 0;

        SetMonData(mon, MON_DATA_HP, &hp);
    }
}

static void ApplyPartyFixtures(void)
{
    u32 i;

    memset(gPlayerParty, 0, sizeof(gPlayerParty));
    gPlayerPartyCount = 0;
    for (i = 0; i < sRequest.partyCount; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];

        CreateFixtureMon(mon, &sRequest.party[i].mon, i, sRequest.party[i].fainted);
        gPlayerPartyCount++;
    }

    if (gPlayerPartyCount != 0)
        FlagSet(FLAG_SYS_POKEMON_GET);
}

static void ApplyPcFixtures(void)
{
    u32 i;

    ResetPokemonStorageSystem();
    E2ETest_SetStorageCurrentBox(sRequest.currentBox);
    VarSet(VAR_PC_BOX_TO_SEND_MON, sRequest.currentBox);
    sObservedPcSlotCount = sRequest.pcSlotCount;
    for (i = 0; i < sRequest.pcSlotCount; i++)
    {
        struct Pokemon mon;

        sObservedPcSlots[i] = sRequest.pcSlots[i];
        if (sRequest.pcSlots[i].mon.species == SPECIES_NONE)
            continue;
        CreateFixtureMon(&mon, &sRequest.pcSlots[i].mon, PARTY_SIZE + i, FALSE);
        SetBoxMonAt(sRequest.pcSlots[i].boxId, sRequest.pcSlots[i].boxPosition, &mon.box);
    }
}

static bool32 ApplyBagFixtures(void)
{
    u32 i;

    ClearBag();
    for (i = 0; i < sRequest.bagItemCount; i++)
    {
        if (!AddBagItem(sRequest.bagItems[i].item, sRequest.bagItems[i].quantity))
            return FALSE;
    }

    if (sRequest.fullPocketMask & E2E_TEST_FULL_POCKET_ITEMS)
    {
        struct BagPocket *pocket = &gBagPockets[POCKET_ITEMS];

        for (i = 0; i < pocket->capacity; i++)
        {
            if (BagPocket_GetSlotData(pocket, i).itemId == ITEM_NONE)
                BagPocket_SetSlotItemIdAndCount(pocket, i, ITEM_LEFTOVERS, 1);
        }
    }
    if (sRequest.fullPocketMask & E2E_TEST_FULL_POCKET_KEY_ITEMS)
    {
        struct BagPocket *pocket = &gBagPockets[POCKET_KEY_ITEMS];

        for (i = 0; i < pocket->capacity; i++)
        {
            if (BagPocket_GetSlotData(pocket, i).itemId == ITEM_NONE)
                BagPocket_SetSlotItemIdAndCount(pocket, i, ITEM_OLD_ROD, 1);
        }
    }
    if (sRequest.fullPocketMask & E2E_TEST_FULL_POCKET_TM_HM)
    {
        struct BagPocket *pocket = &gBagPockets[POCKET_TM_HM];

        for (i = 0; i < pocket->capacity; i++)
        {
            if (BagPocket_GetSlotData(pocket, i).itemId == ITEM_NONE)
                BagPocket_SetSlotItemIdAndCount(pocket, i, ITEM_TM_FOCUS_PUNCH, 1);
        }
    }
    if (sRequest.fullPocketMask & E2E_TEST_FULL_POCKET_BALLS)
    {
        struct BagPocket *pocket = &gBagPockets[POCKET_POKE_BALLS];

        for (i = 0; i < pocket->capacity; i++)
        {
            if (BagPocket_GetSlotData(pocket, i).itemId == ITEM_NONE)
                BagPocket_SetSlotItemIdAndCount(pocket, i, ITEM_POKE_BALL, 1);
        }
    }

    return TRUE;
}

static void ApplyHMsOverwriteFixture(void)
{
    memset(&gSaveBlock3Ptr->challengeSettings, 0, sizeof(gSaveBlock3Ptr->challengeSettings));
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_OneTypeChallenge = 31; // ONE_TYPE_OFF
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = sRequest.hmsOverwrite;
    // Battles run at the new game's speed unless the request sets one.
    gSaveBlock3Ptr->challengeSettings.battleSpeed = BATTLE_SPEED_DEFAULT;
}

static void ApplyLeagueCircuitFixture(void)
{
    u32 regionIndex;
    static const enum CircuitStage sCircuitStages[E2E_TEST_LEAGUE_COUNT] =
    {
        CIRCUIT_STAGE_INDIGO,
        CIRCUIT_STAGE_MASTERS,
        CIRCUIT_STAGE_HOENN,
    };

    for (regionIndex = 0; regionIndex < E2E_TEST_LEAGUE_COUNT; regionIndex++)
    {
        u32 badgeIndex;

        for (badgeIndex = 0; badgeIndex < 8; badgeIndex++)
        {
            SetBadgeStateForRegion(sCircuitRegions[regionIndex], badgeIndex,
                                   badgeIndex < sRequest.regionalBadgeCounts[regionIndex]);
        }
        SetCircuitClearForTesting(sCircuitStages[regionIndex], sRequest.leagueClears[regionIndex]);
    }
    GetTrainerRating();
}

static void CopyRequest(void)
{
    u32 i;

    sRequest.requestId = gE2ETestRequest.requestId;
    sRequest.mapGroup = gE2ETestRequest.mapGroup;
    sRequest.mapNum = gE2ETestRequest.mapNum;
    sRequest.x = gE2ETestRequest.x;
    sRequest.y = gE2ETestRequest.y;
    sRequest.rngSeed = gE2ETestRequest.rngSeed;
    for (i = 0; i < E2E_TEST_MAX_VARS; i++)
    {
        sRequest.vars[i].id = gE2ETestRequest.vars[i].id;
        sRequest.vars[i].value = gE2ETestRequest.vars[i].value;
    }
    for (i = 0; i < E2E_TEST_MAX_FLAGS; i++)
    {
        sRequest.flags[i].id = gE2ETestRequest.flags[i].id;
        sRequest.flags[i].value = gE2ETestRequest.flags[i].value;
        sRequest.flags[i].reserved = gE2ETestRequest.flags[i].reserved;
    }
    sRequest.checkpoint = gE2ETestRequest.checkpoint;
    sRequest.facing = gE2ETestRequest.facing;
    sRequest.varCount = gE2ETestRequest.varCount;
    sRequest.flagCount = gE2ETestRequest.flagCount;
    sRequest.textSpeed = gE2ETestRequest.textSpeed;
    sRequest.useRngSeed = gE2ETestRequest.useRngSeed;
    sRequest.command = gE2ETestRequest.command;
    sRequest.status = gE2ETestRequest.status;
    for (i = 0; i < E2E_TEST_MAX_PARTY; i++)
    {
        u32 move;

        sRequest.party[i].mon.species = gE2ETestRequest.party[i].mon.species;
        for (move = 0; move < MAX_MON_MOVES; move++)
            sRequest.party[i].mon.moves[move] = gE2ETestRequest.party[i].mon.moves[move];
        sRequest.party[i].mon.level = gE2ETestRequest.party[i].mon.level;
        sRequest.party[i].mon.isEgg = gE2ETestRequest.party[i].mon.isEgg;
        sRequest.party[i].fainted = gE2ETestRequest.party[i].fainted;
        memcpy(sRequest.party[i].reserved, (const void *)gE2ETestRequest.party[i].reserved, sizeof(sRequest.party[i].reserved));
    }
    for (i = 0; i < E2E_TEST_MAX_BAG_ITEMS; i++)
    {
        sRequest.bagItems[i].item = gE2ETestRequest.bagItems[i].item;
        sRequest.bagItems[i].quantity = gE2ETestRequest.bagItems[i].quantity;
    }
    for (i = 0; i < E2E_TEST_MAX_PC_SLOTS; i++)
    {
        u32 move;

        sRequest.pcSlots[i].mon.species = gE2ETestRequest.pcSlots[i].mon.species;
        for (move = 0; move < MAX_MON_MOVES; move++)
            sRequest.pcSlots[i].mon.moves[move] = gE2ETestRequest.pcSlots[i].mon.moves[move];
        sRequest.pcSlots[i].mon.level = gE2ETestRequest.pcSlots[i].mon.level;
        sRequest.pcSlots[i].mon.isEgg = gE2ETestRequest.pcSlots[i].mon.isEgg;
        sRequest.pcSlots[i].boxId = gE2ETestRequest.pcSlots[i].boxId;
        sRequest.pcSlots[i].boxPosition = gE2ETestRequest.pcSlots[i].boxPosition;
        memcpy(sRequest.pcSlots[i].reserved, (const void *)gE2ETestRequest.pcSlots[i].reserved, sizeof(sRequest.pcSlots[i].reserved));
    }
    sRequest.wildMon.species = gE2ETestRequest.wildMon.species;
    for (i = 0; i < MAX_MON_MOVES; i++)
        sRequest.wildMon.moves[i] = gE2ETestRequest.wildMon.moves[i];
    sRequest.wildMon.level = gE2ETestRequest.wildMon.level;
    sRequest.wildMon.isEgg = gE2ETestRequest.wildMon.isEgg;
    sRequest.partyCount = gE2ETestRequest.partyCount;
    sRequest.bagItemCount = gE2ETestRequest.bagItemCount;
    sRequest.pcSlotCount = gE2ETestRequest.pcSlotCount;
    sRequest.currentBox = gE2ETestRequest.currentBox;
    sRequest.hmsOverwrite = gE2ETestRequest.hmsOverwrite;
    sRequest.fullPocketMask = gE2ETestRequest.fullPocketMask;
    for (i = 0; i < E2E_TEST_LEAGUE_COUNT; i++)
    {
        sRequest.regionalBadgeCounts[i] = gE2ETestRequest.regionalBadgeCounts[i];
        sRequest.leagueClears[i] = gE2ETestRequest.leagueClears[i];
    }
    sRequest.applyLeagueCircuit = gE2ETestRequest.applyLeagueCircuit;
    sRequest.appearanceId = gE2ETestRequest.appearanceId;
    sRequest.decoratedSecretBase = gE2ETestRequest.decoratedSecretBase;
    sRequest.battleSpeed = gE2ETestRequest.battleSpeed;
    sRequest.trainerRating = gE2ETestRequest.trainerRating;
    sRequest.applyTrainerRating = gE2ETestRequest.applyTrainerRating;
    for (i = 0; i < ARRAY_COUNT(sRequest.reserved2); i++)
        sRequest.reserved2[i] = gE2ETestRequest.reserved2[i];
}

static void PublishResult(u8 status, u8 phase, u16 error)
{
    gE2ETestResult.requestId = sRequest.requestId;
    gE2ETestResult.mapGroup = sMapGroup;
    gE2ETestResult.mapNum = sMapNum;
    gE2ETestResult.x = sX;
    gE2ETestResult.y = sY;
    gE2ETestResult.error = error;
    gE2ETestResult.phase = phase;
    gE2ETestResult.status = status;
}

static void FailRequest(enum E2ETestError error)
{
    sStage = E2E_TEST_STAGE_IDLE;
    gE2ETestRequest.status = E2E_TEST_STATUS_ERROR;
    PublishResult(E2E_TEST_STATUS_ERROR, E2E_TEST_ARRANGE_PHASE_VALIDATE, error);
}

static void RejectPendingRequestWhileBusy(void)
{
    gE2ETestResult.requestId = gE2ETestRequest.requestId;
    gE2ETestResult.mapGroup = sMapGroup;
    gE2ETestResult.mapNum = sMapNum;
    gE2ETestResult.x = sX;
    gE2ETestResult.y = sY;
    gE2ETestResult.error = E2E_TEST_ERROR_BUSY;
    gE2ETestResult.phase = E2E_TEST_ARRANGE_PHASE_VALIDATE;
    gE2ETestResult.status = E2E_TEST_STATUS_ERROR;
    gE2ETestRequest.status = E2E_TEST_STATUS_ERROR;
    // The TypeScript mailbox polls every two frames. Keep this result visible
    // without abandoning the command that still owns sStage.
    sRejectedResultFrames = 2;
}

static bool32 ResolveCheckpoint(void)
{
    switch (sRequest.checkpoint)
    {
    case E2E_TEST_CHECKPOINT_BEDROOM_BEFORE_CLOCK:
        sMapGroup = MAP_GROUP(MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F_HNS);
        sMapNum = MAP_NUM(MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F_HNS);
        sX = 10;
        sY = 6;
        break;
    case E2E_TEST_CHECKPOINT_NEW_BARK_AFTER_INTRO:
        sMapGroup = MAP_GROUP(MAP_NEW_BARK_TOWN_HNS);
        sMapNum = MAP_NUM(MAP_NEW_BARK_TOWN_HNS);
        sX = 9;
        sY = 11;
        break;
    case E2E_TEST_CHECKPOINT_ELM_LAB_BEFORE_INTRO:
        sMapGroup = MAP_GROUP(MAP_NEW_BARK_TOWN_LAB_HNS);
        sMapNum = MAP_NUM(MAP_NEW_BARK_TOWN_LAB_HNS);
        sX = 6;
        sY = 8;
        break;
    case E2E_TEST_CHECKPOINT_HOENN_BEFORE_RESCUE:
    case E2E_TEST_CHECKPOINT_HOENN_FEMALE_BEFORE_RESCUE:
    case E2E_TEST_CHECKPOINT_HOENN_BEFORE_POISON_WHITEOUT:
#if IS_WAYFARER
        sMapGroup = MAP_GROUP(MAP_ROUTE101);
        sMapNum = MAP_NUM(MAP_ROUTE101);
        sX = 9;
        sY = 19;
        break;
#else
        return FALSE;
#endif
    default:
        return FALSE;
    }

    if (sRequest.mapGroup != E2E_TEST_KEEP_MAP || sRequest.mapNum != E2E_TEST_KEEP_MAP)
    {
        if (sRequest.mapGroup == E2E_TEST_KEEP_MAP || sRequest.mapNum == E2E_TEST_KEEP_MAP)
            return FALSE;
        sMapGroup = sRequest.mapGroup;
        sMapNum = sRequest.mapNum;
    }
    if (sRequest.x != E2E_TEST_KEEP_COORDINATE || sRequest.y != E2E_TEST_KEEP_COORDINATE)
    {
        if (sRequest.x == E2E_TEST_KEEP_COORDINATE || sRequest.y == E2E_TEST_KEEP_COORDINATE)
            return FALSE;
        sX = sRequest.x;
        sY = sRequest.y;
    }

    return TRUE;
}

static enum E2ETestError ValidateMonFixture(const struct E2ETestMonFixture *mon, bool32 allowEmpty)
{
    u32 move;

    if (mon->species == SPECIES_NONE)
    {
        if (allowEmpty
         && mon->level == 0
         && mon->isEgg == FALSE)
        {
            for (move = 0; move < MAX_MON_MOVES; move++)
            {
                if (mon->moves[move] != MOVE_NONE)
                    return E2E_TEST_ERROR_MOVE;
            }
            return E2E_TEST_ERROR_NONE;
        }
        return E2E_TEST_ERROR_SPECIES;
    }
    if (mon->species >= NUM_SPECIES || !IsSpeciesEnabled(mon->species))
        return E2E_TEST_ERROR_SPECIES;
    if (mon->level == 0 || mon->level > MAX_LEVEL)
        return E2E_TEST_ERROR_LEVEL;
    if (mon->isEgg > E2E_TEST_FIXTURE_HATCHED)
        return E2E_TEST_ERROR_PARTY;
    for (move = 0; move < MAX_MON_MOVES; move++)
    {
        if (mon->moves[move] >= MOVES_COUNT)
            return E2E_TEST_ERROR_MOVE;
    }
    return E2E_TEST_ERROR_NONE;
}

static bool32 IsValidFixtureFlag(u16 id)
{
    if (id != 0 && id < FLAGS_COUNT)
        return TRUE;
    if (IS_HOENN_FLAG_ID(id))
    {
        u16 sourceId = HOENN_FLAG_SOURCE_ID(id);

        return (sourceId >= WAYFARER_HOENN_FLAGS_LOW_START && sourceId <= WAYFARER_HOENN_FLAGS_LOW_END)
            || (sourceId >= WAYFARER_HOENN_FLAGS_HIGH_START && sourceId <= WAYFARER_HOENN_FLAGS_HIGH_END);
    }
#if IS_WAYFARER
    if (IS_WAYFARER_SEVII_FLAG_ID(id))
        return WAYFARER_SEVII_ID_INDEX(id) < WAYFARER_SEVII_FLAG_COUNT;
    if (IS_WAYFARER_COAST_FLAG_ID(id))
        return WAYFARER_COAST_ID_INDEX(id) < WAYFARER_COAST_FLAG_COUNT;
#endif
    return FALSE;
}

static bool32 IsValidFixtureVar(u16 id)
{
    if (id >= VARS_START && id <= VARS_END)
        return TRUE;

#if IS_WAYFARER
    if (IS_HOENN_VAR_ID(id))
    {
        u16 sourceId = HOENN_VAR_SOURCE_ID(id);

        return sourceId >= VARS_START && sourceId <= VARS_END;
    }
    if (IS_WAYFARER_COAST_VAR_ID(id))
        return WAYFARER_COAST_ID_INDEX(id) < WAYFARER_COAST_VAR_COUNT;
#endif

    return FALSE;
}

static enum E2ETestError ValidateArrangeRequest(void)
{
    const struct MapHeader *mapHeader;
    u32 i;

#if IS_WAYFARER
    if (sRequest.appearanceId != APPEARANCE_NONE && WayfarerGetAppearanceProfile(sRequest.appearanceId) == NULL)
        return E2E_TEST_ERROR_APPEARANCE;
#else
    if (sRequest.appearanceId != 0)
        return E2E_TEST_ERROR_APPEARANCE;
#endif
    if (!ResolveCheckpoint())
        return E2E_TEST_ERROR_CHECKPOINT;
    if (sMapGroup >= MAP_GROUPS_COUNT || sMapNum >= MAP_GROUP_COUNT[sMapGroup])
        return E2E_TEST_ERROR_MAP;
    mapHeader = Overworld_GetMapHeaderByGroupAndId(sMapGroup, sMapNum);
    if (mapHeader == NULL || mapHeader->mapLayout == NULL)
        return E2E_TEST_ERROR_MAP;
    if (sX < 0 || sY < 0 || sX >= mapHeader->mapLayout->width || sY >= mapHeader->mapLayout->height)
        return E2E_TEST_ERROR_COORDINATES;
    if (sRequest.facing < DIR_SOUTH || sRequest.facing > DIR_EAST)
        return E2E_TEST_ERROR_FACING;
    if (sRequest.textSpeed != E2E_TEST_KEEP_TEXT_SPEED
     && sRequest.textSpeed > OPTIONS_TEXT_SPEED_INSTANT)
        return E2E_TEST_ERROR_TEXT_SPEED;
    if (sRequest.varCount > E2E_TEST_MAX_VARS)
        return E2E_TEST_ERROR_VAR_COUNT;
    for (i = 0; i < sRequest.varCount; i++)
    {
        if (!IsValidFixtureVar(sRequest.vars[i].id))
            return E2E_TEST_ERROR_VAR;
    }
    if (sRequest.flagCount > E2E_TEST_MAX_FLAGS)
        return E2E_TEST_ERROR_FLAG_COUNT;
    for (i = 0; i < sRequest.flagCount; i++)
    {
        if (!IsValidFixtureFlag(sRequest.flags[i].id)
         || sRequest.flags[i].value > TRUE
         || sRequest.flags[i].reserved != 0)
            return E2E_TEST_ERROR_FLAG;
    }
    if (sRequest.partyCount > E2E_TEST_MAX_PARTY)
        return E2E_TEST_ERROR_PARTY_COUNT;
    for (i = 0; i < sRequest.partyCount; i++)
    {
        enum E2ETestError error = ValidateMonFixture(&sRequest.party[i].mon, FALSE);

        if (error != E2E_TEST_ERROR_NONE)
            return error;
        if (sRequest.party[i].fainted > TRUE
         || sRequest.party[i].reserved[0] != 0
         || sRequest.party[i].reserved[1] != 0
         || sRequest.party[i].reserved[2] != 0)
            return E2E_TEST_ERROR_PARTY;
    }
    if (sRequest.bagItemCount > E2E_TEST_MAX_BAG_ITEMS)
        return E2E_TEST_ERROR_BAG_ITEM_COUNT;
    for (i = 0; i < sRequest.bagItemCount; i++)
    {
        if (sRequest.bagItems[i].item == ITEM_NONE
         || sRequest.bagItems[i].item >= ITEMS_COUNT
         || GetItemPocket(sRequest.bagItems[i].item) >= POCKETS_COUNT)
            return E2E_TEST_ERROR_BAG_ITEM;
        if (sRequest.bagItems[i].quantity == 0
         || sRequest.bagItems[i].quantity > MAX_BAG_ITEM_CAPACITY)
            return E2E_TEST_ERROR_ITEM_QUANTITY;
    }
    if (sRequest.pcSlotCount > E2E_TEST_MAX_PC_SLOTS)
        return E2E_TEST_ERROR_PC_SLOT_COUNT;
    if (sRequest.currentBox >= TOTAL_BOXES_COUNT)
        return E2E_TEST_ERROR_PC_BOX;
    for (i = 0; i < sRequest.pcSlotCount; i++)
    {
        enum E2ETestError error;
        u32 j;

        if (sRequest.pcSlots[i].boxId >= TOTAL_BOXES_COUNT)
            return E2E_TEST_ERROR_PC_BOX;
        if (sRequest.pcSlots[i].boxPosition >= IN_BOX_COUNT)
            return E2E_TEST_ERROR_PC_SLOT;
        if (sRequest.pcSlots[i].reserved[0] != 0 || sRequest.pcSlots[i].reserved[1] != 0)
            return E2E_TEST_ERROR_PC_SLOT;
        for (j = 0; j < i; j++)
        {
            if (sRequest.pcSlots[i].boxId == sRequest.pcSlots[j].boxId
             && sRequest.pcSlots[i].boxPosition == sRequest.pcSlots[j].boxPosition)
                return E2E_TEST_ERROR_PC_SLOT;
        }
        error = ValidateMonFixture(&sRequest.pcSlots[i].mon, TRUE);
        if (error != E2E_TEST_ERROR_NONE)
            return error;
    }
    if (sRequest.hmsOverwrite > TRUE)
        return E2E_TEST_ERROR_PARTY;
    if (sRequest.fullPocketMask & ~E2E_TEST_FULL_POCKET_MASK)
        return E2E_TEST_ERROR_FULL_POCKET_MASK;
    if (sRequest.applyLeagueCircuit > TRUE)
        return E2E_TEST_ERROR_CIRCUIT;
    if (sRequest.applyTrainerRating > TRUE || sRequest.reserved2[0] != 0
     || sRequest.reserved2[1] != 0 || sRequest.reserved2[2] != 0)
        return E2E_TEST_ERROR_CIRCUIT;
    if (sRequest.decoratedSecretBase > TRUE)
        return E2E_TEST_ERROR_COMMAND;
    if (sRequest.battleSpeed > BATTLE_SPEED_COUNT)
        return E2E_TEST_ERROR_BATTLE_SPEED;
    for (i = 0; i < E2E_TEST_LEAGUE_COUNT; i++)
    {
        if (sRequest.regionalBadgeCounts[i] > 8 || sRequest.leagueClears[i] > TRUE)
            return E2E_TEST_ERROR_CIRCUIT;
    }

    return E2E_TEST_ERROR_NONE;
}

static enum E2ETestError ValidateRequest(void)
{
    switch (sRequest.command)
    {
    case E2E_TEST_COMMAND_ARRANGE:
    case E2E_TEST_COMMAND_WARP:
        return ValidateArrangeRequest();
    case E2E_TEST_COMMAND_START_WILD_BATTLE:
        if (ValidateMonFixture(&sRequest.wildMon, FALSE) != E2E_TEST_ERROR_NONE)
            return ValidateMonFixture(&sRequest.wildMon, FALSE);
        if (sRequest.wildMon.isEgg)
            return E2E_TEST_ERROR_PARTY;
        return E2E_TEST_ERROR_NONE;
    case E2E_TEST_COMMAND_GIFT_STORAGE_CAPACITY:
        return sRequest.mapGroup <= 1 ? E2E_TEST_ERROR_NONE : E2E_TEST_ERROR_PC_SLOT;
    case E2E_TEST_COMMAND_SAVE:
    case E2E_TEST_COMMAND_OBSERVE_REGION_MAP:
    case E2E_TEST_COMMAND_OBSERVE_REGION_MAP_SECTION:
    case E2E_TEST_COMMAND_WIN_BATTLE:
    case E2E_TEST_COMMAND_LOSE_BATTLE:
    case E2E_TEST_COMMAND_OBSERVE_FLAG:
        return E2E_TEST_ERROR_NONE;
    case E2E_TEST_COMMAND_OBSERVE_VAR:
        return IsValidFixtureVar(sRequest.mapGroup) ? E2E_TEST_ERROR_NONE : E2E_TEST_ERROR_VAR;
    case E2E_TEST_COMMAND_SET_VAR:
        return IsValidFixtureVar(sRequest.mapGroup) ? E2E_TEST_ERROR_NONE : E2E_TEST_ERROR_VAR;
    case E2E_TEST_COMMAND_SET_TRAINER_RATING:
        return E2E_TEST_ERROR_NONE;
    default:
        return E2E_TEST_ERROR_COMMAND;
    }
}

static void ApplyCheckpointDefaults(void)
{
    StringCopy(gSaveBlock2Ptr->playerName, sDefaultPlayerName);
#if IS_WAYFARER
    gSaveBlock2Ptr->playerGender = WayfarerGetAppearanceProfile(WayfarerGetPlayerAppearanceId())->gender;
#else
    gSaveBlock2Ptr->playerGender = sRequest.checkpoint == E2E_TEST_CHECKPOINT_HOENN_FEMALE_BEFORE_RESCUE
        ? FEMALE : MALE;
#endif

    switch (sRequest.checkpoint)
    {
    case E2E_TEST_CHECKPOINT_BEDROOM_BEFORE_CLOCK:
        VarSet(VAR_NEWBARK_TOWN_STATE, 0);
        VarSet(VAR_NEWBARKTOWN_LABSTATE, 0);
        break;
    case E2E_TEST_CHECKPOINT_NEW_BARK_AFTER_INTRO:
        VarSet(VAR_NEWBARK_TOWN_STATE, 2);
        VarSet(VAR_NEWBARKTOWN_LABSTATE, 0);
        FlagSet(FLAG_SET_WALL_CLOCK); // as New Bark's bedroom-clock scene, which this skips, leaves it
#if IS_WAYFARER
        FlagSet(FLAG_JOHTO_STARTER_CHOICE_COMMITTED);
#endif
        break;
    case E2E_TEST_CHECKPOINT_ELM_LAB_BEFORE_INTRO:
        VarSet(VAR_NEWBARK_TOWN_STATE, 2);
        VarSet(VAR_NEWBARKTOWN_LABSTATE, 0);
        FlagSet(FLAG_SET_WALL_CLOCK); // as New Bark's bedroom-clock scene, which this skips, leaves it
        break;
    }
}

static bool32 ApplyOverrides(void)
{
    u32 i;

    for (i = 0; i < sRequest.varCount; i++)
        VarSet(sRequest.vars[i].id, sRequest.vars[i].value);
    for (i = 0; i < sRequest.flagCount; i++)
    {
        if (sRequest.flags[i].value)
            FlagSet(sRequest.flags[i].id);
        else
            FlagClear(sRequest.flags[i].id);
    }
    if (sRequest.textSpeed != E2E_TEST_KEEP_TEXT_SPEED)
        gSaveBlock2Ptr->optionsTextSpeed = sRequest.textSpeed;
    if (sRequest.useRngSeed)
    {
        SeedRng(sRequest.rngSeed);
        SeedRng2(sRequest.rngSeed);
    }
    ApplyPartyFixtures();
    if (sRequest.checkpoint == E2E_TEST_CHECKPOINT_HOENN_BEFORE_POISON_WHITEOUT)
    {
        u16 hp = 1;
        u32 status = STATUS1_POISON;

        gSaveBlock3Ptr->challengeSettings.tx_Mode_PoisonSurvive = 0;
        for (i = 0; i < gPlayerPartyCount; i++)
        {
            SetMonData(&gPlayerParty[i], MON_DATA_HP, &hp);
            SetMonData(&gPlayerParty[i], MON_DATA_STATUS, &status);
        }
    }
    if (!ApplyBagFixtures())
        return FALSE;
    sObservedBagItemCount = sRequest.bagItemCount;
    memcpy(sObservedBagItems, sRequest.bagItems, sizeof(sObservedBagItems));
    ApplyPcFixtures();
    ApplyHMsOverwriteFixture();
    if (sRequest.battleSpeed != E2E_TEST_DEFAULT_BATTLE_SPEED)
        gSaveBlock3Ptr->challengeSettings.battleSpeed = sRequest.battleSpeed - 1;
    if (sRequest.applyLeagueCircuit)
        ApplyLeagueCircuitFixture();
    if (sRequest.applyTrainerRating)
        SetTrainerRating(sRequest.trainerRating);
    if (sRequest.decoratedSecretBase)
    {
        struct SecretBase *base = &gSaveBlock1Ptr->secretBases[1];

        memset(base, 0, sizeof(*base));
        base->secretBaseId = 1;
        base->decorations[0] = DECOR_SMALL_DESK;
        base->decorationPositions[0] = (4 << 4) | 4;
        base->decorations[1] = DECOR_PICHU_DOLL;
        base->decorationPositions[1] = (6 << 4) | 4;
        VarSet(WAYFARER_HOENN_CURRENT_SECRET_BASE_VAR, 1);
    }
    ResetObservations();

    return TRUE;
}

static void StartWarp(void)
{
    SetWarpDestination(sMapGroup, sMapNum, WARP_ID_NONE, sX, sY);
    WarpIntoMap();
    // Admission recovery can redirect the requested map to its lobby.
    sMapGroup = gSaveBlock1Ptr->location.mapGroup;
    sMapNum = gSaveBlock1Ptr->location.mapNum;
    sX = gSaveBlock1Ptr->pos.x;
    sY = gSaveBlock1Ptr->pos.y;
    gFieldCallback = FieldCB_WarpExitFadeFromBlack;
    gFieldCallback2 = NULL;
    PublishResult(E2E_TEST_STATUS_RUNNING, E2E_TEST_ARRANGE_PHASE_WARP, E2E_TEST_ERROR_NONE);
    SetMainCallback2(CB2_LoadMap);
    sStage = E2E_TEST_STAGE_WAIT_FIELD;
}

static bool32 IsStorageStateMachineActive(void)
{
    u8 uiState;
    u8 mode;
    u8 cursorArea;
    u8 cursorPosition;
    bool8 movingMon;

    E2ETest_GetStorageUiState(&uiState, &mode, &cursorArea, &cursorPosition, &movingMon);
    return uiState != E2E_TEST_STORAGE_UI_NONE;
}

static void StartWildBattle(void)
{
    u32 move;

    CreateWildMon(sRequest.wildMon.species, sRequest.wildMon.level);
    for (move = 0; move < MAX_MON_MOVES; move++)
        SetMonMoveSlot(&gEnemyParty[0], sRequest.wildMon.moves[move], move);
    ResetObservations();
    gE2ETestRequest.status = E2E_TEST_STATUS_RUNNING;
    PublishResult(E2E_TEST_STATUS_RUNNING, E2E_TEST_ARRANGE_PHASE_FIELD_READY, E2E_TEST_ERROR_NONE);
    TrainerOnlyResetEncounter();
    if (TrainerOnlyCanEnterWildEncounter())
        TrainerOnlyPrepareEncounter();
    BattleSetup_StartWildBattle();
    sStage = E2E_TEST_STAGE_WAIT_BATTLE;
}

static void BeginRequest(void)
{
    enum E2ETestError error;

    CopyRequest();
    error = ValidateRequest();
    if (error != E2E_TEST_ERROR_NONE)
    {
        FailRequest(error);
        return;
    }

    if (sRequest.command == E2E_TEST_COMMAND_WIN_BATTLE
     || sRequest.command == E2E_TEST_COMMAND_LOSE_BATTLE)
    {
        if (!gMain.inBattle)
        {
            FailRequest(E2E_TEST_ERROR_BUSY);
            return;
        }

        if (sRequest.command == E2E_TEST_COMMAND_LOSE_BATTLE)
            BattleDebug_LostBattle();
        else
            BattleDebug_WonBattle();
        gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
        PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_STATE, E2E_TEST_ERROR_NONE);
        return;
    }

    // Observation is read-only and VarGet is valid while a battle or field
    // dialogue owns input. Storage retains its stricter command boundary.
    if ((gMain.inBattle && sRequest.command != E2E_TEST_COMMAND_OBSERVE_VAR)
     || IsStorageStateMachineActive())
    {
        FailRequest(E2E_TEST_ERROR_BUSY);
        return;
    }

    if (sRequest.command == E2E_TEST_COMMAND_GIFT_STORAGE_CAPACITY)
    {
        struct Pokemon mon;
        struct BoxPokemon empty = {0};
        const struct E2ETestMonFixture fixture = {
            .species = SPECIES_PIDGEY, .moves = {MOVE_TACKLE}, .level = 5,
        };
        u32 box, slot;

        if (!IsSettledOverworld())
        {
            FailRequest(E2E_TEST_ERROR_BUSY);
            return;
        }
        if (sRequest.mapGroup)
        {
            while (gPlayerPartyCount < PARTY_SIZE)
            {
                CreateFixtureMon(&gPlayerParty[gPlayerPartyCount], &fixture, gPlayerPartyCount + 100, FALSE);
                gPlayerPartyCount++;
            }
            CreateFixtureMon(&mon, &fixture, 200, FALSE);
            for (box = 0; box < TOTAL_BOXES_COUNT; box++)
                for (slot = 0; slot < IN_BOX_COUNT; slot++)
                    SetBoxMonAt(box, slot, &mon.box);
        }
        else
        {
            SetBoxMonAt(0, 0, &empty);
            VarSet(VAR_PC_BOX_TO_SEND_MON, 0);
            sObservedPcSlotCount = 1;
            sObservedPcSlots[0].boxId = 0;
            sObservedPcSlots[0].boxPosition = 0;
        }
        sMapGroup = gSaveBlock1Ptr->location.mapGroup;
        sMapNum = gSaveBlock1Ptr->location.mapNum;
        sX = gSaveBlock1Ptr->pos.x;
        sY = gSaveBlock1Ptr->pos.y;
        gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
        PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_STATE, E2E_TEST_ERROR_NONE);
        return;
    }

    if (sRequest.command == E2E_TEST_COMMAND_WARP)
    {
        if (!IsSettledOverworld())
        {
            FailRequest(E2E_TEST_ERROR_BUSY);
            return;
        }
        gE2ETestRequest.status = E2E_TEST_STATUS_RUNNING;
        StartWarp();
        return;
    }

    if (sRequest.command == E2E_TEST_COMMAND_START_WILD_BATTLE)
    {
        if (!IsSettledOverworld())
        {
            FailRequest(E2E_TEST_ERROR_BUSY);
            return;
        }
        sMapGroup = gSaveBlock1Ptr->location.mapGroup;
        sMapNum = gSaveBlock1Ptr->location.mapNum;
        sX = gSaveBlock1Ptr->pos.x;
        sY = gSaveBlock1Ptr->pos.y;
        StartWildBattle();
        return;
    }

    if (sRequest.command == E2E_TEST_COMMAND_SAVE)
    {
        u8 saveStatus;

        if (!IsSettledOverworld())
        {
            FailRequest(E2E_TEST_ERROR_BUSY);
            return;
        }
        gE2ETestRequest.status = E2E_TEST_STATUS_RUNNING;
        PublishResult(E2E_TEST_STATUS_RUNNING, E2E_TEST_ARRANGE_PHASE_STATE, E2E_TEST_ERROR_NONE);
        SaveMapView();
        if (gDifferentSaveFile == TRUE)
        {
            saveStatus = TrySavingData(SAVE_OVERWRITE_DIFFERENT_FILE);
            gDifferentSaveFile = FALSE;
        }
        else
        {
            saveStatus = TrySavingData(SAVE_NORMAL);
        }
        if (saveStatus != SAVE_STATUS_OK)
        {
            FailRequest(E2E_TEST_ERROR_SAVE);
            return;
        }
        gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
        PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_STATE, E2E_TEST_ERROR_NONE);
        return;
    }

    if (sRequest.command == E2E_TEST_COMMAND_OBSERVE_REGION_MAP)
    {
        if (!IsSettledOverworld())
        {
            FailRequest(E2E_TEST_ERROR_BUSY);
            return;
        }

        // Exercise the same initialization entry point used by the Pokedex
        // area screen. The retained test-only storage keeps region_map.c's
        // internal pointer valid until the next real region-map UI replaces it.
        memset(&sObservedPokedexRegionMap, 0, sizeof(sObservedPokedexRegionMap));
        ShowRegionMapForPokedexAreaScreen(&sObservedPokedexRegionMap);
        sMapGroup = GetRegionMapType(gMapHeader.regionMapSectionId);
        sMapNum = sObservedPokedexRegionMap.mapSecId;
        sX = sObservedPokedexRegionMap.cursorPosX;
        sY = sObservedPokedexRegionMap.cursorPosY;
        gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
        PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_STATE, E2E_TEST_ERROR_NONE);
        return;
    }

    if (sRequest.command == E2E_TEST_COMMAND_OBSERVE_REGION_MAP_SECTION)
    {
        if (!IsSettledOverworld())
        {
            FailRequest(E2E_TEST_ERROR_BUSY);
            return;
        }

        sMapGroup = GetRegionMapType(gMapHeader.regionMapSectionId);
        sMapNum = GetRegionMapSecIdAt(sRequest.x, sRequest.y);
        sX = sRequest.x;
        sY = sRequest.y;
        gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
        PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_STATE, E2E_TEST_ERROR_NONE);
        return;
    }

    if (sRequest.command == E2E_TEST_COMMAND_OBSERVE_FLAG)
    {
        if (gSaveBlock1Ptr == NULL || gSaveBlock3Ptr == NULL)
        {
            FailRequest(E2E_TEST_ERROR_BUSY);
            return;
        }

        sMapGroup = gSaveBlock1Ptr->location.mapGroup;
        sMapNum = gSaveBlock1Ptr->location.mapNum;
        sX = FlagGet(sRequest.mapGroup);
        sY = 0;
        gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
        PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_STATE, E2E_TEST_ERROR_NONE);
        return;
    }

    if (sRequest.command == E2E_TEST_COMMAND_OBSERVE_VAR)
    {
        if (gSaveBlock1Ptr == NULL)
        {
            FailRequest(E2E_TEST_ERROR_BUSY);
            return;
        }

        sMapGroup = gSaveBlock1Ptr->location.mapGroup;
        sMapNum = gSaveBlock1Ptr->location.mapNum;
        sX = VarGet(sRequest.mapGroup);
        sY = 0;
        gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
        PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_STATE, E2E_TEST_ERROR_NONE);
        return;
    }

    if (sRequest.command == E2E_TEST_COMMAND_SET_VAR)
    {
        if (!IsSettledOverworld())
        {
            FailRequest(E2E_TEST_ERROR_BUSY);
            return;
        }

        VarSet(sRequest.mapGroup, sRequest.mapNum);
        sMapGroup = gSaveBlock1Ptr->location.mapGroup;
        sMapNum = gSaveBlock1Ptr->location.mapNum;
        sX = VarGet(sRequest.mapGroup);
        sY = 0;
        gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
        PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_STATE, E2E_TEST_ERROR_NONE);
        return;
    }

    if (sRequest.command == E2E_TEST_COMMAND_SET_TRAINER_RATING)
    {
        if (!IsSettledOverworld())
        {
            FailRequest(E2E_TEST_ERROR_BUSY);
            return;
        }

        SetTrainerRating(sRequest.trainerRating);
        sMapGroup = gSaveBlock1Ptr->location.mapGroup;
        sMapNum = gSaveBlock1Ptr->location.mapNum;
        sX = gSaveBlock1Ptr->pos.x;
        sY = gSaveBlock1Ptr->pos.y;
        gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
        PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_STATE, E2E_TEST_ERROR_NONE);
        return;
    }

    if (gSaveBlock1Ptr == NULL || gSaveBlock2Ptr == NULL)
        SetSaveBlocksPointers(0);

    gE2ETestRequest.status = E2E_TEST_STATUS_RUNNING;
    PublishResult(E2E_TEST_STATUS_RUNNING, E2E_TEST_ARRANGE_PHASE_NEW_GAME, E2E_TEST_ERROR_NONE);
    gSaveBlock2Ptr->playerGender = sRequest.checkpoint == E2E_TEST_CHECKPOINT_HOENN_FEMALE_BEFORE_RESCUE
        ? FEMALE : MALE;
#if IS_WAYFARER
    WayfarerResetPendingAppearance();
    if (!WayfarerConfirmPendingAppearance(sRequest.appearanceId != APPEARANCE_NONE ? sRequest.appearanceId
        : (gSaveBlock2Ptr->playerGender == FEMALE ? APPEARANCE_KRIS : APPEARANCE_GOLD)))
    {
        FailRequest(E2E_TEST_ERROR_APPEARANCE);
        return;
    }
    WayfarerResetPendingOrigin();
    WayfarerConfirmPendingOrigin(sRequest.checkpoint == E2E_TEST_CHECKPOINT_HOENN_BEFORE_RESCUE
        || sRequest.checkpoint == E2E_TEST_CHECKPOINT_HOENN_FEMALE_BEFORE_RESCUE
        || sRequest.checkpoint == E2E_TEST_CHECKPOINT_HOENN_BEFORE_POISON_WHITEOUT
        ? ORIGIN_LITTLEROOT : ORIGIN_NEW_BARK);
#endif
    SetMainCallback2(CB2_NewGame);
    sStage = E2E_TEST_STAGE_WAIT_NEW_GAME;
}

static void UpdateRequest(void)
{
    if (sStage != E2E_TEST_STAGE_IDLE && gE2ETestRequest.status == E2E_TEST_STATUS_PENDING)
    {
        RejectPendingRequestWhileBusy();
        return;
    }
    if (sRejectedResultFrames != 0)
    {
        sRejectedResultFrames--;
        return;
    }

    switch (sStage)
    {
    case E2E_TEST_STAGE_IDLE:
        if (gE2ETestRequest.status == E2E_TEST_STATUS_PENDING)
            BeginRequest();
        break;
    case E2E_TEST_STAGE_WAIT_NEW_GAME:
        if (!IsSettledOverworld())
            break;
        PublishResult(E2E_TEST_STATUS_RUNNING, E2E_TEST_ARRANGE_PHASE_STATE, E2E_TEST_ERROR_NONE);
        ApplyCheckpointDefaults();
        if (!ApplyOverrides())
        {
            FailRequest(E2E_TEST_ERROR_BAG_ITEM);
            break;
        }
        StartWarp();
        break;
    case E2E_TEST_STAGE_WAIT_FIELD:
        if (sRequest.command == E2E_TEST_COMMAND_WARP
         && gMain.callback1 == CB1_Overworld && gMain.callback2 == CB2_Overworld
         && gSaveBlock1Ptr->location.mapGroup == sMapGroup
         && gSaveBlock1Ptr->location.mapNum == sMapNum
         && ScriptContext_IsEnabled())
        {
            sStage = E2E_TEST_STAGE_IDLE;
            gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
            PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_FIELD_READY, E2E_TEST_ERROR_NONE);
            break;
        }
        if (!IsSettledOverworld()
         || gSaveBlock1Ptr->location.mapGroup != sMapGroup
         || gSaveBlock1Ptr->location.mapNum != sMapNum)
            break;
        PlayerFaceDirection(sRequest.facing);
        sStage = E2E_TEST_STAGE_WAIT_FACING;
        break;
    case E2E_TEST_STAGE_WAIT_FACING:
        if (!IsSettledOverworld() || !IsPlayerStandingStill())
            break;
        sStage = E2E_TEST_STAGE_IDLE;
        gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
        PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_FIELD_READY, E2E_TEST_ERROR_NONE);
        break;
    case E2E_TEST_STAGE_WAIT_BATTLE:
    {
        u8 cursor;

        if (!gMain.inBattle
         || (!E2ETest_IsBattleTextReady() && !E2ETest_GetBattleActionMenuState(&cursor) && !E2ETest_GetTrainerOnlyActionMenuState(&cursor)))
            break;
        sStage = E2E_TEST_STAGE_IDLE;
        gE2ETestRequest.status = E2E_TEST_STATUS_SUCCESS;
        PublishResult(E2E_TEST_STATUS_SUCCESS, E2E_TEST_ARRANGE_PHASE_FIELD_READY, E2E_TEST_ERROR_NONE);
        break;
    }
    }
}

static u8 CountSurfBlobs(void)
{
    u32 i;
    u8 count = 0;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].callback == UpdateSurfBlobFieldEffect)
            count++;
    }
    return count;
}

static void RecordSecretBaseState(void)
{
    u16 baseIndex = VarGet(WAYFARER_HOENN_CURRENT_SECRET_BASE_VAR);
    const struct SecretBase *base;
    u32 fingerprint = 2166136261;
    u32 i;

    if (baseIndex >= SECRET_BASES_COUNT)
        baseIndex = 0;
    base = &gSaveBlock1Ptr->secretBases[baseIndex];
    gE2ETestState.secretBaseDecorationCount = 0;
    for (i = 0; i < DECOR_MAX_SECRET_BASE; i++)
    {
        if (base->decorations[i] != DECOR_NONE)
            gE2ETestState.secretBaseDecorationCount++;
        fingerprint = (fingerprint ^ base->decorations[i]) * 16777619;
        fingerprint = (fingerprint ^ base->decorationPositions[i]) * 16777619;
    }
    gE2ETestState.secretBaseDecorationFingerprint = fingerprint;
}

static void RecordObjectEvents(void)
{
    u32 i;

    gE2ETestState.objectEventCount = 0;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        const struct ObjectEvent *objectEvent = &gObjectEvents[i];
        struct E2ETestObservedObjectEvent *observed;

        if (!objectEvent->active)
            continue;
        observed = (struct E2ETestObservedObjectEvent *)&gE2ETestState.objectEvents[gE2ETestState.objectEventCount++];
        // Object-event coordinates carry the engine's border offset; expose the
        // same map-coordinate system used by map JSON and the player snapshot.
        observed->x = objectEvent->currentCoords.x - MAP_OFFSET;
        observed->y = objectEvent->currentCoords.y - MAP_OFFSET;
        observed->localId = objectEvent->localId;
        observed->mapGroup = objectEvent->mapGroup;
        observed->mapNum = objectEvent->mapNum;
        observed->movementType = objectEvent->movementType;
        observed->movementDirection = objectEvent->movementDirection;
        observed->facingDirection = objectEvent->facingDirection;
        observed->visible = !objectEvent->invisible;
        observed->moving = objectEvent->singleMovementActive || objectEvent->heldMovementActive;
    }
}

static void UpdateState(void)
{
    bool32 overworld = gMain.callback1 == CB1_Overworld && gMain.callback2 == CB2_Overworld;
    u32 i;
    u8 partyMenuActionCount;
    u8 partyMenuActions[E2E_TEST_MAX_PARTY_MENU_ACTIONS];
    u8 storageCursorArea;
    u8 storageCursorPosition;
    u8 storageUiState;
    u8 storageMode;
    bool8 storageMovingMon;
    u8 trainerCardState;

    // Opens the snapshot; E2ETest_Update closes it with committedFrame.
    gE2ETestState.frame++;
    gE2ETestState.starterChooseStage = E2ETest_GetStarterChooseStage();
    gE2ETestState.originIntroStage = 0;
#if IS_WAYFARER
    gE2ETestState.originIntroStage = E2ETest_GetOriginIntroStage();
    gE2ETestState.appearanceCandidate = WayfarerGetPendingAppearanceCandidate();
    gE2ETestState.appearanceConfirmed = WayfarerGetConfirmedPendingAppearance();
    gE2ETestState.appearanceIntroStage = E2ETest_GetAppearanceIntroStage();
    gE2ETestState.playerAppearanceId = gSaveBlock3Ptr == NULL ? APPEARANCE_NONE
        : gSaveBlock3Ptr->wayfarerHoenn.playerAppearanceId;
#endif
    {
        struct TrainerOnlyState trainer;
        TrainerOnlyReadState(&trainer);
        gE2ETestState.trainerOnlyState[0] = trainer.active;
        gE2ETestState.trainerOnlyState[1] = trainer.initialCatchFactor;
        gE2ETestState.trainerOnlyState[2] = trainer.catchFactor;
        gE2ETestState.trainerOnlyState[3] = trainer.escapeFactor;
        gE2ETestState.trainerOnlyState[4] = trainer.approach;
        gE2ETestState.trainerOnlyState[5] = trainer.anger;
        gE2ETestState.trainerOnlyState[6] = trainer.foodTurns;
        gE2ETestState.trainerOnlyState[7] = trainer.rocks;
        gE2ETestState.trainerOnlyState[8] = trainer.completedTurns;
        gE2ETestState.trainerOnlyState[9] = trainer.escapeAttempts;
        gE2ETestState.trainerOnlyState[10] = trainer.warned;
        gE2ETestState.trainerOnlyState[11] = gBattleOutcome;
    }
    gE2ETestState.phase = E2E_TEST_GAME_PHASE_BOOT;
    gE2ETestState.ready = FALSE;
    gE2ETestState.controlsLocked = TRUE;
    gE2ETestState.scriptActive = FALSE;
    gE2ETestState.dialogueOpen = FALSE;
    gE2ETestState.awaitingButton = FALSE;
    gE2ETestState.facing = 0;
    gE2ETestState.avatarFlags = 0;
    gE2ETestState.avatarSurfing = FALSE;
    gE2ETestState.surfBlobCount = 0;
    gE2ETestState.surfEffectActive = FALSE;
    gE2ETestState.fieldMoveMove = sLastFieldMove;
    gE2ETestState.fieldMoveUser = sLastFieldMoveUser;
    gE2ETestState.fieldMoveResult = sLastFieldMoveResult;
    gE2ETestState.fieldMoveUnlocked = sLastFieldMoveUnlocked;
    gE2ETestState.fieldMoveUserSpecies = SPECIES_NONE;
    gE2ETestState.partyCount = 0;
    gE2ETestState.hmsOverwrite = FALSE;
    gE2ETestState.uiMode = E2E_TEST_UI_OVERWORLD;
    gE2ETestState.partyMenuActionCount = 0;
    gE2ETestState.dialogueMessage = sLastDialogueMessage;
    gE2ETestState.dialogueSequence = sDialogueSequence;
    memcpy((void *)gE2ETestState.dialogueText, sLastDialogueText, sizeof(sLastDialogueText));
    memcpy((void *)gE2ETestState.fullDialogueText, sLastFullDialogueText, sizeof(sLastFullDialogueText));
    gE2ETestState.battleDialogueSequence = sBattleDialogueSequence;
    memcpy((void *)gE2ETestState.battleDialogueText, sLastBattleDialogueText, sizeof(sLastBattleDialogueText));
    gE2ETestState.choiceKind = sChoiceKind;
    gE2ETestState.choiceCursor = sChoiceCursor;
    gE2ETestState.choiceOptionCount = sChoiceOptionCount;
    gE2ETestState.choiceResult = sChoiceResult;
    gE2ETestState.displayedMonSpecies = sDisplayedMonSpecies;
    gE2ETestState.objectEventCount = 0;
    gE2ETestState.partyEggMask = 0;
    gE2ETestState.partyFaintedMask = 0;
    gE2ETestState.battleEnemySpecies = SPECIES_NONE;
    gE2ETestState.caughtSpecies = sCaughtSpecies;
    gE2ETestState.lastUsedItem = gLastUsedItem;
    gE2ETestState.battleEnemyLevel = 0;
    gE2ETestState.battleActive = gMain.inBattle;
    gE2ETestState.battleFieldStatuses = gMain.inBattle ? gFieldStatuses : 0;
    gE2ETestState.battleSideStatuses[0] = gMain.inBattle ? gSideStatuses[B_SIDE_PLAYER] : 0;
    gE2ETestState.battleSideStatuses[1] = gMain.inBattle ? gSideStatuses[B_SIDE_OPPONENT] : 0;
    gE2ETestState.battleWeather = gMain.inBattle ? gBattleWeather : 0;
    gE2ETestState.overworldWeather = 0;
    gE2ETestState.battleHazardMasks[0] = 0;
    gE2ETestState.battleHazardMasks[1] = 0;
    if (gMain.inBattle && gBattleStruct != NULL)
    {
        for (i = 0; i < 2; i++)
        {
            if (IsHazardOnSide(i, HAZARDS_STICKY_WEB))
                gE2ETestState.battleHazardMasks[i] |= 1;
            if (IsHazardOnSide(i, HAZARDS_STEALTH_ROCK))
                gE2ETestState.battleHazardMasks[i] |= 2;
        }
    }
    gE2ETestState.catchSwapState = sCatchSwapState;
    gE2ETestState.catchSwapCursor = sCatchSwapCursor;
    gE2ETestState.catchSwapSelectedParty = sCatchSwapSelectedParty;
    gE2ETestState.catchSwapBox = sCatchSwapBox;
    gE2ETestState.catchSwapSlot = sCatchSwapSlot;
    gE2ETestState.storageUiState = E2E_TEST_STORAGE_UI_NONE;
    gE2ETestState.storageOpen = FALSE;
    gE2ETestState.storageReady = FALSE;
    gE2ETestState.storageCursorArea = 0xFF;
    gE2ETestState.storageCursorPosition = 0xFF;
    gE2ETestState.storageMovingMon = FALSE;
    gE2ETestState.storageCurrentBox = TOTAL_BOXES_COUNT;
    gE2ETestState.pcSlotCount = sObservedPcSlotCount;
    gE2ETestState.battleUiState = gMain.inBattle ? E2E_TEST_BATTLE_UI_OTHER : E2E_TEST_BATTLE_UI_NONE;
    gE2ETestState.battleCursor = 0xFF;
    gE2ETestState.battleBagPocket = 0xFF;
    gE2ETestState.battleBagItem = ITEM_NONE;
    gE2ETestState.storageMode = E2E_TEST_STORAGE_MODE_NONE;
    gE2ETestState.globalBadgeCount = 0;
    gE2ETestState.reservedTrainerRating = 0;
    gE2ETestState.trainerRating = 0;
    gE2ETestState.leagueRunActive = FALSE;
    gE2ETestState.leagueRunStage = CIRCUIT_STAGE_NONE;
    gE2ETestState.reservedLeagueRunRating = 0;
    gE2ETestState.leagueRunRating = 0;
    gE2ETestState.leagueRunReplay = FALSE;
    gE2ETestState.leagueEventId = 0;
    gE2ETestState.leagueEventWorldProgress = 0;
    gE2ETestState.leagueEventAcceptedLeague = 0;
    gE2ETestState.leagueEventInvitationState = 0;
    gE2ETestState.leagueInvitedLeague = 0;
    gE2ETestState.leagueDaysRemaining = 0;
    gE2ETestState.leagueResultCall = 0;
    for (i = 0; i < E2E_TEST_LEAGUE_LINEUP_SIZE; i++)
    {
        gE2ETestState.leagueEventCharacterIds[i] = 0;
        gE2ETestState.leagueEventLeadSpecies[i] = SPECIES_NONE;
        gE2ETestState.leagueEventTeamSizes[i] = 0;
        gE2ETestState.leagueEventLeadLevels[i] = 0;
    }
    gE2ETestState.regionalChampionMask = 0;
    gE2ETestState.trainerCardState = E2E_TEST_TRAINER_CARD_NONE;
    for (i = 0; i < E2E_TEST_LEAGUE_COUNT; i++)
    {
        gE2ETestState.regionalBadgeCounts[i] = 0;
        gE2ETestState.leagueClears[i] = FALSE;
        gE2ETestState.leagueStatuses[i] = E2E_TEST_LEAGUE_LOCKED;
    }
    gE2ETestState.mapGroup = E2E_TEST_KEEP_MAP;
    gE2ETestState.mapNum = E2E_TEST_KEEP_MAP;
    gE2ETestState.x = E2E_TEST_KEEP_COORDINATE;
    gE2ETestState.y = E2E_TEST_KEEP_COORDINATE;
    for (i = 0; i < E2E_TEST_MAX_PARTY; i++)
    {
        u32 move;

        gE2ETestState.partySpecies[i] = SPECIES_NONE;
        for (move = 0; move < MAX_MON_MOVES; move++)
            gE2ETestState.partyMoves[i][move] = MOVE_NONE;
    }
    for (i = 0; i < E2E_TEST_MAX_BAG_ITEMS; i++)
    {
        gE2ETestState.bagItemCounts[i] = 0;
        gE2ETestState.bagItemIds[i] = ITEM_NONE;
        gE2ETestState.partyMenuActions[i] = 0xFF;
    }
    for (i = 0; i < E2E_TEST_MAX_PC_SLOTS; i++)
    {
        u32 move;

        gE2ETestState.pcSlots[i].species = SPECIES_NONE;
        for (move = 0; move < MAX_MON_MOVES; move++)
            gE2ETestState.pcSlots[i].moves[move] = MOVE_NONE;
        gE2ETestState.pcSlots[i].level = 0;
        gE2ETestState.pcSlots[i].isEgg = FALSE;
        gE2ETestState.pcSlots[i].boxId = TOTAL_BOXES_COUNT;
        gE2ETestState.pcSlots[i].boxPosition = IN_BOX_COUNT;
        gE2ETestState.pcSlots[i].reserved = 0;
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
        gE2ETestState.battleEnemyMoves[i] = MOVE_NONE;

    if (gMain.inBattle)
        gE2ETestState.phase = E2E_TEST_GAME_PHASE_BATTLE;
    else if (overworld)
        gE2ETestState.phase = IsFieldMessageBoxHidden()
            ? E2E_TEST_GAME_PHASE_OVERWORLD
            : E2E_TEST_GAME_PHASE_DIALOGUE;

    if (gSaveBlock1Ptr == NULL)
        return;

    if (overworld)
        gE2ETestState.overworldWeather = GetCurrentWeather();

    for (i = 0; i < E2E_TEST_LEAGUE_COUNT; i++)
    {
        enum Region region = sCircuitRegions[i];

        gE2ETestState.regionalBadgeCounts[i] = GetBadgeCountForRegion(region);
        enum CircuitStage stage = CIRCUIT_STAGE_INDIGO + i;

        gE2ETestState.leagueClears[i] = HasClearedCircuitStage(stage);
        if (gE2ETestState.leagueClears[i])
            gE2ETestState.leagueStatuses[i] = E2E_TEST_LEAGUE_CLEARED;
        else if (IsCircuitStageAvailable(stage))
            gE2ETestState.leagueStatuses[i] = E2E_TEST_LEAGUE_AVAILABLE;
        if (GetChampionStateForRegion(region))
            gE2ETestState.regionalChampionMask |= 1 << i;
    }
    gE2ETestState.globalBadgeCount = GetGlobalBadgeCount();
    gE2ETestState.trainerRating = GetTrainerRating();
#if IS_WAYFARER
    if (gSaveBlock3Ptr != NULL)
    {
        gE2ETestState.startingOriginId = WayfarerGetStartingOriginId();
        gE2ETestState.johtoStarterChoice = VarGet(VAR_STARTER_MON);
        gE2ETestState.hoennStarterChoice = VarGet(VAR_HOENN_STARTER_CHOICE);
        gE2ETestState.maidenVoyageState = VarGet(VAR_SSAQUA_STATE);
        gE2ETestState.originCurrentRegion = WayfarerGetSavedCurrentRegion();
        gE2ETestState.originVisitedRegions = GetRegionVisitedState(REGION_KANTO)
            | (GetRegionVisitedState(REGION_JOHTO) << 1)
            | (GetRegionVisitedState(REGION_HOENN) << 2);
        gE2ETestState.originHoennInitialized = WayfarerHoennStateIsInitialized();
        gE2ETestState.johtoStarterCommitted = FlagGet(FLAG_JOHTO_STARTER_CHOICE_COMMITTED);
        gE2ETestState.johtoStarterReceived = FlagGet(FLAG_JOHTO_STARTER_RECEIVED);
        gE2ETestState.hoennStarterReceived = FlagGet(FLAG_HOENN_STARTER_RECEIVED);
        gE2ETestState.lastHealMapGroup = gSaveBlock1Ptr->lastHealLocation.mapGroup;
        gE2ETestState.lastHealMapNum = gSaveBlock1Ptr->lastHealLocation.mapNum;
        gE2ETestState.lastHealWarpId = gSaveBlock1Ptr->lastHealLocation.warpId;
        gE2ETestState.lastHealX = gSaveBlock1Ptr->lastHealLocation.x;
        gE2ETestState.lastHealY = gSaveBlock1Ptr->lastHealLocation.y;
        gE2ETestState.playerGender = gSaveBlock2Ptr->playerGender;
        gE2ETestState.originEquipment = FlagGet(FLAG_RECEIVED_RUNNING_SHOES)
            | (FlagGet(FLAG_SYS_POKEDEX_GET) << 1);
        gE2ETestState.littlerootTownState = VarGet(HOENN_VAR_ID(VAR_LITTLEROOT_TOWN_STATE));
        gE2ETestState.leagueRunActive = gSaveBlock3Ptr->wayfarerHoenn.leagueRun.active;
        gE2ETestState.leagueRunStage = gSaveBlock3Ptr->wayfarerHoenn.leagueRun.stage;
        gE2ETestState.leagueRunRating = gSaveBlock3Ptr->wayfarerHoenn.leagueRun.ratingAtEntry;
        gE2ETestState.leagueRunReplay = gSaveBlock3Ptr->wayfarerHoenn.leagueRun.replay;
#if WAYFARER_LEAGUE_EVENTS
        gE2ETestState.leagueEventId = GetAcceptedLeagueEventId();
        gE2ETestState.leagueEventWorldProgress = GetAcceptedLeagueEventWorldProgress();
        gE2ETestState.leagueEventAcceptedLeague = GetAcceptedLeagueEventLeagueId();
        gE2ETestState.leagueEventInvitationState = gSaveBlock3Ptr->leagueEvent.invitationState;
        gE2ETestState.leagueInvitedLeague = GetLeagueInvitationLeague();
        gE2ETestState.leagueDaysRemaining = GetLeagueInvitationDaysRemaining();
        gE2ETestState.leagueResultCall = GetLeagueResultCall();
        if (gE2ETestState.leagueEventId != 0)
        {
            for (i = 0; i < E2E_TEST_LEAGUE_LINEUP_SIZE; i++)
            {
                const struct LeagueSavedTeam *team;

                if (GetAcceptedLeagueEventMember(i, &team))
                {
                    gE2ETestState.leagueEventCharacterIds[i] = team->characterId;
                    if (team->teamSize != 0 && team->battleOrder[0] < 6)
                    {
                        gE2ETestState.leagueEventLeadSpecies[i] = team->members[team->battleOrder[0]].species;
                        gE2ETestState.leagueEventLeadLevels[i] = team->members[team->battleOrder[0]].level;
                    }
                    gE2ETestState.leagueEventTeamSizes[i] = team->teamSize;
                }
            }
        }
#endif
        gE2ETestState.palletOpeningPhase = gSaveBlock3Ptr->wayfarerPalletOpening.phase;
        gE2ETestState.palletStarterSlot = gSaveBlock3Ptr->wayfarerPalletOpening.starterSlot;
        gE2ETestState.palletOpeningReceipts = gSaveBlock3Ptr->wayfarerPalletOpening.receipts;
    }
#endif
    trainerCardState = E2ETest_GetTrainerCardState();
    gE2ETestState.trainerCardState = trainerCardState;

    gE2ETestState.mapGroup = gSaveBlock1Ptr->location.mapGroup;
    gE2ETestState.mapNum = gSaveBlock1Ptr->location.mapNum;
    gE2ETestState.x = gSaveBlock1Ptr->pos.x;
    gE2ETestState.y = gSaveBlock1Ptr->pos.y;
    gE2ETestState.partyCount = gPlayerPartyCount;
    gE2ETestState.money = GetMoney(&gSaveBlock1Ptr->money);
    gE2ETestState.hmsOverwrite = HMsOverwriteOptionActive();
    RecordObjectEvents();
    RecordSecretBaseState();
    for (i = 0; i < E2E_TEST_MAX_PARTY; i++)
    {
        u32 move;
        struct Pokemon *mon = &gPlayerParty[i];

        gE2ETestState.partySpecies[i] = GetMonData(mon, MON_DATA_SPECIES);
        gE2ETestState.partyHp[i] = GetMonData(mon, MON_DATA_HP);
        gE2ETestState.partyStatus[i] = GetMonData(mon, MON_DATA_STATUS);
        for (move = 0; move < MAX_MON_MOVES; move++)
            gE2ETestState.partyMoves[i][move] = GetMonData(mon, MON_DATA_MOVE1 + move);
        if (GetMonData(mon, MON_DATA_IS_EGG))
            gE2ETestState.partyEggMask |= 1 << i;
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(mon, MON_DATA_HP) == 0)
            gE2ETestState.partyFaintedMask |= 1 << i;
    }
    for (i = 0; i < sObservedBagItemCount; i++)
    {
        gE2ETestState.bagItemIds[i] = sObservedBagItems[i].item;
        gE2ETestState.bagItemCounts[i] = CountTotalItemQuantityInBag(sObservedBagItems[i].item);
    }
    for (i = 0; i < sObservedPcSlotCount; i++)
    {
        u32 move;
        struct BoxPokemon *mon = GetBoxedMonPtr(sObservedPcSlots[i].boxId, sObservedPcSlots[i].boxPosition);

        gE2ETestState.pcSlots[i].species = GetBoxMonData(mon, MON_DATA_SPECIES);
        for (move = 0; move < MAX_MON_MOVES; move++)
            gE2ETestState.pcSlots[i].moves[move] = GetBoxMonData(mon, MON_DATA_MOVE1 + move);
        gE2ETestState.pcSlots[i].level = GetLevelFromBoxMonExp(mon);
        gE2ETestState.pcSlots[i].isEgg = GetBoxMonData(mon, MON_DATA_IS_EGG);
        gE2ETestState.pcSlots[i].boxId = sObservedPcSlots[i].boxId;
        gE2ETestState.pcSlots[i].boxPosition = sObservedPcSlots[i].boxPosition;
        gE2ETestState.pcSlots[i].reserved = 0;
    }
    gE2ETestState.storageCurrentBox = StorageGetCurrentBox();
    E2ETest_GetStorageUiState(&storageUiState, &storageMode, &storageCursorArea, &storageCursorPosition, &storageMovingMon);
    gE2ETestState.storageUiState = storageUiState;
    gE2ETestState.storageMode = storageMode;
    gE2ETestState.storageOpen = storageUiState != E2E_TEST_STORAGE_UI_NONE;
    gE2ETestState.storageReady = storageUiState == E2E_TEST_STORAGE_UI_READY
                              || storageUiState == E2E_TEST_STORAGE_UI_PC_MENU;
    gE2ETestState.storageCursorArea = storageCursorArea;
    gE2ETestState.storageCursorPosition = storageCursorPosition;
    gE2ETestState.storageMovingMon = storageMovingMon;
    if (gMain.inBattle)
    {
        u8 cursor;
        u8 bagUiState;
        u8 pocket;
        u16 item;

        gE2ETestState.battleEnemySpecies = GetMonData(&gEnemyParty[0], MON_DATA_SPECIES);
        gE2ETestState.battleEnemyLevel = GetMonData(&gEnemyParty[0], MON_DATA_LEVEL);
        for (i = 0; i < MAX_MON_MOVES; i++)
            gE2ETestState.battleEnemyMoves[i] = GetMonData(&gEnemyParty[0], MON_DATA_MOVE1 + i);
        if (E2ETest_GetTrainerOnlyActionMenuState(&cursor) || E2ETest_GetBattleActionMenuState(&cursor))
        {
            gE2ETestState.battleUiState = E2E_TEST_BATTLE_UI_ACTION_MENU;
            gE2ETestState.battleCursor = cursor;
        }
        else if (E2ETest_GetBattleMoveMenuState(&cursor))
        {
            gE2ETestState.battleUiState = E2E_TEST_BATTLE_UI_MOVE_MENU;
            gE2ETestState.battleCursor = cursor;
        }
        else if (E2ETest_GetBattleBagState(&bagUiState, &pocket, &item))
        {
            gE2ETestState.battleUiState = bagUiState;
            gE2ETestState.battleBagPocket = pocket;
            gE2ETestState.battleBagItem = item;
        }
        else if (E2ETest_IsCaughtDexReady())
            gE2ETestState.battleUiState = E2E_TEST_BATTLE_UI_CAUGHT_DEX;
        else if (sNicknamePrompt)
        {
            gE2ETestState.battleUiState = E2E_TEST_BATTLE_UI_NICKNAME;
            gE2ETestState.battleCursor = sNicknameCursor;
        }
        else if (sCatchSwapState == E2E_TEST_CATCH_SWAP_PROMPT)
        {
            gE2ETestState.battleUiState = E2E_TEST_BATTLE_UI_CATCH_SWAP_PROMPT;
            gE2ETestState.battleCursor = sCatchSwapCursor;
        }
        else if (E2ETest_GetCatchSwapPartyState(&cursor))
        {
            gE2ETestState.battleUiState = E2E_TEST_BATTLE_UI_CATCH_SWAP_PARTY;
            gE2ETestState.battleCursor = cursor;
        }
        else if (E2ETest_IsBattleTextReady())
            gE2ETestState.battleUiState = E2E_TEST_BATTLE_UI_TEXT;
    }
    if (sLastFieldMoveUser < PARTY_SIZE)
        gE2ETestState.fieldMoveUserSpecies = GetMonData(&gPlayerParty[sLastFieldMoveUser], MON_DATA_SPECIES);
    if (E2ETest_IsSummaryScreenOpen())
        gE2ETestState.uiMode = E2E_TEST_UI_SUMMARY;
    else if (E2ETest_IsPartyMenuOpen())
        gE2ETestState.uiMode = E2E_TEST_UI_PARTY_MENU;
    else if (GetStartMenuWindowId() != WINDOW_NONE)
        gE2ETestState.uiMode = E2E_TEST_UI_PAUSE_MENU;
    else if (!IsFieldMessageBoxHidden())
        gE2ETestState.uiMode = E2E_TEST_UI_DIALOGUE;
    if (trainerCardState != E2E_TEST_TRAINER_CARD_NONE)
        gE2ETestState.uiMode = E2E_TEST_UI_TRAINER_CARD;
    if (gE2ETestState.storageOpen)
        gE2ETestState.uiMode = E2E_TEST_UI_STORAGE;
    else if (gE2ETestState.battleUiState == E2E_TEST_BATTLE_UI_CATCH_SWAP_PROMPT
          || gE2ETestState.battleUiState == E2E_TEST_BATTLE_UI_CATCH_SWAP_PARTY)
        gE2ETestState.uiMode = E2E_TEST_UI_CATCH_SWAP;
    else if (gMain.inBattle
          && gE2ETestState.uiMode != E2E_TEST_UI_PARTY_MENU
          && gE2ETestState.uiMode != E2E_TEST_UI_SUMMARY)
        gE2ETestState.uiMode = E2E_TEST_UI_BATTLE;

    E2ETest_GetPartyMenuActions(partyMenuActions, &partyMenuActionCount);
    gE2ETestState.partyMenuActionCount = partyMenuActionCount;
    for (i = 0; i < partyMenuActionCount; i++)
        gE2ETestState.partyMenuActions[i] = partyMenuActions[i];

    if (!overworld)
        return;

    gE2ETestState.controlsLocked = ArePlayerFieldControlsLocked();
    gE2ETestState.scriptActive = ScriptContext_IsEnabled();
    gE2ETestState.dialogueOpen = !IsFieldMessageBoxHidden();
    gE2ETestState.awaitingButton = E2ETest_IsScriptWaitingForButton();
    gE2ETestState.facing = GetPlayerFacingDirection();
    gE2ETestState.avatarFlags = GetPlayerAvatarFlags();
    gE2ETestState.avatarSurfing = TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING);
    gE2ETestState.surfBlobCount = CountSurfBlobs();
    gE2ETestState.surfEffectActive = FieldEffectActiveListContains(FLDEFF_USE_SURF);
    gE2ETestState.ready = IsSettledOverworld();
}

void E2ETest_Update(void)
{
    // The emulator host can pause anywhere inside UpdateState, for example on
    // a lag frame. frame is bumped first and committedFrame is stamped after
    // the last field write, so a snapshot is complete only when they match.
    UpdateState();
    gE2ETestState.committedFrame = gE2ETestState.frame;
    UpdateRequest();
}

#endif // E2E_TESTING
