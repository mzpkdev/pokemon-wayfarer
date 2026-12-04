@ Wayfarer's whiteout heal at a Pokémon Center, for every region. Emerald's EventScript_AfterWhiteOutHeal
@ keys the Potions advice on the Rustboro Gym, which only Hoenn's flag bank records, so in Johto and
@ Kanto the advice never ended. Wayfarer ends it once the player beats their own region's first Gym
@ (Falkner, Brock or Roxanne). The special reads no map-relative flag, so one script serves every region.
EventScript_AfterWhiteOutHeal_Wayfarer::
	lockall
	msgbox gText_FirstShouldRestoreMonsHealth
	call EventScript_PkmnCenterNurse_TakeAndHealPkmn
	specialvar VAR_RESULT, WayfarerHasDefeatedOriginFirstGym
	call_if_eq VAR_RESULT, FALSE, EventScript_AfterWhiteOutHealMsgPreFirstBoss
	call_if_eq VAR_RESULT, TRUE, EventScript_AfterWhiteOutHealMsg
	applymovement VAR_LAST_TALKED, Movement_PkmnCenterNurse_Bow
	waitmovement 0
	fadedefaultbgm
	releaseall
	end
