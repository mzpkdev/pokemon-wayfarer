#include "global.h"
#include "haunt_picks.h"
#include "event_data.h"
#include "item.h"
#include "item_menu.h"
#include "main.h"
#include "overworld.h"
#include "script.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "constants/haunt_item_kinds.h"
#include "constants/items.h"

#if IS_WAYFARER

// notable-haunts.md "Bring me": the closed kind table. Each row keeps to one pocket,
// since the Bag kind screen can't switch pockets.
enum HauntItemKindMatch
{
    HAUNT_KIND_MATCH_POCKET,     // every item of the pocket
    HAUNT_KIND_MATCH_SORT_TYPES, // sortType is one of sortTypes
    HAUNT_KIND_MATCH_ITEMS,      // one of the authored items
};

#define MAX_HAUNT_KIND_SORT_TYPES 2

struct HauntItemKind
{
    const u8 *name;
    const u16 *items; // HAUNT_KIND_MATCH_ITEMS, ITEM_NONE-terminated
    enum Pocket pocket:8;
    enum HauntItemKindMatch match:8;
    enum ItemSortType sortTypes[MAX_HAUNT_KIND_SORT_TYPES]; // ITEM_TYPE_UNCATEGORIZED pads
};

static const u8 sText_KindBerry[] = _("BERRY");
static const u8 sText_KindHealing[] = _("healing item");
static const u8 sText_KindFossil[] = _("fossil");
static const u8 sText_KindStone[] = _("stone");
static const u8 sText_KindPearl[] = _("pearl or shell");
static const u8 sText_KindDrink[] = _("drink");
static const u8 sText_ThatsNotAKind[] = _("That's not a {STR_VAR_1}.{PAUSE_UNTIL_PRESS}");

// Pearls share ITEM_TYPE_SELLABLE with nuggets, mushrooms and stardust.
static const u16 sPearlItems[] = {ITEM_PEARL, ITEM_BIG_PEARL, ITEM_PEARL_STRING, ITEM_SHOAL_SHELL, ITEM_NONE};
// Drinks share ITEM_TYPE_HEALTH_RECOVERY with the potions.
static const u16 sDrinkItems[] = {ITEM_FRESH_WATER, ITEM_SODA_POP, ITEM_LEMONADE, ITEM_MOOMOO_MILK, ITEM_BERRY_JUICE, ITEM_NONE};

static const struct HauntItemKind sHauntItemKinds[HAUNT_ITEM_KIND_COUNT] =
{
    [HAUNT_ITEM_KIND_BERRY] =
    {
        .name = sText_KindBerry,
        .pocket = POCKET_BERRIES,
        .match = HAUNT_KIND_MATCH_POCKET,
    },
    [HAUNT_ITEM_KIND_HEALING] =
    {
        .name = sText_KindHealing,
        .pocket = POCKET_MEDICINE,
        .match = HAUNT_KIND_MATCH_SORT_TYPES,
        .sortTypes = {ITEM_TYPE_HEALTH_RECOVERY},
    },
    [HAUNT_ITEM_KIND_FOSSIL] =
    {
        .name = sText_KindFossil,
        .pocket = POCKET_ITEMS,
        .match = HAUNT_KIND_MATCH_SORT_TYPES,
        .sortTypes = {ITEM_TYPE_FOSSIL},
    },
    [HAUNT_ITEM_KIND_STONE] =
    {
        .name = sText_KindStone,
        .pocket = POCKET_ITEMS,
        .match = HAUNT_KIND_MATCH_SORT_TYPES,
        .sortTypes = {ITEM_TYPE_EVOLUTION_STONE, ITEM_TYPE_SHARD},
    },
    [HAUNT_ITEM_KIND_PEARL] =
    {
        .name = sText_KindPearl,
        .items = sPearlItems,
        .pocket = POCKET_ITEMS,
        .match = HAUNT_KIND_MATCH_ITEMS,
    },
    [HAUNT_ITEM_KIND_DRINK] =
    {
        .name = sText_KindDrink,
        .items = sDrinkItems,
        .pocket = POCKET_MEDICINE,
        .match = HAUNT_KIND_MATCH_ITEMS,
    },
};

static bool32 MatchesKind(const struct HauntItemKind *kind, enum Item itemId)
{
    u32 i;

    switch (kind->match)
    {
    case HAUNT_KIND_MATCH_POCKET:
        return TRUE;
    case HAUNT_KIND_MATCH_SORT_TYPES:
        for (i = 0; i < MAX_HAUNT_KIND_SORT_TYPES; i++)
            if (kind->sortTypes[i] != ITEM_TYPE_UNCATEGORIZED && gItemsInfo[itemId].sortType == kind->sortTypes[i])
                return TRUE;
        return FALSE;
    case HAUNT_KIND_MATCH_ITEMS:
        for (i = 0; kind->items[i] != ITEM_NONE; i++)
            if (kind->items[i] == itemId)
                return TRUE;
        return FALSE;
    }
    return FALSE;
}

bool32 IsItemOfHauntKind(enum Item itemId, u32 kind)
{
    if (kind >= HAUNT_ITEM_KIND_COUNT || itemId == ITEM_NONE || itemId >= ITEMS_COUNT)
        return FALSE;
    if (GetItemPocket(itemId) != sHauntItemKinds[kind].pocket || GetItemImportance(itemId) != 0)
        return FALSE;
    return MatchesKind(&sHauntItemKinds[kind], itemId);
}

enum Pocket GetHauntItemKindPocket(u32 kind)
{
    if (kind >= HAUNT_ITEM_KIND_COUNT)
        return POCKETS_COUNT;
    return sHauntItemKinds[kind].pocket;
}

const u8 *GetHauntItemKindName(u32 kind)
{
    if (kind >= HAUNT_ITEM_KIND_COUNT)
        return NULL;
    return sHauntItemKinds[kind].name;
}

bool32 HasItemOfHauntKind(u32 kind)
{
    struct BagPocket *pocket;
    u32 i;

    if (kind >= HAUNT_ITEM_KIND_COUNT)
        return FALSE;
    pocket = &gBagPockets[sHauntItemKinds[kind].pocket];
    for (i = 0; i < pocket->capacity; i++)
    {
        struct ItemSlot slot = BagPocket_GetSlotData(pocket, i);
        if (slot.quantity != 0 && IsItemOfHauntKind(slot.itemId, kind))
            return TRUE;
    }
    return FALSE;
}

void BufferHauntItemKindRefusal(u32 kind)
{
    const u8 *name = GetHauntItemKindName(kind);

    StringCopy(gStringVar1, name != NULL ? name : gText_EmptyString2);
    StringExpandPlaceholders(gStringVar4, sText_ThatsNotAKind);
}

bool8 HasItemOfKind(void)
{
    return HasItemOfHauntKind(gSpecialVar_0x8005);
}

static void CB2_ChooseItemOfHauntKind(void)
{
    GoToBagMenu(ITEMMENULOCATION_HAUNT_KIND, GetHauntItemKindPocket(gSpecialVar_0x8005), CB2_ReturnToFieldContinueScript);
}

// Resumes the script a frame later, once its waitstate has stopped it.
static void Task_ResumeScript(u8 taskId)
{
    ScriptContext_Enable();
    DestroyTask(taskId);
}

void Bag_ChooseItemOfKind(void)
{
    if (gSpecialVar_0x8005 >= HAUNT_ITEM_KIND_COUNT)
    {
        // An unknown kind has no pocket: answer as a cancel.
        gSpecialVar_ItemId = ITEM_NONE;
        CreateTask(Task_ResumeScript, 1);
        return;
    }
    SetMainCallback2(CB2_ChooseItemOfHauntKind);
}

#endif // IS_WAYFARER
