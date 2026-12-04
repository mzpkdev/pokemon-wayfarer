#include "constants/wayfarer_origin.h"
#include "constants/wayfarer_johto_story.h"

NewBarkTown_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NewBarkTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, NewBarkTown_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0

NewBarkTown_OnFrame::
	map_script_2 VAR_NEWBARK_TOWN_STATE, 6, NewBarkTown_EventScript_ElmCallAfterLeague
	.2byte 0

@ Elm calls only the Johto origin after the League. A visitor hears nothing, but Elm's S.S.
@ ticket is still owed (its own flag, not the lab state).
NewBarkTown_EventScript_ElmCallAfterLeague::
	specialvar VAR_RESULT, WayfarerIsJohtoOrigin
	goto_if_eq VAR_RESULT, FALSE, NewBarkTown_EventScript_ElmCallAfterLeagueSkipped
	lock
	setspeaker NewBarkTown_Text_ElmName
	pokenavcall BlackthornCity_Text_ElmCall
	waitmessage
	delay 30
	setvar VAR_NEWBARK_TOWN_STATE, 7
	setflag FLAG_WAYFARER_JOHTO_ELM_TICKET_OWED
	release
	end

NewBarkTown_EventScript_ElmCallAfterLeagueSkipped::
	setvar VAR_NEWBARK_TOWN_STATE, 7
	setflag FLAG_WAYFARER_JOHTO_ELM_TICKET_OWED
	end

NewBarkTown_Text_ElmName:
	.string "PROF.ELM$"

NewBarkTown_OnTransition::
	@ Every origin can fly back once it has been here, as in Pallet and Littleroot.
	setflag FLAG_VISITED_NEWBARK_TOWN
	@ The static Silver (chapter 1) exists only for the Johto origin, and only while no later
	@ Silver battle has started.
	setvar VAR_0x8004, SILVER_CHAPTER_NEW_BARK
	specialvar VAR_RESULT, WayfarerJohtoSilverAvailable
	call_if_eq VAR_RESULT, FALSE, NewBarkTown_EventScript_HideSilver
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 2, NewBarkTown_Set_TalkToElm
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 4, NewBarkTown_Set_TalkToMom
	end

NewBarkTown_EventScript_HideSilver::
	setflag FLAG_HIDE_SILVER_NEWBARKTOWN
	return

NewBarkTown_Set_TalkToElm::
	call_if_eq VAR_RESULT, TRUE, NewBarkTown_EventScript_ShowSilver
	setobjectxyperm LOCALID_LASS, 0, 11
	callnative SetTimeBasedEncounters
	end

NewBarkTown_EventScript_ShowSilver::
	clearflag FLAG_HIDE_SILVER_NEWBARKTOWN
	return

NewBarkTown_Set_TalkToMom::
	setobjectxyperm LOCALID_LASS, 0, 11
	callnative SetTimeBasedEncounters
	end

NewBarkTown_EventScript_LabSign::
	msgbox NewBarkTown_Text_LabSign, MSGBOX_SIGN
	end

NewBarkTown_EventScript_TownSign::
	msgbox NewBarkTown_Text_Sign, MSGBOX_SIGN
	closemessage
	end


NewBarkTown_EventScript_Lass::
#if IS_WAYFARER
	setvar VAR_0x8004, ORIGIN_SCENE_JOHTO_HOUSEHOLD
	specialvar VAR_RESULT, WayfarerDispatchOriginScene
	goto_if_eq VAR_RESULT, ORIGIN_SCENE_AUTHORED, NewBarkTown_EventScript_AuthoredEnd
	goto_if_eq VAR_RESULT, ORIGIN_SCENE_VISITOR, NewBarkTown_EventScript_VisitorLass
#endif
	lock
	faceplayer
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 2, NewBarkTown_EventScript_LassState2
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 3, NewBarkTown_EventScript_LassState3
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 4, NewBarkTown_EventScript_LassState4
	msgbox NewBarkTown_Text_LassState5, MSGBOX_DEFAULT
	closemessage
	release
	end
	
NewBarkTown_EventScript_LassState2::
	playse SE_PIN
	applymovement LOCALID_LASS, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LASS
	faceplayer
	waitmovement 0
	msgbox NewBarkTown_Text_LassState2, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_EventScript_LassState3::
	msgbox NewBarkTown_Text_LassState3, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_EventScript_LassState4::
	playse SE_PIN
	applymovement LOCALID_LASS, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LASS
	faceplayer
	waitmovement 0
	msgbox NewBarkTown_Text_LassState4, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_EventScript_Wooper::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WOOPER, CRY_MODE_NORMAL
	msgbox NewBarkTown_Text_Wooper, MSGBOX_DEFAULT
	waitmoncry
	release
	end

NewBarkTown_EventScript_LeaveTrigger::
	lock
	call_if_eq VAR_NEWBARK_TOWN_STATE, 2, NewBarkTown_EventScript_LeaveTriggersState2
	call_if_eq VAR_NEWBARK_TOWN_STATE, 4, NewBarkTown_EventScript_LeaveTriggersState4
	applymovement OBJ_EVENT_ID_PLAYER, OldaleTown_Movement_PlayerStepBack
	waitmovement 0
	release
	end

NewBarkTown_EventScript_LeaveTriggersState2::
	playse SE_PIN
	applymovement LOCALID_LASS, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LASS
	applymovement LOCALID_LASS, NewBarkTown_Movement_FaceDown
	waitmovement 0
	msgbox NewBarkTown_Text_LassState2, MSGBOX_DEFAULT
	closemessage
	return

NewBarkTown_EventScript_LeaveTriggersState4::
	playse SE_PIN
	applymovement LOCALID_LASS, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_LASS
	applymovement LOCALID_LASS, NewBarkTown_Movement_FaceDown
	waitmovement 0
	msgbox NewBarkTown_Text_LassState4, MSGBOX_DEFAULT
	closemessage
	return 



NewBarkTown_EventScript_FatMan::
	lock
	faceplayer
#if IS_WAYFARER
	@ "Yo, {PLAYER}!" is a neighbour's greeting: a visitor (any origin but New Bark) gets the stranger's line at every state.
	setvar VAR_0x8004, ORIGIN_SCENE_JOHTO_HOUSEHOLD
	specialvar VAR_RESULT, WayfarerDispatchOriginScene
	goto_if_eq VAR_RESULT, ORIGIN_SCENE_AUTHORED, NewBarkTown_EventScript_AuthoredEnd
	goto_if_eq VAR_RESULT, ORIGIN_SCENE_VISITOR, NewBarkTown_EventScript_VisitorFatMan
#endif
	goto_if_eq VAR_NEWBARK_TOWN_STATE, 2, NewBarkTown_EventScript_FatManState2
	msgbox NewBarkTown_Text_FatManState3, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_EventScript_FatManState2::
#if IS_WAYFARER
	setvar VAR_0x8004, ORIGIN_SCENE_JOHTO_HOUSEHOLD
	specialvar VAR_RESULT, WayfarerDispatchOriginScene
	goto_if_eq VAR_RESULT, ORIGIN_SCENE_AUTHORED, NewBarkTown_EventScript_AuthoredEnd
	goto_if_eq VAR_RESULT, ORIGIN_SCENE_VISITOR, NewBarkTown_EventScript_VisitorFatMan
#endif
	msgbox NewBarkTown_Text_FatManState2, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_EventScript_Silver::
	lock
	msgbox NewBarkTown_Text_Silver1, MSGBOX_DEFAULT
	delay 60
	playse SE_PIN
	applymovement LOCALID_SILVER, Common_Movement_ExclamationMark
	faceplayer
	waitmovement 0
	msgbox NewBarkTown_Text_Silver2, MSGBOX_DEFAULT
	playse SE_BANG
	applymovement LOCALID_SILVER, NewBarkTown_Movement_SilverPushesPlayer
	applymovement OBJ_EVENT_ID_PLAYER, NewBarkTown_Movement_PlayerPushedBySilver
	waitmovement 0
	applymovement LOCALID_SILVER, Common_Movement_FaceOriginalDirection
	waitmovement 0
	waitmovement 0
	release
	end


NewBarkTown_EventScript_Door::
	msgbox NewBarkTown_Text_Door, MSGBOX_SIGN
	end

NewBarkTown_EventScript_TestMan1::
	givebp 4
	msgbox BattleFrontier_Text_ObtainedXBattlePoints, MSGBOX_GETPOINTS
	end

NewBarkTown_EventScript_TestMan2::
	setvar VAR_NEWBARK_TOWN_STATE, 4
	setflag FLAG_HIDE_MOMS_FRIEND
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_START_NUZLOCKE
	setflag FLAG_HIDE_SILVER_NEWBARKTOWN
	end

NewBarkTown_EventScript_TestMan3::
	setvar VAR_NEWBARK_TOWN_STATE, 5
	
	clearflag FLAG_COMPLETED_AERODACTYL_PUZZLE
	clearflag FLAG_COMPLETED_HOOH_PUZZLE
	clearflag FLAG_COMPLETED_KABUTO_PUZZLE
	clearflag FLAG_COMPLETED_OMANYTE_PUZZLE
	end

NewBarkTown_Movement_SilverPushesPlayer:
	walk_fast_left
	walk_fast_left
	walk_fast_down
	face_down
	lock_facing_direction
	unlock_facing_direction
	walk_fast_up
	walk_fast_right
	walk_fast_right
	step_end


NewBarkTown_Movement_PlayerPushedBySilver:
	walk_fast_left
	face_up
	walk_fast_down
	face_up
	lock_facing_direction
	jump_2_down
	unlock_facing_direction
	face_down
	step_end

	


NewBarkTown_Movement_FaceDown:
	face_down
	step_end

NewBarkTown_Text_LabSign:
	.string "PROF.ELM'S LAB$"

NewBarkTown_Text_Door:
	.string "The door is locked.$"

NewBarkTown_Text_Wooper:
	.string "WOOPER: Woooooop.$"

NewBarkTown_Text_FatManState2:
	.string "Wow, your POKéGEAR is impressive!\n"
	.string "Did your mom get it for you?$"

NewBarkTown_Text_FatManState3:
	.string "Yo, {PLAYER}!\p"
	.string "I hear PROF.ELM discovered\n"
	.string "some new POKéMON.$"

NewBarkTown_Text_LassState2:
	.string "Wait, {PLAYER}!\p"
	.string "It's dangerous to go out\n"
	.string "without a POKéMON!\p"
	.string "Wild POKéMON jump out of the grass\n"
	.string "on the way to the next town.$"

NewBarkTown_Text_LassState3:
	.string "Oh! Your POKéMON is adorable!\n"
	.string "I wish I had one!$"

NewBarkTown_Text_LassState4:
	.string "Hi, {PLAYER}! Leaving again?\p"
	.string "You should tell your mom if\n"
	.string "you are leaving.$"

NewBarkTown_Text_LassState5:
	.string "Call your mom on your POKéGEAR\n"
	.string "to let her know how you're doing.$\p"

NewBarkTown_Text_Silver1:
	.string ". . .\p"
	.string "So this is the famous ELM\n"
	.string "POKéMON LAB…$"

NewBarkTown_Text_Silver2:
	.string "…What are you staring at?$"

NewBarkTown_Text_Sign:
	.string "NEW BARK TOWN\p"
	.string "The Town Where the Winds of\n"
	.string "a New Beginning Blow$"

NewBarkTown_EventScript_PlayersHouseMailbox::
#if IS_WAYFARER
	setvar VAR_0x8004, ORIGIN_SCENE_JOHTO_HOUSEHOLD
	specialvar VAR_RESULT, WayfarerDispatchOriginScene
	goto_if_eq VAR_RESULT, ORIGIN_SCENE_AUTHORED, NewBarkTown_EventScript_AuthoredEnd
	goto_if_eq VAR_RESULT, ORIGIN_SCENE_VISITOR, NewBarkTown_EventScript_VisitorHouseMailbox
#endif
	msgbox NewBarkTown_Text_PlayersHouse, MSGBOX_SIGN
	end

NewBarkTown_EventScript_ElmsHouseMailbox::
	msgbox NewBarkTown_Text_ElmsHouse, MSGBOX_SIGN
	end

NewBarkTown_Text_PlayersHouse:
	.string "{PLAYER}'S HOUSE$"

NewBarkTown_Text_ElmsHouse:
	.string "PROF.ELM'S HOUSE$"


#if IS_WAYFARER
NewBarkTown_EventScript_VisitorLass::
	lock
	faceplayer
	msgbox NewBarkTown_Text_VisitorLass, MSGBOX_DEFAULT
	release
	end
NewBarkTown_Text_VisitorLass:
	.string "PROF.ELM studies POKéMON\n"
	.string "in the lab over there.\p"
	.string "He likes meeting trainers\n"
	.string "from other towns.$"
#endif

#if IS_WAYFARER
NewBarkTown_EventScript_AuthoredEnd::
	releaseall
	end
#endif

#if IS_WAYFARER
NewBarkTown_EventScript_VisitorFatMan::
	msgbox NewBarkTown_Text_VisitorFatMan, MSGBOX_DEFAULT
	closemessage
	release
	end
NewBarkTown_EventScript_VisitorHouseMailbox::
	msgbox NewBarkTown_Text_VisitorHouse, MSGBOX_SIGN
	end
NewBarkTown_Text_VisitorFatMan:
	.string "A POKéGEAR comes in handy\n"
	.string "when you're traveling.\p"
	.string "You can check the map and\n"
	.string "keep in touch with friends.$"
NewBarkTown_Text_VisitorHouse:
	.string "A NEW BARK TOWN RESIDENT'S HOUSE$"
#endif
