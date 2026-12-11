#include "global.h"
#include "notable_haunts.h"

#if IS_WAYFARER
#include "event_data.h"
#include "event_object_movement.h"
#include "league_events.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "wayfarer_daily_slots.h"
#include "wayfarer_origin.h"
#include "wayfarer_persistence.h"
#include "wayfarer_world_data.h"
#include "wayfarer_world_sim.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/notable_trainers.h"
#include "constants/wayfarer_world.h"

// Haunt placement (notable haunts spec, "Placement"): which haunts open today and who holds each. A pure function
// of the day, world progress, the accepted league event, the story flags and badges, and the catalogs. It keeps
// nothing in RAM: each call scores on the stack, and only the saved open slots remember today's placement.
// tools/notable_haunts/placement.py mirrors these rules on the host and reproduces the spec's worked examples.

// tools/notable_haunts/placement.py draws with the same kind.
STATIC_ASSERT(DAILY_ROLL_HAUNT == 9, HauntRollKindMatchesTheHostMirror);

// Placeholders the spec names.
#define REACH_BAND          30  // a trainer's TR at most this far above world progress
#define HANDICAP_MARGIN     40  // the Handicap gate: the trainer's TR at least this far above
#define HANDICAP_BAND       70  // and a Handicap haunt's reach band
#define MOMENTUM_WINDOW     20
#define MOMENTUM_RISE       5
#define MIN_SCORE           2   // a trainer needs a real fit to be drawn
#define OPEN_SHARE          6   // one active haunt in six opens each day, per region

#define SCORE_THEME_SIGNATURE   4
#define SCORE_THEME_OTHER       2
#define SCORE_STYLE             2
#define SCORE_MOMENTUM          1
#define SCORE_HOMETOWN          3

// Fill order: Kanto, Johto, Hoenn, then Sevii and Alola as one group (both reached by ship).
enum
{
    OPEN_GROUP_KANTO,
    OPEN_GROUP_JOHTO,
    OPEN_GROUP_HOENN,
    OPEN_GROUP_ISLANDS,
    OPEN_GROUP_COUNT,
};

static const u16 sStyleActivities[] =
{
    [NOTABLE_STYLE_FIELD_MARSHAL] = HAUNT_ACTIVITY_STUDY | HAUNT_ACTIVITY_SIGHTSEE,
    [NOTABLE_STYLE_GAMBLER] = HAUNT_ACTIVITY_GAMBLE,
    [NOTABLE_STYLE_HEXER] = HAUNT_ACTIVITY_LIE_LOW,
    [NOTABLE_STYLE_BRAWLER] = HAUNT_ACTIVITY_TRAIN,
    [NOTABLE_STYLE_TACTICIAN] = HAUNT_ACTIVITY_STUDY,
    [NOTABLE_STYLE_SWEEPER] = HAUNT_ACTIVITY_TRAIN,
    [NOTABLE_STYLE_TURTLE] = HAUNT_ACTIVITY_RELAX,
    [NOTABLE_STYLE_BOMBER] = HAUNT_ACTIVITY_STUDY,
};

#define MOMENTUM_RISING_ACTIVITIES   HAUNT_ACTIVITY_TRAIN
#define MOMENTUM_SETTLED_ACTIVITIES  (HAUNT_ACTIVITY_RELAX | HAUNT_ACTIVITY_SIGHTSEE)

// What a day's fill reads about each trainer, worked out once per placement.
struct PlacementTrainer
{
    u16 tr;
    u8 rising:1;
    u8 excluded:1;  // qualifier 1: in the accepted event lineup (Tate & Liza are never placeable)
    u8 placed:1;
    u8 unused:5;
};

struct PlacementInputs
{
    u32 day;
    u32 worldProgress;
    struct PlacementTrainer trainers[NOTABLE_TRAINER_COUNT + 1];   // by characterId
};

static u8 OpenGroup(const struct NotableHaunt *haunt)
{
    switch (haunt->region)
    {
    case HAUNT_REGION_KANTO: return OPEN_GROUP_KANTO;
    case HAUNT_REGION_JOHTO: return OPEN_GROUP_JOHTO;
    case HAUNT_REGION_HOENN: return OPEN_GROUP_HOENN;
    default: return OPEN_GROUP_ISLANDS;
    }
}

static bool8 HauntHasMap(const struct NotableHaunt *haunt, u16 map)
{
    u32 i;

    for (i = 0; i < haunt->mapCount; i++)
    {
        if (haunt->maps[i] == map)
            return TRUE;
    }
    return FALSE;
}

static bool8 IsNextDoorTo(const struct NotableHaunt *haunt, u8 hometown)
{
    return hometown != HAUNT_HOMETOWN_NONE && (haunt->nextDoor & (1u << hometown));
}

u8 NotableHaunts_GetTrainerHometown(u8 characterId)
{
    if (characterId < 1 || characterId > NOTABLE_TRAINER_COUNT)
        return HAUNT_HOMETOWN_NONE;
    return gNotableHauntTrainerHometowns[characterId];
}

// The Gym's own leader object, as the story shows it (its template's flag): Giovanni's stays hidden until his
// finale. The world simulation keeps an unbeaten leader's object shown wherever they are; that is not this. A
// leader with no world record (a face-only sprite) keeps their Gym object.
bool8 NotableHaunts_IsGymObjectShown(u8 characterId)
{
    const struct WayfarerWorldTrainer *trainer;
    u16 map, flag;
    u8 slot;

    if (NotableHaunts_GetTrainerHometown(characterId) == HAUNT_HOMETOWN_NONE)
        return FALSE;
    slot = WorldSim_SlotForCharacter(characterId);
    if (slot >= WORLD_SIM_TRAINER_COUNT)
        return TRUE;
    trainer = &gWayfarerWorldTrainers[slot];
    if (trainer->leaderLocalId == 0 || trainer->gymNode == WORLD_NODE_NONE)
        return TRUE;
    map = WorldSim_NodeMap(trainer->gymNode);
    flag = GetObjectEventFlagIdByLocalIdAndMap(trainer->leaderLocalId, map & 0xFF, map >> 8);
    return flag == 0 || !FlagGet(flag);
}

static bool8 HasHometownBadge(u8 hometown)
{
    const struct NotableHauntBadge *badge = &gNotableHauntHometownBadges[hometown];

    return GetBadgeStateForRegion(badge->region, badge->index);
}

// --- Candidates ----------------------------------------------------------------------------------------------

// Qualifier 4: the story doesn't show or describe the trainer as elsewhere at the haunt's own map.
static bool8 StoryAllows(u8 characterId, const struct NotableHaunt *haunt)
{
    switch (characterId)
    {
    case NOTABLE_TRAINER_GIOVANNI:
        // Never in Viridian City, and never at Tohjo Falls, beside the room where his last scene stands.
        return !HauntHasMap(haunt, MAP_VIRIDIAN_CITY_HNS)
            && !HauntHasMap(haunt, MAP_TOHJO_FALLS_CAVERN_HNS) && !HauntHasMap(haunt, MAP_TOHJO_FALLS_GIOVANNI_ROOM_HNS);
    case NOTABLE_TRAINER_MISTY:
        // Not on Route 25 while her date there is showing.
        return !(HauntHasMap(haunt, MAP_ROUTE25_HNS) && FlagGet(FLAG_HIDE_CERULEAN_GYM_TRAINERS));
    case NOTABLE_TRAINER_WHITNEY:
        // Her morning outing to the Radio Tower stands nearby until the quiz is solved.
        return !(IsNextDoorTo(haunt, HAUNT_HOMETOWN_GOLDENROD) && !FlagGet(FLAG_ENABLE_RADIO));
    case NOTABLE_TRAINER_WATTSON:
        // He stands outside with the New Mauville request from TM Shock Wave until TM Thunderbolt is claimed.
        // Hoenn's scripts set these, under Emerald's ids.
        return !(IsNextDoorTo(haunt, HAUNT_HOMETOWN_MAUVILLE) && FlagGet(WAYFARER_HOENN_TM_SHOCK_WAVE_FLAG)
              && !FlagGet(WAYFARER_HOENN_TM_THUNDERBOLT_FLAG));
    case NOTABLE_TRAINER_JASMINE:
        // Tending AMPHY at the Lighthouse, her Gym object hidden.
        return !(IsNextDoorTo(haunt, HAUNT_HOMETOWN_OLIVINE) && FlagGet(FLAG_HIDE_OLIVINE_CITY_GYM_JASMINE));
    case NOTABLE_TRAINER_NORMAN:
        // The father of a player raised in his household.
        return !WayfarerUsesNativeHoennHousehold();
    default:
        return TRUE;
    }
}

static bool8 IsCandidate(const struct PlacementInputs *in, u8 characterId, const struct NotableHaunt *haunt)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
    const struct PlacementTrainer *facts = &in->trainers[characterId];
    u8 hometown = NotableHaunts_GetTrainerHometown(characterId);
    u8 region;

    // 1. Placeable. (The resolved Masters partner joins this once the partner exists.)
    if (trainer == NULL || characterId == NOTABLE_TRAINER_TATE_LIZA || facts->excluded)
        return FALSE;
    // 2. Region: Sevii counts as Kanto; Alola is nobody's home.
    switch (haunt->region)
    {
    case HAUNT_REGION_KANTO:
    case HAUNT_REGION_SEVII: region = NOTABLE_REGION_KANTO; break;
    case HAUNT_REGION_JOHTO: region = NOTABLE_REGION_JOHTO; break;
    case HAUNT_REGION_HOENN: region = NOTABLE_REGION_HOENN; break;
    default: region = 0xFF; break;
    }
    if (trainer->homeRegion != region && !trainer->traveller)
        return FALSE;
    // 3. Aloof: only at a remote elite haunt.
    if (trainer->aloof && !(haunt->eliteTR != 0 && haunt->setting == HAUNT_SETTING_REMOTE))
        return FALSE;
    // 4. The story.
    if (!StoryAllows(characterId, haunt))
        return FALSE;
    // 5. Not next door to their own Gym while its badge is unwon and its leader object shown.
    if (IsNextDoorTo(haunt, hometown) && !HasHometownBadge(hometown) && NotableHaunts_IsGymObjectShown(characterId))
        return FALSE;
    // 6. Within reach. A Handicap haunt takes only trainers who pass the gate.
    if (haunt->quest == HAUNT_QUEST_HANDICAP)
        return facts->tr >= in->worldProgress + HANDICAP_MARGIN && facts->tr <= in->worldProgress + HANDICAP_BAND;
    return facts->tr <= in->worldProgress + REACH_BAND;
}

// --- Score ---------------------------------------------------------------------------------------------------

static bool8 SpeciesHasTheme(u16 species, u32 themeMask)
{
    return (themeMask & (1u << gSpeciesInfo[species].types[0])) || (themeMask & (1u << gSpeciesInfo[species].types[1]));
}

static u8 Score(const struct PlacementInputs *in, u8 characterId, const struct NotableHaunt *haunt)
{
    const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
    u8 score = 0;
    u32 slot;

    // Themes come from the authored (final-stage) species of the ace slots; roster slot 1 is the signature.
    if (SpeciesHasTheme(trainer->roster[0].species, haunt->themeMask))
    {
        score += SCORE_THEME_SIGNATURE;
    }
    else
    {
        for (slot = 1; slot < PARTY_SIZE; slot++)
        {
            if ((trainer->aceMask & (1 << slot)) && SpeciesHasTheme(trainer->roster[slot].species, haunt->themeMask))
            {
                score += SCORE_THEME_OTHER;
                break;
            }
        }
    }
    if (trainer->playStyle < ARRAY_COUNT(sStyleActivities) && (sStyleActivities[trainer->playStyle] & haunt->activities))
        score += SCORE_STYLE;
    if ((in->trainers[characterId].rising ? MOMENTUM_RISING_ACTIVITIES : MOMENTUM_SETTLED_ACTIVITIES) & haunt->activities)
        score += SCORE_MOMENTUM;
    if (haunt->hometown != HAUNT_HOMETOWN_NONE && haunt->hometown == NotableHaunts_GetTrainerHometown(characterId))
        score += SCORE_HOMETOWN;
    return score;
}

// The weight a haunt's pool gives a trainer: the score squared, or 0 when they aren't in the pool.
static u32 Weight(const struct PlacementInputs *in, u8 characterId, const struct NotableHaunt *haunt)
{
    u32 score;

    if (in->trainers[characterId].placed || !IsCandidate(in, characterId, haunt))
        return 0;
    score = Score(in, characterId, haunt);
    return score >= MIN_SCORE ? score * score : 0;
}

// --- Open haunts and fill ------------------------------------------------------------------------------------

// A haunt's catalog position, as the draws read it (0 for the first haunt).
#define POSITION(haunt) ((haunt)->number - 1)

static u32 OpenRoll(const struct PlacementInputs *in, const struct NotableHaunt *haunt)
{
    return Hash32(0, in->day, DAILY_ROLL_HAUNT, POSITION(haunt), 0);
}

// Before b: the lower roll, ties to the lower position.
static bool8 OpensBefore(const struct PlacementInputs *in, const struct NotableHaunt *a, const struct NotableHaunt *b)
{
    u32 ra = OpenRoll(in, a), rb = OpenRoll(in, b);

    return ra < rb || (ra == rb && a->number < b->number);
}

// A group's open haunts: ceil(n / 6) of its n active haunts, the lowest rolls, appended in ascending order.
static void OpenGroupHaunts(const struct PlacementInputs *in, u8 group, struct NotableHauntPlacement *placement)
{
    u8 chosen[NOTABLE_HAUNT_OPEN_SLOTS];
    u32 i, j, active = 0, open, count = 0;

    for (i = 0; i < NOTABLE_HAUNT_COUNT; i++)
    {
        if (OpenGroup(&gNotableHaunts[i]) == group && NotableHaunt_IsActive(&gNotableHaunts[i], in->worldProgress))
            active++;
    }
    open = (active + OPEN_SHARE - 1) / OPEN_SHARE;
    if (open > NOTABLE_HAUNT_OPEN_SLOTS - placement->count)
        open = NOTABLE_HAUNT_OPEN_SLOTS - placement->count;
    // Insertion into a short sorted list of the best so far.
    for (i = 0; i < NOTABLE_HAUNT_COUNT && open != 0; i++)
    {
        const struct NotableHaunt *haunt = &gNotableHaunts[i];

        if (OpenGroup(haunt) != group || !NotableHaunt_IsActive(haunt, in->worldProgress))
            continue;
        if (count == open && !OpensBefore(in, haunt, NotableHaunt_Get(chosen[count - 1])))
            continue;
        if (count < open)
            count++;
        for (j = count - 1; j > 0 && OpensBefore(in, haunt, NotableHaunt_Get(chosen[j - 1])); j--)
            chosen[j] = chosen[j - 1];
        chosen[j] = haunt->number;
    }
    for (i = 0; i < count; i++)
        placement->haunt[placement->count++] = chosen[i];
}

// Draw a haunt's trainer from its pool, each weighted by their score squared, in trainer catalog order.
static u8 Draw(const struct PlacementInputs *in, const struct NotableHaunt *haunt)
{
    u32 total = 0, roll, run = 0;
    u8 characterId;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
        total += Weight(in, characterId, haunt);
    if (total == 0)
        return 0;
    roll = Hash32(0, in->day, DAILY_ROLL_HAUNT, POSITION(haunt), 1) % total;
    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        run += Weight(in, characterId, haunt);
        if (run > roll)
            return characterId;
    }
    return 0;
}

static void ReadInputs(struct PlacementInputs *in, u32 day, u32 worldProgress)
{
    const struct LeagueSavedTeam *team;
    u32 recent = worldProgress > MOMENTUM_WINDOW ? worldProgress - MOMENTUM_WINDOW : 0;
    u8 characterId, match;

    memset(in, 0, sizeof(*in));
    in->day = day;
    in->worldProgress = worldProgress;
    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);

        in->trainers[characterId].tr = GetNotableTrainerRating(trainer, worldProgress);
        // Momentum: rising while the TR climbed at least 5 over the last 20 of world progress.
        in->trainers[characterId].rising = in->trainers[characterId].tr >= GetNotableTrainerRating(trainer, recent) + MOMENTUM_RISE;
    }
    for (match = 0; match < LEAGUE_EVENT_LINEUP_SIZE; match++)
    {
        if (GetAcceptedLeagueEventMember(match, &team) && team->characterId >= 1 && team->characterId <= NOTABLE_TRAINER_COUNT)
            in->trainers[team->characterId].excluded = TRUE;
    }
}

void NotableHaunts_ComputePlacement(u32 day, u32 worldProgress, struct NotableHauntPlacement *placement)
{
    struct PlacementInputs inputs;   // on the stack: placement keeps nothing in RAM
    struct PlacementInputs *in = &inputs;
    u32 i;
    u8 group;

    memset(placement, 0, sizeof(*placement));
    // Every new save shares day 1, spent on the same first steps: nothing opens.
    if (day <= 1)
        return;
    ReadInputs(in, day, worldProgress);
    for (group = 0; group < OPEN_GROUP_COUNT; group++)
        OpenGroupHaunts(in, group, placement);
    for (i = 0; i < placement->count; i++)
    {
        u8 characterId = Draw(in, NotableHaunt_Get(placement->haunt[i]));

        placement->characterId[i] = characterId;
        if (characterId != 0)
            in->trainers[characterId].placed = TRUE;
    }
}

#endif // IS_WAYFARER
