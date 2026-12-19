SouthernIsland_Interior_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SouthernIsland_Interior_hns_OnTransition
	.byte 0

SouthernIsland_Interior_hns_OnTransition::
	goto_if_eq VAR_ROAMER_POKEMON_HNS, 0, SouthernIsland_Interior_hns_HideLatias
	removeobject LOCALID_SOUTHERN_ISLAND_INTERIOR_HNS_LATIOS
	setflag FLAG_HIDE_LATIOS
	end
SouthernIsland_Interior_hns_HideLatias::
	removeobject LOCALID_SOUTHERN_ISLAND_INTERIOR_HNS_LATIAS
	setflag FLAG_HIDE_LATIAS
	end

SouthernIsland_Interior_hns_EventScript_Latios::
	lock
	faceplayer
	playmoncry SPECIES_LATIOS, CRY_MODE_ENCOUNTER
	waitmoncry
	seteventmon SPECIES_LATIOS, 50
	special BattleSetup_StartLegendaryBattle
	waitstate
#if IS_WAYFARER
	legendaryresult FLAG_REST_LATIOS_HNS
	goto_if_eq VAR_RESULT, 0, SouthernIsland_Interior_hns_EventScript_LatiosRan
	call_if_eq VAR_RESULT, 2, Common_EventScript_LegendaryResting
#else
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SouthernIsland_Interior_hns_EventScript_LatiosRan
#endif
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_SOUTHERN_ISLAND_INTERIOR_HNS_LATIOS
	setflag FLAG_HIDE_LATIOS
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

SouthernIsland_Interior_hns_EventScript_LatiosRan::
	release
	end


SouthernIsland_Interior_hns_EventScript_Latias::
	lock
	faceplayer
	playmoncry SPECIES_LATIAS, CRY_MODE_ENCOUNTER
	waitmoncry
	seteventmon SPECIES_LATIAS, 50
	special BattleSetup_StartLegendaryBattle
	waitstate
#if IS_WAYFARER
	legendaryresult FLAG_REST_LATIAS_HNS
	goto_if_eq VAR_RESULT, 0, SouthernIsland_Interior_hns_EventScript_LatiasRan
	call_if_eq VAR_RESULT, 2, Common_EventScript_LegendaryResting
#else
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SouthernIsland_Interior_hns_EventScript_LatiasRan
#endif
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_SOUTHERN_ISLAND_INTERIOR_HNS_LATIAS
	setflag FLAG_HIDE_LATIAS
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

SouthernIsland_Interior_hns_EventScript_LatiasRan::
	release
	end
