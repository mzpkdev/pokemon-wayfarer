#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "event_data.h"
#include "gym_rematch.h"
#include "league_circuit.h"
#include "league_event_types.h"
#include "league_events.h"
#include "league_run_helpers.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "pokemon.h"
#include "string_util.h"
#include "notable_trainers.h"
#include "trainer_rating.h"
#include "wayfarer_origin.h"
#include "wayfarer_persistence.h"
#include "wayfarer_walkers.h"
#include "wayfarer_world.h"
#include "wayfarer_world_data.h"
#include "wayfarer_world_sim.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/notable_haunts.h"
#include "constants/regions.h"
#include "constants/wayfarer_origin.h"
#include "constants/wayfarer_world.h"
#include "constants/battle.h"
#include "constants/notable_trainers.h"
#include "constants/opponents.h"
#include "constants/species.h"
#include "constants/wayfarer_persistence.h"

extern const u8 PetalburgCity_Gym_Text_NormanRematchOffer[];

#if IS_WAYFARER

// .product/specs/gym-leader-rematches.md

static const struct GymRematchInputs sOffered = {
    .wired = TRUE, .badgeHeld = TRUE, .atHome = TRUE,
};

TEST("A leader at home after their badge offers a rematch")
{
    EXPECT(GymRematch_OfferFor(&sOffered));
}

TEST("No rematch without the badge, away from home, at a haunt, in the lineup, or after today's win")
{
    struct GymRematchInputs inputs;

    inputs = sOffered;
    inputs.wired = FALSE;
    EXPECT(!GymRematch_OfferFor(&inputs));
    inputs = sOffered;
    inputs.badgeHeld = FALSE;
    EXPECT(!GymRematch_OfferFor(&inputs));
    inputs = sOffered;
    inputs.atHome = FALSE;
    EXPECT(!GymRematch_OfferFor(&inputs));
    inputs = sOffered;
    inputs.placed = TRUE;
    EXPECT(!GymRematch_OfferFor(&inputs));
    inputs = sOffered;
    inputs.inLineup = TRUE;
    EXPECT(!GymRematch_OfferFor(&inputs));
    inputs = sOffered;
    inputs.wonToday = TRUE;
    EXPECT(!GymRematch_OfferFor(&inputs));
}

static void SetNuzlocke(bool8 on, bool8 easy)
{
    FlagSet(FLAG_SYS_POKEMON_GET);
    if (on || easy)
        FlagSet(FLAG_START_NUZLOCKE);
    else
        FlagClear(FLAG_START_NUZLOCKE);
    FlagClear(FLAG_END_NUZLOCKE);
    gSaveBlock3Ptr->challengeSettings.tx_Challenges_Nuzlocke = on;
    gSaveBlock3Ptr->challengeSettings.tx_Nuzlocke_EasyMode = easy;
}

TEST("A Nuzlocke run is offered rematches, under the run's own rules")
{
    struct GymRematchInputs inputs;

    // Both Nuzlocke modes count as a run, read through the same check the spar uses.
    SetNuzlocke(TRUE, FALSE);
    EXPECT(NotableInteractions_IsNuzlockeRun());
    GymRematch_GatherInputs(NOTABLE_TRAINER_MISTY, &inputs);
    EXPECT(inputs.nuzlocke);
    SetNuzlocke(FALSE, TRUE);
    EXPECT(NotableInteractions_IsNuzlockeRun());
    GymRematch_GatherInputs(NOTABLE_TRAINER_MISTY, &inputs);
    EXPECT(inputs.nuzlocke);
    // The switch decides the offer.
    inputs = sOffered;
    inputs.nuzlocke = TRUE;
    EXPECT_EQ(GymRematch_OfferFor(&inputs), GYM_REMATCH_OFFERED_IN_NUZLOCKE);
    SetNuzlocke(FALSE, FALSE);
    EXPECT(!NotableInteractions_IsNuzlockeRun());
    GymRematch_GatherInputs(NOTABLE_TRAINER_MISTY, &inputs);
    EXPECT(!inputs.nuzlocke);
}

static void SetHometownBadge(u8 characterId, bool8 held)
{
    const struct NotableHauntBadge *badge = &gNotableHauntHometownBadges[NotableHaunts_GetTrainerHometown(characterId)];

    SetBadgeStateForRegion(badge->region, badge->index, held);
}

TEST("The offer reads the badge, home, haunt, today's win and the run from the live state")
{
    struct WayfarerWorldRecord *record;
    u8 slot = WorldSim_SlotForCharacter(NOTABLE_TRAINER_MISTY);
    u8 seat = GymRematch_SeatFor(NOTABLE_TRAINER_MISTY);

    ASSUME(slot < WORLD_SIM_TRAINER_COUNT);
    WayfarerInitPersistentState();
    WayfarerWorld_InitNewGame();
    NotableHaunts_Reset();
    ClearDailyFlags();
    SetNuzlocke(FALSE, FALSE);
    record = &WayfarerWorld_GetState()->records[slot];
    // Misty, home-locked in her Gym, with her badge: offered.
    SetHometownBadge(NOTABLE_TRAINER_MISTY, TRUE);
    record->state = WORLD_STATE_HOME_LOCKED;
    EXPECT(GymRematch_CanOffer(NOTABLE_TRAINER_MISTY));
    // Without the badge.
    SetHometownBadge(NOTABLE_TRAINER_MISTY, FALSE);
    EXPECT(!GymRematch_CanOffer(NOTABLE_TRAINER_MISTY));
    SetHometownBadge(NOTABLE_TRAINER_MISTY, TRUE);
    // Away at the league, not at home.
    record->state = WORLD_STATE_AWAY_LEAGUE;
    EXPECT(!GymRematch_CanOffer(NOTABLE_TRAINER_MISTY));
    record->state = WORLD_STATE_HOME_LOCKED;
    // At a haunt today.
    gSaveBlock3Ptr->notableHaunts.slots[0].haunt = NOTABLE_HAUNT_ROUTE_1;
    gSaveBlock3Ptr->notableHaunts.slots[0].characterId = NOTABLE_TRAINER_MISTY;
    EXPECT(!GymRematch_CanOffer(NOTABLE_TRAINER_MISTY));
    NotableHaunts_Reset();
    EXPECT(GymRematch_CanOffer(NOTABLE_TRAINER_MISTY));
    // Beaten in a rematch today.
    FlagSet(gGymRematchDailyFlags[seat]);
    EXPECT(!GymRematch_CanOffer(NOTABLE_TRAINER_MISTY));
    ClearDailyFlags();
    // In a Nuzlocke run, as the switch says.
    SetNuzlocke(TRUE, FALSE);
    EXPECT_EQ(GymRematch_CanOffer(NOTABLE_TRAINER_MISTY), GYM_REMATCH_OFFERED_IN_NUZLOCKE);
    SetNuzlocke(FALSE, FALSE);
    SetHometownBadge(NOTABLE_TRAINER_MISTY, FALSE);
}

#if WAYFARER_LEAGUE_EVENTS
TEST("The offer reads the accepted league lineup")
{
    const struct LeagueSavedTeam *team;
    struct GymRematchInputs inputs;
    u32 match;
    u8 badge, characterId;

    WayfarerInitPersistentState();
    WayfarerWorld_InitNewGame();
    for (badge = 0; badge < 8; badge++)
    {
        SetBadgeStateForRegion(REGION_KANTO, badge, TRUE);
        SetBadgeStateForRegion(REGION_HOENN, badge, TRUE);
    }
    SetTrainerRating(160);
    ASSUME(Test_AdmitCircuitRun(CIRCUIT_STAGE_INDIGO));
    ASSUME(GetAcceptedLeagueEventMember(0, &team));
    GymRematch_GatherInputs(team->characterId, &inputs);
    EXPECT(inputs.inLineup);
    // Every leader reads true exactly when they are one of the lineup's members.
    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        bool8 member = FALSE;

        for (match = 0; match < LEAGUE_EVENT_LINEUP_SIZE; match++)
        {
            if (GetAcceptedLeagueEventMember(match, &team) && team->characterId == characterId)
                member = TRUE;
        }
        GymRematch_GatherInputs(characterId, &inputs);
        EXPECT_EQ(inputs.inLineup, member);
    }
    WayfarerInitPersistentState();
}
#endif // WAYFARER_LEAGUE_EVENTS

TEST("Every Gym Leader but Giovanni has one seat, and Blue has Viridian's")
{
    u32 id;
    u32 seats = 0;

    for (id = 1; id <= NOTABLE_TRAINER_COUNT; id++)
    {
        u8 seat = GymRematch_SeatFor(id);
        // A hometown is the city of a Gym Leader's badge encounter: nobody else has one.
        bool32 isLeader = NotableHaunts_GetTrainerHometown(id) != HAUNT_HOMETOWN_NONE;
        bool32 wantsSeat = (isLeader && id != NOTABLE_TRAINER_GIOVANNI) || id == NOTABLE_TRAINER_BLUE;

        if (wantsSeat)
        {
            EXPECT_NE(seat, GYM_REMATCH_SEAT_NONE);
            seats++;
        }
        else
        {
            EXPECT_EQ(seat, GYM_REMATCH_SEAT_NONE);
        }
    }
    EXPECT_EQ(seats, GYM_REMATCH_SEAT_COUNT);
    EXPECT_EQ(GymRematch_SeatFor(NOTABLE_TRAINER_NONE), GYM_REMATCH_SEAT_NONE);
}

TEST("Each wired seat battles a rematch alias of its own leader, with both lines")
{
    u32 seat;
    u32 wired = 0;

    for (seat = 0; seat < GYM_REMATCH_SEAT_COUNT; seat++)
    {
        const struct GymRematchSeatInfo *info = &gGymRematchSeats[seat];
        const struct NotableTrainer *trainer;

        if (info->trainerId == TRAINER_NONE)
        {
            EXPECT(info->offerText == NULL && info->defeatText == NULL);
            continue;
        }
        wired++;
        trainer = GetNotableTrainerForEncounter(info->trainerId);
        EXPECT(trainer != NULL);
        EXPECT_EQ(trainer->characterId, info->characterId);
        // Not the badge encounter: that one is the leader's first alias.
        EXPECT_NE(info->trainerId, GetNotableTrainerEncounterForCharacter(info->characterId));
        EXPECT(info->offerText != NULL && info->defeatText != NULL);
        // Singles, but for Tate & Liza's double.
        EXPECT_EQ(GymRematch_IsDoubleSeat(seat), info->characterId == NOTABLE_TRAINER_TATE_LIZA);
    }
    // Kanto's six HNS Gyms, Cinnabar and Viridian, Johto's eight and Hoenn's eight: every seat.
    EXPECT_EQ(wired, GYM_REMATCH_SEAT_COUNT);
}

static void GiveAbleMons(u32 count)
{
    u32 i;

    ZeroPlayerPartyMons();
    for (i = 0; i < count; i++)
    {
        CreateMon(&gPlayerParty[i], SPECIES_PIKACHU, 20, 0, OTID_STRUCT_PLAYER_ID);
        CalculateMonStats(&gPlayerParty[i]);
    }
    CalculatePlayerPartyCount();
}

static void SetUpTateAndLizaAtHome(void)
{
    WayfarerInitPersistentState();
    WayfarerWorld_InitNewGame();
    NotableHaunts_Reset();
    ClearDailyFlags();
    FlagClear(FLAG_START_NUZLOCKE);
    SetHometownBadge(NOTABLE_TRAINER_TATE_LIZA, TRUE);
    SetHometownBadge(NOTABLE_TRAINER_ROXANNE, TRUE);
}

static void TearDownTateAndLiza(void)
{
    ZeroPlayerPartyMons();
    SetHometownBadge(NOTABLE_TRAINER_TATE_LIZA, FALSE);
    SetHometownBadge(NOTABLE_TRAINER_ROXANNE, FALSE);
}

TEST("Tate & Liza offer their rematch double at home, and it battles TATE_AND_LIZA_2")
{
    struct GymRematchInputs inputs;

    SetUpTateAndLizaAtHome();
    // Face-only: at home while their Gym object stands.
    ASSUME(WayfarerWalkers_IsLeaderAtHome(NOTABLE_TRAINER_TATE_LIZA));
    GiveAbleMons(2);
    GymRematch_GatherInputs(NOTABLE_TRAINER_TATE_LIZA, &inputs);
    EXPECT(inputs.wired);
    EXPECT(inputs.badgeHeld && inputs.atHome);
    EXPECT(GymRematch_CanOffer(NOTABLE_TRAINER_TATE_LIZA));
    gSpecialVar_0x8004 = NOTABLE_TRAINER_TATE_LIZA;
    EXPECT_EQ(GymRematch_BufferOffer(), GYM_REMATCH_OFFER_YES_NO);
    EXPECT(GymRematch_SetUpBattle());
    EXPECT_EQ(TRAINER_BATTLE_PARAM.opponentA, TRAINER_TATE_AND_LIZA_2);
    EXPECT_EQ(GetTrainerBattleType(TRAINER_BATTLE_PARAM.opponentA), TRAINER_BATTLE_TYPE_DOUBLES);
    TearDownTateAndLiza();
}

TEST("Tate & Liza's double asks for two POKéMON that can battle: a fainted one or an Egg doesn't count")
{
    u8 seat = GymRematch_SeatFor(NOTABLE_TRAINER_TATE_LIZA);
    u16 hp = 0;
    u8 isEgg = TRUE;

    SetUpTateAndLizaAtHome();
    GiveAbleMons(1);
    EXPECT(!GymRematch_CanBattleSeat(seat));
    gStringVar4[0] = EOS;
    EXPECT_EQ(GymRematch_BufferSeatOffer(seat), GYM_REMATCH_OFFER_NEED_TWO);
    EXPECT_NE(gStringVar4[0], EOS);
    // Two in the party, but the second has fainted.
    GiveAbleMons(2);
    SetMonData(&gPlayerParty[1], MON_DATA_HP, &hp);
    EXPECT(!GymRematch_CanBattleSeat(seat));
    EXPECT_EQ(GymRematch_BufferSeatOffer(seat), GYM_REMATCH_OFFER_NEED_TWO);
    // Two in the party, but the second is an Egg.
    GiveAbleMons(2);
    SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    EXPECT(!GymRematch_CanBattleSeat(seat));
    EXPECT_EQ(GymRematch_BufferSeatOffer(seat), GYM_REMATCH_OFFER_NEED_TWO);
    // Two that can battle: the offer.
    GiveAbleMons(2);
    EXPECT(GymRematch_CanBattleSeat(seat));
    EXPECT_EQ(GymRematch_BufferSeatOffer(seat), GYM_REMATCH_OFFER_YES_NO);
    TearDownTateAndLiza();
}

TEST("A single leader's rematch needs only one POKéMON, and a lost one leaves the day's bit clear")
{
    u8 seat = GymRematch_SeatFor(NOTABLE_TRAINER_ROXANNE);
    u8 outcome = gBattleOutcome;

    SetUpTateAndLizaAtHome();
    GiveAbleMons(1);
    ASSUME(WayfarerWalkers_IsLeaderAtHome(NOTABLE_TRAINER_ROXANNE));
    EXPECT(GymRematch_CanBattleSeat(seat));
    gSpecialVar_0x8004 = NOTABLE_TRAINER_ROXANNE;
    EXPECT_EQ(GymRematch_BufferOffer(), GYM_REMATCH_OFFER_YES_NO);
    EXPECT(GymRematch_SetUpBattle());
    EXPECT_EQ(TRAINER_BATTLE_PARAM.opponentA, TRAINER_ROXANNE_2);
    gBattleOutcome = B_OUTCOME_LOST;
    GymRematch_EndBattle();
    EXPECT(!GymRematch_IsWonToday(seat));
    gBattleOutcome = outcome;
    TearDownTateAndLiza();
}

static void SetTotalBadges(u8 count)
{
    u8 i;
    for (i = 0; i < 24; i++)
        SetBadgeStateForRegion(REGION_KANTO + i / 8, i % 8, i < count);
}

static void SetUpBlue(void)
{
    WayfarerInitPersistentState();
    WayfarerWorld_InitNewGame();
    NotableHaunts_Reset();
    ClearDailyFlags();
    SetNuzlocke(FALSE, FALSE);
    FlagClear(FLAG_VIRIDIAN_GIOVANNI_DEPARTED_HNS);
}

static void TearDownBlue(void)
{
    FlagClear(FLAG_VIRIDIAN_GIOVANNI_DEPARTED_HNS);
    SetTotalBadges(0);
    WayfarerInitPersistentState();
    WayfarerWorld_InitNewGame();
}

static void StandInViridianGym(void)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_VIRIDIAN_CITY_GYM);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_VIRIDIAN_CITY_GYM);
}

// Blue dwelling at home in the Viridian Gym, as his Gym object shows him.
static void PutBlueInGym(struct WayfarerWorldRecord *record, const struct WayfarerWorldTrainer *blue)
{
    record->node = blue->gymNode;
    record->state = WORLD_STATE_DWELLING;
    record->destKind = WORLD_DEST_HOME;
    record->destId = WORLD_SPOT_NONE;
    record->activity = WORLD_ACTIVITY_HOME;
}

TEST("Blue is seated at Viridian once Giovanni has left and the Indigo League is won")
{
    struct WayfarerWorldContext ctx;
    u8 slot = WorldSim_SlotForCharacter(NOTABLE_TRAINER_BLUE);

    ASSUME(slot < WORLD_SIM_TRAINER_COUNT);
    SetUpBlue();
    WayfarerWorld_BuildContext(&ctx);
    EXPECT(!WayfarerWorld_IsBlueSeated());
    EXPECT_EQ(ctx.seatedMask, 0);
    // Giovanni gone, but no Indigo win yet.
    FlagSet(FLAG_VIRIDIAN_GIOVANNI_DEPARTED_HNS);
    WayfarerWorld_BuildContext(&ctx);
    EXPECT(!WayfarerWorld_IsBlueSeated());
    EXPECT_EQ(ctx.seatedMask, 0);
    // The Indigo win in, but Giovanni still leads.
    FlagClear(FLAG_VIRIDIAN_GIOVANNI_DEPARTED_HNS);
    SetTotalBadges(8);
    EXPECT_EQ(Test_CompleteAndCommitCircuit(CIRCUIT_STAGE_INDIGO), CIRCUIT_COMMIT_FIRST_CLEAR);
    ASSUME(HasCommittedFirstIndigoVictory());
    WayfarerWorld_BuildContext(&ctx);
    EXPECT(!WayfarerWorld_IsBlueSeated());
    EXPECT_EQ(ctx.seatedMask, 0);
    // Both: the world seats him, but only once a heartbeat latches it into his record. The Gym Guy and his seat read
    // that record, as his Gym object does, so none of them runs ahead of the others.
    FlagSet(FLAG_VIRIDIAN_GIOVANNI_DEPARTED_HNS);
    WayfarerWorld_BuildContext(&ctx);
    EXPECT_EQ(ctx.seatedMask, 1u << slot);
    EXPECT(!WayfarerWorld_IsBlueSeated());
    WorldSim_ApplyDerived(WayfarerWorld_GetState(), &ctx, NULL, NULL);
    EXPECT(WayfarerWorld_IsBlueSeated());
    // Latched: nothing the context says later unseats him.
    ctx.seatedMask = 0;
    WorldSim_ApplyDerived(WayfarerWorld_GetState(), &ctx, NULL, NULL);
    EXPECT(WayfarerWorld_IsBlueSeated());
    TearDownBlue();
}

TEST("Blue's Gym object and rematch follow his latched seat, not his badge")
{
    struct GymRematchInputs inputs;
    struct ObjectEventTemplate template = {0};
    struct WarpData location = gSaveBlock1Ptr->location;
    struct WayfarerWorldRecord *record;
    const struct WayfarerWorldTrainer *blue;
    u8 slot = WorldSim_SlotForCharacter(NOTABLE_TRAINER_BLUE);
    u8 seat = GymRematch_SeatFor(NOTABLE_TRAINER_BLUE);

    ASSUME(slot < WORLD_SIM_TRAINER_COUNT);
    blue = &gWayfarerWorldTrainers[slot];
    SetUpBlue();
    record = &WayfarerWorld_GetState()->records[slot];
    StandInViridianGym();
    template.localId = blue->leaderLocalId;
    EXPECT_EQ(WorldSim_NodeMap(blue->gymNode), MAP_VIRIDIAN_CITY_GYM);

    // Unseated, standing on the Gym's node anyway: his object stays hidden and he isn't home there.
    PutBlueInGym(record, blue);
    EXPECT(!WorldSim_HoldsGym(WayfarerWorld_GetState(), slot));
    EXPECT(WayfarerWalkers_HideTemplate(&template));
    EXPECT(!WayfarerWalkers_IsLeaderAtHome(NOTABLE_TRAINER_BLUE));
    GymRematch_GatherInputs(NOTABLE_TRAINER_BLUE, &inputs);
    EXPECT(inputs.wired);
    EXPECT(!inputs.badgeHeld);
    EXPECT(!inputs.atHome);
    EXPECT(!GymRematch_CanOffer(NOTABLE_TRAINER_BLUE));

    // Seated (latched) with the condition met: shown at home, and offered.
    FlagSet(FLAG_VIRIDIAN_GIOVANNI_DEPARTED_HNS);
    SetTotalBadges(8);
    EXPECT_EQ(Test_CompleteAndCommitCircuit(CIRCUIT_STAGE_INDIGO), CIRCUIT_COMMIT_FIRST_CLEAR);
    StandInViridianGym();  // the commit leaves the player in the Hall of Fame
    record->seated = TRUE;
    PutBlueInGym(record, blue);
    EXPECT(WorldSim_HoldsGym(WayfarerWorld_GetState(), slot));
    EXPECT(!WayfarerWalkers_HideTemplate(&template));
    EXPECT(WayfarerWalkers_IsLeaderAtHome(NOTABLE_TRAINER_BLUE));
    EXPECT(GymRematch_CanOffer(NOTABLE_TRAINER_BLUE));
    GiveAbleMons(1);
    gSpecialVar_0x8004 = NOTABLE_TRAINER_BLUE;
    EXPECT_EQ(GymRematch_BufferOffer(), GYM_REMATCH_OFFER_YES_NO);
    EXPECT(GymRematch_SetUpBattle());
    EXPECT_EQ(TRAINER_BATTLE_PARAM.opponentA, TRAINER_BLUE_DOJO_HNS);
    // Beaten today: no second offer.
    FlagSet(gGymRematchDailyFlags[seat]);
    EXPECT(!GymRematch_CanOffer(NOTABLE_TRAINER_BLUE));
    ClearDailyFlags();

    // Out of the Gym on a trip, his object hides as any leader's does.
    record->node = blue->homeNode;
    record->destKind = WORLD_DEST_SPOT;
    EXPECT(WayfarerWalkers_HideTemplate(&template));
    EXPECT(!GymRematch_CanOffer(NOTABLE_TRAINER_BLUE));
    PutBlueInGym(record, blue);

    // His seat reads no Kanto badge: holding every badge but no Indigo win doesn't seat him.
    TearDownBlue();
    SetUpBlue();
    record = &WayfarerWorld_GetState()->records[slot];
    StandInViridianGym();
    SetTotalBadges(24);
    PutBlueInGym(record, blue);
    EXPECT(!GymRematch_CanOffer(NOTABLE_TRAINER_BLUE));
    EXPECT(WayfarerWalkers_HideTemplate(&template));

    ZeroPlayerPartyMons();
    gSaveBlock1Ptr->location = location;
    TearDownBlue();
}

TEST("Norman offers as the player's father in the native Hoenn household, and says no farewell there")
{
    u8 seat = GymRematch_SeatFor(NOTABLE_TRAINER_NORMAN);
    u8 origin = gSaveBlock3Ptr->wayfarerHoenn.startingOriginId;

    gSpecialVar_0x8004 = NOTABLE_TRAINER_NORMAN;
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_LITTLEROOT;
    ASSUME(WayfarerUsesNativeHoennHousehold());
    EXPECT(GymRematch_OfferTextFor(seat) == PetalburgCity_Gym_Text_NormanRematchOffer);
    EXPECT(GymRematch_OfferTextFor(seat) != gGymRematchSeats[seat].offerText);
    EXPECT(!GymRematch_SaysFarewell());
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = ORIGIN_NEW_BARK;
    ASSUME(!WayfarerUsesNativeHoennHousehold());
    EXPECT(GymRematch_OfferTextFor(seat) == gGymRematchSeats[seat].offerText);
    EXPECT(GymRematch_SaysFarewell());
    // Everyone else always says goodbye.
    gSpecialVar_0x8004 = NOTABLE_TRAINER_ROXANNE;
    EXPECT(GymRematch_SaysFarewell());
    gSaveBlock3Ptr->wayfarerHoenn.startingOriginId = origin;
}

TEST("The daily bits are distinct, in the Hoenn bank's daily range, clear of the notable gifts, and reset daily")
{
    u32 seat, other;

    for (seat = 0; seat < GYM_REMATCH_SEAT_COUNT; seat++)
    {
        u16 flag = gGymRematchDailyFlags[seat];
        u16 source = flag & ~WAYFARER_HOENN_FLAG_NAMESPACE;

        EXPECT_EQ(flag, HOENN_FLAG_ID(source));
        EXPECT(source >= WAYFARER_HOENN_DAILY_FLAGS_START && source <= WAYFARER_HOENN_DAILY_FLAGS_END);
        EXPECT(source < WAYFARER_HOENN_NOTABLE_GIFT_SOURCE_FLAG_START
            || source >= WAYFARER_HOENN_NOTABLE_GIFT_SOURCE_FLAG_START + WORLD_SIM_TRAINER_COUNT);
        for (other = seat + 1; other < GYM_REMATCH_SEAT_COUNT; other++)
            EXPECT_NE(flag, gGymRematchDailyFlags[other]);
        FlagSet(flag);
    }
    ClearDailyFlags();
    for (seat = 0; seat < GYM_REMATCH_SEAT_COUNT; seat++)
        EXPECT(!GymRematch_IsWonToday(seat));
}

TEST("A won rematch sets the leader's daily bit; a lost one doesn't")
{
    u8 seat = GymRematch_SeatFor(NOTABLE_TRAINER_MISTY);
    u8 outcome = gBattleOutcome;

    ClearDailyFlags();
    ZeroPlayerPartyMons();
    // No Pokémon able to battle: nothing is set up.
    gSpecialVar_0x8004 = NOTABLE_TRAINER_MISTY;
    EXPECT(!GymRematch_SetUpBattle());
    CreateMon(&gPlayerParty[0], SPECIES_PIKACHU, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&gPlayerParty[0]);
    EXPECT(GymRematch_SetUpBattle());
    {
        EXPECT_EQ(TRAINER_BATTLE_PARAM.opponentA, TRAINER_MISTY_DOJO_HNS);
        gBattleOutcome = B_OUTCOME_LOST;
        gSpecialVar_0x8004 = 0;
        GymRematch_EndBattle();
        EXPECT(!GymRematch_IsWonToday(seat));
        EXPECT_EQ(gSpecialVar_0x8004, NOTABLE_TRAINER_MISTY);
    }

    // The end without a set-up does nothing.
    gBattleOutcome = B_OUTCOME_WON;
    GymRematch_EndBattle();
    EXPECT(!GymRematch_IsWonToday(seat));

    gSpecialVar_0x8004 = NOTABLE_TRAINER_MISTY;
    EXPECT(GymRematch_SetUpBattle());
    {
        gSpecialVar_0x8004 = 0;
        GymRematch_EndBattle();
        EXPECT(GymRematch_IsWonToday(seat));
        EXPECT_EQ(gSpecialVar_0x8004, NOTABLE_TRAINER_MISTY);
        // Only Misty's bit.
        EXPECT(!GymRematch_IsWonToday(GymRematch_SeatFor(NOTABLE_TRAINER_BROCK)));
    }
    ClearDailyFlags();
    ZeroPlayerPartyMons();
    gBattleOutcome = outcome;
}

#endif // IS_WAYFARER
