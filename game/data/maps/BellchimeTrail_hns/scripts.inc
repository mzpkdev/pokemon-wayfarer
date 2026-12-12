BellchimeTrail_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BellchimeTrail_hns_OnTransition
	.byte 0

BellchimeTrail_hns_OnTransition:
#if !IS_WAYFARER
	call BellchimeTrail_EventScript_ShowMortyCameo
#endif
	end

#if !IS_WAYFARER
@ Morty tours Kanto after the player has Morty's badge and has reached Vermilion City,
@ as Chuck does. The cameo stands until the player talks to it, which opens the Dojo seat.
BellchimeTrail_EventScript_ShowMortyCameo::
	goto_if_unset FLAG_VISITED_VERMILION_CITY, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE04_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_HIDE_DOJO_MORTY, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_BELLCHIME_MORTY
	return
#endif


@ Wayfarer retires the HNS leader cameos: haunts take their place, and no Dojo seat opens.
#if !IS_WAYFARER
BellchimeTrail_EventScript_Morty::
	lock
	faceplayer
	msgbox BellchimeTrail_Text_Morty, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HIDE_BELLCHIME_MORTY
	removeobject LOCALID_BELLCHIME_MORTY
	fadescreenswapbuffers FADE_FROM_BLACK
	clearflag FLAG_HIDE_DOJO_MORTY
	release
	end

BellchimeTrail_Text_Morty:
	.string "MORTY: The legendary POKéMON\n"
	.string "did not choose me...\p"
	.string "But that does not mean that I\n"
	.string "have lost out on my future.\p"
	.string "I will continue my training until I\n"
	.string "I discover a new future for me.\p"
	.string "If you seek another battle, find\n"
	.string "me at the FIGHTING DOJO.$"
#endif

EcruteakBellchimeTrail_EventScript_Item_BigMushroom::
	finditem ITEM_BIG_MUSHROOM
	end

EcruteakBellchimeTrail_EventScript_DoorTrigger::
	lock
	opendoor 28, 12
	waitdooranim
	addobject OBJ_EVENT_ID_CAMERA
	removeobject OBJ_EVENT_ID_PLAYER
	closedoor 28, 12
	applymovement OBJ_EVENT_ID_CAMERA, EcruteakBellchimeTrail_Movement_CameraPanUp
	waitmovement 0
	warp MAP_TIN_TOWER_1F_HNS, 1
	release
	end

EcruteakBellchimeTrail_Movement_CameraPanUp::
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	step_end
