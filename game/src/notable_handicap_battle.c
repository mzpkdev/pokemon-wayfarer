#include "global.h"
#include "notable_handicap_battle.h"

#if IS_WAYFARER

#include "battle.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "event_data.h"
#include "malloc.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "trainer_rating.h"
#include "constants/battle.h"

// Handicap battle (the Notable haunts roadmap spec: Handicap, and Engine notes "Handicap engine"). The state is the
// spar kind (notable_interactions.c) and the queued totem boost; the one saved bit pair is the haunts' handicap
// attempted and beaten bits.

// The five stats a totem's "all stats" boost raises, in settotemboost's order: Attack, Defense, Speed, Sp. Atk and
// Sp. Def. Accuracy and evasion stay at 0.
#define TOTEM_BOOSTED_STATS 5

static void QueueTotemBoost(void)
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
    u32 playerTR = GetTrainerRating();

    return trainer != NULL && GetNotableTrainerRating(trainer, playerTR) >= playerTR + HANDICAP_MARGIN;
}

u16 NotableHandicap_SetUp(void)
{
    u8 characterId = gSpecialVar_0x8004;
    u16 trainerId = GetNotableTrainerEncounterForCharacter(characterId);
    const struct NotableTrainer *trainer = GetNotableTrainerForEncounter(trainerId);
    struct Pokemon *ace;
    bool32 built;

    if (NotableInteractions_IsSparBattle() || trainer == NULL || trainer->isDoubleBattle
     || NotableHaunts_HandicapAttempted(characterId))
        return FALSE;
    // The battle builds the ace again as it starts; this only checks the trainer has one to fight with.
    ace = Alloc(sizeof(*ace));
    if (ace == NULL)
        return FALSE;
    built = CreateNotableAce(trainerId, ace);
    Free(ace);
    if (!built || !NotableInteractions_BeginSpar(NOTABLE_SPAR_HANDICAP))
        return FALSE;
    gBattleOutcome = 0;
    QueueTotemBoost();
    return TRUE;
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
    // A loss faints the whole party, and with no whiteout nothing healed it.
    if (ran && !won)
        HealPlayerParty();
    return won;
}

#endif // IS_WAYFARER
