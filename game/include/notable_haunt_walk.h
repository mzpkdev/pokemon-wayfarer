#ifndef GUARD_NOTABLE_HAUNT_WALK_H
#define GUARD_NOTABLE_HAUNT_WALK_H

// The haunt quests that run on past the talk (notable haunts spec, "Walk with me", "By sea", "Lost something",
// and Engine notes "Follower NPCs"): a walk, which the placed trainer takes beside the player as the engine's NPC
// follower until the player steps through the haunt's exit (or, by sea, off the ship at its next port), and Lost
// something's search, a lost spot the player finds by facing it and pressing A.
//
// The walk in progress is the saved quest in progress (kind HAUNT_IN_PROGRESS_WALK, its haunt). It ends with the
// walk's completion, a give-up (a wrong exit, or talking to the follower), a whiteout, a reload (load validation
// step 1), or, by sea, the ship casting off again from its next port. While it lasts, the trainer stays Pinned at
// their haunt and NotableInteractions_PartnerSlot names no partner; only the battle partner reads the follower.

#include "global.h"
#include "constants/follower_npc.h"
#include "constants/notable_haunt_talk.h"

#if IS_WAYFARER

struct NotableHaunt;
struct WarpEvent;

// The haunt walk's follower: the Bike and the water moves, and a whiteout clears it. Without
// FOLLOWER_NPC_FLAG_CAN_LEAVE_ROUTE, Fly, Teleport and an Escape Rope stay blocked.
#define HAUNT_WALK_FOLLOWER_FLAGS (FNPC_BIKE | FNPC_ALL_WATER | FNPC_WHITE_OUT)

// --- The walk in progress -------------------------------------------------------------------------------------

// The haunt whose walk is in progress, or 0.
u8 NotableHaunts_GetWalkHaunt(void);
// The trainer walking with the player on a haunt walk, or 0.
u8 NotableHaunts_GetWalkCharacter(void);
// Whether this trainer at this haunt can be offered its walk now: no follower already, neither a Nuzlocke nor a
// One-Type run, a trainer with walking frames (a world trainer), and by sea a ship in service at the port's berth
// and the S.S. Ticket in the Bag. FALSE for a haunt that isn't a walk.
bool8 NotableHaunt_CanOfferWalk(u8 haunt, u8 characterId);
// Whether a walk by sea can board at this port now: the ship at its berth is in service (Olivine's Aqua isn't while
// the Johto start's maiden voyage is pending: its sailor runs the story voyage, not the ferry) and the S.S. Ticket
// is in the Bag.
bool8 NotableHaunt_CanBoardBySea(u8 port);
// Starts the walk of a placed trainer: the quest in progress, and the follower. FALSE when it can't be offered.
bool8 NotableHaunts_StartWalk(u8 haunt, u8 characterId);
// Ends the walk silently: the follower leaves (its trainer is back at their haunt) and the quest in progress
// clears. Nothing is paid and the claim bit stays as it is.
void NotableHaunts_EndWalk(void);
// A whiteout: the follower flag has cleared the follower; the walk ends unfinished.
void NotableHaunts_OnWhiteOut(void);
// Load validation step 1 for a walk: its follower is removed (a Notable interactions walk's follower stays).
void NotableHaunts_ClearWalkFollower(void);

// --- Exits ------------------------------------------------------------------------------------------------------

// What a warp or a map edge is to the walk in progress (HAUNT_WALK_EXIT_*): the exit, a wrong exit, or nothing.
// Pure: reads the haunt only. x and y are map coordinates (no MAP_OFFSET); edge is HAUNT_EDGE_NONE for a warp.
u8 NotableHaunt_WalkExitAt(const struct NotableHaunt *haunt, u16 map, s16 x, s16 y, u8 edge);
// By sea, stepping off a ship: the walk's port is the stop the walk started from (its index in the ship's loop).
// In port there, it is a wrong exit; in port at the next stop, the exit; anything else, nothing. Pure.
u8 NotableHaunt_SeaExitAt(u8 walkStop, u8 voyageStop, u8 voyagePhase);
// Whether a voyage at this stop and phase still carries the walk: in port where it started, or at sea to, or in
// port at, the next stop. Pure.
bool8 NotableHaunt_SeaWalkGoesOn(u8 walkStop, u8 voyageStop, u8 voyagePhase);

// field_control_avatar.c: the player is about to take the warp at (x, y) (map coordinates), or to step off the map
// from (x, y) (with MAP_OFFSET, as the field keeps them) facing direction. Starts the exit's or the wrong exit's
// script and returns TRUE when it is one.
bool8 NotableHaunt_TryWalkWarp(s16 x, s16 y, const struct WarpEvent *warp);
bool8 NotableHaunt_TryWalkEdge(s16 x, s16 y, u8 direction);
// The ferry's field poll after the voyage advanced: by sea, the walk ends silently once the ship casts off from its
// next port.
void NotableHaunts_OnVoyageAdvanced(void);
// While a walk by sea is in progress, the sailors leave out the Seagallop and the Lilycove charters.
bool8 NotableHaunts_IsWalkingBySea(void);

// --- Lost something ---------------------------------------------------------------------------------------------

// The open Lost something haunt whose active spot is at (x, y) on this map and can be found now (searching, the
// claim bit clear), or 0.
u8 NotableHaunt_SearchableSpotAt(u16 map, s16 x, s16 y);
// The searchable spots on this map for the Dowsing Machine: up to `max` of them into xs and ys; returns how many.
u8 NotableHaunt_GetSearchableSpots(u16 map, s16 *xs, s16 *ys, u8 max);

// --- Specials -------------------------------------------------------------------------------------------------

// YES to the proposal of the haunt in VAR_0x8005 for the trainer in VAR_0x8004: HAUNT_ACCEPT_*. A walk starts, a
// search opens; any other quest only answers.
u32 NotableHaunt_AcceptQuest(void);
// Talking to the walk's follower: VAR_0x8004 and VAR_0x8005 for the trainer and the haunt; HAUNT_WALKER_*.
u32 NotableHaunt_PrepareWalkerTalk(void);
// Starts the walk of the trainer in VAR_0x8004 at the haunt in VAR_0x8005, after their YES.
void NotableHaunt_BeginWalk(void);
// Ends the walk in progress (a script's give-up or completion).
void NotableHaunt_EndWalk(void);
// The exit sailor aboard: HAUNT_ASHORE_* for the walk in progress, with VAR_0x8004 and VAR_0x8005 set.
u32 NotableHaunt_GetWalkAshore(void);
// The direction (DIR_*) one tile back from a wrong exit: away from the way the player faces. VAR_0x8006 is the way
// the follower steps to take the player's tile (the facing), or DIR_NONE when it doesn't stand behind the player.
u32 NotableHaunt_GetStepBack(void);
// The lost spot in front of the player is found: the search state becomes found.
void NotableHaunt_FindKeepsake(void);

// A walk whose follower the engine dropped (full object slots on a warp or reload) ends unfinished; the map's object
// spawn calls it after placing the follower.
void NotableHaunts_DropLostWalk(void);

// For field_control_avatar.c.
extern const u8 NotableHaunt_EventScript_WalkerTalk[];
extern const u8 NotableHaunt_EventScript_FoundKeepsake[];

#endif // IS_WAYFARER
#endif // GUARD_NOTABLE_HAUNT_WALK_H
