#ifndef GUARD_NOTABLE_HAUNT_TALK_H
#define GUARD_NOTABLE_HAUNT_TALK_H

// A placed trainer at a haunt: their object and their buddy's on the map, and the talk flow (notable haunts spec,
// "Talk flow", "Dialogue", "Presentation", Engine notes "On the map").
//
// The objects. The haunt on the current map, if it is open and holds a trainer, shows that trainer at the standing
// tile and their buddy POKéMON, at its current species, at the buddy tile. Both are runtime objects (no map
// template), at LOCALID_NOTABLE_HAUNT_TRAINER and LOCALID_NOTABLE_HAUNT_BUDDY. They spawn with the map's own objects
// (on load and as the camera brings the tile into view) and only together: with no room for both, neither spawns.
//
// The talk. Greeting by friendship stage, then the quest proposal (ASK, the proposal line, YES / NO, then the
// trainer's YES or NO) while the haunt's claim bit is clear, or QUIRK once it is set, then BYE. The speaker's name
// shows in the namebox. Quests don't start yet: YES only answers.
//
// String variables. A voice bit prints {BUDDY} as STR_VAR_1, {ITEM} as STR_VAR_2 and {ACE} as STR_VAR_3. A haunt
// line never names the buddy or an item, so the proposal uses STR_VAR_1 for Courier's {OTHER}, STR_VAR_2 for the
// haunt's own slot ({LOCAL}, {KIND}, {HINT}, {FILLER}, or Courier's {PLACE}) and STR_VAR_3 for {ACE}. Each line is
// buffered just before it prints.

#include "global.h"
#include "constants/notable_haunt_talk.h"

#if IS_WAYFARER

struct NotableHaunt;
struct NotableHauntLostSpot;
struct NotableHauntPlacement;
struct NotableTrainer;
struct ObjectEvent;

// --- Pure helpers --------------------------------------------------------------------------------------------

// Trade's offered filler: the highest-numbered roster slot (0-5) that isn't an ace.
u8 NotableHaunt_FillerSlot(const struct NotableTrainer *trainer);
// Lost something's active spot for this trainer: spot (characterId - 1) mod k, k the haunt's spot count.
const struct NotableHauntLostSpot *NotableHaunt_ActiveLostSpot(const struct NotableHaunt *haunt, u8 characterId);
// Courier's recipient for a sender at a haunt (spec "The recipient"): the region list (placed trainers of the
// sender's home region, plus, when the sender is away and holds the S.S. Ticket, that region's Gym Leaders at home
// in their Gym, given as homeGyms, bit characterId - 1), else every other placed trainer; ordered from the one after
// the sender in catalog order, wrapping; entry worldProgress mod m. 0: no one. A Sevii haunt counts as Kanto for
// "away", as it does for the candidates.
u8 NotableHaunt_PickRecipient(u8 sender, const struct NotableHaunt *haunt, const struct NotableHauntPlacement *placement,
                              u32 worldProgress, bool8 hasTicket, u64 homeGyms);
// Sprite palettes kept free besides the pair's own, as the walkers' companion keeps one.
#define HAUNT_SPARE_PALETTES 1

// The slot budget: the trainer (and the buddy, with a buddy tile) fit only together, leaving the walkers' reserve
// of object slots free (WALKER_SPAWN_FREE_SLOTS); the palettes the pair would load (palettesNeeded) must be free,
// with HAUNT_SPARE_PALETTES to spare.
bool8 NotableHaunt_PairFits(u8 freeSlots, u8 freePalettes, u8 palettesNeeded, bool8 withBuddy);
// The trainer's object graphics at a haunt: a world trainer's own sprite, else their league object.
u16 NotableHaunt_TrainerGraphics(u8 characterId);
// The buddy's object graphics: the buddy slot at its current species.
u16 NotableHaunt_BuddyGraphics(u8 characterId);
// The sprite palettes spawning this trainer (and buddy) would load: one for each palette tag not loaded yet.
u8 NotableHaunt_PalettesNeeded(u8 characterId, bool8 withBuddy);
// The talk's second step for this trainer at this haunt now (HAUNT_TALK_*).
u8 NotableHaunt_TalkStep(u8 haunt, u8 characterId);
// The proposal line with its string variables filled for this trainer, unexpanded; NULL when the haunt has none.
const u8 *NotableHaunt_PrepareProposal(u8 haunt, u8 characterId);

// --- Text, in gStringVar4 --------------------------------------------------------------------------------------

// A voice bit (HAUNT_VOICE_*) with {BUDDY} and {ACE} filled. Empty for an unknown trainer or bit.
void NotableHaunt_BufferVoiceText(u8 characterId, u8 bit);
// The proposal line with its slots filled. Empty when there is none.
void NotableHaunt_BufferProposalText(u8 haunt, u8 characterId);
// The trainer's name, as the namebox shows it.
const u8 *NotableHaunt_TrainerName(u8 characterId);

// --- Objects ---------------------------------------------------------------------------------------------------

// Spawns the current map's haunt trainer and buddy where both fit and the standing tile is in view. Called after
// the map's own objects spawn (TrySpawnObjectEvents). A pair is keyed by the map it spawned on: across a seam the
// old map's pair stays that map's haunt until it leaves view, and the new map's pair spawns once the ids are free.
// The trainer walking with the player is never shown at a haunt.
void NotableHaunt_TrySpawnObjects(void);
// Removes a pair that no longer matches its map's placement, or half of a pair, then tries to spawn again. Called
// from the walkers' update while the field controls are free.
void NotableHaunt_UpdateObjects(void);
bool8 NotableHaunt_IsTrainerObject(const struct ObjectEvent *objectEvent);
bool8 NotableHaunt_IsBuddyObject(const struct ObjectEvent *objectEvent);

// --- Specials --------------------------------------------------------------------------------------------------

// The talked-to haunt trainer: VAR_0x8004 = character, VAR_0x8005 = haunt; returns HAUNT_TALK_*.
u32 NotableHaunt_PrepareTalk(void);
// The talked-to buddy: VAR_0x8005 = its species, for its cry; FALSE when it isn't a haunt buddy.
u32 NotableHaunt_PrepareBuddy(void);
// Sets the namebox to the trainer in VAR_0x8004.
void NotableHaunt_SetSpeaker(void);
// The voice bit in VAR_0x8006 for the trainer in VAR_0x8004.
void NotableHaunt_BufferVoice(void);
// The proposal of the haunt in VAR_0x8005 for the trainer in VAR_0x8004.
void NotableHaunt_BufferProposal(void);

// For field_control_avatar.c.
extern const u8 NotableHaunt_EventScript_Talk[];
extern const u8 NotableHaunt_EventScript_Buddy[];

#endif // IS_WAYFARER
#endif // GUARD_NOTABLE_HAUNT_TALK_H
