#ifndef GUARD_NOTABLE_WANTED_H
#define GUARD_NOTABLE_WANTED_H

#include "constants/notable_trade.h"

// The haunts spec's Wanted: a Trade with a fixed ask. The trainer wants the haunt's strongest local wild species that
// shares a type with their aces, and offers their best filler worth no more. The held item rule, the scene, the
// received filler, the traded-slot record and the trade-back are Trade's (notable_trade.h). The haunt talk runs it
// (NotableHaunt_EventScript_Wanted); its talk step derives the wanted species with NotableWanted_OfferFor in GetOffer's
// place, so the talk's script starts at SetUp.
//
// A script runs, with the character in VAR_0x8006 and the haunt in VAR_HAUNT_NUMBER (the talk's KeepTalk sets it;
// nothing here changes it):
//   specialvar VAR_RESULT, NotableWanted_GetOffer     @ NOTABLE_TRADE_OFFER_*: TRADE is Wanted's proposal, STR_VAR_1
//                                                     @ {WANTED} and STR_VAR_2 {FILLER}; NO_FAIR has STR_VAR_1 only;
//                                                     @ TRADE_BACK has STR_VAR_2 {TRADED}, as Trade's. Derives the
//                                                     @ wanted species once into VAR_0x8009 for the specials below
//   specialvar VAR_RESULT, NotableWanted_SetUp        @ after YES: NOTABLE_TRADE_REFUSAL_*; buffers STR_VAR_1 and 2
//                                                     @ again for the offer line. Checks VAR_0x8009 against the
//                                                     @ haunt's wanted species and refuses (NO_OFFER) if it differs
//   chooseboxmon SELECT_PC_MON_NOTABLE_WANTED         @ the party only; VAR_0x8004 = the slot or PARTY_NOTHING_CHOSEN
//   waitstate
//   specialvar VAR_RESULT, NotableWanted_CheckPick    @ NOTABLE_TRADE_PICK_*: fused (no value check, so never unfair
//                                                     @ for a POKéMON the screen let through)
//   specialvar VAR_RESULT, NotableTrade_TakeHeldItem  @ Trade's
//   specialvar VAR_RESULT, NotableWanted_Prepare      @ builds gEnemyParty[0]; FALSE: nothing to trade (the offer is
//                                                     @ gone), so the script ends without the scene
//   special DoInGameTradeScene
//   waitstate
//   specialvar VAR_RESULT, NotableWanted_Finish       @ writes or frees the traded-slot record, from the filler the
//                                                     @ player received; FALSE: no record written
// Each Wanted special takes the trade-back's path while the trainer holds a record, so one script serves both. Deriving
// the wanted species reads every wild table of the haunt's maps, so a talk does it once (GetOffer, or the haunt talk's
// step): the script leaves VAR_0x8009 alone from there to Finish. The pick, the scene and the record run with no save
// point between them.

struct BoxPokemon;

// The haunt's wanted species for the trainer: of the species the haunt's wild tables hold (every map's base header,
// method and time of day, each slot's stage cap and the stages it steps down to), the strongest by line value, then the lowest
// species number, that shares a type with the trainer's aces; else the strongest of any type. SPECIES_NONE for no
// haunt or trainer, or a haunt with no local species. At worst 171 scanlines (Cerulean Cave): a talk derives it once.
u16 NotableWanted_GetWantedSpecies(u8 haunt, u8 characterId);
// Whether a wild header joins a Wanted haunt's pool: only a map's base header, its first, so a map with one table per
// day or per set reads one; never the Bug-Catching Contest park's, whose tables are all its contest days'.
bool32 NotableWanted_IsPoolHeader(u32 headerId);
// The filler offered for the wanted species (a roster slot, 0-based): of the trainer's filler slots, the one with the
// highest line value at its current stage that is at most the wanted species', ties to the highest-numbered slot, and
// never of the wanted species' family. 0 when there is no fair offer.
u8 NotableWanted_OfferSlot(u8 characterId, u16 wantedSpecies);
// What the trainer proposes at the haunt, NOTABLE_TRADE_OFFER_*: NONE with no trade for them (a double-battle trainer,
// a Nuzlocke or One-Type run) or no local species, TRADE_BACK while they hold a traded slot, else TRADE, or NO_FAIR
// with no fair filler. The wanted species goes to wanted (SPECIES_NONE for a trade-back or none). Derives it, so it
// costs what NotableWanted_GetWantedSpecies does: a talk calls it once, and keeps the species in VAR_0x8009.
u16 NotableWanted_OfferFor(u8 haunt, u8 characterId, u16 *wanted);
// Whether two species are one family: their family roots (GetSpeciesFamilyRoot) are one species or share its name, so
// a regional line is one family with the region-less one.
bool32 NotableWanted_IsSameFamily(u16 a, u16 b);
// A species' name as its region-less line has it: a regional form's "-A", "-G", "-H" or "-P" suffix dropped
// ("SANDSHREW-A" is SANDSHREW). dst holds POKEMON_NAME_BUFFER_SIZE.
void NotableWanted_BufferLineName(u8 *dst, u16 species);

// The selection screen's filter: the received filler on a trade-back, else the talk's wanted species (VAR_0x8009).
bool32 NotableWanted_CanPick(struct BoxPokemon *boxmon);

// Specials.
u16 NotableWanted_GetOffer(void);
u16 NotableWanted_SetUp(void);
u16 NotableWanted_CheckPick(void);
u16 NotableWanted_Prepare(void);
u16 NotableWanted_Finish(void);

#endif // GUARD_NOTABLE_WANTED_H
