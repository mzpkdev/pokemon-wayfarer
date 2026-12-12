#include "global.h"
#include "notable_haunt_walk.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "follower_npc.h"
#include "item.h"
#include "challenge_menu.h"
#include "notable_haunt_talk.h"
#include "notable_haunts.h"
#include "nuzlocke.h"
#include "pokemon.h"
#include "script.h"
#include "string_util.h"
#include "wayfarer_ferry.h"
#include "wayfarer_world_data.h"
#include "wayfarer_world_sim.h"
#include "constants/battle_partner.h"
#include "constants/event_objects.h"
#include "constants/follower_npc.h"
#include "constants/items.h"
#include "constants/notable_haunts.h"
#include "constants/notable_trainers.h"
#include "constants/wayfarer_ferry.h"
#include "constants/wayfarer_world.h"

// Haunt walks and Lost something's search (notable haunts spec, "Walk with me", "By sea", "Lost something").

#if IS_WAYFARER

extern const u8 NotableHaunt_EventScript_WalkExit[];
extern const u8 NotableHaunt_EventScript_WrongExit[];

// Read only: the mark is written through NotableHaunts_SetQuestInProgress.
static const struct NotableHauntQuestInProgress *Quest(void)
{
    return &gSaveBlock3Ptr->notableHaunts.questInProgress;
}

static u16 CurrentMap(void)
{
    return gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);
}

// The haunt walk's own follower. A Notable interactions walk's follower is PARTNER_NOTABLE too; the walker's talk
// script tells them apart.
static bool8 FollowerIsWalker(void)
{
    return PlayerHasFollowerNPC() && GetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER) == PARTNER_NOTABLE
        && GetFollowerNPCScriptPointer() == NotableHaunt_EventScript_WalkerTalk;
}

// --- The walk in progress -------------------------------------------------------------------------------------

// The haunt the quest-in-progress mark names as walked, whether or not its follower is still there.
static u8 MarkedWalkHaunt(void)
{
    return Quest()->kind == HAUNT_IN_PROGRESS_WALK ? Quest()->haunt : 0;
}

// A walk is on only while its follower is: the engine drops a follower when the object slots are full on a warp or
// a reload, and the walk then ends at the spawn (NotableHaunts_DropLostWalk); until then no check sees a walk.
u8 NotableHaunts_GetWalkHaunt(void)
{
    return FollowerIsWalker() ? MarkedWalkHaunt() : 0;
}

void NotableHaunts_DropLostWalk(void)
{
    // Unfinished and unpaid, as a reload ends it: the claim stays clear and the trainer is back at their haunt.
    if (MarkedWalkHaunt() != 0 && !FollowerIsWalker())
        NotableHaunts_SetQuestInProgress(0, HAUNT_IN_PROGRESS_NONE);
}

u8 NotableHaunts_GetWalkCharacter(void)
{
    u8 haunt = NotableHaunts_GetWalkHaunt();
    return haunt != 0 ? NotableHaunts_GetPlacedCharacter(haunt) : NOTABLE_TRAINER_NONE;
}

static const struct NotableHaunt *WalkHaunt(void)
{
    return NotableHaunt_Get(NotableHaunts_GetWalkHaunt());
}

// A walk by sea starts at the port whose berth is among its quest maps.
static u8 WalkPort(const struct NotableHaunt *haunt)
{
    u32 i;

    for (i = 0; i < haunt->mapCount; i++)
    {
        u8 port = Ferry_GetPortOfMap(haunt->maps[i] >> 8, haunt->maps[i] & 0xFF);
        if (port != FERRY_PORT_NONE)
            return port;
    }
    return FERRY_PORT_NONE;
}

bool8 NotableHaunt_CanOfferWalk(u8 haunt, u8 characterId)
{
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);

    if (data == NULL || data->quest != HAUNT_QUEST_WALK_WITH_ME || characterId == NOTABLE_TRAINER_NONE)
        return FALSE;
    // One follower and one quest in progress at a time, and a partner's team would break a Nuzlocke or One-Type
    // run's rules. A party with no able POKéMON still gets the proposal: YES answers NOT_READY
    // (NotableHaunt_AcceptQuest).
    if (PlayerHasFollowerNPC() || NotableHaunts_GetQuestInProgress() != HAUNT_IN_PROGRESS_NONE || IsNuzlockeActive() || IsOneTypeChallengeActive())
        return FALSE;
    // A follower needs walking frames: the world trainers have them, the face-only thirteen don't.
    if (WorldSim_SlotForCharacter(characterId) >= WORLD_SIM_TRAINER_COUNT)
        return FALSE;
    if (data->bySea && !NotableHaunt_CanBoardBySea(WalkPort(data)))
        return FALSE;
    return TRUE;
}

bool8 NotableHaunt_CanBoardBySea(u8 port)
{
    u8 ship;

    if (port == FERRY_PORT_NONE)
        return FALSE;
    // The berth can show a ship that isn't in service: Olivine's Aqua while the maiden voyage is pending, whose
    // sailor boards the story voyage, where the walk's exit never comes.
    ship = Ferry_GetPortShip(port);
    return ship != FERRY_SHIP_NONE && Ferry_ShipInService(ship) && CheckBagHasItem(ITEM_SS_TICKET, 1);
}

bool8 NotableHaunts_StartWalk(u8 haunt, u8 characterId)
{
    u8 slot;

    if (NotableHaunts_GetPlacedCharacter(haunt) != characterId || !NotableHaunt_CanOfferWalk(haunt, characterId))
        return FALSE;
    slot = WorldSim_SlotForCharacter(characterId);
    NotableHaunts_SetQuestInProgress(haunt, HAUNT_IN_PROGRESS_WALK);
    SetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER, PARTNER_NOTABLE);
    CreateFollowerNPC(gWayfarerWorldTrainers[slot].graphicsId, HAUNT_WALK_FOLLOWER_FLAGS, NotableHaunt_EventScript_WalkerTalk);
    // Creating the follower doesn't put the following POKéMON away; this does (DestroyFollowerNPC brings it back).
    UpdateFollowingPokemon();
    // The trainer leaves their standing tile, and their buddy with them.
    NotableHaunt_UpdateObjects();
    return TRUE;
}

void NotableHaunts_EndWalk(void)
{
    if (MarkedWalkHaunt() == 0)
        return;
    if (FollowerIsWalker())
        DestroyFollowerNPC();
    NotableHaunts_SetQuestInProgress(0, HAUNT_IN_PROGRESS_NONE);
    // Placement waited while the walk lasted (a walk by sea can cross midnight); the trainer is back at their
    // haunt, or a new day's draw takes the haunt now.
    NotableHaunts_UpdatePlacement();
    NotableHaunt_UpdateObjects();
}

void NotableHaunts_OnWhiteOut(void)
{
    if (MarkedWalkHaunt() == 0)
        return;
    // FOLLOWER_NPC_FLAG_CLEAR_ON_WHITE_OUT has cleared it already; a follower that somehow stayed goes too.
    if (FollowerIsWalker())
        ClearFollowerNPCData();
    NotableHaunts_SetQuestInProgress(0, HAUNT_IN_PROGRESS_NONE);
}

void NotableHaunts_ClearWalkFollower(void)
{
    u32 i;

    // At load a saved script pointer may come from another build, so the mark and a notable follower name the walker:
    // no other notable partner starts while a walk is on.
    if (MarkedWalkHaunt() == 0 || !PlayerHasFollowerNPC()
     || GetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER) != PARTNER_NOTABLE)
        return;
    ClearFollowerNPCData();
    // The save holds the follower's object too, and the load has already copied the objects out for Continue to
    // restore (this runs only at load, before any sprite exists), so it goes from both.
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gSaveBlock1Ptr->objectEvents[i].active && gSaveBlock1Ptr->objectEvents[i].localId == OBJ_EVENT_ID_NPC_FOLLOWER)
            memset(&gSaveBlock1Ptr->objectEvents[i], 0, sizeof(gSaveBlock1Ptr->objectEvents[i]));
        if (gObjectEvents[i].active && gObjectEvents[i].localId == OBJ_EVENT_ID_NPC_FOLLOWER)
            memset(&gObjectEvents[i], 0, sizeof(gObjectEvents[i]));
    }
}

// --- Exits ------------------------------------------------------------------------------------------------------

static bool8 ExitMatches(const struct NotableHauntExit *exit, u16 map, s16 x, s16 y, u8 edge)
{
    if (exit->tile.map != map || exit->edge != edge)
        return FALSE;
    return edge != HAUNT_EDGE_NONE || (exit->tile.x == x && exit->tile.y == y);
}

u8 NotableHaunt_WalkExitAt(const struct NotableHaunt *haunt, u16 map, s16 x, s16 y, u8 edge)
{
    u32 i;

    if (haunt == NULL || haunt->quest != HAUNT_QUEST_WALK_WITH_ME)
        return HAUNT_WALK_EXIT_NONE;
    if (haunt->exit != NULL && ExitMatches(haunt->exit, map, x, y, edge))
        return HAUNT_WALK_EXIT_DONE;
    for (i = 0; i < haunt->wrongExitCount; i++)
    {
        if (ExitMatches(&haunt->wrongExits[i], map, x, y, edge))
            return HAUNT_WALK_EXIT_WRONG;
    }
    return HAUNT_WALK_EXIT_NONE;
}

u8 NotableHaunt_SeaExitAt(u8 walkStop, u8 voyageStop, u8 voyagePhase)
{
    if (walkStop >= FERRY_LOOP_LENGTH || voyagePhase != FERRY_PHASE_PORT)
        return HAUNT_WALK_EXIT_NONE;
    if (voyageStop == walkStop)
        return HAUNT_WALK_EXIT_WRONG;
    if (voyageStop == (walkStop + 1) % FERRY_LOOP_LENGTH)
        return HAUNT_WALK_EXIT_DONE;
    return HAUNT_WALK_EXIT_NONE;
}

bool8 NotableHaunt_SeaWalkGoesOn(u8 walkStop, u8 voyageStop, u8 voyagePhase)
{
    if (walkStop >= FERRY_LOOP_LENGTH)
        return FALSE;
    return (voyagePhase == FERRY_PHASE_PORT && voyageStop == walkStop) || voyageStop == (walkStop + 1) % FERRY_LOOP_LENGTH;
}

// The walk's port's index in the loop of the ship the player is aboard, or FERRY_LOOP_LENGTH when not aboard.
static u8 WalkStop(const struct NotableHaunt *haunt)
{
    const struct WayfarerVoyage *voyage = Ferry_GetVoyage();
    u8 port = WalkPort(haunt);
    u8 stop;

    if (voyage->ship == FERRY_SHIP_NONE || port == FERRY_PORT_NONE)
        return FERRY_LOOP_LENGTH;
    stop = Ferry_GetPortStop(voyage->ship, port);
    return stop < FERRY_LOOP_LENGTH ? stop : FERRY_LOOP_LENGTH;
}

static u8 SeaExit(const struct NotableHaunt *haunt)
{
    const struct WayfarerVoyage *voyage = Ferry_GetVoyage();
    return NotableHaunt_SeaExitAt(WalkStop(haunt), voyage->stop, voyage->phase);
}

static bool8 StartExitScript(u8 exit)
{
    if (exit == HAUNT_WALK_EXIT_NONE)
        return FALSE;
    gSpecialVar_0x8004 = NotableHaunts_GetWalkCharacter();
    gSpecialVar_0x8005 = NotableHaunts_GetWalkHaunt();
    ScriptContext_SetupScript(exit == HAUNT_WALK_EXIT_DONE ? NotableHaunt_EventScript_WalkExit : NotableHaunt_EventScript_WrongExit);
    return TRUE;
}

// Where a warp goes: its own destination, or the dynamic warp's.
static u16 WarpDestination(const struct WarpEvent *warp)
{
    if (warp->mapGroup == MAP_GROUP(MAP_DYNAMIC) && warp->mapNum == MAP_NUM(MAP_DYNAMIC))
        return (u8)gSaveBlock1Ptr->dynamicWarp.mapNum | ((u8)gSaveBlock1Ptr->dynamicWarp.mapGroup << 8);
    return warp->mapNum | (warp->mapGroup << 8);
}

bool8 NotableHaunt_TryWalkWarp(s16 x, s16 y, const struct WarpEvent *warp)
{
    const struct NotableHaunt *haunt = WalkHaunt();
    u16 map = CurrentMap();
    u16 destination;

    if (haunt == NULL || warp == NULL)
        return FALSE;
    destination = WarpDestination(warp);
    // By sea, a warp off the ship (the Anne's gangway) is stepping off at the port she is in.
    if (haunt->bySea && Ferry_IsShipMap(map >> 8, map & 0xFF) && !Ferry_IsShipMap(destination >> 8, destination & 0xFF))
        return StartExitScript(SeaExit(haunt));
    return StartExitScript(NotableHaunt_WalkExitAt(haunt, map, x, y, HAUNT_EDGE_NONE));
}

bool8 NotableHaunt_TryWalkEdge(s16 x, s16 y, u8 direction)
{
    const struct NotableHaunt *haunt = WalkHaunt();
    s16 toX = x, toY = y;
    u8 edge;

    if (haunt == NULL)
        return FALSE;
    MoveCoords(direction, &toX, &toY);
    // Only a step that crosses into a connected map, onto a tile the player can enter, leaves by the edge.
    if (GetMapConnectionAtPos(toX, toY) == NULL
     || GetCollisionAtCoords(&gObjectEvents[gPlayerAvatar.objectEventId], toX, toY, direction) != COLLISION_NONE)
        return FALSE;
    switch (direction)
    {
    case DIR_NORTH:
        edge = HAUNT_EDGE_NORTH;
        break;
    case DIR_SOUTH:
        edge = HAUNT_EDGE_SOUTH;
        break;
    case DIR_WEST:
        edge = HAUNT_EDGE_WEST;
        break;
    case DIR_EAST:
        edge = HAUNT_EDGE_EAST;
        break;
    default:
        return FALSE;
    }
    if (!StartExitScript(NotableHaunt_WalkExitAt(haunt, CurrentMap(), 0, 0, edge)))
        return FALSE;
    // The press may not have turned the player yet; they face the edge they were stepping over.
    ObjectEventTurn(&gObjectEvents[gPlayerAvatar.objectEventId], direction);
    return TRUE;
}

void NotableHaunts_OnVoyageAdvanced(void)
{
    const struct NotableHaunt *haunt = WalkHaunt();
    const struct WayfarerVoyage *voyage = Ferry_GetVoyage();

    if (haunt == NULL || !haunt->bySea || voyage->ship == FERRY_SHIP_NONE)
        return;
    // Staying aboard as the ship casts off again from its next port ends the walk, unfinished.
    if (!NotableHaunt_SeaWalkGoesOn(WalkStop(haunt), voyage->stop, voyage->phase))
        NotableHaunts_EndWalk();
}

bool8 NotableHaunts_IsWalkingBySea(void)
{
    const struct NotableHaunt *haunt = WalkHaunt();
    return haunt != NULL && haunt->bySea;
}

// --- Lost something ---------------------------------------------------------------------------------------------

// The active spot of an open Lost something haunt that can be found now, or NULL.
static const struct NotableHauntLostSpot *SearchableSpot(u8 haunt)
{
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);
    u8 characterId = NotableHaunts_GetPlacedCharacter(haunt);

    if (data == NULL || data->quest != HAUNT_QUEST_LOST_SOMETHING || characterId == NOTABLE_TRAINER_NONE
     || NotableHaunts_IsClaimed(haunt) || NotableHaunts_GetSearch(haunt) != HAUNT_SEARCH_SEARCHING)
        return NULL;
    return NotableHaunt_ActiveLostSpot(data, characterId);
}

u8 NotableHaunt_SearchableSpotAt(u16 map, s16 x, s16 y)
{
    u8 haunts[NOTABLE_HAUNT_OPEN_SLOTS];
    u8 i, count = NotableHaunts_GetOpenHaunts(haunts);

    for (i = 0; i < count; i++)
    {
        const struct NotableHauntLostSpot *spot = SearchableSpot(haunts[i]);
        if (spot != NULL && spot->tile.map == map && spot->tile.x == x && spot->tile.y == y)
            return haunts[i];
    }
    return 0;
}

u8 NotableHaunt_GetSearchableSpots(u16 map, s16 *xs, s16 *ys, u8 max)
{
    u8 haunts[NOTABLE_HAUNT_OPEN_SLOTS];
    u8 i, found = 0, count = NotableHaunts_GetOpenHaunts(haunts);

    for (i = 0; i < count && found < max; i++)
    {
        const struct NotableHauntLostSpot *spot = SearchableSpot(haunts[i]);
        if (spot != NULL && spot->tile.map == map)
        {
            xs[found] = spot->tile.x;
            ys[found] = spot->tile.y;
            found++;
        }
    }
    return found;
}

// --- Specials -------------------------------------------------------------------------------------------------

static bool8 HasAbleMon(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG)
         && GetMonData(&gPlayerParty[i], MON_DATA_HP) != 0)
            return TRUE;
    }
    return FALSE;
}

u32 NotableHaunt_AcceptQuest(void)
{
    u8 characterId = gSpecialVar_0x8004, haunt = gSpecialVar_0x8005;
    const struct NotableHaunt *data = NotableHaunt_Get(haunt);

    if (data == NULL || NotableHaunts_GetPlacedCharacter(haunt) != characterId || NotableHaunts_IsClaimed(haunt))
        return HAUNT_ACCEPT_ANSWERED;
    switch (data->quest)
    {
    case HAUNT_QUEST_WALK_WITH_ME:
        if (!NotableHaunt_CanOfferWalk(haunt, characterId))
            return HAUNT_ACCEPT_ANSWERED;
        return HasAbleMon() ? HAUNT_ACCEPT_WALK : HAUNT_ACCEPT_NOT_READY;
    case HAUNT_QUEST_LOST_SOMETHING:
        // The active spot becomes searchable; YES again while searching changes nothing.
        if (NotableHaunts_GetSearch(haunt) == HAUNT_SEARCH_NONE)
            NotableHaunts_SetSearch(haunt, HAUNT_SEARCH_SEARCHING);
        return HAUNT_ACCEPT_ANSWERED;
    }
    return HAUNT_ACCEPT_ANSWERED;
}

void NotableHaunt_BeginWalk(void)
{
    NotableHaunts_StartWalk(gSpecialVar_0x8005, gSpecialVar_0x8004);
}

u32 NotableHaunt_PrepareWalkerTalk(void)
{
    const struct NotableHaunt *haunt = WalkHaunt();

    if (haunt == NULL)
        return HAUNT_WALKER_NONE;
    gSpecialVar_0x8004 = NotableHaunts_GetWalkCharacter();
    gSpecialVar_0x8005 = NotableHaunts_GetWalkHaunt();
    // Aboard at sea the trainer has a cabin: the bed's question, as a host with no bed asks it.
    if (haunt->bySea && Ferry_IsAboard() && Ferry_IsAtSea())
        return HAUNT_WALKER_SLEEP;
    return HAUNT_WALKER_GIVE_UP;
}

void NotableHaunt_EndWalk(void)
{
    NotableHaunts_EndWalk();
}

u32 NotableHaunt_GetWalkAshore(void)
{
    const struct NotableHaunt *haunt = WalkHaunt();

    if (haunt == NULL || !haunt->bySea)
        return HAUNT_ASHORE_NONE;
    gSpecialVar_0x8004 = NotableHaunts_GetWalkCharacter();
    gSpecialVar_0x8005 = NotableHaunts_GetWalkHaunt();
    switch (SeaExit(haunt))
    {
    case HAUNT_WALK_EXIT_DONE:
        return HAUNT_ASHORE_DONE;
    case HAUNT_WALK_EXIT_WRONG:
        return HAUNT_ASHORE_GIVE_UP;
    }
    return HAUNT_ASHORE_NONE;
}

u32 NotableHaunt_GetStepBack(void)
{
    u8 facing = GetPlayerFacingDirection();
    u8 back = GetOppositeDirection(facing);
    s16 x, y;

    // The follower stands on the tile behind the player after a step (even while it is still hidden after a warp): it
    // takes the player's tile as the player steps back, so the two swap and never share one.
    gSpecialVar_0x8006 = DIR_NONE;
    if (PlayerHasFollowerNPC())
    {
        const struct ObjectEvent *follower = &gObjectEvents[GetFollowerNPCObjectId()];

        PlayerGetDestCoords(&x, &y);
        MoveCoords(back, &x, &y);
        if (follower->currentCoords.x == x && follower->currentCoords.y == y)
            gSpecialVar_0x8006 = facing;
    }
    return back;
}

void NotableHaunt_FindKeepsake(void)
{
    s16 x, y;
    u8 haunt;

    PlayerGetDestCoords(&x, &y);
    MoveCoords(GetPlayerFacingDirection(), &x, &y);
    haunt = NotableHaunt_SearchableSpotAt(CurrentMap(), x - MAP_OFFSET, y - MAP_OFFSET);
    if (haunt != 0)
        NotableHaunts_SetSearch(haunt, HAUNT_SEARCH_FOUND);
}

#endif // IS_WAYFARER
