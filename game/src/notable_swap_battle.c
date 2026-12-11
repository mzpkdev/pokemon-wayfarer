#include "global.h"
#include "notable_swap_battle.h"

#if IS_WAYFARER

#include "battle.h"
#include "battle_main.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "load_save.h"
#include "malloc.h"
#include "notable_handicap_battle.h"
#include "notable_haunts.h"
#include "notable_interactions.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/trainers.h"

// Swap battle (the Notable haunts roadmap spec: Swap battle, and Engine notes "Swap battle engine").
// The state is the spar kind (notable_interactions.c): SWAP while the party is parked, SWAP_RESTORED once the
// battle has put it back. Nothing here is saved: the parked party sits in gSaveBlock1Ptr->playerParty.

static bool32 IsAblePick(struct Pokemon *mon)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

    return species != SPECIES_NONE && species != SPECIES_EGG && GetMonData(mon, MON_DATA_HP) != 0;
}

u32 NotableSwap_AceOtId(u8 characterId)
{
    // A fixed ID per character (Knuth's multiplicative hash of the character), never the player's.
    u32 otId = (characterId * 2654435761u) ^ 0x57415946;

    if (otId == READ_OTID_FROM_SAVE)
        otId ^= 1;
    return otId;
}

void NotableSwap_SetAceOwner(struct Pokemon *ace, u16 trainerId, u8 characterId)
{
    u8 otName[PLAYER_NAME_LENGTH + 1];
    u32 otId = NotableSwap_AceOtId(characterId);
    u32 otGender = GetTrainerStructFromId(trainerId)->gender == TRAINER_GENDER_FEMALE ? FEMALE : MALE;
    // Shininess is worked out from the OT ID, so keep it across the change.
    bool32 isShiny = GetMonData(ace, MON_DATA_IS_SHINY);

    StringCopyN(otName, GetTrainerNameFromId(trainerId), PLAYER_NAME_LENGTH);
    otName[PLAYER_NAME_LENGTH] = EOS;
    SetMonData(ace, MON_DATA_OT_NAME, otName);
    SetMonOtId(ace, otId);
    SetMonData(ace, MON_DATA_OT_GENDER, &otGender);
    SetMonData(ace, MON_DATA_IS_SHINY, &isShiny);
}

bool8 NotableSwap_IsSwapBattle(void)
{
    u8 kind = NotableInteractions_GetSparKind();

    return kind == NOTABLE_SPAR_SWAP || kind == NOTABLE_SPAR_SWAP_RESTORED;
}

bool8 NotableSwap_IsPartySwapped(void)
{
    return NotableInteractions_GetSparKind() == NOTABLE_SPAR_SWAP;
}

u16 NotableSwap_SetUp(void)
{
    u8 slot = gSpecialVar_0x8005;
    u8 characterId = gSpecialVar_0x8004;
    u16 trainerId = GetNotableTrainerEncounterForCharacter(characterId);
    const struct NotableTrainer *trainer = GetNotableTrainerForEncounter(trainerId);
    struct Pokemon *ace;

    if (NotableInteractions_IsSparBattle() || NotableHaunts_GetQuestInProgress() != HAUNT_IN_PROGRESS_NONE
     || NotableHaunt_Get(gSpecialVar_0x8006) == NULL || slot >= PARTY_SIZE || !IsAblePick(&gPlayerParty[slot])
     || trainer == NULL || trainer->isDoubleBattle)
        return FALSE;
    // Build the ace before touching anything, so a failure leaves the party as it was.
    ace = Alloc(sizeof(*ace));
    if (ace == NULL)
        return FALSE;
    if (!CreateNotableAce(trainerId, ace) || !NotableInteractions_BeginSpar(NOTABLE_SPAR_SWAP))
    {
        Free(ace);
        return FALSE;
    }
    NotableSwap_SetAceOwner(ace, trainerId, characterId);
    NotableHaunts_SetQuestInProgress(gSpecialVar_0x8006, HAUNT_IN_PROGRESS_SWAP_BATTLE);

    // The trainer's side: a healed copy of the pick, alone. The battle keeps it (CreateNotablePrebuiltEnemyParty).
    ZeroEnemyPartyMons();
    gEnemyParty[0] = gPlayerParty[slot];
    HealPokemon(&gEnemyParty[0]);

    // The player's side: the party parked whole in the save block, then the ace alone in slot 0.
    SavePlayerParty();
    ZeroPlayerPartyMons();
    gPlayerParty[0] = *ace;
    CalculatePlayerPartyCount();
    Free(ace);
    return TRUE;
}

void NotableSwap_RestoreParty(void)
{
    if (!NotableSwap_IsPartySwapped())
        return;
    LoadPlayerParty();
    NotableInteractions_SetSparKind(NOTABLE_SPAR_SWAP_RESTORED);
}

u16 NotableSwap_End(void)
{
    if (!NotableSwap_IsSwapBattle())
        return FALSE;
    NotableSwap_RestoreParty();
    NotableInteractions_ClearSpar();
    NotableHaunts_SetQuestInProgress(0, HAUNT_IN_PROGRESS_NONE);
    ZeroEnemyPartyMons();
    UpdateFollowingPokemon();
    return gBattleOutcome == B_OUTCOME_WON;
}

void NotableSwap_OnBattleAborted(void)
{
    if (!NotableInteractions_IsSparBattle())
        return;
    NotableSwap_RestoreParty();
    if (NotableHandicap_IsHandicapBattle())
        NotableHandicap_ClearTotemBoost();
    NotableInteractions_ClearSpar();
    NotableHaunts_SetQuestInProgress(0, HAUNT_IN_PROGRESS_NONE);
}

void NotableSwap_RecoverOnLoad(void)
{
    FlagClear(FLAG_DISABLE_EXP_GAIN);
    FlagClear(FLAG_NO_WHITEOUT);
}

#endif // IS_WAYFARER
