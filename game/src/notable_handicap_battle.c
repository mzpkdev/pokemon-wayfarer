#include "global.h"
#include "notable_handicap_battle.h"

#if IS_WAYFARER

#include "battle.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "malloc.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "trainer_rating.h"
#include "wayfarer_celadon_hideout.h"
#include "constants/battle.h"

// Handicap battle (the Notable haunts roadmap spec: Handicap, and Engine notes "Handicap engine"). The state is the
// spar kind (notable_interactions.c), the queued totem boost and the haunts' quest in progress; the one saved bit pair
// is the haunts' handicap attempted and beaten bits.

// The five stats a totem's "all stats" boost raises, in settotemboost's order: Attack, Defense, Speed, Sp. Atk and
// Sp. Def. Accuracy and evasion stay at 0.
#define TOTEM_BOOSTED_STATS 5

void NotableHandicap_QueueTotemBoost(void)
{
    struct QueuedStatBoost *boost = &gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT];
    u32 i;

    NotableHandicap_ClearTotemBoost();
    for (i = 0; i < TOTEM_BOOSTED_STATS; i++)
    {
        boost->stats |= 1 << i;
        boost->statChanges[i] = 1;
    }
    boost->stats |= 0x80; // plays "…aura flared to life!", as ScriptSetTotemBoost marks it
}

void NotableHandicap_ClearTotemBoost(void)
{
    memset(&gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT], 0, sizeof(gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT]));
}

bool8 NotableHandicap_IsHandicapBattle(void)
{
    return NotableInteractions_GetSparKind() == NOTABLE_SPAR_HANDICAP;
}

bool8 NotableHandicap_IsGateOpen(u8 characterId)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);

    // Both sides as placement reads them, so a trainer placed by the Handicap band is open here.
    return trainer != NULL && NotableHaunts_GetTrainerRating(trainer) >= NotableHaunts_GetWorldProgress() + HANDICAP_MARGIN;
}

// Why the battle in VAR_0x8004 (character) and VAR_0x8006 (haunt) can't be set up, or HANDICAP_REFUSAL_NONE. Nothing
// is changed.
static u8 GetRefusal(void)
{
    u8 characterId = gSpecialVar_0x8004;
    u16 trainerId = GetNotableTrainerEncounterForCharacter(characterId);
    const struct NotableTrainer *trainer = GetNotableTrainerForEncounter(trainerId);
    struct Pokemon *ace;
    bool32 built;

    if (NotableInteractions_IsSparBattle() || NotableHaunts_GetQuestInProgress() != HAUNT_IN_PROGRESS_NONE)
        return HANDICAP_REFUSAL_BUSY;
    if (NotableHaunt_Get(gSpecialVar_0x8006) == NULL)
        return HANDICAP_REFUSAL_NO_HAUNT;
    if (trainer == NULL)
        return HANDICAP_REFUSAL_UNKNOWN_TRAINER;
    if (trainer->isDoubleBattle)
        return HANDICAP_REFUSAL_DOUBLE_BATTLE;
    // A loss faints the whole team, which a Nuzlocke run would then delete, leaving no party at all.
    if (NotableInteractions_IsNuzlockeRun())
        return HANDICAP_REFUSAL_NUZLOCKE;
    if (NotableHaunts_HandicapAttempted(characterId))
        return HANDICAP_REFUSAL_ATTEMPT_SPENT;
    if (!WayfarerCanStartOrdinaryBattleForScript())
        return HANDICAP_REFUSAL_NO_ABLE_PARTY;
    // The battle builds the ace again as it starts; this only checks the trainer has one to fight with.
    ace = Alloc(sizeof(*ace));
    if (ace == NULL)
        return HANDICAP_REFUSAL_NO_ACE;
    built = CreateNotableAce(trainerId, ace);
    Free(ace);
    return built ? HANDICAP_REFUSAL_NONE : HANDICAP_REFUSAL_NO_ACE;
}

u16 NotableHandicap_SetUp(void)
{
    if (GetRefusal() != HANDICAP_REFUSAL_NONE || !NotableInteractions_BeginSpar(NOTABLE_SPAR_HANDICAP))
        return FALSE;
    NotableHaunts_SetQuestInProgress(gSpecialVar_0x8006, HAUNT_IN_PROGRESS_HANDICAP);
    gBattleOutcome = 0;
    NotableHandicap_QueueTotemBoost();
    return TRUE;
}

static const u8 sText_RefusalNone[] = _("nothing stops it.");
static const u8 sText_RefusalBusy[] = _("a battle or quest is\nalready set up.");
static const u8 sText_RefusalNoHaunt[] = _("no haunt is given.");
static const u8 sText_RefusalUnknownTrainer[] = _("the trainer is unknown.");
static const u8 sText_RefusalDoubleBattle[] = _("the trainer battles\nonly doubles.");
static const u8 sText_RefusalNuzlocke[] = _("this is a Nuzlocke run.");
static const u8 sText_RefusalAttemptSpent[] = _("the one attempt is\nspent.");
static const u8 sText_RefusalNoAbleParty[] = _("no POKéMON can battle.");
static const u8 sText_RefusalNoAce[] = _("the trainer has no ace.");

static const u8 *const sRefusalTexts[] =
{
    [HANDICAP_REFUSAL_NONE] = sText_RefusalNone,
    [HANDICAP_REFUSAL_BUSY] = sText_RefusalBusy,
    [HANDICAP_REFUSAL_NO_HAUNT] = sText_RefusalNoHaunt,
    [HANDICAP_REFUSAL_UNKNOWN_TRAINER] = sText_RefusalUnknownTrainer,
    [HANDICAP_REFUSAL_DOUBLE_BATTLE] = sText_RefusalDoubleBattle,
    [HANDICAP_REFUSAL_NUZLOCKE] = sText_RefusalNuzlocke,
    [HANDICAP_REFUSAL_ATTEMPT_SPENT] = sText_RefusalAttemptSpent,
    [HANDICAP_REFUSAL_NO_ABLE_PARTY] = sText_RefusalNoAbleParty,
    [HANDICAP_REFUSAL_NO_ACE] = sText_RefusalNoAce,
};

u16 NotableHandicap_BufferRefusal(void)
{
    u8 reason = GetRefusal();

    StringCopy(gStringVar1, sRefusalTexts[reason]);
    return reason;
}

static void ReviveFaintedParty(void)
{
    u16 hp = 1;
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);
        if (species != SPECIES_NONE && species != SPECIES_EGG && GetMonData(&gPlayerParty[i], MON_DATA_HP) == 0)
            SetMonData(&gPlayerParty[i], MON_DATA_HP, &hp);
    }
}

u16 NotableHandicap_End(void)
{
    const struct NotableTrainer *trainer;
    bool32 ran, won;

    if (!NotableHandicap_IsHandicapBattle())
        return FALSE;
    ran = gBattleOutcome != 0;
    won = gBattleOutcome == B_OUTCOME_WON;
    trainer = GetNotableTrainerForEncounter(TRAINER_BATTLE_PARAM.opponentA);
    // The attempt is spent once the battle ran, won or lost.
    if (ran && trainer != NULL)
        NotableHaunts_RecordHandicap(trainer->characterId, won);
    NotableInteractions_ClearSpar();
    NotableHandicap_ClearTotemBoost();
    NotableHaunts_SetQuestInProgress(0, HAUNT_IN_PROGRESS_NONE);
    // A loss faints the whole party, and with no whiteout nothing healed it. A win can faint one too (recoil, a Life
    // Orb), even the last able one: it gets up with 1 HP, so the party is never left unable to move on.
    if (ran && !won)
        HealPlayerParty();
    else if (won)
        ReviveFaintedParty();
    UpdateFollowingPokemon();
    return won;
}

#endif // IS_WAYFARER
