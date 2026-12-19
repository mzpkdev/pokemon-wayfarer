SinjohRuins_RegielekiRoom_hns_MapScripts::
	.byte 0

SinjohRuins_RegielekiRoom_EventScript_Regieleki::
	lock
	faceplayer
	playmoncry SPECIES_REGIELEKI, CRY_MODE_ENCOUNTER
	waitmoncry
	seteventmon SPECIES_REGIELEKI, 80
	special BattleSetup_StartLegendaryBattle
	waitstate
#if IS_WAYFARER
	legendaryresult FLAG_REST_REGIELEKI
	goto_if_eq VAR_RESULT, 0, SinjohRuins_RegielekiRoom_EventScript_RegielekiRan
	call_if_eq VAR_RESULT, 2, Common_EventScript_LegendaryResting
#else
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SinjohRuins_RegielekiRoom_EventScript_RegielekiRan
#endif
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_SINJOHRUINS_REGIELEKI
	setflag FLAG_HIDE_SINJOHRUINS_REGIELEKI
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

SinjohRuins_RegielekiRoom_EventScript_RegielekiRan::
	release
	end
