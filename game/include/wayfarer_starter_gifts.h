#ifndef GUARD_WAYFARER_STARTER_GIFTS_H
#define GUARD_WAYFARER_STARTER_GIFTS_H

#include "global.h"
#include "constants/starter_gifts.h"

#if IS_WAYFARER
// Regional starter gifts (.product/specs/regional-starter-gifts.md). One table holds every gifter's
// trio, taken bit, deed and lines, so the seven gifters share one definition.
u16 StarterGift_GetStatusOf(u8 gifter);
// The species a gift slot gives now: the trio's species, rerolled once under the starter-and-gift
// randomizer option when it is on. SPECIES_NONE for an invalid gifter or slot.
u16 StarterGift_GetSpeciesOf(u8 gifter, u8 slot);
bool8 StarterGift_IsTaken(u8 gifter);
// Gives the slot's species at STARTER_GIFT_LEVEL to the party, else the PC, and sets the taken bit
// only once it has been added. MON_CANT_GIVE when it is not open to the player or there is no room.
u32 StarterGift_GiveOf(u8 gifter, u8 slot);
// Mentions: the colleague the speaker names now (their first, in order, whose gift is still open to
// the player), or STARTER_GIFT_COUNT for none; the speaker's line for that colleague, or NULL.
u8 StarterGift_GetMentionOf(u8 speaker);
const u8 *StarterGift_GetMentionLineOf(u8 speaker, u8 colleague);
// The speaker's colleague at an index in their order, or STARTER_GIFT_COUNT past the end.
u8 StarterGift_GetColleagueOf(u8 speaker, u8 index);

// Specials. The gifter is in VAR_0x8004; the slot or line is in VAR_0x8005.
u16 StarterGift_GetStatus(void);
u16 StarterGift_GetSpecies(void);
void StarterGift_BufferTrio(void);
void StarterGift_BufferLine(void);
u16 StarterGift_Give(void);
// Special: the speaker in VAR_0x8004's mention, into gStringVar4; FALSE when there is none.
u16 StarterGift_BufferMention(void);
// Special: whether party slot VAR_0x8004 holds a Pokémon hatched from an Egg (met level 0, not an Egg).
u16 IsPartyMonHatched(void);
#endif

#endif // GUARD_WAYFARER_STARTER_GIFTS_H
