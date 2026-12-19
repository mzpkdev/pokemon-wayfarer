#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "legendary_rest.h"
#include "pokemon.h"
#include "roamer.h"
#include "string_util.h"
#include "constants/battle.h"

#if IS_WAYFARER
// Each entry has one saved pending-reveal bit, in the same order as this table.
// Entries without a hide flag restore themselves through their map scripts.
static const struct
{
    u16 restFlag;
    u16 hideFlag;
} sRestHideFlags[FLAG_LEGENDARY_REVEAL_COUNT] = {
    { FLAG_REST_MOLTRES, FLAG_WAYFARER_SEVII_HIDE_MOLTRES },
    { FLAG_REST_RAYQUAZA_HNS, FLAG_HIDE_RAYQUAZA },
    { FLAG_REST_MEWTWO, FLAG_HIDE_MEWTWO },
    { FLAG_REST_MOLTRES_HNS, FLAG_HIDE_MOLTRES },
    { FLAG_REST_SUICUNE, FLAG_HIDE_ROUTE25_SUICUNE },
    { FLAG_REST_CELEBI, FLAG_HIDE_ILEX_FOREST_SECOND_CELEBI },
    { FLAG_REST_LATIAS_HNS, FLAG_HIDE_LATIAS },
    { FLAG_REST_LATIOS_HNS, FLAG_HIDE_LATIOS },
    { FLAG_REST_ARCEUS, FLAG_HIDE_SINJOHRUINS_ARCEUSROOM_ARCEUS },
    { FLAG_REST_REGIROCK_HNS, FLAG_HIDE_SINJOHRUINS_REGIROCK },
    { FLAG_REST_REGICE_HNS, FLAG_HIDE_SINJOHRUINS_REGICE },
    { FLAG_REST_REGISTEEL_HNS, FLAG_HIDE_SINJOHRUINS_REGISTEEL },
    { FLAG_REST_REGIGIGAS, FLAG_HIDE_SINJOHRUINS_REGIGIGAS },
    { FLAG_REST_REGIELEKI, FLAG_HIDE_SINJOHRUINS_REGIELEKI },
    { FLAG_REST_REGIDRAGO, FLAG_HIDE_SINJOHRUINS_REGIDRAGO },
    { FLAG_REST_TAPU_KOKO, FLAG_HIDE_TAPU_KOKO },
    { FLAG_REST_TAPU_LELE, FLAG_HIDE_TAPU_LELE },
    { FLAG_REST_TAPU_BULU, FLAG_HIDE_TAPU_BULU },
    { FLAG_REST_TAPU_FINI, FLAG_HIDE_TAPU_FINI },
};

static void CancelPendingReveal(u16 restFlag)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sRestHideFlags); i++)
    {
        if (sRestHideFlags[i].restFlag == restFlag)
        {
            FlagClear(FLAG_LEGENDARY_REVEAL_FIRST + i);
            break;
        }
    }
}

#endif

u16 GetLegendaryResult(void)
{
#if IS_WAYFARER
    u16 restFlag = gSpecialVar_0x8004;
    if (restFlag < FLAG_LEGENDARY_REST_FIRST || restFlag > FLAG_LEGENDARY_REST_LAST)
        return LEGENDARY_PENDING;
    if (gBattleOutcome == B_OUTCOME_CAUGHT)
    {
        FlagClear(restFlag);
        CancelPendingReveal(restFlag);
        return LEGENDARY_CAUGHT;
    }
    if (gBattleResults.legendaryDrivenOff && gBattleOutcome == B_OUTCOME_MON_FLED)
    {
        FlagSet(restFlag);
        CancelPendingReveal(restFlag);
        StringCopy(gStringVar1, GetSpeciesName(gBattleResults.lastOpponentSpecies));
        return LEGENDARY_DRIVEN_OFF;
    }
#endif
    return LEGENDARY_PENDING;
}

void ResetLegendaryRestDaily(void)
{
#if IS_WAYFARER
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sRestHideFlags); i++)
    {
        if (FlagGet(sRestHideFlags[i].restFlag))
            FlagSet(FLAG_LEGENDARY_REVEAL_FIRST + i);
    }
    for (i = 0; i < FLAG_LEGENDARY_REST_COUNT; i++)
        FlagClear(FLAG_LEGENDARY_REST_FIRST + i);
    ClearRoamerRest();
#endif
}

void LegendaryRest_OnMapLoad(void)
{
#if IS_WAYFARER
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sRestHideFlags); i++)
    {
        if (FlagGet(FLAG_LEGENDARY_REVEAL_FIRST + i))
        {
            FlagClear(FLAG_LEGENDARY_REVEAL_FIRST + i);
            // A new battle may have started another rest after midnight.
            if (!FlagGet(sRestHideFlags[i].restFlag))
                FlagClear(sRestHideFlags[i].hideFlag);
        }
    }
#endif
}
