#include "global.h"
#include "notable_haunts.h"

#if IS_WAYFARER
#include "event_data.h"
#include "event_object_movement.h"
#include "league_events.h"
#include "notable_interactions.h"
#include "notable_story.h"
#include "notable_trainers.h"
#include "pokemon.h"
#include "wayfarer_daily_slots.h"
#include "wayfarer_origin.h"
#include "wayfarer_persistence.h"
#include "wayfarer_world.h"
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
    u8 rising:1;
    u8 excluded:1;  // qualifier 1: Tate & Liza, in the accepted event lineup, or walking with the player
    u8 placed:1;
    u8 inReach:1;   // qualifier 6: TR within reach
    u8 handicap:1;  // qualifier 6 at a Handicap haunt: TR within the gate's band
    u8 regions:3;   // qualifier 2: 1 << NOTABLE_REGION_* they may be placed in
};

struct PlacementInputs
{
    u32 day;
    u32 worldProgress;
    u8 openOverride;                                                // tests: open this many per group (0: the share)
    struct PlacementTrainer trainers[NOTABLE_TRAINER_COUNT + 1];   // by characterId
};
// The placement stamp keeps one bit per Gym badge in a word of its own.
STATIC_ASSERT(HAUNT_HOMETOWN_COUNT - 1 <= 32, PlacementStampBadgesFitAWord);
STATIC_ASSERT(NOTABLE_REGION_KANTO < 3 && NOTABLE_REGION_JOHTO < 3 && NOTABLE_REGION_HOENN < 3, PlacementRegionsFitTheirBits);
// The highest score, squared, fits a weight byte.
STATIC_ASSERT((SCORE_THEME_SIGNATURE + SCORE_STYLE + SCORE_MOMENTUM + SCORE_HOMETOWN)
            * (SCORE_THEME_SIGNATURE + SCORE_STYLE + SCORE_MOMENTUM + SCORE_HOMETOWN) <= 0xFF, PlacementWeightFitsAByte);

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

// A face-only leader's Gym objects (no world record), or NULL for anyone else.
static const struct NotableHauntGymObject *FaceOnlyGym(u8 characterId)
{
    u8 hometown = NotableHaunts_GetTrainerHometown(characterId);

    if (hometown == HAUNT_HOMETOWN_NONE || WorldSim_SlotForCharacter(characterId) < WORLD_SIM_TRAINER_COUNT
     || gNotableHauntFaceOnlyGyms[hometown].localIds[0] == 0)
        return NULL;
    return &gNotableHauntFaceOnlyGyms[hometown];
}

bool8 NotableHaunts_IsFaceOnlyLeader(u8 characterId)
{
    return FaceOnlyGym(characterId) != NULL;
}

bool8 NotableHaunts_IsFaceOnlyGymObject(u8 characterId, u16 map, u8 localId)
{
    const struct NotableHauntGymObject *gym = FaceOnlyGym(characterId);
    u32 i;

    if (gym == NULL || gym->map != map || localId == 0)
        return FALSE;
    for (i = 0; i < ARRAY_COUNT(gym->localIds); i++)
    {
        if (gym->localIds[i] == localId)
            return TRUE;
    }
    return FALSE;
}

bool8 NotableHaunts_IsFaceOnlyTownObject(u8 characterId, u16 map, u8 localId)
{
    const struct NotableHauntGymObject *gym = FaceOnlyGym(characterId);

    return gym != NULL && gym->townLocalId != 0 && gym->townMap == map && gym->townLocalId == localId;
}

// A Gym object's template flag clear, or a temp flag: a temp flag is the Gym map's own, set on entry, so it means
// nothing elsewhere.
static bool8 IsTemplateShown(u16 map, u8 localId)
{
    u16 flag = GetObjectEventFlagIdByLocalIdAndMap(localId, map & 0xFF, map >> 8);
    return flag == 0 || flag <= TEMP_FLAGS_END || !FlagGet(flag);
}

// The Gym's own leader object, as the story shows it (its template's flag): Giovanni's stays hidden until his
// finale, Wattson's while he waits outside with his New Mauville request. The world simulation keeps an unbeaten
// leader's object shown wherever they are; that is not this. A face-only leader (no world record) is read from
// their own Gym objects (gNotableHauntFaceOnlyGyms: Tate & Liza by the first twin's). Giovanni's and Whitney's
// Gym copies (the only two with a temp flag) follow the story's rules their Gyms stage them by.
bool8 NotableHaunts_IsGymObjectShown(u8 characterId)
{
    const struct NotableHauntGymObject *faceOnly;
    const struct WayfarerWorldTrainer *trainer;
    u8 slot = WorldSim_SlotForCharacter(characterId);

    // A successor has no hometown of their own: their Gym's object (Blue's, at Viridian) is theirs once they hold it.
    if (slot < WORLD_SIM_TRAINER_COUNT && (gWayfarerWorldTrainers[slot].flags & WORLD_TRAINER_FLAG_SUCCESSOR))
    {
        trainer = &gWayfarerWorldTrainers[slot];
        return WorldSim_HoldsGym(WayfarerWorld_GetState(), slot)
            && IsTemplateShown(WorldSim_NodeMap(trainer->gymNode), trainer->leaderLocalId);
    }
    if (NotableHaunts_GetTrainerHometown(characterId) == HAUNT_HOMETOWN_NONE)
        return FALSE;
    if (characterId == NOTABLE_TRAINER_GIOVANNI)
        return NotableStory_IsGiovanniAtViridianGym();
    // Out at the Radio Tower on a morning until the quiz is solved (qualifier 4 already keeps her off next door
    // then, so the time of day never changes a placement).
    if (characterId == NOTABLE_TRAINER_WHITNEY)
        return !NotableStory_IsWhitneyAtTower();
    faceOnly = FaceOnlyGym(characterId);
    if (faceOnly != NULL)
        return IsTemplateShown(faceOnly->map, faceOnly->localIds[0]);
    if (slot >= WORLD_SIM_TRAINER_COUNT)
        return TRUE;
    trainer = &gWayfarerWorldTrainers[slot];
    if (trainer->leaderLocalId == 0 || trainer->gymNode == WORLD_NODE_NONE)
        return TRUE;
    return IsTemplateShown(WorldSim_NodeMap(trainer->gymNode), trainer->leaderLocalId);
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
    case NOTABLE_TRAINER_BUGSY:
        // Not in Ilex Forest until his badge: its gate opens a few steps from his Gym, though the gate keeps the
        // forest from being next door (qualifier 5).
        return !(HauntHasMap(haunt, MAP_ILEX_FOREST_HNS) && !HasHometownBadge(HAUNT_HOMETOWN_AZALEA));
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
    u8 hometown, region;

    // 1. Placeable: not Tate & Liza, nor in the accepted event lineup, nor walking with the player (ReadInputs).
    // (The resolved Masters partner joins this once the partner exists.)
    if (facts->excluded)
        return FALSE;
    // 2. Region: Sevii counts as Kanto; Alola takes travellers only.
    switch (haunt->region)
    {
    case HAUNT_REGION_KANTO:
    case HAUNT_REGION_SEVII: region = 1 << NOTABLE_REGION_KANTO; break;
    case HAUNT_REGION_JOHTO: region = 1 << NOTABLE_REGION_JOHTO; break;
    case HAUNT_REGION_HOENN: region = 1 << NOTABLE_REGION_HOENN; break;
    default: region = 0; break;
    }
    if (!(facts->regions & region) && !trainer->traveller)
        return FALSE;
    // 6. Within reach (checked early: it is the cheapest). A Handicap haunt takes only trainers who pass the gate.
    if (!(haunt->quest == HAUNT_QUEST_HANDICAP ? facts->handicap : facts->inReach))
        return FALSE;
    // 3. Aloof: only at a remote elite haunt.
    if (trainer->aloof && !(haunt->eliteTR != 0 && haunt->setting == HAUNT_SETTING_REMOTE))
        return FALSE;
    // 4. The story.
    if (!StoryAllows(characterId, haunt))
        return FALSE;
    // 5. Not next door to their own Gym while its badge is unwon and its leader object shown.
    hometown = NotableHaunts_GetTrainerHometown(characterId);
    if (IsNextDoorTo(haunt, hometown) && !HasHometownBadge(hometown) && NotableHaunts_IsGymObjectShown(characterId))
        return FALSE;
    return TRUE;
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

// Opens before another: the lower roll, ties to the lower position (catalog order).
static bool8 OpensBefore(u32 roll, u8 number, u32 otherRoll, u8 otherNumber)
{
    return roll < otherRoll || (roll == otherRoll && number < otherNumber);
}

// A group's open haunts: ceil(n / 6) of its n active haunts, the lowest rolls, appended in ascending order.
static void OpenGroupHaunts(const struct PlacementInputs *in, u8 group, struct NotableHauntPlacement *placement)
{
    u8 chosen[NOTABLE_HAUNT_OPEN_SLOTS];
    u32 rolls[NOTABLE_HAUNT_OPEN_SLOTS];  // chosen's, each worked out once
    u32 i, j, roll, active = 0, open, count = 0;

    for (i = 0; i < NOTABLE_HAUNT_COUNT; i++)
    {
        if (OpenGroup(&gNotableHaunts[i]) == group && NotableHaunt_IsActive(&gNotableHaunts[i], in->worldProgress))
            active++;
    }
    open = in->openOverride != 0 ? in->openOverride : (active + OPEN_SHARE - 1) / OPEN_SHARE;
    if (open > active)
        open = active;
    if (open > NOTABLE_HAUNT_OPEN_SLOTS - placement->count)
        open = NOTABLE_HAUNT_OPEN_SLOTS - placement->count;
    // Insertion into a short sorted list of the best so far.
    for (i = 0; i < NOTABLE_HAUNT_COUNT && open != 0; i++)
    {
        const struct NotableHaunt *haunt = &gNotableHaunts[i];

        if (OpenGroup(haunt) != group || !NotableHaunt_IsActive(haunt, in->worldProgress))
            continue;
        roll = OpenRoll(in, haunt);
        if (count == open && !OpensBefore(roll, haunt->number, rolls[count - 1], chosen[count - 1]))
            continue;
        if (count < open)
            count++;
        for (j = count - 1; j > 0 && OpensBefore(roll, haunt->number, rolls[j - 1], chosen[j - 1]); j--)
        {
            chosen[j] = chosen[j - 1];
            rolls[j] = rolls[j - 1];
        }
        chosen[j] = haunt->number;
        rolls[j] = roll;
    }
    for (i = 0; i < count; i++)
        placement->haunt[placement->count++] = chosen[i];
}

// Draw a haunt's trainer from its pool, each weighted by their score squared, in trainer catalog order.
static u8 Draw(const struct PlacementInputs *in, const struct NotableHaunt *haunt)
{
    u8 weights[NOTABLE_TRAINER_COUNT + 1];   // each scored once
    u32 total = 0, roll, run = 0;
    u8 characterId;

    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        weights[characterId] = Weight(in, characterId, haunt);
        total += weights[characterId];
    }
    if (total == 0)
        return 0;
    roll = Hash32(0, in->day, DAILY_ROLL_HAUNT, POSITION(haunt), 1) % total;
    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        run += weights[characterId];
        if (run > roll)
            return characterId;
    }
    return 0;
}

static void ReadInputs(struct PlacementInputs *in, u32 day, u32 worldProgress)
{
    const struct LeagueSavedTeam *team;
    u32 recent = worldProgress > MOMENTUM_WINDOW ? worldProgress - MOMENTUM_WINDOW : 0;
    u16 growthRecent[NOTABLE_ARCHETYPE_BURST + 1];
    u8 characterId, match, slot, archetype;

    memset(in, 0, sizeof(*in));
    in->day = day;
    in->worldProgress = worldProgress;
    // The momentum curves once per archetype: a trainer's past TR is then one step from their own start and peak.
    for (archetype = 0; archetype <= NOTABLE_ARCHETYPE_BURST; archetype++)
        growthRecent[archetype] = GetNotableTrainerGrowthPercent(archetype, recent);
    for (characterId = 1; characterId <= NOTABLE_TRAINER_COUNT; characterId++)
    {
        const struct NotableTrainer *trainer = GetNotableTrainerById(characterId);
        struct PlacementTrainer *facts = &in->trainers[characterId];
        u32 tr;

        if (trainer == NULL || characterId == NOTABLE_TRAINER_TATE_LIZA || trainer->archetype > NOTABLE_ARCHETYPE_BURST)
        {
            facts->excluded = TRUE;
            continue;
        }
        // The haunt TR the Handicap gate and the haunt battles read too.
        tr = NotableHaunts_GetTrainerRatingAt(trainer, worldProgress);
        facts->inReach = tr <= worldProgress + REACH_BAND;
        facts->handicap = tr >= worldProgress + HANDICAP_MARGIN && tr <= worldProgress + HANDICAP_BAND;
        facts->regions = trainer->homeRegion < 3 ? 1 << trainer->homeRegion : 0;
        // Momentum: rising while the TR climbed at least 5 over the last 20 of world progress.
        facts->rising = tr >= GetNotableTrainerRatingAt(trainer, growthRecent[trainer->archetype]) + MOMENTUM_RISE;
    }
    for (match = 0; match < LEAGUE_EVENT_LINEUP_SIZE; match++)
    {
        if (GetAcceptedLeagueEventMember(match, &team) && team->characterId >= 1 && team->characterId <= NOTABLE_TRAINER_COUNT)
            in->trainers[team->characterId].excluded = TRUE;
    }
    // The trainer walking with the player (always a world trainer).
    slot = NotableInteractions_PartnerSlot();
    if (slot < WORLD_SIM_TRAINER_COUNT)
        in->trainers[gWayfarerWorldTrainers[slot].characterId].excluded = TRUE;
}

static void ComputePlacement(u32 day, u32 worldProgress, u8 openOverride, struct NotableHauntPlacement *placement)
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
    in->openOverride = openOverride;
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

void NotableHaunts_ComputePlacement(u32 day, u32 worldProgress, struct NotableHauntPlacement *placement)
{
    ComputePlacement(day, worldProgress, 0, placement);
}

// A fingerprint of what placement reads beyond the catalogs: the day, world progress, the accepted lineup, the
// trainer walking with the player, the Gym badges, the story flags of qualifier 4 and Giovanni's Gym copy. (Another
// Gym object shown or hidden by the story isn't in it: that reaches placement with the next change of these.) The
// badges and the story flags are a word each, so a region's story rules can add up to 32 flags without pushing the
// first badges out of the fingerprint.
u32 NotableHaunts_PlacementStamp(u32 day, u32 worldProgress)
{
    const struct LeagueSavedTeam *team;
    u32 lineup = 0, badges = 0, story = 0, i;
    u8 match;

    for (match = 0; match < LEAGUE_EVENT_LINEUP_SIZE; match++)
    {
        if (GetAcceptedLeagueEventMember(match, &team))
            lineup = lineup * 61 + team->characterId;
    }
    for (i = 1; i < HAUNT_HOMETOWN_COUNT; i++)
        badges = (badges << 1) | HasHometownBadge(i);
    story = (story << 1) | FlagGet(FLAG_HIDE_CERULEAN_GYM_TRAINERS);
    story = (story << 1) | FlagGet(FLAG_ENABLE_RADIO);
    story = (story << 1) | FlagGet(WAYFARER_HOENN_TM_SHOCK_WAVE_FLAG);
    story = (story << 1) | FlagGet(WAYFARER_HOENN_TM_THUNDERBOLT_FLAG);
    story = (story << 1) | FlagGet(FLAG_HIDE_OLIVINE_CITY_GYM_JASMINE);
    story = (story << 1) | WayfarerUsesNativeHoennHousehold();
    story = (story << 1) | NotableStory_IsGiovanniAtViridianGym();
    return Hash32(Hash32(Hash32(0, day, DAILY_ROLL_HAUNT, worldProgress, lineup), day, DAILY_ROLL_HAUNT, badges, story),
                  day, DAILY_ROLL_HAUNT, NotableInteractions_PartnerSlot(), 0);
}

#if TESTING
// Opens `open` haunts per group instead of one in six (a cost measure with more open haunts than Kanto's).
void NotableHaunts_ComputePlacementOpening(u32 day, u32 worldProgress, u8 open, struct NotableHauntPlacement *placement)
{
    ComputePlacement(day, worldProgress, open, placement);
}
#endif

#endif // IS_WAYFARER
