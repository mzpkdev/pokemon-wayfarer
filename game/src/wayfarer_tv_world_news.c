// TV world news (Wayfarer only). Spec: .product/specs/tv-world-news.md.

#include "global.h"
#include "wayfarer_tv_world_news.h"

#if IS_WAYFARER
#include "event_data.h"
#include "field_move.h"
#include "league_circuit.h"
#include "notable_haunt_talk.h"
#include "notable_haunt_walk.h"
#include "notable_haunts.h"
#include "overworld.h"
#include "pokemon_storage_system.h"
#include "region_map.h"
#include "string_util.h"
#include "wayfarer_daily_slots.h"
#include "wayfarer_ferry.h"
#include "wayfarer_persistence.h"
#include "wayfarer_sevii_ferry.h"
#include "wayfarer_swarms.h"
#include "constants/notable_haunts.h"
#include "constants/regions.h"
#include "constants/rtc.h"
#include "constants/wayfarer_ferry.h"
#include "wayfarer_tv_world_legendaries.h"

// ---------- Ways in ----------

static bool8 CanUseFieldMoveNow(enum FieldMove fieldMove)
{
    u8 partyIndex;

    return ResolveFieldMoveUser(FieldMove_GetMoveId(fieldMove), &partyIndex) == FIELD_MOVE_USER_FOUND;
}

static bool8 IsGateOpen(u8 gate)
{
    switch (gate)
    {
    case TV_GATE_CERULEAN_CAVE:
        return FlagGet(FLAG_HIDE_CERULEANCAVE_GUARD);
    case TV_GATE_JOHTO_SAFARI:
        return VarGet(VAR_SAFARI_ZONE_GATE_STATE) >= 4;
    case TV_GATE_FRONTIER:
        return Ferry_IsBattleFrontierInvited();
    case TV_GATE_MT_SILVER:
        return FlagGet(FLAG_INDIGOJUNCTION_HIDE_SILVER_GUARD);
    case TV_GATE_INDIGO:
        // From Route 22 past the Kanto guard, or from Route 26, which is past Route 27's water.
        return FlagGet(FLAG_INDIGOJUNCTION_HIDE_KANTO_GUARD) || CanUseFieldMoveNow(FIELD_MOVE_SURF);
    }
    return TRUE;
}

// Dive's own rule is by map source, so it is checked on the place's map, not the TV's.
static bool8 IsWayInOpen(const struct TvWayIn *way, u8 mapGroup, u8 mapNum)
{
    if ((way->moves & WAY_SURF) && !CanUseFieldMoveNow(FIELD_MOVE_SURF))
        return FALSE;
    if ((way->moves & WAY_STRENGTH) && !CanUseFieldMoveNow(FIELD_MOVE_STRENGTH))
        return FALSE;
    if ((way->moves & WAY_WATERFALL) && !CanUseFieldMoveNow(FIELD_MOVE_WATERFALL))
        return FALSE;
    if ((way->moves & WAY_WHIRLPOOL) && !CanUseFieldMoveNow(FIELD_MOVE_WHIRLPOOL))
        return FALSE;
    if ((way->moves & WAY_DIVE) && !(WayfarerIsDiveAuthorizedForMap(mapGroup, mapNum) && CanUseFieldMoveNow(FIELD_MOVE_DIVE)))
        return FALSE;
    if ((way->moves & WAY_ROCK_SMASH) && !CanUseFieldMoveNow(FIELD_MOVE_ROCK_SMASH))
        return FALSE;
    return IsGateOpen(way->gate);
}

// ---------- Trainer sightings ----------

// The haunts whose way in needs something (notable-haunts.md, each haunt's "Reaching it"); every other haunt
// needs nothing.
static const struct TvWayIn sHauntWayIns[NOTABLE_HAUNT_COUNT + 1] =
{
    [NOTABLE_HAUNT_SEAFOAM_ISLANDS]     = { WAY_SURF, TV_GATE_NONE },
    [NOTABLE_HAUNT_CINNABAR_SHORE]      = { WAY_SURF, TV_GATE_NONE },
    [NOTABLE_HAUNT_VICTORY_ROAD]        = { WAY_STRENGTH, TV_GATE_INDIGO },
    [NOTABLE_HAUNT_CERULEAN_CAVE]       = { WAY_SURF, TV_GATE_CERULEAN_CAVE },
    [NOTABLE_HAUNT_INDIGO_PLATEAU]      = { WAY_STRENGTH, TV_GATE_INDIGO },
    [NOTABLE_HAUNT_LEAGUE_PLAZA]        = { WAY_STRENGTH, TV_GATE_INDIGO },
    [NOTABLE_HAUNT_CIANWOOD_SHORE]      = { WAY_SURF, TV_GATE_NONE },
    [NOTABLE_HAUNT_JOHTO_SAFARI_ZONE]   = { WAY_SURF, TV_GATE_JOHTO_SAFARI },
    [NOTABLE_HAUNT_TOHJO_FALLS]         = { WAY_SURF, TV_GATE_NONE },
    [NOTABLE_HAUNT_MT_SILVER]           = { WAY_SURF, TV_GATE_MT_SILVER },
    [NOTABLE_HAUNT_MT_PYRE]             = { WAY_SURF, TV_GATE_NONE },
    [NOTABLE_HAUNT_SHOAL_CAVE]          = { WAY_SURF, TV_GATE_NONE },
    [NOTABLE_HAUNT_HOENN_VICTORY_ROAD]  = { WAY_SURF | WAY_WATERFALL, TV_GATE_NONE },
    [NOTABLE_HAUNT_BATTLE_FRONTIER]     = { 0, TV_GATE_FRONTIER },
    [NOTABLE_HAUNT_EMBER_SPA]           = { WAY_SURF, TV_GATE_NONE },
    [NOTABLE_HAUNT_TREASURE_BEACH]      = { WAY_SURF, TV_GATE_NONE },
    [NOTABLE_HAUNT_RESORT_GORGEOUS]     = { WAY_SURF, TV_GATE_NONE },
    [NOTABLE_HAUNT_TRAINER_TOWER]       = { WAY_SURF, TV_GATE_NONE },
    [NOTABLE_HAUNT_AKALA_FOREST]        = { WAY_SURF, TV_GATE_NONE },
};

static const u8 sHauntRegions[] =
{
    [HAUNT_REGION_KANTO] = WILD_SWARM_REGION_KANTO,
    [HAUNT_REGION_JOHTO] = WILD_SWARM_REGION_JOHTO,
    [HAUNT_REGION_HOENN] = WILD_SWARM_REGION_HOENN,
    [HAUNT_REGION_SEVII] = WILD_SWARM_REGION_SEVII,
    [HAUNT_REGION_ALOLA] = WILD_SWARM_REGION_ALOLA,
};

// A haunt is a subject when someone is placed there, they aren't walking with the player, and the way in is open.
static bool8 IsSightingTrue(u8 haunt, u8 region)
{
    const struct NotableHaunt *info = NotableHaunt_Get(haunt);
    u8 character;

    if (info == NULL || info->region >= ARRAY_COUNT(sHauntRegions) || sHauntRegions[info->region] != region)
        return FALSE;
    character = NotableHaunts_GetPlacedCharacter(haunt);
    if (character == 0 || character == NotableHaunts_GetWalkCharacter())
        return FALSE;
    return IsWayInOpen(&sHauntWayIns[haunt], info->stand.map >> 8, info->stand.map & 0xFF);
}

// ---------- Legendary stirrings ----------

static bool8 IsStirringTrue(u8 index, u8 region)
{
    const struct TvLegendaryStirring *entry = &gTvLegendaryStirrings[index];

    if (entry->region != region)
        return FALSE;
    if (entry->restFlag != 0 && FlagGet(entry->restFlag))
        return FALSE;
    if (entry->isSettled != NULL && entry->isSettled())
        return FALSE;
    if (entry->isAvailable != NULL && !entry->isAvailable())
        return FALSE;
    return IsWayInOpen(&entry->wayIn, entry->mapGroup, entry->mapNum);
}

// ---------- Harbor report ----------

#define SAILING_DAY_HOUR    12
#define SAILING_NIGHT_HOUR  DAY_HOUR_END

// Key: port * 2, plus 1 for the night sailing. A sailing is a subject when it is still to come today and a ship
// calls then.
static u8 GetSailingShip(u8 key)
{
    u8 port = key / 2;
    bool8 night = key % 2;
    u32 hour = GetTimeOfDayHours();

    if (!night && (hour < DAY_HOUR_BEGIN || hour >= DAY_HOUR_END))
        return FERRY_SHIP_NONE;
    return Ferry_GetPortShipAt(port, night ? SAILING_NIGHT_HOUR : SAILING_DAY_HOUR);
}

static bool8 IsSailingTrue(u8 key, u8 region)
{
    if (Ferry_PortRegion(key / 2) != region)
        return FALSE;
    return GetSailingShip(key) != FERRY_SHIP_NONE;
}

// ---------- Rising trainer ----------

static const u8 sBadgeRegions[] = { REGION_KANTO, REGION_JOHTO, REGION_HOENN };

static const u8 sBadgeRegionNameKanto[] = _("KANTO");
static const u8 sBadgeRegionNameJohto[] = _("JOHTO");
static const u8 sBadgeRegionNameHoenn[] = _("HOENN");
static const u8 *const sBadgeRegionNames[] = { sBadgeRegionNameKanto, sBadgeRegionNameJohto, sBadgeRegionNameHoenn };

static const u8 sBadgeBoulder[] = _("BOULDER BADGE");
static const u8 sBadgeCascade[] = _("CASCADE BADGE");
static const u8 sBadgeThunder[] = _("THUNDER BADGE");
static const u8 sBadgeRainbow[] = _("RAINBOW BADGE");
static const u8 sBadgeSoul[] = _("SOUL BADGE");
static const u8 sBadgeMarsh[] = _("MARSH BADGE");
static const u8 sBadgeVolcano[] = _("VOLCANO BADGE");
static const u8 sBadgeEarth[] = _("EARTH BADGE");
static const u8 sBadgeZephyr[] = _("ZEPHYR BADGE");
static const u8 sBadgeHive[] = _("HIVE BADGE");
static const u8 sBadgePlain[] = _("PLAIN BADGE");
static const u8 sBadgeFog[] = _("FOG BADGE");
static const u8 sBadgeStorm[] = _("STORM BADGE");
static const u8 sBadgeMineral[] = _("MINERAL BADGE");
static const u8 sBadgeGlacier[] = _("GLACIER BADGE");
static const u8 sBadgeRising[] = _("RISING BADGE");
static const u8 sBadgeStone[] = _("STONE BADGE");
static const u8 sBadgeKnuckle[] = _("KNUCKLE BADGE");
static const u8 sBadgeDynamo[] = _("DYNAMO BADGE");
static const u8 sBadgeHeat[] = _("HEAT BADGE");
static const u8 sBadgeBalance[] = _("BALANCE BADGE");
static const u8 sBadgeFeather[] = _("FEATHER BADGE");
static const u8 sBadgeMind[] = _("MIND BADGE");
static const u8 sBadgeRain[] = _("RAIN BADGE");

static const u8 *const sBadgeNames[3][8] =
{
    { sBadgeBoulder, sBadgeCascade, sBadgeThunder, sBadgeRainbow, sBadgeSoul, sBadgeMarsh, sBadgeVolcano, sBadgeEarth },
    { sBadgeZephyr, sBadgeHive, sBadgePlain, sBadgeFog, sBadgeStorm, sBadgeMineral, sBadgeGlacier, sBadgeRising },
    { sBadgeStone, sBadgeKnuckle, sBadgeDynamo, sBadgeHeat, sBadgeBalance, sBadgeFeather, sBadgeMind, sBadgeRain },
};

static const u8 sLeagueIndigo[] = _("INDIGO PLATEAU");
static const u8 sLeagueMasters[] = _("SEVII MASTERS");
static const u8 sLeagueHoenn[] = _("HOENN LEAGUE");

static const u8 *const sLeagueNames[] =
{
    [CIRCUIT_STAGE_INDIGO] = sLeagueIndigo,
    [CIRCUIT_STAGE_MASTERS] = sLeagueMasters,
    [CIRCUIT_STAGE_HOENN] = sLeagueHoenn,
};

static struct TvWorldNewsRecord *Record(void)
{
    return &gPokemonStoragePtr->tvWorldNews;
}

static u8 GetBadgeBits(u8 badgeRegion)
{
    u8 bits = 0, i;

    for (i = 0; i < 8; i++)
    {
        if (GetBadgeStateForRegion(sBadgeRegions[badgeRegion], i))
            bits |= 1 << i;
    }
    return bits;
}

static u8 GetStageBits(void)
{
    u8 bits = 0, stage;

    for (stage = CIRCUIT_STAGE_INDIGO; stage <= CIRCUIT_STAGE_HOENN; stage++)
    {
        if (HasClearedCircuitStage(stage))
            bits |= 1 << stage;
    }
    return bits;
}

void TvWorldNews_InitNewGame(void)
{
    memset(Record(), 0, sizeof(struct TvWorldNewsRecord));
}

void TvWorldNews_OnMapLoad(void)
{
    struct TvWorldNewsRecord *record = Record();
    u8 badges[3], stages, r, i;

    for (r = 0; r < 3; r++)
        badges[r] = GetBadgeBits(r);
    stages = GetStageBits();

    // A new game, or a save from before TV world news: take the snapshot, report nothing done before.
    if (record->seeded != TV_RECORD_SEEDED)
    {
        memset(record, 0, sizeof(struct TvWorldNewsRecord));
        record->seeded = TV_RECORD_SEEDED;
    }
    else
    {
        // Several at once: the last in region, badge and stage order wins.
        for (r = 0; r < 3; r++)
        {
            for (i = 0; i < 8; i++)
            {
                if ((badges[r] & (1 << i)) && !(record->badges[r] & (1 << i)))
                {
                    record->deedKind = TV_DEED_BADGE;
                    record->deedRegion = r;
                    record->deedDetail = i;
                    record->deedDay = DailySlots_GetStampedDay();
                }
            }
        }
        for (i = CIRCUIT_STAGE_INDIGO; i <= CIRCUIT_STAGE_HOENN; i++)
        {
            if ((stages & (1 << i)) && !(record->stages & (1 << i)))
            {
                record->deedKind = TV_DEED_LEAGUE;
                record->deedRegion = 0;
                record->deedDetail = i;
                record->deedDay = DailySlots_GetStampedDay();
            }
        }
    }
    for (r = 0; r < 3; r++)
        record->badges[r] = badges[r];
    record->stages = stages;
}

static bool8 IsDeedFresh(void)
{
    const struct TvWorldNewsRecord *record = Record();

    if (record->seeded != TV_RECORD_SEEDED || record->deedKind == TV_DEED_NONE)
        return FALSE;
    return (u16)((u16)DailySlots_GetStampedDay() - record->deedDay) < TV_RISING_TRAINER_DAYS;
}

// ---------- Picking ----------

#define NO_SUBJECT TV_NO_SUBJECT

static bool8 IsSubjectTrue(u8 kind, u16 key, u8 region)
{
    switch (kind)
    {
    case TV_KIND_SIGHTING:
        return IsSightingTrue(key, region);
    case TV_KIND_STIRRING:
        return IsStirringTrue(key, region);
    case TV_KIND_HARBOR:
        return IsSailingTrue(key, region);
    }
    return FALSE;
}

// The kind's candidate keys: today's open haunts, the table's entries, or every port's two sailings.
static u8 GetCandidates(u8 kind, u16 *keys)
{
    u8 count = 0, i, n;
    u8 haunts[NOTABLE_HAUNT_OPEN_SLOTS];

    switch (kind)
    {
    case TV_KIND_SIGHTING:
        n = NotableHaunts_GetOpenHaunts(haunts);
        for (i = 0; i < n; i++)
            keys[count++] = haunts[i];
        break;
    case TV_KIND_STIRRING:
        for (i = 0; i < gTvLegendaryStirringCount; i++)
            keys[count++] = i;
        break;
    case TV_KIND_HARBOR:
        for (i = 0; i < FERRY_PORT_COUNT * 2; i++)
            keys[count++] = i;
        break;
    }
    return count;
}

#define MAX_CANDIDATES 64

// The true subject with the highest score today; ties go to the lower key. Picking by score, not by an index into
// the list, keeps the story steady while other subjects come and go.
u16 TvWorldNews_PickSubject(u8 kind, u8 region)
{
    u16 keys[MAX_CANDIDATES];
    u16 best = NO_SUBJECT;
    u32 bestScore = 0;
    u8 count = GetCandidates(kind, keys), i;

    for (i = 0; i < count; i++)
    {
        u32 score;

        if (!IsSubjectTrue(kind, keys[i], region))
            continue;
        score = DailySlots_Roll(DAILY_ROLL_TV_STORY_PICK, region, kind * 256 + keys[i]);
        if (best == NO_SUBJECT || score > bestScore || (score == bestScore && keys[i] < best))
        {
            best = keys[i];
            bestScore = score;
        }
    }
    return best;
}

static u8 PickStory(u8 region, u16 *subjectOut, u8 *kindOut)
{
    u32 bestScore = 0;
    u8 bestKind = TV_KIND_COUNT, kind;
    u16 bestSubject = NO_SUBJECT;

    if (IsDeedFresh())
        return Record()->deedKind == TV_DEED_BADGE ? TV_STORY_BADGE : TV_STORY_LEAGUE;
    if (region >= WILD_SWARM_REGION_COUNT)
        return TV_STORY_NONE;

    for (kind = 0; kind < TV_KIND_COUNT; kind++)
    {
        u16 subject = TvWorldNews_PickSubject(kind, region);
        u32 score;

        if (subject == NO_SUBJECT)
            continue;
        score = DailySlots_Roll(DAILY_ROLL_TV_STORY_KIND, region, kind);
        if (bestKind == TV_KIND_COUNT || score > bestScore)
        {
            bestKind = kind;
            bestScore = score;
            bestSubject = subject;
        }
    }
    *subjectOut = bestSubject;
    *kindOut = bestKind;
    switch (bestKind)
    {
    case TV_KIND_SIGHTING:
        return TV_STORY_TRAINER;
    case TV_KIND_STIRRING:
        return TV_STORY_LEGENDARY;
    case TV_KIND_HARBOR:
        return (bestSubject % 2) ? TV_STORY_HARBOR_NIGHT : TV_STORY_HARBOR_DAY;
    }
    return TV_STORY_NONE;
}

u8 TvWorldNews_GetStory(u8 region)
{
    u16 subject;
    u8 kind;

    return PickStory(region, &subject, &kind);
}

u16 TvWorldNews_BufferStory(void)
{
    const struct TvWorldNewsRecord *record = Record();
    u16 subject = NO_SUBJECT;
    u8 kind = TV_KIND_COUNT, ship;
    u8 story = PickStory(WildSwarms_PlayerRegion(), &subject, &kind);

    switch (story)
    {
    case TV_STORY_TRAINER:
        StringCopy(gStringVar1, NotableHaunt_TrainerName(NotableHaunts_GetPlacedCharacter(subject)));
        StringCopy(gStringVar2, NotableHaunt_Get(subject)->name);
        break;
    case TV_STORY_LEGENDARY:
        WayfarerGetPlaceNameOfMap(gStringVar1, gTvLegendaryStirrings[subject].mapGroup, gTvLegendaryStirrings[subject].mapNum);
        break;
    case TV_STORY_HARBOR_DAY:
    case TV_STORY_HARBOR_NIGHT:
        ship = GetSailingShip(subject);
        StringCopy(gStringVar1, Ferry_GetShipName(ship));
        StringCopy(gStringVar2, Ferry_GetPortName(subject / 2));
        StringCopy(gStringVar3, Ferry_GetPortName(Ferry_GetLoopPort(ship, Ferry_GetPortStop(ship, subject / 2) + 1)));
        break;
    case TV_STORY_BADGE:
        StringCopy(gStringVar1, sBadgeRegionNames[record->deedRegion % 3]);
        StringCopy(gStringVar2, sBadgeNames[record->deedRegion % 3][record->deedDetail % 8]);
        break;
    case TV_STORY_LEAGUE:
        if (record->deedDetail < CIRCUIT_STAGE_INDIGO || record->deedDetail > CIRCUIT_STAGE_HOENN)
            return TV_STORY_NONE;
        StringCopy(gStringVar1, sLeagueNames[record->deedDetail]);
        break;
    }
    return story;
}
#endif // IS_WAYFARER
