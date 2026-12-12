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
// The recipient a Courier sender at this haunt would name now, from the saved placement; 0: no one.
u8 NotableHaunt_CourierRecipient(u8 haunt, u8 sender);
// A trainer's Gym town (their hometown's map name) into dest; FALSE, with dest empty, for a trainer with none.
bool8 NotableHaunt_BufferHometown(u8 *dest, u8 characterId);
// The name of the haunt a trainer is placed at into dest; FALSE, with dest empty, when they are at none.
bool8 NotableHaunt_BufferHauntName(u8 *dest, u8 characterId);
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
// The talk's second step for this trainer at this haunt now (HAUNT_TALK_*). At a Wanted haunt with the quest open it
// derives the wanted species into VAR_0x8009 (SPECIES_NONE on a trade-back), where the talk reads it after.
u8 NotableHaunt_TalkStep(u8 haunt, u8 characterId);
// The proposal line with its string variables filled for this trainer, unexpanded; NULL when the haunt has none. At a
// Wanted haunt it names the wanted species the talk step left in VAR_0x8009, so the talk step comes first.
const u8 *NotableHaunt_PrepareProposal(u8 haunt, u8 characterId);

// --- Text, in gStringVar4 --------------------------------------------------------------------------------------

// A voice bit (HAUNT_VOICE_*) with {BUDDY} and {ACE} filled. Empty for an unknown trainer or bit.
void NotableHaunt_BufferVoiceText(u8 characterId, u8 bit);
// The proposal line with its slots filled. Empty when there is none.
void NotableHaunt_BufferProposalText(u8 haunt, u8 characterId);
// The trainer's name, as the namebox shows it.
const u8 *NotableHaunt_TrainerName(u8 characterId);

// --- Quests and rewards (notable_haunt_quests.c; spec "Quests", "Rewards and claims") ---------------------------

// What the trainer's next reward is now (HAUNT_REWARD_*): the pool entry after their reward counter if it exists
// and its gate is at most worldProgress, else the fallback. *item is the entry's item (ITEM_NONE for a lesson or
// the fallback). Entries come strictly in order: a gated entry is never skipped.
u8 NotableHaunt_NextReward(u8 characterId, u32 worldProgress, u16 *item);
// The fallback's prize money for the trainer now (NotableHaunts_GetPrizeMoney at haunt world progress).
u32 NotableHaunt_FallbackMoney(u8 characterId);
// The quest at this haunt is completed and its reward given: moves the placed trainer's reward counter when the
// reward was a pool entry (never past the pool), sets the claim bit, adds the completed quest's friendship (+10),
// and resets the haunt's quest state (Catch me one's asked bit, Lost something's search). Every haunt quest's
// completion runs it, through NotableHaunt_EventScript_Reward.
void NotableHaunts_OnQuestCompleted(u8 haunt, bool8 poolEntry);
// The trainer's share of a completed quest: their reward counter (a pool entry, never past the pool) and +10.
// OnQuestCompleted runs it for the placed trainer; a Courier delivery runs it for the recipient, with no haunt.
void NotableHaunts_PayTrainer(u8 characterId, bool8 poolEntry);
// The haunt's done line (its own, else its quest type's shared one), or NULL when it has none.
const u8 *NotableHaunt_DoneLine(u8 haunt);
// The follow-up that takes the talk's second step for the trainer at the haunt, HAUNT_FOLLOW_UP_*: Courier's delivery
// while they are the active parcel's recipient and their reward can be given now; else Egg sitting's while their egg
// is outstanding, once per meeting or as soon as it has hatched and its reward can be given now; else Courier's trail
// while they sent the active parcel and its trail is unsaid.
u8 NotableHaunt_FollowUp(u8 haunt, u8 characterId);
// {ACE} for a trainer into STR_VAR_3: their signature POKéMON at its current species; empty for none.
void NotableHaunt_BufferAce(u8 characterId);
// The haunt's loss line (its own, else the Quiz's shared one), or NULL: NOT_READY.
const u8 *NotableHaunt_LossLine(u8 haunt);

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
// Clears the namebox before a system line.
void NotableHaunt_ClearSpeaker(void);
// The quest type (HAUNT_QUEST_*) of the haunt in VAR_0x8005.
u32 NotableHaunt_GetQuest(void);
// The quest's argument for its pick screen: Catch me one's species in VAR_0x8009, Bring me's kind in VAR_0x8005.
void NotableHaunt_PrepareQuestArg(void);
// Catch me one's YES: the asked bit of the haunt in VAR_0x8005.
void NotableHaunt_SetAsked(void);
// The haunt's done line (VAR_0x8005) into gStringVar4; FALSE when it has none.
u32 NotableHaunt_BufferDoneLine(void);
// The haunt's loss line into gStringVar4; FALSE when it has none (NOT_READY plays instead).
u32 NotableHaunt_BufferLossLine(void);
// The reward for the trainer in VAR_HAUNT_CHARACTER: returns HAUNT_REWARD_*. An item goes in VAR_0x8008, a lesson's
// trainer in VAR_0x8006 (the storage screen's lesson mode reads it), the fallback's amount in STR_VAR_1.
u32 NotableHaunt_PrepareReward(void);
// The fallback: adds the prize money for the trainer in VAR_HAUNT_CHARACTER, its amount in STR_VAR_1.
void NotableHaunt_GiveFallbackMoney(void);
// Whether the party has an able, non-Egg POKéMON to pick (One on one, Swap battle); FALSE: NOT_READY.
u32 NotableHaunt_HasAblePick(void);
// Swap battle's reveal, after the pick, into gStringVar4: {ACE} for the trainer in VAR_HAUNT_CHARACTER.
void NotableHaunt_BufferSwapReveal(void);
// Swap battle's set-up vars from the talk and the pick: VAR_0x8004 = character, VAR_0x8005 = the pick's party slot,
// VAR_0x8006 = haunt, as NotableSwap_SetUp reads them.
void NotableHaunt_PrepareSwap(void);
// Egg sitting (spec "Egg sitting"). The follow-up this talk plays for the trainer in VAR_0x8004 at the haunt in
// VAR_0x8005 (HAUNT_FOLLOW_UP_*).
u32 NotableHaunt_GetFollowUp(void);
// The egg was given at the haunt in VAR_HAUNT_NUMBER: its claim and follow-up bits, with no reward.
void NotableHaunt_EggGiven(void);
// An Egg sitting follow-up plays at the haunt in VAR_0x8005: its follow-up bit, so it plays once this meeting.
void NotableHaunt_SetFollowUpPlayed(void);
// Egg sitting's line HAUNT_EGG_LINE_* in VAR_0x8006 into gStringVar4. The hatched follow-up's reward claims no haunt
// (VAR_HAUNT_NUMBER 0), as a Courier delivery's doesn't.
void NotableHaunt_BufferEggLine(void);
// Trade's line HAUNT_TRADE_LINE_* in VAR_0x8006 into gStringVar4.
void NotableHaunt_BufferTradeLine(void);
// Handicap's gate line into gStringVar4.
void NotableHaunt_BufferHandicapGate(void);
// Handicap's outcome line, won or lost by the trainer in VAR_HAUNT_CHARACTER's beaten bit, into gStringVar4;
// TRUE after a win.
u32 NotableHaunt_BufferHandicapOutcome(void);
// After the Handicap battle: VAR_HAUNT_NUMBER's reward is owed until it is given. FALSE when nothing is owed: the
// battle never ran, so the trainer's attempt wasn't spent.
u32 NotableHaunt_SetOwed(void);
// Handicap's callback for the trainer in VAR_0x8004 into gStringVar4, and the claim of the haunt in VAR_0x8005.
void NotableHaunt_HandicapCallback(void);
// The reward was given: NotableHaunts_OnQuestCompleted for VAR_HAUNT_NUMBER, the counter moving unless it was the
// fallback. With VAR_HAUNT_NUMBER 0 (no haunt) it pays VAR_HAUNT_CHARACTER alone: NotableHaunts_PayTrainer.
void NotableHaunt_ClaimReward(void);

// The completed quest's reward, called with VAR_0x8004 = character and VAR_0x8005 = haunt (0: none, for a Courier
// delivery, which claims no haunt) after the done line and PRAISE: GIFT and the item, a lesson, or the fallback's
// money. VAR_RESULT TRUE once given (for a haunt, the claim is set and NotableHaunts_OnQuestCompleted has run; with
// none, NotableHaunts_PayTrainer); FALSE when it waits (a full Bag, a cancelled lesson, nobody able to learn), with
// nothing changed. VAR_0x8004 and VAR_0x8005 hold the talk again on return.
extern const u8 NotableHaunt_EventScript_Reward[];

// For field_control_avatar.c.
extern const u8 NotableHaunt_EventScript_Talk[];
extern const u8 NotableHaunt_EventScript_Buddy[];

#endif // IS_WAYFARER
#endif // GUARD_NOTABLE_HAUNT_TALK_H
