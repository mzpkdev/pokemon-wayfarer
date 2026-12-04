#ifndef GUARD_OPTION_MENU_H
#define GUARD_OPTION_MENU_H

void CB2_InitOptionMenu(void);

#if TESTING
// The BATTLE OPTIONS tab's rows, for test/battle_speed.c.
u32 OptionMenu_GetBattleItemCount(void);
const u8 *OptionMenu_GetBattleItemName(u32 index);
u32 OptionMenu_GetBattleItemChoiceCount(u32 index);
#endif

#endif // GUARD_OPTION_MENU_H
