#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_partner.h"
#include "battle_util2.h"
#include "data.h"
#include "event_data.h"
#include "follower_npc.h"
#include "item.h"
#include "league_events.h"
#include "league_selection.h"
#include "load_save.h"
#include "mail.h"
#include "notable_haunt_talk.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "notable_moves.h"
#include "notable_quiz.h"
#include "notable_trade.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "save.h"
#include "string_util.h"
#include "trainer_party_scaling.h"
#include "trainer_rating.h"
#include "wayfarer_daily_slots.h"
#include "wayfarer_persistence.h"
#include "wayfarer_world.h"
#include "wayfarer_world_data.h"
#include "wayfarer_world_sim.h"
#include "gba/flash_internal.h"
#include "test/test.h"
#include "constants/battle_partner.h"
#include "constants/characters.h"
#include "constants/event_objects.h"
#include "constants/heal_locations.h"
#include "constants/notable_trade.h"
#include "constants/notable_trainers.h"
#include "constants/pokeball.h"
#include "constants/species.h"
#include "constants/wayfarer_origin.h"

// The traded slot on the trainer's team (the Notable haunts roadmap spec: "The trainer's team after a trade", and
// Engine notes "Trade engine"): the player's POKéMON in the slot the offered filler left, in every battle and as the
// buddy, read from the saved record.

#if IS_WAYFARER

#define BROCK_OFFER_SLOT 4      // roster slot 5, Omastar: the highest-numbered slot that isn't an ace
#define ONE_TYPE_OFF 31         // challenge_menu.c's value for no One-Type challenge
#define ROCKY_NATURE 5
#define ROCKY_IVS (7 | (8 << 5) | (9 << 10) | (10 << 15) | (11 << 20) | (12 << 25))

static void SetWorldProgress(u32 worldProgress)
{
    gDailySlotsDebugWorldProgress = worldProgress;
    gDailySlotsDebugFlags |= DAILY_DEBUG_WORLD_PROGRESS;
}

static void GiveMon(u32 slot, u16 species, u8 level)
{
    CreateMon(&gPlayerParty[slot], species, level, 0x1234 + slot, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gPlayerParty[slot]);
    CalculatePlayerPartyCount();
}

static void ResetTeam(void)
{
    struct ChallengeSettings *cs = &gSaveBlock3Ptr->challengeSettings;

    NotableTrade_ResetRecords();
    NotableHaunts_Reset();
    FlagClear(FLAG_START_NUZLOCKE);
    cs->tx_Challenges_Nuzlocke = FALSE;
    cs->tx_Nuzlocke_EasyMode = FALSE;
    cs->tx_Challenges_OneTypeChallenge = ONE_TYPE_OFF;
    cs->tx_Challenges_MaxPartyIVs = 0;
    cs->tx_Challenges_TrainerScalingIVs = FALSE;
    cs->tx_Challenges_TrainerScalingEVs = FALSE;
    cs->tx_Random_Trainer = FALSE;
    cs->tx_Random_Moves = FALSE;
    SetWorldProgress(0);
    SetTrainerRating(0);
    ResetTrainerScalingSnapshot();
    ResetNotableBattleSnapshot();
    gIsDebugBattle = FALSE;
    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("RED"));
    ClearBag();
    ClearAllMail();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    gSpecialVar_0x8004 = 0;
    gSpecialVar_0x8005 = 0;
    gSpecialVar_0x8006 = NOTABLE_TRAINER_BROCK;
}

static void EndTeam(void)
{
    NotableTrade_ResetRecords();
    gDailySlotsDebugFlags &= ~DAILY_DEBUG_WORLD_PROGRESS;
    SetTrainerRating(0);
    ResetTrainerScalingSnapshot();
    ResetNotableBattleSnapshot();
    gSpecialVar_0x8005 = 0;
}

static void PlayScene(void)
{
    struct Pokemon temp = gPlayerParty[gSpecialVar_0x8004];

    gPlayerParty[gSpecialVar_0x8004] = gEnemyParty[0];
    gEnemyParty[0] = temp;
}

static void RunTrade(void)
{
    EXPECT_EQ(NotableTrade_SetUp(), NOTABLE_TRADE_REFUSAL_NONE);
    EXPECT_EQ(NotableTrade_CheckValue(), NOTABLE_TRADE_PICK_ACCEPTED);
    EXPECT_EQ(NotableTrade_TakeHeldItem(), NOTABLE_TRADE_ITEM_TAKEN);
    NotableTrade_Prepare();
    PlayScene();
    NotableTrade_Finish();
}

// The player's ROCKY, a Geodude with a nickname, nature, IVs, ability and ball of its own, traded to Brock at Lv 20.
static struct Pokemon TradeRocky(u16 species)
{
    struct Pokemon given;
    u32 data;

    GiveMon(0, species, 20);
    GiveMon(1, SPECIES_PIKACHU, 20);
    SetMonData(&gPlayerParty[0], MON_DATA_NICKNAME, COMPOUND_STRING("ROCKY"));
    data = ROCKY_NATURE;
    SetMonData(&gPlayerParty[0], MON_DATA_HIDDEN_NATURE, &data);
    data = ROCKY_IVS;
    SetMonData(&gPlayerParty[0], MON_DATA_IVS, &data);
    data = 1;
    SetMonData(&gPlayerParty[0], MON_DATA_ABILITY_NUM, &data);
    data = BALL_ULTRA;
    SetMonData(&gPlayerParty[0], MON_DATA_POKEBALL, &data);
    CalculateMonStats(&gPlayerParty[0]);
    given = gPlayerParty[0];
    gSpecialVar_0x8004 = 0;
    RunTrade();
    EXPECT(NotableTrade_IsTradedSlot(NOTABLE_TRAINER_BROCK, BROCK_OFFER_SLOT));
    return given;
}

// The lowest world progress (a multiple of 10) at which the trainer's team reaches the roster slot.
static u32 ProgressReaching(const struct NotableTrainer *trainer, u32 slot)
{
    struct NotableTrainerSnapshot snapshot;
    u32 worldProgress;

    for (worldProgress = 0; worldProgress <= 250; worldProgress += 10)
    {
        if (ResolveNotableTrainerSnapshot(trainer, worldProgress, FALSE, &snapshot) && snapshot.teamSize > slot)
            return worldProgress;
    }
    return 0xFFFF;
}

// Brock's battle at the world progress: his party built as a battle builds it, into gEnemyParty.
static u8 BuildBrocksBattle(u32 worldProgress)
{
    u8 count;

    SetTrainerRating(worldProgress);
    ResetTrainerScalingSnapshot();
    ResetNotableBattleSnapshot();
    AllocateBattleResources();
    count = CreateNPCTrainerPartyForOpponent(gEnemyParty, GetNotableTrainerEncounterForCharacter(NOTABLE_TRAINER_BROCK),
                                             TRUE, BATTLE_TYPE_TRAINER);
    FreeBattleResources();
    return count;
}

// The battle party member with the personality, or NULL.
static struct Pokemon *FindByPersonality(struct Pokemon *party, u32 count, u32 personality)
{
    u32 i;

    for (i = 0; i < count; i++)
        if (GetMonData(&party[i], MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(&party[i], MON_DATA_PERSONALITY) == personality)
            return &party[i];
    return NULL;
}

// ROCKY as the record keeps it: the individual, whatever the team made its species, level, moves, item and EVs.
static void ExpectRocky(struct Pokemon *mon, struct Pokemon *given)
{
    u8 name[POKEMON_NAME_BUFFER_SIZE];

    EXPECT(mon != NULL);
    if (mon == NULL)
        return;
    EXPECT_EQ(GetMonData(mon, MON_DATA_PERSONALITY), GetMonData(given, MON_DATA_PERSONALITY));
    EXPECT_EQ(GetMonData(mon, MON_DATA_OT_ID), GetMonData(given, MON_DATA_OT_ID));
    EXPECT_EQ(GetMonData(mon, MON_DATA_IVS), ROCKY_IVS);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HIDDEN_NATURE), ROCKY_NATURE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_ABILITY_NUM), 1);
    EXPECT_EQ(GetMonData(mon, MON_DATA_POKEBALL), BALL_ULTRA);
    EXPECT_EQ(GetMonData(mon, MON_DATA_IS_SHINY), GetMonData(given, MON_DATA_IS_SHINY));
    GetMonData(mon, MON_DATA_NICKNAME, name);
    EXPECT_EQ(StringCompare(name, COMPOUND_STRING("ROCKY")), 0);
    GetMonData(mon, MON_DATA_OT_NAME, name);
    EXPECT_EQ(StringCompare(name, COMPOUND_STRING("RED")), 0);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP));
}

// --- The snapshot -----------------------------------------------------------------------------------------------

TEST("The trainer's team takes the traded POKéMON in the filler's slot, forward from the species it was traded as")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    struct NotableTrainerSnapshot snapshot;
    struct NotableTradedSlot *record;
    u32 worldProgress;

    ResetTeam();
    TradeRocky(SPECIES_GEODUDE);
    worldProgress = ProgressReaching(brock, BROCK_OFFER_SLOT);
    EXPECT_LT(worldProgress, 0xFFFF);
    EXPECT(ResolveNotableTrainerSnapshot(brock, worldProgress, FALSE, &snapshot));
    EXPECT_EQ(snapshot.members[BROCK_OFFER_SLOT].species,
              EvolveSpeciesForwardToLevel(SPECIES_GEODUDE, snapshot.members[BROCK_OFFER_SLOT].lvl,
                                          NotableTrade_FindRecord(NOTABLE_TRAINER_BROCK)->personality));
    // The slot keeps its own level and held item.
    EXPECT_EQ(snapshot.members[BROCK_OFFER_SLOT].lvl, GetNotableTrainerSlotLevel(brock, BROCK_OFFER_SLOT, worldProgress));
    EXPECT_EQ(snapshot.members[BROCK_OFFER_SLOT].heldItem, brock->roster[BROCK_OFFER_SLOT].heldItem);
    // Every other slot, aces included, is as without a trade; the offered filler's slot species is unchanged.
    EXPECT_EQ(snapshot.members[0].species, StepDownSpeciesToLevel(brock->roster[0].species, snapshot.members[0].lvl));
    EXPECT_EQ(GetNotableTrainerSlotSpecies(brock, BROCK_OFFER_SLOT, worldProgress),
              StepDownSpeciesToLevel(brock->roster[BROCK_OFFER_SLOT].species, snapshot.members[BROCK_OFFER_SLOT].lvl));

    // A Golem traded at Lv 20 is a Golem at any member level: it never steps down.
    record = NotableTrade_FindRecord(NOTABLE_TRAINER_BROCK);
    record->species = SPECIES_GOLEM;
    EXPECT(ResolveNotableTrainerSnapshot(brock, worldProgress, FALSE, &snapshot));
    EXPECT_EQ(snapshot.members[BROCK_OFFER_SLOT].species, SPECIES_GOLEM);
    EXPECT_EQ(GetNotableTrainerMemberSpecies(brock, BROCK_OFFER_SLOT, 5), SPECIES_GOLEM);
    // A Geodude grows into a Graveler at its stage's level, and no further than its member level allows.
    record->species = SPECIES_GEODUDE;
    EXPECT_EQ(GetNotableTrainerMemberSpecies(brock, BROCK_OFFER_SLOT, 24), SPECIES_GEODUDE);
    EXPECT_EQ(GetNotableTrainerMemberSpecies(brock, BROCK_OFFER_SLOT, 25), SPECIES_GRAVELER);
    EndTeam();
}

TEST("A traded slot outside the team's size isn't on the team, and an ace slot is never read as one")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    struct NotableTrainerSnapshot snapshot;
    struct NotableTradedSlot *record;
    struct Pokemon given;
    u8 count;

    ResetTeam();
    given = TradeRocky(SPECIES_GEODUDE);
    // At world progress 0 Brock's team is too small to reach slot 5: the battle has no ROCKY.
    EXPECT(ResolveNotableTrainerSnapshot(brock, 0, FALSE, &snapshot));
    EXPECT_LE(snapshot.teamSize, BROCK_OFFER_SLOT);
    count = BuildBrocksBattle(0);
    EXPECT_GT(count, 0);
    EXPECT(FindByPersonality(gEnemyParty, count, GetMonData(&given, MON_DATA_PERSONALITY)) == NULL);
    // A record naming an ace slot (never written, but forged) leaves the ace as it is.
    record = NotableTrade_FindRecord(NOTABLE_TRAINER_BROCK);
    record->slot = 1;
    EXPECT_EQ(GetNotableTrainerMemberSpecies(brock, 0, 50), StepDownSpeciesToLevel(brock->roster[0].species, 50));
    EndTeam();
}

TEST("The Quiz reads the aces only: a trade changes none of its questions")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    struct NotableQuizAce before[NOTABLE_QUIZ_QUESTIONS], after[NOTABLE_QUIZ_QUESTIONS];
    u32 i, worldProgress;

    ResetTeam();
    worldProgress = ProgressReaching(brock, BROCK_OFFER_SLOT);
    EXPECT(GetNotableQuizAces(brock, worldProgress, before));
    TradeRocky(SPECIES_GEODUDE);
    EXPECT(GetNotableQuizAces(brock, worldProgress, after));
    for (i = 0; i < NOTABLE_QUIZ_QUESTIONS; i++)
    {
        EXPECT_EQ(after[i].species, before[i].species);
        EXPECT_EQ(after[i].ability, before[i].ability);
    }
    EndTeam();
}

// --- Battles ----------------------------------------------------------------------------------------------------

TEST("The trainer's battle fields the traded POKéMON as the player's own: its identity, the slot's level and item")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    struct NotableTrainerSnapshot snapshot;
    struct Pokemon given, *rocky;
    u32 worldProgress, i;
    u8 count;

    ResetTeam();
    given = TradeRocky(SPECIES_GEODUDE);
    worldProgress = ProgressReaching(brock, BROCK_OFFER_SLOT);
    EXPECT(ResolveNotableTrainerSnapshot(brock, worldProgress, FALSE, &snapshot));
    count = BuildBrocksBattle(worldProgress);
    EXPECT_EQ(count, snapshot.teamSize);
    rocky = FindByPersonality(gEnemyParty, count, GetMonData(&given, MON_DATA_PERSONALITY));
    ExpectRocky(rocky, &given);
    if (rocky == NULL)
        return;
    EXPECT_EQ(GetMonData(rocky, MON_DATA_SPECIES), snapshot.members[BROCK_OFFER_SLOT].species);
    EXPECT_EQ(GetMonData(rocky, MON_DATA_LEVEL), snapshot.members[BROCK_OFFER_SLOT].lvl);
    EXPECT_EQ(GetMonData(rocky, MON_DATA_HELD_ITEM), snapshot.members[BROCK_OFFER_SLOT].heldItem);
    // Its moves are the slot's, from Brock's move pool.
    for (i = 0; i < MAX_MON_MOVES; i++)
        EXPECT_EQ(GetMonData(rocky, MON_DATA_MOVE1 + i), snapshot.members[BROCK_OFFER_SLOT].moves[i]);

    // The scaling-IVs challenge sets the other members' IVs; ROCKY keeps its own.
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_TrainerScalingIVs = TRUE;
    count = BuildBrocksBattle(worldProgress);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_TrainerScalingIVs = FALSE;
    ExpectRocky(FindByPersonality(gEnemyParty, count, GetMonData(&given, MON_DATA_PERSONALITY)), &given);
    EndTeam();
}

TEST("After the trade-back the slot's own filler is back on the team")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    struct NotableTrainerSnapshot snapshot;
    struct Pokemon given;
    u32 worldProgress;
    u8 count;

    ResetTeam();
    given = TradeRocky(SPECIES_GEODUDE);
    EXPECT_EQ(NotableTrade_GetOffer(), NOTABLE_TRADE_OFFER_TRADE_BACK);
    RunTrade();
    EXPECT(!NotableTrade_IsTradedSlot(NOTABLE_TRAINER_BROCK, BROCK_OFFER_SLOT));
    worldProgress = ProgressReaching(brock, BROCK_OFFER_SLOT);
    EXPECT(ResolveNotableTrainerSnapshot(brock, worldProgress, FALSE, &snapshot));
    EXPECT_EQ(snapshot.members[BROCK_OFFER_SLOT].species,
              StepDownSpeciesToLevel(brock->roster[BROCK_OFFER_SLOT].species, snapshot.members[BROCK_OFFER_SLOT].lvl));
    count = BuildBrocksBattle(worldProgress);
    EXPECT(FindByPersonality(gEnemyParty, count, GetMonData(&given, MON_DATA_PERSONALITY)) == NULL);
    EndTeam();
}

TEST("Under trainer-species randomization the traded slot is left out: the randomizer owns the team")
{
    struct Pokemon given;
    u32 worldProgress;
    u8 count;

    ResetTeam();
    given = TradeRocky(SPECIES_GEODUDE);
    worldProgress = ProgressReaching(GetNotableTrainerById(NOTABLE_TRAINER_BROCK), BROCK_OFFER_SLOT);
    gSaveBlock3Ptr->challengeSettings.tx_Random_Trainer = TRUE;
    count = BuildBrocksBattle(worldProgress);
    gSaveBlock3Ptr->challengeSettings.tx_Random_Trainer = FALSE;
    EXPECT_GT(count, 0);
    EXPECT(FindByPersonality(gEnemyParty, count, GetMonData(&given, MON_DATA_PERSONALITY)) == NULL);
    EndTeam();
}

TEST("A save and reload between the trade and the battle keeps the traded POKéMON on the team")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    struct Pokemon given;
    u32 worldProgress;
    u8 loadStatus, count;

    CheckForFlashMemory();
    if (gFlashMemoryPresent != TRUE)
    {
        gFlashMemoryPresent = TRUE;
        InitFlashTimer();
    }
    ClearSaveData();
    Save_ResetSaveCounters();
    gSaveBlock1Ptr->saveVersionMagic = SAVE_VERSION_MAGIC;
    gSaveBlock1Ptr->saveVersion = SAVE_VERSION;
    WayfarerInitPersistentState();
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
    gSaveBlock3Ptr->wayfarerHoenn.fallbackHealLocation = HEAL_LOCATION_NEW_BARK_TOWN_HNS;
    WayfarerWorld_InitNewGame();
    ResetTeam();
    given = TradeRocky(SPECIES_GEODUDE);
    HandleSavingData(SAVE_NORMAL);
    // Nothing of the trade is left in RAM: the record can only come back from the save.
    memset(gPokemonStoragePtr->notableTradedSlots, 0, sizeof(gPokemonStoragePtr->notableTradedSlots));
    ClearSav1();
    ClearSav2();
    ClearSav3();
    loadStatus = LoadGameSave(SAVE_NORMAL);
    ClearSaveData();
    Save_ResetSaveCounters();
    EXPECT_EQ(loadStatus, SAVE_STATUS_OK);
    EXPECT(NotableTrade_IsTradedSlot(NOTABLE_TRAINER_BROCK, BROCK_OFFER_SLOT));
    worldProgress = ProgressReaching(brock, BROCK_OFFER_SLOT);
    count = BuildBrocksBattle(worldProgress);
    ExpectRocky(FindByPersonality(gEnemyParty, count, GetMonData(&given, MON_DATA_PERSONALITY)), &given);
    EndTeam();
}

// --- League events and the walking partner ----------------------------------------------------------------------

TEST("A League event's saved team keeps the traded POKéMON as it was at acceptance, without its nickname")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    const struct LeagueTrainer *entry = GetLeagueTrainer(NOTABLE_TRAINER_BROCK);
    struct NotableTrainerSnapshot snapshot;
    struct LeagueSavedTeam team;
    struct Pokemon given;
    u32 worldProgress, i, found = 0;

    EXPECT(entry != NULL && entry->enabled);
    ResetTeam();
    given = TradeRocky(SPECIES_GEODUDE);
    worldProgress = ProgressReaching(brock, BROCK_OFFER_SLOT);
    EXPECT(ResolveNotableTrainerSnapshot(brock, worldProgress, FALSE, &snapshot));
    EXPECT(BuildLeagueEventSavedTeam(&snapshot, entry->sourceTrainerId, &team));
    for (i = 0; i < PARTY_SIZE; i++)
    {
        const struct LeagueSavedMon *saved = &team.members[i];
        if (saved->species == SPECIES_NONE || saved->rosterSlot != BROCK_OFFER_SLOT)
            continue;
        found++;
        EXPECT_EQ(saved->species, snapshot.members[BROCK_OFFER_SLOT].species);
        EXPECT_EQ(saved->personality, GetMonData(&given, MON_DATA_PERSONALITY));
        EXPECT_EQ(saved->otId, GetMonData(&given, MON_DATA_OT_ID));
        EXPECT_EQ(saved->iv, ROCKY_IVS);
        EXPECT_EQ(saved->nature, ROCKY_NATURE);
        EXPECT_EQ(saved->abilityNum, 1);
        EXPECT_EQ(saved->ball, BALL_ULTRA);
    }
    EXPECT_EQ(found, 1);
    EndTeam();
}

TEST("The walking partner's party fields the traded POKéMON when its slot is among the three")
{
    const struct NotableTrainer *brock = GetNotableTrainerById(NOTABLE_TRAINER_BROCK);
    const struct Trainer *partner;
    struct NotableTradedSlot *record;
    struct Pokemon given;
    u32 i, slot = 1;   // roster slot 2: a filler among the partner's first three
    u32 worldProgress, found = 0;

    EXPECT(!(brock->aceMask & (1 << slot)));
    ResetTeam();
    given = TradeRocky(SPECIES_GEODUDE);
    record = NotableTrade_FindRecord(NOTABLE_TRAINER_BROCK);
    record->slot = slot + 1;
    worldProgress = ProgressReaching(brock, slot);
    SetTrainerRating(worldProgress);
    ResetTrainerScalingSnapshot();
    memset(&gSaveBlock3Ptr->NPCfollower, 0, sizeof(gSaveBlock3Ptr->NPCfollower));
    SetFollowerNPCData(FNPC_DATA_IN_PROGRESS, TRUE);
    SetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER, PARTNER_NOTABLE);
    SetFollowerNPCData(FNPC_DATA_GFX_ID, gWayfarerWorldTrainers[WorldSim_SlotForCharacter(NOTABLE_TRAINER_BROCK)].graphicsId);
    // The battle's own build (battle_partner.c): the partner's team into gPlayerParty[3-5], then the traded slot.
    FillPartnerParty(TRAINER_PARTNER(PARTNER_NOTABLE));
    partner = NotableInteractions_PartnerTrainer();
    EXPECT_GT(partner->partySize, 1);
    for (i = 0; i < 3; i++)
    {
        if (GetMonData(&gPlayerParty[i + 3], MON_DATA_PERSONALITY) != GetMonData(&given, MON_DATA_PERSONALITY))
            continue;
        found++;
        ExpectRocky(&gPlayerParty[i + 3], &given);
        EXPECT_EQ(GetMonData(&gPlayerParty[i + 3], MON_DATA_SPECIES), GetNotableTrainerMemberSpecies(brock, slot, partner->party[i].lvl));
    }
    EXPECT_EQ(found, 1);
    memset(&gSaveBlock3Ptr->NPCfollower, 0, sizeof(gSaveBlock3Ptr->NPCfollower));
    for (i = 0; i < 3; i++)
        ZeroMonData(&gPlayerParty[i + 3]);
    EndTeam();
}

// --- The buddy --------------------------------------------------------------------------------------------------

TEST("A traded buddy slot makes the traded POKéMON the buddy: {BUDDY} and the POKéMON beside the trainer")
{
    u32 characterId, checked = 0;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
        struct NotableTradedSlot *record;
        u32 slot;

        if (trainer == NULL || trainer->buddySlot < 1 || trainer->buddySlot > PARTY_SIZE
         || (trainer->aceMask & (1 << (trainer->buddySlot - 1))))
            continue;
        slot = trainer->buddySlot - 1;
        ResetTeam();
        SetWorldProgress(100);
        // Without a trade the buddy is the slot's own species.
        EXPECT_EQ(GetNotableTrainerBuddySpecies(trainer, 100), GetNotableTrainerSlotSpecies(trainer, slot, 100));
        record = &gPokemonStoragePtr->notableTradedSlots[0];
        memset(record, 0, sizeof(*record));
        record->personality = 0xCAFE;
        record->otId = 0x12345678;
        record->species = SPECIES_GOLEM;
        record->characterId = characterId;
        record->slot = slot + 1;
        record->tradeLevel = 20;
        record->ball = BALL_POKE;
        EXPECT_EQ(GetNotableTrainerBuddySpecies(trainer, 100), SPECIES_GOLEM);
        EXPECT_EQ(NotableHaunt_BuddyGraphics(characterId), SPECIES_GOLEM + OBJ_EVENT_MON);
        // A shiny one shows shiny.
        record->shiny = TRUE;
        EXPECT_EQ(NotableHaunt_BuddyGraphics(characterId), SPECIES_GOLEM + OBJ_EVENT_MON + OBJ_EVENT_MON_SHINY);
        checked++;
    }
    EXPECT_GT(checked, 0);
    EndTeam();
}

TEST("A female traded buddy takes the female look only where the species has one")
{
    const struct NotableTrainer *trainer = NULL;
    struct NotableTradedSlot *record;
    u32 characterId, slot, female = 0, male = 0;
    u16 species = SPECIES_NONE, plain = SPECIES_GOLEM;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT && trainer == NULL; characterId++)
    {
        trainer = GetNotableTrainerById(characterId);
        if (trainer == NULL || trainer->buddySlot < 1 || trainer->buddySlot > PARTY_SIZE
         || (trainer->aceMask & (1 << (trainer->buddySlot - 1))))
            trainer = NULL;
    }
    EXPECT(trainer != NULL);
    if (trainer == NULL)
        return;
    slot = trainer->buddySlot - 1;
    // A fully evolved species with a female overworld palette, so the buddy is that species at any level.
#if P_GENDER_DIFFERENCES
    for (species = 1; species < NUM_SPECIES; species++)
        if (gSpeciesInfo[species].overworldShinyPaletteFemale != NULL && gSpeciesInfo[species].genderRatio != MON_MALE
         && gSpeciesInfo[species].genderRatio != MON_FEMALE && gSpeciesInfo[species].genderRatio != MON_GENDERLESS
         && EvolveSpeciesForwardToLevel(species, MAX_LEVEL, 0) == species)
            break;
#endif
    EXPECT_LT(species, NUM_SPECIES);
    while (GetGenderFromSpeciesAndPersonality(species, female) != MON_FEMALE)
        female++;
    while (GetGenderFromSpeciesAndPersonality(species, male) != MON_MALE)
        male++;
    ResetTeam();
    SetWorldProgress(100);
    record = &gPokemonStoragePtr->notableTradedSlots[0];
    memset(record, 0, sizeof(*record));
    record->otId = 0x12345678;
    record->characterId = trainer->characterId;
    record->slot = slot + 1;
    record->tradeLevel = 20;
    record->ball = BALL_POKE;
    record->species = species;
    record->personality = female;
    EXPECT_EQ(GetNotableTrainerBuddySpecies(trainer, 100), species);
    EXPECT_EQ(NotableHaunt_BuddyGraphics(trainer->characterId), species + OBJ_EVENT_MON + OBJ_EVENT_MON_FEMALE);
    record->personality = male;
    EXPECT_EQ(NotableHaunt_BuddyGraphics(trainer->characterId), species + OBJ_EVENT_MON);
    // Golem has no female look: a female Golem shows as any Golem.
    record->species = plain;
    record->personality = 0;
    while (GetGenderFromSpeciesAndPersonality(plain, record->personality) != MON_FEMALE)
        record->personality++;
    EXPECT_EQ(NotableHaunt_BuddyGraphics(trainer->characterId), plain + OBJ_EVENT_MON);
    EndTeam();
}

#endif // IS_WAYFARER
