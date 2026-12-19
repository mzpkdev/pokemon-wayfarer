SinjohRuins_RegisteelRoom_hns_MapScripts::
	.byte 0

SinjohRuins_RegisteelRoom_EventScript_Registeel::
	lock
	faceplayer
	playmoncry SPECIES_REGISTEEL, CRY_MODE_ENCOUNTER
	waitmoncry
	seteventmon SPECIES_REGISTEEL, 80
	special BattleSetup_StartLegendaryBattle
	waitstate
#if IS_WAYFARER
	legendaryresult FLAG_REST_REGISTEEL_HNS
	goto_if_eq VAR_RESULT, 0, SinjohRuins_RegisteelRoom_EventScript_RegisteelRan
	call_if_eq VAR_RESULT, 2, Common_EventScript_LegendaryResting
#else
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SinjohRuins_RegisteelRoom_EventScript_RegisteelRan
#endif
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_SINJOHRUINS_REGISTEEL
	setflag FLAG_HIDE_SINJOHRUINS_REGISTEEL
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

SinjohRuins_RegisteelRoom_EventScript_RegisteelRan::
	release
	end
