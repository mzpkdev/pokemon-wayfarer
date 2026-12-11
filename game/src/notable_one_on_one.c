#include "global.h"
#include "notable_one_on_one.h"

#if IS_WAYFARER

#include "battle.h"
#include "battle_main.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "load_save.h"
#include "main.h"
#include "malloc.h"
#include "notable_interactions.h"
#include "notable_trainers.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokemon.h"
#include "constants/battle_frontier.h"
#include "constants/flags.h"
#include "constants/trainers.h"

// One on one (the Notable haunts roadmap spec: One on one). The state is the spar kind (notable_interactions.c):
// ONE_ON_ONE while the party is parked, ONE_ON_ONE_RESTORED once the battle has put it back. The pick's party slot
// is kept in the frontier's selected order (gSaveBlock2Ptr->frontier.selectedPartyMons), as a follower NPC battle
// keeps its picks; nothing else is held.

static bool32 IsAblePick(struct Pokemon *mon)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

    return species != SPECIES_NONE && species != SPECIES_EGG && GetMonData(mon, MON_DATA_HP) != 0;
}

static void CB2_ReturnFromChooseMon(void)
{
    gSpecialVar_Result = gSelectedOrderFromParty[0] != 0;
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void NotableOneOnOne_ChooseMon(void)
{
    gMain.savedCallback = CB2_ReturnFromChooseMon;
    VarSet(VAR_FRONTIER_FACILITY, FACILITY_HAUNT_ONE_ON_ONE);
    InitChooseHalfPartyForBattle(0);
}

bool8 NotableOneOnOne_IsBattle(void)
{
    u8 kind = NotableInteractions_GetSparKind();

    return kind == NOTABLE_SPAR_ONE_ON_ONE || kind == NOTABLE_SPAR_ONE_ON_ONE_RESTORED;
}

bool8 NotableOneOnOne_IsPartyReduced(void)
{
    return NotableInteractions_GetSparKind() == NOTABLE_SPAR_ONE_ON_ONE;
}

u16 NotableOneOnOne_SetUp(void)
{
    u8 slot = gSelectedOrderFromParty[0] - 1;
    u16 trainerId = GetNotableTrainerEncounterForCharacter(gSpecialVar_0x8004);
    const struct NotableTrainer *trainer = GetNotableTrainerForEncounter(trainerId);
    struct Pokemon pick, *ace;
    bool32 built;
    u32 i;

    // A Nuzlocke run is never offered one (the talk gives QUIRK); this is the guard.
    if (NotableInteractions_IsNuzlockeRun() || NotableInteractions_IsSparBattle() || gSelectedOrderFromParty[0] == 0 || slot >= PARTY_SIZE
     || gSelectedOrderFromParty[1] != 0 || !IsAblePick(&gPlayerParty[slot]) || trainer == NULL || trainer->isDoubleBattle)
        return FALSE;
    // The trainer's side is built by the battle as it starts (CreateNotablePrebuiltEnemyParty), with the gimmick
    // their whole team gives the ace; this only checks there is an ace to fight, before anything changes.
    ace = Alloc(sizeof(*ace));
    if (ace == NULL)
        return FALSE;
    built = CreateNotableAce(trainerId, ace);
    Free(ace);
    if (!built || !NotableInteractions_BeginSpar(NOTABLE_SPAR_ONE_ON_ONE))
        return FALSE;

    // The player's side: the party parked whole in the save block, then the pick alone in slot 0.
    SavePlayerParty();
    for (i = 0; i < MAX_FRONTIER_PARTY_SIZE; i++)
        gSaveBlock2Ptr->frontier.selectedPartyMons[i] = 0;
    gSaveBlock2Ptr->frontier.selectedPartyMons[0] = slot + 1;
    pick = gPlayerParty[slot];
    ZeroPlayerPartyMons();
    gPlayerParty[0] = pick;
    CalculatePlayerPartyCount();
    return TRUE;
}

void NotableOneOnOne_RestoreParty(void)
{
    u16 slot;

    if (!NotableOneOnOne_IsPartyReduced())
        return;
    slot = gSaveBlock2Ptr->frontier.selectedPartyMons[0] - 1;
    // The pick as the battle left it (damage, experience, level-ups), back in its own slot.
    if (slot < PARTY_SIZE && GetMonData(&gPlayerParty[0], MON_DATA_SPECIES) != SPECIES_NONE)
        SavePlayerPartyMon(slot, &gPlayerParty[0]);
    LoadPlayerParty();
    // The battle counted the pick's level-ups and critical hits under slot 0; the evolution check that follows
    // (TryEvolvePokemon) reads them by party slot, so they move to the pick's own slot.
    if (slot < PARTY_SIZE)
    {
        bool32 leveledUp = gLeveledUpInBattle & 1;
        u8 criticalHits = gPartyCriticalHits[0];

        gLeveledUpInBattle = leveledUp ? 1u << slot : 0;
        memset(gPartyCriticalHits, 0, sizeof(gPartyCriticalHits));
        gPartyCriticalHits[slot] = criticalHits;
    }
    NotableInteractions_SetSparKind(NOTABLE_SPAR_ONE_ON_ONE_RESTORED);
}

u16 NotableOneOnOne_End(void)
{
    u16 slot, hp = 1;
    bool8 won = gBattleOutcome == B_OUTCOME_WON;

    if (!NotableOneOnOne_IsBattle())
        return FALSE;
    NotableOneOnOne_RestoreParty();
    slot = gSaveBlock2Ptr->frontier.selectedPartyMons[0] - 1;
    // No whiteout: a fainted pick gets up with 1 HP, as after a spar, won or lost (recoil or a Life Orb can faint it
    // on a win), so the party never ends with no one able.
    if (slot < PARTY_SIZE && GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(&gPlayerParty[slot], MON_DATA_HP) == 0)
        SetMonData(&gPlayerParty[slot], MON_DATA_HP, &hp);
    NotableInteractions_ClearSpar();
    ZeroEnemyPartyMons();
    UpdateFollowingPokemon();
    return won;
}

void NotableOneOnOne_OnBattleAborted(void)
{
    NotableOneOnOne_RestoreParty();
}

#endif // IS_WAYFARER
