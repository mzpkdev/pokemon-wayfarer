#include "global.h"
#include "event_data.h"
#include "haunt_picks.h"
#include "item.h"
#include "notable_moves.h"
#include "notable_trainers.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/haunt_item_kinds.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/notable_trainers.h"
#include "constants/party_menu.h"
#include "constants/species.h"

#if IS_WAYFARER

void Haunt_PrepareLessonMove(void);

// notable-haunts.md "Bring me": the kind table.

TEST("Haunt picks: item kinds match the spec's members and keep to one pocket")
{
    // berry: the whole Berries pocket.
    EXPECT(IsItemOfHauntKind(ITEM_ORAN_BERRY, HAUNT_ITEM_KIND_BERRY));
    EXPECT(IsItemOfHauntKind(ITEM_CHERI_BERRY, HAUNT_ITEM_KIND_BERRY));
    EXPECT(!IsItemOfHauntKind(ITEM_POTION, HAUNT_ITEM_KIND_BERRY));
    // healing: health recovery in Medicine, drinks included.
    EXPECT(IsItemOfHauntKind(ITEM_POTION, HAUNT_ITEM_KIND_HEALING));
    EXPECT(IsItemOfHauntKind(ITEM_FRESH_WATER, HAUNT_ITEM_KIND_HEALING));
    EXPECT(IsItemOfHauntKind(ITEM_REVIVE, HAUNT_ITEM_KIND_HEALING));
    EXPECT(IsItemOfHauntKind(ITEM_SACRED_ASH, HAUNT_ITEM_KIND_HEALING));
    EXPECT(!IsItemOfHauntKind(ITEM_ANTIDOTE, HAUNT_ITEM_KIND_HEALING));
    EXPECT(!IsItemOfHauntKind(ITEM_RARE_CANDY, HAUNT_ITEM_KIND_HEALING));
    EXPECT(!IsItemOfHauntKind(ITEM_ORAN_BERRY, HAUNT_ITEM_KIND_HEALING));
    // fossil: the ordinary fossils count; OLD AMBER, ROOT and CLAW are still key items, so they don't.
    EXPECT(IsItemOfHauntKind(ITEM_HELIX_FOSSIL, HAUNT_ITEM_KIND_FOSSIL));
    EXPECT(IsItemOfHauntKind(ITEM_DOME_FOSSIL, HAUNT_ITEM_KIND_FOSSIL));
    EXPECT(IsItemOfHauntKind(ITEM_ARMOR_FOSSIL, HAUNT_ITEM_KIND_FOSSIL));
    EXPECT(!IsItemOfHauntKind(ITEM_OLD_AMBER, HAUNT_ITEM_KIND_FOSSIL));
    EXPECT(!IsItemOfHauntKind(ITEM_ROOT_FOSSIL, HAUNT_ITEM_KIND_FOSSIL));
    EXPECT(IsItemOfHauntKind(ITEM_FOSSILIZED_DINO, HAUNT_ITEM_KIND_FOSSIL));
    EXPECT(!IsItemOfHauntKind(ITEM_HARD_STONE, HAUNT_ITEM_KIND_FOSSIL));
    // stone: evolution stones and shards.
    EXPECT(IsItemOfHauntKind(ITEM_FIRE_STONE, HAUNT_ITEM_KIND_STONE));
    EXPECT(IsItemOfHauntKind(ITEM_MOON_STONE, HAUNT_ITEM_KIND_STONE));
    EXPECT(IsItemOfHauntKind(ITEM_RED_SHARD, HAUNT_ITEM_KIND_STONE));
    EXPECT(!IsItemOfHauntKind(ITEM_EVERSTONE, HAUNT_ITEM_KIND_STONE));
    EXPECT(!IsItemOfHauntKind(ITEM_NUGGET, HAUNT_ITEM_KIND_STONE));
    // pearl: an authored list, since nuggets and stardust share its sort type.
    EXPECT(IsItemOfHauntKind(ITEM_PEARL, HAUNT_ITEM_KIND_PEARL));
    EXPECT(IsItemOfHauntKind(ITEM_SHOAL_SHELL, HAUNT_ITEM_KIND_PEARL));
    EXPECT(!IsItemOfHauntKind(ITEM_NUGGET, HAUNT_ITEM_KIND_PEARL));
    EXPECT(!IsItemOfHauntKind(ITEM_STARDUST, HAUNT_ITEM_KIND_PEARL));
    // drink: an authored list, since potions share its sort type.
    EXPECT(IsItemOfHauntKind(ITEM_LEMONADE, HAUNT_ITEM_KIND_DRINK));
    EXPECT(IsItemOfHauntKind(ITEM_MOOMOO_MILK, HAUNT_ITEM_KIND_DRINK));
    EXPECT(IsItemOfHauntKind(ITEM_BERRY_JUICE, HAUNT_ITEM_KIND_DRINK));
    EXPECT(!IsItemOfHauntKind(ITEM_POTION, HAUNT_ITEM_KIND_DRINK));
    // No kind takes key items, ITEM_NONE, or an unknown kind.
    EXPECT(!IsItemOfHauntKind(ITEM_NONE, HAUNT_ITEM_KIND_HEALING));
    EXPECT(!IsItemOfHauntKind(ITEM_POTION, HAUNT_ITEM_KIND_COUNT));
    EXPECT_EQ(GetHauntItemKindPocket(HAUNT_ITEM_KIND_COUNT), POCKETS_COUNT);
    EXPECT(GetHauntItemKindName(HAUNT_ITEM_KIND_COUNT) == NULL);

    for (u32 kind = 0; kind < HAUNT_ITEM_KIND_COUNT; kind++)
    {
        const u8 *name = GetHauntItemKindName(kind);
        // "a {KIND}" reads right only before a consonant.
        EXPECT(name != NULL);
        EXPECT(name[0] != CHAR_A && name[0] != CHAR_E && name[0] != CHAR_I && name[0] != CHAR_O && name[0] != CHAR_U);
        EXPECT(name[0] != CHAR_a && name[0] != CHAR_e && name[0] != CHAR_i && name[0] != CHAR_o && name[0] != CHAR_u);
        for (enum Item item = ITEM_NONE + 1; item < ITEMS_COUNT; item++)
        {
            if (!IsItemOfHauntKind(item, kind))
                continue;
            EXPECT_EQ(GetItemPocket(item), GetHauntItemKindPocket(kind));
            EXPECT_EQ(GetItemImportance(item), 0);
        }
    }
}

TEST("Haunt picks: item kinds hold the spec's item counts")
{
    u32 counts[HAUNT_ITEM_KIND_COUNT] = {0};

    for (enum Item item = ITEM_NONE + 1; item < ITEMS_COUNT; item++)
        for (u32 kind = 0; kind < HAUNT_ITEM_KIND_COUNT; kind++)
            if (IsItemOfHauntKind(item, kind))
                counts[kind]++;
    EXPECT_EQ(counts[HAUNT_ITEM_KIND_HEALING], 21);
    EXPECT_EQ(counts[HAUNT_ITEM_KIND_FOSSIL], 12);
    EXPECT_EQ(counts[HAUNT_ITEM_KIND_STONE], 14);
    EXPECT_EQ(counts[HAUNT_ITEM_KIND_PEARL], 4);
    EXPECT_EQ(counts[HAUNT_ITEM_KIND_DRINK], 5);
    EXPECT_GT(counts[HAUNT_ITEM_KIND_BERRY], 0);
}

TEST("Haunt picks: HasItemOfKind answers from the kind's pocket and ignores other items")
{
    ClearBag();
    gSpecialVar_0x8005 = HAUNT_ITEM_KIND_PEARL;
    EXPECT(!HasItemOfKind());
    AddBagItem(ITEM_NUGGET, 3);
    AddBagItem(ITEM_STARDUST, 1);
    EXPECT(!HasItemOfKind());
    AddBagItem(ITEM_SHOAL_SHELL, 1);
    EXPECT(HasItemOfKind());

    gSpecialVar_0x8005 = HAUNT_ITEM_KIND_DRINK;
    AddBagItem(ITEM_POTION, 5);
    EXPECT(!HasItemOfKind());
    AddBagItem(ITEM_SODA_POP, 1);
    EXPECT(HasItemOfKind());

    gSpecialVar_0x8005 = HAUNT_ITEM_KIND_COUNT;
    EXPECT(!HasItemOfKind());
    ClearBag();
}

// notable-haunts.md "Storage-screen modes".

static void ClearPartyAndBoxes(void)
{
    ZeroPlayerPartyMons();
    for (u32 box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (u32 pos = 0; pos < IN_BOX_COUNT; pos++)
            ZeroBoxMonData(GetBoxedMonPtr(box, pos));
}

static void GivePartyMon(u32 slot, u16 species, u8 level)
{
    CreateMon(&gPlayerParty[slot], species, level, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
}

static bool32 IsAnyFormSelectable(u16 species)
{
    gSpecialVar_0x8009 = species;
    RUN_OVERWORLD_SCRIPT( checkboxmonselectable SELECT_PC_MON_SPECIES_ANY_FORM; );
    return gSpecialVar_Result;
}

TEST("Haunt picks: Catch me one's filter takes any form of the species, never an Egg or another species")
{
    ClearPartyAndBoxes();
    EXPECT(!IsAnyFormSelectable(SPECIES_RATTATA));

    GivePartyMon(0, SPECIES_RATICATE, 20);
    EXPECT(!IsAnyFormSelectable(SPECIES_RATTATA));
    EXPECT(IsAnyFormSelectable(SPECIES_RATICATE));

    // Regional forms are their own Pokédex entries in Wayfarer (P_SEPARATE_REGIONAL_FORMS).
    GivePartyMon(1, SPECIES_RATTATA_ALOLA, 5);
    EXPECT(!IsAnyFormSelectable(SPECIES_RATTATA));
    EXPECT(IsAnyFormSelectable(SPECIES_RATTATA_ALOLA));

    // A cosmetic form counts too.
    ClearPartyAndBoxes();
    GivePartyMon(0, SPECIES_PIKACHU_COSPLAY, 20);
    EXPECT(IsAnyFormSelectable(SPECIES_PIKACHU));
    EXPECT(!IsAnyFormSelectable(SPECIES_RAICHU));

    ClearPartyAndBoxes();
    GivePartyMon(0, SPECIES_PIDGEY, 5);
    {
        bool8 isEgg = TRUE;
        CreateMon(&gPlayerParty[1], SPECIES_RATTATA, 5, 0, OTID_STRUCT_PLAYER_ID);
        SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    }
    EXPECT(!IsAnyFormSelectable(SPECIES_RATTATA));

    // A boxed match counts too.
    {
        struct Pokemon mon;
        CreateMon(&mon, SPECIES_RATTATA, 5, 0, OTID_STRUCT_PLAYER_ID);
        *GetBoxedMonPtr(3, 7) = mon.box;
    }
    EXPECT(IsAnyFormSelectable(SPECIES_RATTATA));
    ClearPartyAndBoxes();
}

static u16 LessonMoveFor(u16 species, u16 knownMove)
{
    u16 known[MAX_MON_MOVES] = {knownMove, MOVE_NONE, MOVE_NONE, MOVE_NONE};
    return GetNotableLessonMove(GetNotableTrainerById(NOTABLE_TRAINER_BROCK), species, known);
}

TEST("Haunt picks: A lesson teaches the first pool move the POKéMON can learn and doesn't know")
{
    // Brock's pool opens with BIND, then STEALTH ROCK.
    EXPECT_EQ(LessonMoveFor(SPECIES_ONIX, MOVE_NONE), MOVE_BIND);
    // Steelix learns BIND as an Onix, an earlier form.
    EXPECT_EQ(LessonMoveFor(SPECIES_STEELIX, MOVE_NONE), MOVE_BIND);
    // A known move is skipped; the from levels play no part.
    EXPECT_NE(LessonMoveFor(SPECIES_ONIX, MOVE_BIND), MOVE_BIND);
    EXPECT_NE(LessonMoveFor(SPECIES_ONIX, MOVE_BIND), MOVE_NONE);
    // Geodude can't learn BIND, so its lesson is a later entry.
    EXPECT_NE(LessonMoveFor(SPECIES_GEODUDE, MOVE_NONE), MOVE_BIND);
    EXPECT_NE(LessonMoveFor(SPECIES_GEODUDE, MOVE_NONE), MOVE_NONE);
    // Magikarp can learn nothing of Brock's.
    EXPECT_EQ(LessonMoveFor(SPECIES_MAGIKARP, MOVE_NONE), MOVE_NONE);
    // No trainer, no lesson.
    EXPECT_EQ(GetNotableLessonMove(NULL, SPECIES_ONIX, (const u16[MAX_MON_MOVES]){0}), MOVE_NONE);

    EXPECT(CanSpeciesLearnNotableLessonMove(SPECIES_ONIX, MOVE_BIND));
    EXPECT(!CanSpeciesLearnNotableLessonMove(SPECIES_MAGIKARP, MOVE_EARTHQUAKE));
    EXPECT(!CanSpeciesLearnNotableLessonMove(SPECIES_NONE, MOVE_BIND));
}

static bool32 IsLessonSelectable(u32 characterId)
{
    gSpecialVar_0x8006 = characterId;
    RUN_OVERWORLD_SCRIPT( checkboxmonselectable SELECT_PC_MON_HAUNT_LESSON; );
    return gSpecialVar_Result;
}

TEST("Haunt picks: The lesson filter passes only POKéMON with a pool move to learn, and the pick sets the move")
{
    ClearPartyAndBoxes();
    GivePartyMon(0, SPECIES_MAGIKARP, 10);
    EXPECT(!IsLessonSelectable(NOTABLE_TRAINER_BROCK));
    EXPECT(!IsLessonSelectable(NOTABLE_TRAINER_NONE));

    GivePartyMon(1, SPECIES_ONIX, 10);
    EXPECT(IsLessonSelectable(NOTABLE_TRAINER_BROCK));

    // Picking the Onix: VAR_0x8005 gets the first pool move it can learn.
    gSpecialVar_0x8006 = NOTABLE_TRAINER_BROCK;
    gSpecialVar_0x8004 = 1;
    gSpecialVar_Result = TRUE;
    Haunt_PrepareLessonMove();
    EXPECT_EQ(gSpecialVar_0x8004, 1);
    EXPECT_EQ(gSpecialVar_0x8005, MOVE_BIND);

    // Picking the Magikarp ends as nothing chosen.
    gSpecialVar_0x8004 = 0;
    Haunt_PrepareLessonMove();
    EXPECT_EQ(gSpecialVar_0x8004, PARTY_NOTHING_CHOSEN);
    EXPECT_EQ(gSpecialVar_0x8005, MOVE_NONE);
    EXPECT_EQ(gSpecialVar_Result, FALSE);

    // A cancel stays a cancel.
    gSpecialVar_0x8004 = PARTY_NOTHING_CHOSEN;
    Haunt_PrepareLessonMove();
    EXPECT_EQ(gSpecialVar_0x8004, PARTY_NOTHING_CHOSEN);

    // A boxed POKéMON is picked by box and position.
    ClearPartyAndBoxes();
    GivePartyMon(0, SPECIES_MAGIKARP, 10);
    {
        struct Pokemon mon;
        CreateMon(&mon, SPECIES_ONIX, 10, 0, OTID_STRUCT_PLAYER_ID);
        *GetBoxedMonPtr(2, 4) = mon.box;
    }
    EXPECT(IsLessonSelectable(NOTABLE_TRAINER_BROCK));
    gSpecialVar_0x8004 = PC_MON_CHOSEN;
    gSpecialVar_MonBoxId = 2;
    gSpecialVar_MonBoxPos = 4;
    Haunt_PrepareLessonMove();
    EXPECT_EQ(gSpecialVar_0x8005, MOVE_BIND);
    ClearPartyAndBoxes();
}

// A full PC with nothing to pick is the common NOT_READY answer, so the check must not stall the
// field. Timed with TM3 at 1/1024 of the clock: 16384 ticks a second, about 273 a frame. One
// species read per slot is the floor, about two frames over 426 slots (it was 79 frames when each
// slot went through BoxMonToMon and its own learnset scan).
#define SELECT_PC_MON_NONE_FOR_TIMING 0xFF

static u32 TimeSelectableCheck(u32 selectionType)
{
    u32 ticks;

    VBlankIntrWait();
    REG_TM3CNT = (TIMER_ENABLE | TIMER_1024CLK) << 16;
    if (selectionType == SELECT_PC_MON_NONE_FOR_TIMING)
        RUN_OVERWORLD_SCRIPT( setvar VAR_RESULT, FALSE; );
    else if (selectionType == SELECT_PC_MON_HAUNT_LESSON)
        RUN_OVERWORLD_SCRIPT( checkboxmonselectable SELECT_PC_MON_HAUNT_LESSON; );
    else
        RUN_OVERWORLD_SCRIPT( checkboxmonselectable SELECT_PC_MON_SPECIES_ANY_FORM; );
    ticks = REG_TM3CNT_L;
    REG_TM3CNT_H = 0;
    return ticks;
}

TEST("Haunt picks: the none-to-show check over a full PC takes under three frames")
{
    struct Pokemon mon;
    u32 lessonTicks, anyFormTicks;

    ClearPartyAndBoxes();
    GivePartyMon(0, SPECIES_MAGIKARP, 10);
    CreateMon(&mon, SPECIES_MAGIKARP, 5, 0, OTID_STRUCT_PLAYER_ID);
    for (u32 box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (u32 pos = 0; pos < IN_BOX_COUNT; pos++)
            *GetBoxedMonPtr(box, pos) = mon.box;

    gSpecialVar_0x8006 = NOTABLE_TRAINER_BROCK;
    lessonTicks = TimeSelectableCheck(SELECT_PC_MON_HAUNT_LESSON);
    EXPECT(!gSpecialVar_Result);
    gSpecialVar_0x8009 = SPECIES_RATTATA;
    anyFormTicks = TimeSelectableCheck(SELECT_PC_MON_SPECIES_ANY_FORM);
    EXPECT(!gSpecialVar_Result);
    Test_MgbaPrintf("full PC check: lesson %d ticks, any form %d ticks, empty script %d ticks (273 a frame)",
                    lessonTicks, anyFormTicks, TimeSelectableCheck(SELECT_PC_MON_NONE_FOR_TIMING));
    EXPECT_LT(lessonTicks, 3 * 273);
    EXPECT_LT(anyFormTicks, 3 * 273);
    // The last slot is still read after 425 remembered misses.
    CreateMon(&mon, SPECIES_ONIX, 5, 0, OTID_STRUCT_PLAYER_ID);
    *GetBoxedMonPtr(TOTAL_BOXES_COUNT - 1, IN_BOX_COUNT - 1) = mon.box;
    EXPECT(IsLessonSelectable(NOTABLE_TRAINER_BROCK));
    EXPECT(IsAnyFormSelectable(SPECIES_ONIX));
    ClearPartyAndBoxes();
}

#endif // IS_WAYFARER
