#ifndef GUARD_NOTABLE_INTERACTIONS_H
#define GUARD_NOTABLE_INTERACTIONS_H

// What a notable trainer offers when the player talks to them at a spot or out walking
// (.product/specs/notable-interactions.md): at most one offer per talk, picked from the trainer's friendship
// stage, where they are, and a few facts about the player. Nothing is random.
//
// Script: NotableTalk_EventScript_WalkerTalk (data/scripts/wayfarer_notable_talk.inc) asks
// NotableInteractions_PickOffer after the greeting and runs the offer's script.

#include "global.h"

#if IS_WAYFARER

#include "constants/notable_interactions.h"

// NOTABLE_OFFER_* (constants/notable_interactions.h, shared with the scripts).
typedef u8 NotableOfferId;

// Where the trainer is when the player talks to them.
enum NotablePlace
{
    NOTABLE_PLACE_WALKING,     // out walking, or on the way to their spot
    NOTABLE_PLACE_SPOT,        // at a spot that is neither a shop nor a train spot
    NOTABLE_PLACE_SHOP_SPOT,   // Poké Mart or department store (or a named spot for shopping)
    NOTABLE_PLACE_TRAIN_SPOT,  // tall grass (or a named spot for training)
};

struct NotableOfferInputs
{
    u8 stage;              // enum NotableFriendshipStage
    u8 place;              // enum NotablePlace
    bool8 partyHurt;       // a party Pokémon has fainted or is under half HP
    bool8 giftGivenToday;  // this trainer already gave a gift today
    bool8 canWalk;         // nobody walks with the player, and the player has a Pokémon able to battle
    bool8 noSpar;          // a Nuzlocke run: a lost spar would delete the fainted team, so none is offered
};

NotableOfferId NotableInteractions_OfferFor(const struct NotableOfferInputs *inputs);
// The gift a trainer gives today: from the Friend or the Close list, by character and day.
u16 NotableInteractions_GiftFor(u8 characterId, u8 stage, u16 day);
// Whether a party Pokémon has fainted or is under half its HP.
bool8 NotableInteractions_IsPartyHurt(void);

// Whether this is a Nuzlocke run, in either mode. Spars and Handicap battles aren't offered in one: a loss faints
// Pokémon the run would then delete.
bool8 NotableInteractions_IsNuzlockeRun(void);
// The world-sim slot of the trainer walking with the player, or 0xFF.
u8 NotableInteractions_PartnerSlot(void);
// A battle with a notable trainer that is practice: no money, no experience, no friendship, no whiteout. A Swap
// battle (notable_swap_battle.h) is one too, with the parties swapped.
enum NotableSparKind
{
    NOTABLE_SPAR_NONE,
    NOTABLE_SPAR_PLAIN,
    NOTABLE_SPAR_SWAP,          // the party is parked and the player fights with the trainer's ace
    NOTABLE_SPAR_SWAP_RESTORED, // the battle ended and the parked party is back
    NOTABLE_SPAR_HANDICAP,      // the player's whole team against the trainer's lone ace; experience counts
    NOTABLE_SPAR_ONE_ON_ONE,          // a haunt's One on one: the party is parked and the pick fights alone
    NOTABLE_SPAR_ONE_ON_ONE_RESTORED, // the battle ended and the party is back, the pick as the battle left it
};

// Whether a spar of any kind is running.
bool8 NotableInteractions_IsSparBattle(void);
u8 NotableInteractions_GetSparKind(void);
void NotableInteractions_SetSparKind(u8 kind);
// Sets up the battle against the character in VAR_0x8004 and sets FLAG_NO_WHITEOUT and FLAG_DISABLE_EXP_GAIN;
// FALSE, with nothing changed, if it can't. ClearSpar clears the flags and the kind, and leaves the party alone.
bool32 NotableInteractions_BeginSpar(u8 kind);
void NotableInteractions_ClearSpar(void);
// Whether a battle against this trainer leaves the walking partner out (notable trainers and league battles).
bool8 NotableInteractions_PartnerSitsOut(u16 opponentTrainerId);
// The partner's trainer data (name, class, pictures) for TRAINER_PARTNER(PARTNER_NOTABLE).
const struct Trainer *NotableInteractions_PartnerTrainer(void);
// Whether the partner is drawn with their front picture (only some trainers have a back picture).
bool8 NotableInteractions_PartnerUsesFrontPic(void);
// Fills gPlayerParty[3..5] with up to three Pokémon from the partner's current team.
void NotableInteractions_FillPartnerParty(void);
struct Pokemon;
// After the partner's party is built (FillPartnerParty, into partnerParty[0-2]): the trainer's traded slot, when it is
// among them, becomes the player's POKéMON (NotableTrade_ApplyTradedIdentity).
void NotableInteractions_ApplyPartnerTradedSlot(struct Pokemon *partnerParty);

// Specials (VAR_0x8004 holds the talked-to character after PickOffer).
// The greeting beat: TRUE when the ace came out (VAR_0x8005 = its species); then AceEmote, FollowerEmote (TRUE for
// a Pokémon meet) and AceIn.
u16 NotableInteractions_AceOut(void);
void NotableInteractions_AceEmote(void);
u16 NotableInteractions_FollowerEmote(void);
void NotableInteractions_AceIn(void);
u16 NotableInteractions_PickOffer(void);
void NotableInteractions_BufferGift(void);
void NotableInteractions_MarkGiftGiven(void);
u16 NotableInteractions_SetUpSpar(void);
u16 NotableInteractions_EndSpar(void);
void NotableInteractions_StartWalk(void);
void NotableInteractions_PreparePartnerTalk(void);
void NotableInteractions_EndWalk(void);

extern const u8 NotableInteractions_EventScript_PartnerTalk[];

#endif // IS_WAYFARER
#endif // GUARD_NOTABLE_INTERACTIONS_H
