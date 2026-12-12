#ifndef GUARD_NOTABLE_TRADE_H
#define GUARD_NOTABLE_TRADE_H

#include "constants/notable_trade.h"

// The haunts spec's Trade engine: a notable trainer's filler for one of the player's POKéMON, the record of the
// trainer's traded slot, and the trade-back. The haunt talk runs it (NotableHaunt_EventScript_Trade), and so does the
// debug Scripts menu ("Trade with Brock").
//
// A script runs, with the character in VAR_0x8006 (VAR_0x8004 is the picked party slot and VAR_0x8005 the trade
// scene's, so the character can't go there as in Swap and Handicap):
//   specialvar VAR_RESULT, NotableTrade_GetOffer      @ NOTABLE_TRADE_OFFER_*; STR_VAR_2 is {FILLER} or {TRADED}
//   specialvar VAR_RESULT, NotableTrade_SetUp         @ after YES: NOTABLE_TRADE_REFUSAL_*
//   chooseboxmon SELECT_PC_MON_NOTABLE_TRADE          @ the party only; VAR_0x8004 = the slot or PARTY_NOTHING_CHOSEN
//   waitstate
//   specialvar VAR_RESULT, NotableTrade_CheckValue    @ NOTABLE_TRADE_PICK_*: unfair (never on a trade-back) or fused
//   specialvar VAR_RESULT, NotableTrade_TakeHeldItem  @ NOTABLE_TRADE_ITEM_*: no room in the Bag or the PC mailbox,
//                                                     @ and nothing changed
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
// The same for any roster slot (0-based): Wanted offers a filler other than Trade's. Slot 0, the signature POKéMON, is
// always an ace and never offered, so 0 stands for no slot and gives SPECIES_NONE.
u16 NotableTrade_SlotSpecies(u8 characterId, u8 slot);
// The received filler's personality: a fixed function of the trainer and slot, never shiny against their OT ID.
u32 NotableTrade_FillerPersonality(u8 characterId, u8 slot);
// The received filler's IVs (MON_DATA_IVS) from the same seed: each 10 to 31, never all 31. The Max party IVs
// challenge applies over them.
u32 NotableTrade_FillerIVs(u8 characterId, u8 slot);
// Builds the received filler at the level into mon: Trade's offered slot, or any filler slot.
void NotableTrade_BuildFiller(u8 characterId, u8 level, struct Pokemon *mon);
void NotableTrade_BuildFillerAt(u8 characterId, u8 slot, u8 level, struct Pokemon *mon);

// Whether the trainer trades at all: a known trainer who battles alone, outside a Nuzlocke (either mode) or One-Type
// run. Trade and Wanted both gate on it.
bool32 NotableTrade_IsAllowed(u8 characterId);
// The types of the trainer's aces (1 << TYPE_*), read from the ace slots' authored species. 0 for no trainer.
u32 NotableTrade_AceTypes(u8 characterId);

// What the trainer proposes, NOTABLE_TRADE_OFFER_*, as NotableTrade_GetOffer, for the haunt talk; the offered filler's
// species or the traded POKéMON's nickname goes to name, unless it is NULL.
u16 NotableTrade_OfferFor(u8 characterId, u8 *name);

// Whether a party POKéMON can be picked to trade with the trainer: a trade-back takes only the received filler, a
// trade one of the trainer's ace types; never an Egg, the last able member, or anything outside the party. Its type
// is read as it will be once its held item is taken (an Arceus plate's form reverts).
bool32 NotableTrade_CanPick(struct BoxPokemon *boxmon, u8 characterId);
// As NotableTrade_CanPick, for a Wanted quest: the wanted species in any of its forms, except that a regional form is
// its own line (a Galarian Corsola is wanted, a Corsola isn't one).
bool32 NotableTrade_CanPickWanted(struct BoxPokemon *boxmon, u16 wantedSpecies);
// The filler slot (0-based) a POKéMON was received from in a trade with the trainer, by its personality and OT; 0 for
// none.
u8 NotableTrade_ReceivedFillerSlot(struct Pokemon *mon, u8 characterId);

// Whether the species is a fused form (Kyurem-Black or White, Necrozma's Dusk Mane or Dawn Wings, a Calyrex rider):
// one is never traded, since its partner waits in storage.
bool32 NotableTrade_IsFusedSpecies(u16 species);

// Traded-slot records.
struct NotableTradedSlot *NotableTrade_FindRecord(u8 characterId);
u32 NotableTrade_CountRecords(void);
void NotableTrade_ResetRecords(void);
// The traded slot on the trainer's team (the haunts spec, "The trainer's team after a trade"), read from the saved
// record. Whether the trainer's roster slot (0-based) holds the player's POKéMON.
bool32 NotableTrade_IsTradedSlot(u8 characterId, u32 slot);
// The traded POKéMON's species at a member level: from the species it was traded as, forward only
// (EvolveSpeciesForwardToLevel), never below it. SPECIES_NONE when the slot holds no traded POKéMON.
u16 NotableTrade_TradedSpecies(u8 characterId, u32 slot, u8 memberLevel);
// Rebuilds a built team member as the trainer's traded POKéMON: the record's personality, OT, nickname, IVs,
// ability, nature, shininess, ball and language, keeping the member's species, level, moves, held item, EVs,
// friendship and gimmicks. Nothing changes when the trainer holds no record.
void NotableTrade_ApplyTradedIdentity(u8 characterId, struct Pokemon *mon);
// The traded POKéMON's object event bits on top of its species + OBJ_EVENT_MON: OBJ_EVENT_MON_SHINY when the record
// is shiny, OBJ_EVENT_MON_FEMALE when it is female and the species has a female overworld palette. 0 when the slot
// (never an ace) holds no traded POKéMON.
u16 NotableTrade_TradedObjectFlags(u8 characterId, u32 slot, u16 species);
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
// Prepare and Finish for another offered slot (Wanted's). A trade-back reads the record either way. FALSE, with
// nothing changed, when there is no trade to run: no picked POKéMON, or no record and no filler at the slot (Prepare);
// no record and no slot or no free record (Finish).
bool32 NotableTrade_PrepareAt(u8 slot);
bool32 NotableTrade_FinishAt(u8 slot);

#endif // GUARD_NOTABLE_TRADE_H
