#include "global.h"
#include "wayfarer_starter_gifts.h"
#if IS_WAYFARER
#include "event_data.h"
#include "notable_friendship.h"
#include "pokemon.h"
#include "randomizer.h"
#include "string_util.h"
#include "wayfarer_kanto_opening.h"
#include "wayfarer_origin.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/notable_trainers.h"
#include "constants/party_menu.h"
#include "constants/species.h"
#include "constants/vars.h"

// Regional starter gifts (.product/specs/regional-starter-gifts.md). Each land's gifter offers one
// pick of their trio, once per game, for a local deed. The only saved state is one taken bit per
// gifter: an earned gift is offered at every talk until it is taken, and declining saves nothing.

struct StarterGift
{
    u16 trio[STARTER_GIFT_SLOT_COUNT];
    u16 takenFlag;
    const u8 *offerLine;    // names the deed; the choice menu follows it
    const u8 *farewellLine; // after the Pokémon is received
};

static const u8 sOfferLine_Oak[] = _(
    "OAK: So, you beat my grandson!\p"
    "He won't admit it, but a loss like\n"
    "that will make him stronger.\p"
    "I'd like you to have one of these\n"
    "KANTO POKéMON. Which will it be?$");
static const u8 sFarewellLine_Oak[] = _(
    "OAK: Raise it well, {PLAYER}!\n"
    "I'm curious to see how it grows.$");

static const u8 sOfferLine_Elm[] = _(
    "ELM: It really hatched from an EGG!\n"
    "Thank you for showing me!\p"
    "As thanks, take one of these JOHTO\n"
    "POKéMON. Which one would you like?$");
static const u8 sFarewellLine_Elm[] = _(
    "ELM: Take good care of it!\n"
    "Maybe it'll hatch EGGS of its own!$");

static const u8 sOfferLine_Birch[] = _(
    "PROF. BIRCH: You beat NORMAN at the\n"
    "PETALBURG GYM! He's an old friend.\p"
    "I'd like you to have one of these\n"
    "HOENN POKéMON. Which one?$");
static const u8 sFarewellLine_Birch[] = _(
    "PROF. BIRCH: Take good care of it,\n"
    "{PLAYER}!$");

static const u8 sOfferLine_Cozmo[] = _(
    "PROF. COZMO: I correspond with a\n"
    "researcher in a far-off region,\l"
    "UNOVA.\p"
    "These POKéMON came to me from\n"
    "there as specimens, but they need\l"
    "a TRAINER more than a study.\p"
    "You brought my METEORITE back.\n"
    "Please, take one. Which one?$");
static const u8 sFarewellLine_Cozmo[] = _(
    "PROF. COZMO: It came a long way.\n"
    "Please look after it.$");

static const u8 sOfferLine_Baoba[] = _(
    "BAOBA: The SAFARI ZONE is thriving,\n"
    "all thanks to you!\p"
    "These came to me from KALOS.\n"
    "Pick one as my thanks!$");
static const u8 sFarewellLine_Baoba[] = _(
    "BAOBA: Show it the world, {PLAYER}!$");

static const u8 sOfferLine_SamsonOak[] = _(
    "SAMSON OAK: You surveyed all of\n"
    "MELEMELE ISLE! Woo!\p"
    "As thanks, choose one of these\n"
    "ALOLA POKéMON. Which one?$");
static const u8 sFarewellLine_SamsonOak[] = _(
    "SAMSON OAK: Raise it with lots of\n"
    "sunshine! Woo!$");

static const u8 sOfferLine_Celio[] = _(
    "CELIO: The Network Machine works\n"
    "perfectly. I owe you a lot.\p"
    "A friend in GALAR sent me these\n"
    "POKéMON. Please, choose one.$");
static const u8 sFarewellLine_Celio[] = _(
    "CELIO: I hope you two get along!$");

static const struct StarterGift sStarterGifts[STARTER_GIFT_COUNT] =
{
    [STARTER_GIFT_OAK] =
    {
        .trio = {SPECIES_BULBASAUR, SPECIES_CHARMANDER, SPECIES_SQUIRTLE},
        .takenFlag = FLAG_WAYFARER_STARTER_GIFT_OAK_TAKEN,
        .offerLine = sOfferLine_Oak,
        .farewellLine = sFarewellLine_Oak,
    },
    [STARTER_GIFT_ELM] =
    {
        .trio = {SPECIES_CHIKORITA, SPECIES_CYNDAQUIL, SPECIES_TOTODILE},
        .takenFlag = FLAG_WAYFARER_STARTER_GIFT_ELM_TAKEN,
        .offerLine = sOfferLine_Elm,
        .farewellLine = sFarewellLine_Elm,
    },
    [STARTER_GIFT_BIRCH] =
    {
        .trio = {SPECIES_TREECKO, SPECIES_TORCHIC, SPECIES_MUDKIP},
        .takenFlag = FLAG_WAYFARER_STARTER_GIFT_BIRCH_TAKEN,
        .offerLine = sOfferLine_Birch,
        .farewellLine = sFarewellLine_Birch,
    },
    [STARTER_GIFT_COZMO] =
    {
        .trio = {SPECIES_SNIVY, SPECIES_TEPIG, SPECIES_OSHAWOTT},
        .takenFlag = FLAG_WAYFARER_STARTER_GIFT_COZMO_TAKEN,
        .offerLine = sOfferLine_Cozmo,
        .farewellLine = sFarewellLine_Cozmo,
    },
    [STARTER_GIFT_BAOBA] =
    {
        .trio = {SPECIES_CHESPIN, SPECIES_FENNEKIN, SPECIES_FROAKIE},
        .takenFlag = FLAG_WAYFARER_STARTER_GIFT_BAOBA_TAKEN,
        .offerLine = sOfferLine_Baoba,
        .farewellLine = sFarewellLine_Baoba,
    },
    [STARTER_GIFT_SAMSON_OAK] =
    {
        .trio = {SPECIES_ROWLET, SPECIES_LITTEN, SPECIES_POPPLIO},
        .takenFlag = FLAG_WAYFARER_STARTER_GIFT_SAMSON_OAK_TAKEN,
        .offerLine = sOfferLine_SamsonOak,
        .farewellLine = sFarewellLine_SamsonOak,
    },
    [STARTER_GIFT_CELIO] =
    {
        .trio = {SPECIES_GROOKEY, SPECIES_SCORBUNNY, SPECIES_SOBBLE},
        .takenFlag = FLAG_WAYFARER_SEVII_STARTER_GIFT_TAKEN,
        .offerLine = sOfferLine_Celio,
        .farewellLine = sFarewellLine_Celio,
    },
};

// Mentions: each gifter points to two colleagues in other lands, in order, and names the first whose
// gift is still open to the player. Each line is gossip between colleagues: how the speaker knows
// them, what they care about (which is what earns their gift), and the ship that goes there. None
// promises a reward, and every line holds in every state of both quests.
#define STARTER_GIFT_COLLEAGUE_COUNT 2

struct StarterGiftColleague
{
    u8 gifter;
    const u8 *line;
};

static const u8 sMention_OakToSamsonOak[] = _(
    "OAK: My cousin SAMSON moved to\n"
    "MELEMELE ISLE in ALOLA years ago.\p"
    "He writes that the POKéMON there\n"
    "grew different, to suit the\l"
    "islands. He's out surveying them!\p"
    "The S.S. ANNE calls there now.\n"
    "He'd be glad of the company.$");
static const u8 sMention_OakToElm[] = _(
    "OAK: My old student ELM has his\n"
    "own lab now, in NEW BARK TOWN,\l"
    "JOHTO.\p"
    "He was always asking where EGGS\n"
    "come from. Never did let it go!\p"
    "Hatch one, and he'll want to\n"
    "hear all about it.$");
static const u8 sMention_ElmToOak[] = _(
    "ELM: I learned everything in\n"
    "PROF. OAK's lab, in PALLET TOWN,\l"
    "KANTO.\p"
    "He's prouder of his grandson BLUE\n"
    "than he lets on. They're both so\l"
    "stubborn!\p"
    "Whoever beats BLUE will have that\n"
    "old man's attention, that's sure.$");
static const u8 sMention_ElmToBirch[] = _(
    "ELM: I write to PROF. BIRCH in\n"
    "LITTLEROOT TOWN, HOENN. He'd sooner\l"
    "be in tall grass than at a desk!\p"
    "His old friend NORMAN runs the\n"
    "PETALBURG GYM, and BIRCH loves a\l"
    "TRAINER who can beat him.\p"
    "Ships from OLIVINE sail there.$");
static const u8 sMention_BirchToOak[] = _(
    "PROF. BIRCH: I read every paper\n"
    "PROF. OAK ever wrote! He's in\l"
    "PALLET TOWN, in KANTO.\p"
    "His grandson BLUE is as tough as\n"
    "they come. Beat him, and you'll\l"
    "have the old man's attention.\p"
    "The S.S. AQUA calls at VERMILION.$");
static const u8 sMention_BirchToElm[] = _(
    "PROF. BIRCH: My friend ELM, in\n"
    "NEW BARK TOWN, JOHTO, thinks EGGS\l"
    "are POKéMON's greatest mystery.\p"
    "I keep telling him to come do\n"
    "fieldwork! Show him something you\l"
    "hatched, and he'll be thrilled.\p"
    "Ships for OLIVINE leave from\n"
    "SLATEPORT and LILYCOVE.$");
static const u8 sMention_CozmoToCelio[] = _(
    "PROF. COZMO: My letters to UNOVA\n"
    "travel through a NETWORK MACHINE\l"
    "on ONE ISLAND, in SEVII.\p"
    "A young man named CELIO built it.\n"
    "Brilliant, but the thing has a\l"
    "temper. He could use a hand.$");
static const u8 sMention_CozmoToBaoba[] = _(
    "PROF. COZMO: BAOBA, at JOHTO's\n"
    "SAFARI ZONE GATE, keeps POKéMON\l"
    "from KALOS, as I keep UNOVA's.\p"
    "He dreams of a SAFARI ZONE full\n"
    "of rare POKéMON, and he's always\l"
    "looking for TRAINERS to help.$");
static const u8 sMention_BaobaToSamsonOak[] = _(
    "BAOBA: Want to see truly exotic\n"
    "POKéMON? Go to ALOLA! On MELEMELE\l"
    "ISLE, even MEOWTH look different!\p"
    "A fellow named SAMSON OAK is out\n"
    "surveying them. “Woo!” he says,\l"
    "about everything.\p"
    "The S.S. ANNE sails there from\n"
    "VERMILION CITY.$");
static const u8 sMention_BaobaToCozmo[] = _(
    "BAOBA: PROF. COZMO, in FALLARBOR\n"
    "TOWN, HOENN, keeps UNOVA POKéMON\l"
    "his pen pal sent him!\p"
    "He spends his days chasing a\n"
    "METEORITE. Ask him about it, and\l"
    "you'll be there all day!$");
static const u8 sMention_SamsonOakToOak[] = _(
    "SAMSON OAK: My cousin is PROF.\n"
    "OAK, in PALLET TOWN, KANTO. Woo!\p"
    "He brags about his grandson BLUE\n"
    "in every letter.\p"
    "Beat BLUE, and I bet he'd brag\n"
    "about you instead! The S.S. ANNE\l"
    "sails on to VERMILION.$");
static const u8 sMention_SamsonOakToCelio[] = _(
    "SAMSON OAK: The S.S. ANNE stops\n"
    "at ONE ISLAND, too. A fellow there,\l"
    "CELIO, links up PCs across the\l"
    "regions with a giant machine!\p"
    "Machines like that need looking\n"
    "after. I bet he'd love a hand. Woo!$");
static const u8 sMention_CelioToCozmo[] = _(
    "CELIO: My network reaches HOENN.\n"
    "A PROF. COZMO in FALLARBOR TOWN\l"
    "writes to UNOVA through it.\p"
    "His letters are all about one\n"
    "METEORITE. I've never met anyone\l"
    "so devoted to a rock!$");
static const u8 sMention_CelioToSamsonOak[] = _(
    "CELIO: From here, the S.S. ANNE\n"
    "sails on to MELEMELE ISLE, ALOLA.\p"
    "SAMSON OAK there sends me notes\n"
    "on ALOLAN forms by the dozen.\p"
    "He could use someone to catch\n"
    "them for him.$");

static const struct StarterGiftColleague sStarterGiftColleagues[STARTER_GIFT_COUNT][STARTER_GIFT_COLLEAGUE_COUNT] =
{
    [STARTER_GIFT_OAK] =
    {
        {STARTER_GIFT_SAMSON_OAK, sMention_OakToSamsonOak},
        {STARTER_GIFT_ELM, sMention_OakToElm},
    },
    [STARTER_GIFT_ELM] =
    {
        {STARTER_GIFT_OAK, sMention_ElmToOak},
        {STARTER_GIFT_BIRCH, sMention_ElmToBirch},
    },
    [STARTER_GIFT_BIRCH] =
    {
        {STARTER_GIFT_OAK, sMention_BirchToOak},
        {STARTER_GIFT_ELM, sMention_BirchToElm},
    },
    [STARTER_GIFT_COZMO] =
    {
        {STARTER_GIFT_CELIO, sMention_CozmoToCelio},
        {STARTER_GIFT_BAOBA, sMention_CozmoToBaoba},
    },
    [STARTER_GIFT_BAOBA] =
    {
        {STARTER_GIFT_SAMSON_OAK, sMention_BaobaToSamsonOak},
        {STARTER_GIFT_COZMO, sMention_BaobaToCozmo},
    },
    [STARTER_GIFT_SAMSON_OAK] =
    {
        {STARTER_GIFT_OAK, sMention_SamsonOakToOak},
        {STARTER_GIFT_CELIO, sMention_SamsonOakToCelio},
    },
    [STARTER_GIFT_CELIO] =
    {
        {STARTER_GIFT_COZMO, sMention_CelioToCozmo},
        {STARTER_GIFT_SAMSON_OAK, sMention_CelioToSamsonOak},
    },
};

// The professor who gave the origin's opening starter does not give a second one from that trio.
static bool8 IsNotOfferedToOrigin(u8 gifter)
{
    switch (gifter)
    {
    case STARTER_GIFT_OAK:
        return WayfarerKanto_IsPalletOrigin();
    case STARTER_GIFT_ELM:
        return WayfarerIsJohtoOrigin();
    case STARTER_GIFT_BIRCH:
        return WayfarerIsHoennOrigin();
    default:
        return FALSE;
    }
}

static bool8 IsEarned(u8 gifter)
{
    switch (gifter)
    {
    case STARTER_GIFT_OAK:
        // Any won battle against Blue, under any of his trainer aliases; a loss never counts.
        return NotableFriendship_HasFirstWin(NOTABLE_TRAINER_BLUE);
    case STARTER_GIFT_ELM:
        // Elm's deed is shown at the talk (IsPartyMonHatched) and never saved.
        return FALSE;
    case STARTER_GIFT_BIRCH:
        // Norman is beaten, and Birch's own opening for this player is over (lab state 5: the
        // Pokédex handover for a Hoenn-origin player, the lab thanks for a visitor).
        return FlagGet(HOENN_FLAG_ID(WAYFARER_HOENN_PETALBURG_GYM_DEFEATED_FLAG))
            && VarGet(WAYFARER_HOENN_BIRCH_LAB_STATE_VAR) >= 5;
    case STARTER_GIFT_COZMO:
        return FlagGet(HOENN_FLAG_ID(WAYFARER_HOENN_TM_RETURN_RECEIVED_FLAG));
    case STARTER_GIFT_BAOBA:
        return VarGet(VAR_BAOBA_QUEST_STATE) >= 5;
    case STARTER_GIFT_SAMSON_OAK:
        return FlagGet(FLAG_CAUGHT_ALL_MELEMELE);
    case STARTER_GIFT_CELIO:
        return FlagGet(FLAG_WAYFARER_SEVII_CELIO_REPAIR_COMPLETE);
    default:
        return FALSE;
    }
}

bool8 StarterGift_IsTaken(u8 gifter)
{
    return gifter < STARTER_GIFT_COUNT && FlagGet(sStarterGifts[gifter].takenFlag);
}

u16 StarterGift_GetStatusOf(u8 gifter)
{
    if (gifter >= STARTER_GIFT_COUNT || IsNotOfferedToOrigin(gifter) || StarterGift_IsTaken(gifter))
        return STARTER_GIFT_STATUS_NONE;
    return IsEarned(gifter) ? STARTER_GIFT_STATUS_OFFERED : STARTER_GIFT_STATUS_UNEARNED;
}

u16 StarterGift_GetSpeciesOf(u8 gifter, u8 slot)
{
    u16 species;

    if (gifter >= STARTER_GIFT_COUNT || slot >= STARTER_GIFT_SLOT_COUNT)
        return SPECIES_NONE;
    species = sStarterGifts[gifter].trio[slot];
#if RANDOMIZER_AVAILABLE
    // Seeded by the save's randomizer seed and the species, as the opening starters are, so the
    // menu, the picture and the gift agree, and a repeat talk shows the same Pokémon.
    if (RandomizerFeatureEnabled(RANDOMIZE_STARTER_AND_GIFT_MON))
        species = RandomizeMon(RANDOMIZER_REASON_STARTER_AND_GIFT_MON,
                               GetRandomizerOption(RANDOMIZER_OPTION_SPECIES_MODE),
                               GetRandomizerSeed() ^ species, species);
#endif
    return species;
}

u32 StarterGift_GiveOf(u8 gifter, u8 slot)
{
    struct Pokemon mon;
    u16 species = StarterGift_GetSpeciesOf(gifter, slot);
    u32 result;

    // Elm's gift is open while unearned: his deed is shown in the same talk, just before the offer.
    if (species == SPECIES_NONE || StarterGift_GetStatusOf(gifter) == STARTER_GIFT_STATUS_NONE)
        return MON_CANT_GIVE;
    // The species is resolved above, so it is given as is: ScriptGiveMon would reroll it under the
    // fixed-encounter option, and the one-type challenge belongs to the opening starter.
    CreateRandomMon(&mon, species, STARTER_GIFT_LEVEL);
    result = GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
    if (result == MON_CANT_GIVE)
        return result;
    FlagSet(sStarterGifts[gifter].takenFlag);
    StringCopy(gStringVar1, GetSpeciesName(species));
    return result;
}

u8 StarterGift_GetMentionOf(u8 speaker)
{
    u32 i;

    if (speaker >= STARTER_GIFT_COUNT)
        return STARTER_GIFT_COUNT;
    for (i = 0; i < STARTER_GIFT_COLLEAGUE_COUNT; i++)
    {
        u8 colleague = sStarterGiftColleagues[speaker][i].gifter;

        if (StarterGift_GetStatusOf(colleague) != STARTER_GIFT_STATUS_NONE)
            return colleague;
    }
    return STARTER_GIFT_COUNT;
}

const u8 *StarterGift_GetMentionLineOf(u8 speaker, u8 colleague)
{
    u32 i;

    if (speaker >= STARTER_GIFT_COUNT)
        return NULL;
    for (i = 0; i < STARTER_GIFT_COLLEAGUE_COUNT; i++)
    {
        if (sStarterGiftColleagues[speaker][i].gifter == colleague)
            return sStarterGiftColleagues[speaker][i].line;
    }
    return NULL;
}

u8 StarterGift_GetColleagueOf(u8 speaker, u8 index)
{
    if (speaker >= STARTER_GIFT_COUNT || index >= STARTER_GIFT_COLLEAGUE_COUNT)
        return STARTER_GIFT_COUNT;
    return sStarterGiftColleagues[speaker][index].gifter;
}

u16 StarterGift_GetStatus(void)
{
    return StarterGift_GetStatusOf(gSpecialVar_0x8004);
}

u16 StarterGift_GetSpecies(void)
{
    return StarterGift_GetSpeciesOf(gSpecialVar_0x8004, gSpecialVar_0x8005);
}

// The trio's names, as the choice menu shows them, in STR_VAR_1 to STR_VAR_3.
void StarterGift_BufferTrio(void)
{
    StringCopy(gStringVar1, GetSpeciesName(StarterGift_GetSpeciesOf(gSpecialVar_0x8004, 0)));
    StringCopy(gStringVar2, GetSpeciesName(StarterGift_GetSpeciesOf(gSpecialVar_0x8004, 1)));
    StringCopy(gStringVar3, GetSpeciesName(StarterGift_GetSpeciesOf(gSpecialVar_0x8004, 2)));
}

// The gifter's STARTER_GIFT_LINE_* line, expanded into gStringVar4.
void StarterGift_BufferLine(void)
{
    const u8 *line = NULL;

    if (gSpecialVar_0x8004 < STARTER_GIFT_COUNT)
        line = gSpecialVar_0x8005 == STARTER_GIFT_LINE_OFFER ? sStarterGifts[gSpecialVar_0x8004].offerLine
                                                              : sStarterGifts[gSpecialVar_0x8004].farewellLine;
    if (line == NULL)
        gStringVar4[0] = EOS;
    else
        StringExpandPlaceholders(gStringVar4, line);
}

// The speaker in VAR_0x8004 names their first colleague whose gift is still open: the line goes to
// gStringVar4. FALSE, with gStringVar4 empty, when there is no one to mention.
u16 StarterGift_BufferMention(void)
{
    const u8 *line = StarterGift_GetMentionLineOf(gSpecialVar_0x8004, StarterGift_GetMentionOf(gSpecialVar_0x8004));

    if (line == NULL)
    {
        gStringVar4[0] = EOS;
        return FALSE;
    }
    StringExpandPlaceholders(gStringVar4, line);
    return TRUE;
}

u16 StarterGift_Give(void)
{
    return StarterGift_GiveOf(gSpecialVar_0x8004, gSpecialVar_0x8005);
}

// AddHatchedMonToParty writes met level 0 for every hatch; the summary screen reads it as "hatched".
u16 IsPartyMonHatched(void)
{
    struct Pokemon *mon;

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return FALSE;
    mon = &gPlayerParty[gSpecialVar_0x8004];
    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
        && !GetMonData(mon, MON_DATA_IS_EGG)
        && GetMonData(mon, MON_DATA_MET_LEVEL) == 0;
}
#endif
