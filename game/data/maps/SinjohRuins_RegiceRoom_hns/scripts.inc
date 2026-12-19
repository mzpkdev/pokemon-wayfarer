SinjohRuins_RegiceRoom_hns_MapScripts::
	.byte 0

SinjohRuins_RegiceRoom_EventScript_Regice::
	lock
	faceplayer
	playmoncry SPECIES_REGICE, CRY_MODE_ENCOUNTER
	waitmoncry
	seteventmon SPECIES_REGICE, 80
	special BattleSetup_StartLegendaryBattle
	waitstate
#if IS_WAYFARER
	legendaryresult FLAG_REST_REGICE_HNS
	goto_if_eq VAR_RESULT, 0, SinjohRuins_RegiceRoom_EventScript_RegiceRan
	call_if_eq VAR_RESULT, 2, Common_EventScript_LegendaryResting
#else
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SinjohRuins_RegiceRoom_EventScript_RegiceRan
#endif
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_SINJOHRUINS_REGICE
	setflag FLAG_HIDE_SINJOHRUINS_REGICE
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

SinjohRuins_RegiceRoom_EventScript_RegiceRan::
	release
	end

