#ifndef GUARD_NOTABLE_TRADE_H
#define GUARD_NOTABLE_TRADE_H

#include "constants/notable_trade.h"

// The haunts spec's Trade engine: a notable trainer's filler for one of the player's POKéMON, the record of the
// trainer's traded slot, and the trade-back. No haunt runs it yet; the debug Scripts menu does ("Trade with Brock").
//
// A script runs, with the character in VAR_0x8006 (VAR_0x8004 is the picked party slot and VAR_0x8005 the trade
// scene's, so the character can't go there as in Swap and Handicap):
//   specialvar VAR_RESULT, NotableTrade_GetOffer      @ NOTABLE_TRADE_OFFER_*; STR_VAR_1 is {FILLER} or {TRADED}
//   specialvar VAR_RESULT, NotableTrade_SetUp         @ after YES: NOTABLE_TRADE_REFUSAL_*
//   chooseboxmon SELECT_PC_MON_NOTABLE_TRADE          @ the party only; VAR_0x8004 = the slot or PARTY_NOTHING_CHOSEN
//   waitstate
//   specialvar VAR_RESULT, NotableTrade_CheckValue    @ FALSE: "That's not a fair trade." (a trade-back is never weighed)
//   specialvar VAR_RESULT, NotableTrade_TakeHeldItem  @ FALSE: no room in the Bag, and nothing changed
//   special NotableTrade_Prepare                      @ builds gEnemyParty[0]
//   special DoInGameTradeScene
//   waitstate
//   special NotableTrade_Finish                       @ writes or frees the traded-slot record
// The pick, the scene and the record run with no save point between them.

// VAR_0x8005 during a notable trade scene: this plus the character, so the scene names the trainer, not an entry of
// the in-game trade table (trade.c).
#define NOTABLE_TRADE_SCENE 0x100

struct BoxPokemon;
struct Pokemon;
struct NotableTradedSlot;

// The highest base stat total among the final forms the species can reach, every branch included; battle-only forms
// (Mega, Primal, Ultra Burst, Gigantamax, Tera, Totem) never count.
u16 GetSpeciesLineValue(u16 species);

// The offered filler's roster slot (0-based): the highest-numbered slot that isn't an ace. 0 for no trainer.
u8 NotableTrade_OfferSlot(u8 characterId);
// The offered filler's species: the slot's authored species stepped down to its member level at the haunts' world
// progress. SPECIES_NONE for no trainer.
u16 NotableTrade_OfferSpecies(u8 characterId);
// The received filler's personality: a fixed function of the trainer and slot, never shiny against their OT ID.
u32 NotableTrade_FillerPersonality(u8 characterId, u8 slot);
// The received filler's IVs (MON_DATA_IVS) from the same seed: each 10 to 31, never all 31. The Max party IVs
// challenge applies over them.
u32 NotableTrade_FillerIVs(u8 characterId, u8 slot);
// Builds the received filler at the level into mon.
void NotableTrade_BuildFiller(u8 characterId, u8 level, struct Pokemon *mon);

// Whether a party POKéMON can be picked to trade with the trainer: a trade-back takes only the received filler, a
// trade one of the trainer's ace types; never an Egg, the last able member, or anything outside the party.
bool32 NotableTrade_CanPick(struct BoxPokemon *boxmon, u8 characterId);
// As NotableTrade_CanPick, for a Wanted quest: the wanted species, any form.
bool32 NotableTrade_CanPickWanted(struct BoxPokemon *boxmon, u16 wantedSpecies);

// Traded-slot records.
struct NotableTradedSlot *NotableTrade_FindRecord(u8 characterId);
u32 NotableTrade_CountRecords(void);
void NotableTrade_ResetRecords(void);
// Load validation step 2 for the records, then step 3: FALSE is an invalid save.
void NotableTrade_PruneRecords(void);
bool8 NotableTrade_AreRecordsValid(void);

// The trade scene's partner name for VAR_0x8005 = NOTABLE_TRADE_SCENE + character, cut to the length.
void NotableTrade_BufferScenePartner(u8 *dst, u32 maxLength);

// Specials.
u16 NotableTrade_GetOffer(void);
u16 NotableTrade_SetUp(void);
u16 NotableTrade_CheckValue(void);
u16 NotableTrade_TakeHeldItem(void);
void NotableTrade_Prepare(void);
void NotableTrade_Finish(void);

#endif // GUARD_NOTABLE_TRADE_H
