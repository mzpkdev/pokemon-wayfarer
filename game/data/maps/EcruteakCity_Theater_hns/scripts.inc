#include "constants/wayfarer_johto_story.h"

EcruteakCity_Theater_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakCity_Theater_OnTransition
	.byte 0
EcruteakCity_Theater_OnTransition::
	call_if_eq VAR_ECRUTEAK_CITY_THEATER, 1, EcruteakCity_Theater_MapScript_SetRocketSceneActive
	call_if_eq VAR_WAYFARER_JOHTO_KIMONO_CEREMONY_STATE, KIMONO_CEREMONY_RESOLVED, EcruteakCity_Theater_MapScript_SetKimonoMovement
	end

EcruteakCity_Theater_MapScript_SetRocketSceneActive::
	setobjectxyperm LOCALID_ECRUTEAK_ZUKI, 10, 2
	setobjectmovementtype LOCALID_ECRUTEAK_ROCKET, MOVEMENT_TYPE_TOWER_BEAM
	return

EcruteakCity_Theater_MapScript_SetKimonoMovement::
	setobjectmovementtype LOCALID_ECRUTEAK_ZUKI, MOVEMENT_TYPE_ROTATE_CLOCKWISE
	setobjectmovementtype LOCALID_ECRUTEAK_NAOKO, MOVEMENT_TYPE_ROTATE_CLOCKWISE
	setobjectmovementtype LOCALID_ECRUTEAK_MIKI, MOVEMENT_TYPE_ROTATE_CLOCKWISE
	setobjectmovementtype LOCALID_ECRUTEAK_SAYO, MOVEMENT_TYPE_ROTATE_COUNTERCLOCKWISE
	setobjectmovementtype LOCALID_ECRUTEAK_KUNI, MOVEMENT_TYPE_ROTATE_COUNTERCLOCKWISE
	setobjectmovementtype LOCALID_ECRUTEAK_SISTER, MOVEMENT_TYPE_ROTATE_CLOCKWISE
	return

EcruteakCity_Theater_EventScript_RocketEventTrigger::
	lockall
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	delay 60
	turnobject LOCALID_ECRUTEAK_ROCKET, DIR_NORTH
	special SpawnCameraObject
	applymovement OBJ_EVENT_ID_CAMERA, EcruteakCity_Theater_Movement_CameraPanUp
	waitmovement 0
	msgbox EcruteakCity_Theater_Text_Rocket1, MSGBOX_DEFAULT
	closemessage
	msgbox EcruteakCity_Theater_Text_KimonoRocket1, MSGBOX_DEFAULT
	closemessage
	msgbox EcruteakCity_Theater_Text_Rocket2, MSGBOX_DEFAULT
	applymovement LOCALID_ECRUTEAK_ZUKI, EcruteakCity_Theater_Movement_KimonoGirlMoveBack
	waitmovement 0
	msgbox EcruteakCity_Theater_Text_Rocket3, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ECRUTEAK_ROCKET, EcruteakCity_Theater_Movement_RocketDance
	delay 50
	applymovement OBJ_EVENT_ID_CAMERA, EcruteakCity_Theater_Movement_CameraPanDown
	waitmovement 0
	special RemoveCameraObject
	setobjectmovementtype LOCALID_ECRUTEAK_ROCKET, MOVEMENT_TYPE_TOWER_BEAM
	setobjectxyperm LOCALID_ECRUTEAK_ZUKI, 10, 2
	setvar VAR_ECRUTEAK_CITY_THEATER, 1
	releaseall
	end

EcruteakCity_Theater_Movement_RocketDance:
	walk_in_place_down
	delay_2
	walk_in_place_right
	delay_2
	face_up
	delay_2
	face_left
	delay_8
	walk_in_place_down
	delay_2
	walk_in_place_left
	delay_2
	face_up
	delay_8
	face_right
	step_end

EcruteakCity_Theater_Movement_CameraPanUp:
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	step_end

EcruteakCity_Theater_Movement_CameraPanDown:
	slide_down
	slide_down
	slide_down
	slide_down
	slide_down
	slide_down
	slide_down
	slide_down
	slide_down
	slide_down
	slide_down
	slide_down
	step_end

EcruteakCity_Theater_Movement_KimonoGirlMoveBack:
	lock_facing_direction
	walk_up
	unlock_facing_direction
	step_end

EcruteakCity_Theater_Text_Rocket1:
	.string "ROCKET: Stop dancing such a serious\n"
	.string "dance! Show me something like\l"
	.string "a hula dance!$"

EcruteakCity_Theater_Text_KimonoRocket1:
	.string "KIMONO GIRL: ...You mustn't push\n"
	.string "such a request on me.$"

EcruteakCity_Theater_Text_Rocket2:
	.string "ROCKET: Huh?\p"
	.string "Are you telling me you don't\n"
	.string "respect what the customer\l"
	.string "wants?$"

EcruteakCity_Theater_Text_Rocket3:
	.string "Well, then I'll show you how\n"
	.string "to dance. I'll show you a\l"
	.string "great one.\p"
	.string "Wahahaha!$"

EcruteakCity_Theater_EventScript_Rocket::
	lock
	faceplayer
	msgbox EcruteakCity_Theater_Text_RocketSeen, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_33_HNS, EcruteakCity_Theater_Text_RocketBeaten
	msgbox EcruteakCity_Theater_Text_RocketAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ECRUTEAK_ROCKET, EcruteakCity_Theater_Movement_RocketLeave
	waitmovement 0
	setflag FLAG_HIDE_ECRUTEAK_ROCKET
	removeobject LOCALID_ECRUTEAK_ROCKET
	call_if_eq VAR_FACING, DIR_EAST, EcruteakCity_Theater_EventScript_PostRocketLeft
	call_if_eq VAR_FACING, DIR_WEST, EcruteakCity_Theater_EventScript_PostRocketRight
	call_if_eq VAR_FACING, DIR_SOUTH, EcruteakCity_Theater_EventScript_PostRocketTop
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	msgbox EcruteakCity_Theater_Text_KimonoRocket3, MSGBOX_DEFAULT
	closemessage	
	setvar VAR_ECRUTEAK_CITY_THEATER, 2
	release
	end
	
EcruteakCity_Theater_EventScript_PostRocketLeft::
	applymovement LOCALID_ECRUTEAK_ZUKI, Common_Movement_WalkLeft1
	waitmovement 0
	applymovement LOCALID_ECRUTEAK_ZUKI, Common_Movement_WalkDown1
	waitmovement 0
	return

EcruteakCity_Theater_EventScript_PostRocketRight::
	applymovement LOCALID_ECRUTEAK_ZUKI, Common_Movement_WalkRight1
	waitmovement 0
	applymovement LOCALID_ECRUTEAK_ZUKI, Common_Movement_WalkDown1
	waitmovement 0
	return

EcruteakCity_Theater_EventScript_PostRocketTop::
	turnobject LOCALID_ECRUTEAK_ZUKI, DIR_SOUTH
	return

EcruteakCity_Theater_Movement_RocketLeave:
	jump_2_down
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

EcruteakCity_Theater_Text_RocketSeen:
	.string "Huh? Who are you?\n"
	.string "You dare to get in my way?$"

EcruteakCity_Theater_Text_RocketBeaten:
	.string "Oh, no!\n"
	.string "You make me look like a\l"
	.string "villain!$"

EcruteakCity_Theater_Text_RocketAfter:
	.string "Oops! I have an important mission!\n"
	.string "If they find out I was wasting\l"
	.string "time here, they'll make me start\l"
	.string "over as the lowest ROCKET GRUNT!\p"
	.string "I better leave now!$"

EcruteakCity_Theater_Text_KimonoRocket3:
	.string "You must be {PLAYER},\n"
	.string "correct? That was indeed\l"
	.string "excellent.\p"
	.string "Kind and strong... Good at\n"
	.string "raising POKéMON as well...\p"
	.string "That person does know what\n"
	.string "to look for in people...\p"
	.string "Ohoho! That was just me\n"
	.string "talking to myself.\l"
	.string "Never mind.$"


EcruteakCity_Theater_EventScript_KimonoGirl::
	lock
	faceplayer
	goto_if_eq VAR_WAYFARER_JOHTO_KIMONO_CEREMONY_STATE, KIMONO_CEREMONY_STARTED, EcruteakCity_Theater_EventScript_KimonoGirlDuringEvent
	msgbox EcruteakCity_Theater_Text_KimonoDone, MSGBOX_DEFAULT
	closemessage
	release
	end
EcruteakCity_Theater_EventScript_KimonoGirlDuringEvent::
	msgbox EcruteakCity_Theater_Text_KimonoGirlsBeforeBattle, MSGBOX_DEFAULT
	closemessage
	release
	end


@ Zuki's conversation. The trial is offered when the Rocket is beaten and the branch's Wing, the
@ resolved Radio Tower and TR all hold; otherwise she says what is still missing. Once the trial
@ has started she keeps offering it, and the Kimono Girls stay on stage.
EcruteakCity_Theater_EventScript_Zuki::
	lock
	faceplayer
	goto_if_ge VAR_WAYFARER_JOHTO_KIMONO_CEREMONY_STATE, KIMONO_CEREMONY_DONE, EcruteakCity_Theater_EventScript_ZukiAfterLegendary
	goto_if_eq VAR_ECRUTEAK_CITY_THEATER, 1, EcruteakCity_Theater_EventScript_ZukiDuringRocket
	specialvar VAR_RESULT, WayfarerJohtoKimonoMissing
	goto_if_ne VAR_RESULT, 0, EcruteakCity_Theater_EventScript_ZukiExplains
	goto_if_lt VAR_ECRUTEAK_CITY_THEATER, 2, EcruteakCity_Theater_EventScript_ZukiExplains
	goto_if_ge VAR_WAYFARER_JOHTO_KIMONO_CEREMONY_STATE, KIMONO_CEREMONY_STARTED, EcruteakCity_Theater_EventScript_ZukiBattle
	goto EcruteakCity_Theater_EventScript_LegendaryCutscene

@ What the Kimono Girls test, and what the player still lacks.
EcruteakCity_Theater_EventScript_ZukiExplains::
	call_if_eq VAR_LUGIA_OR_HOOH, 0, EcruteakCity_Theater_EventScript_ZukiNoBranch
	call_if_ne VAR_LUGIA_OR_HOOH, 0, EcruteakCity_Theater_EventScript_ZukiBranch
	specialvar VAR_RESULT, WayfarerJohtoKimonoMissing
	goto_if_eq VAR_RESULT, KIMONO_MISSING_WING, EcruteakCity_Theater_EventScript_ZukiNeedsWing
	goto_if_eq VAR_RESULT, KIMONO_MISSING_TR, EcruteakCity_Theater_EventScript_ZukiNeedsTr
	goto_if_eq VAR_RESULT, KIMONO_MISSING_BOTH, EcruteakCity_Theater_EventScript_ZukiNeedsBoth
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_ZukiNoBranch::
	msgbox EcruteakCity_Theater_Text_ZukiTestsNoBranch, MSGBOX_DEFAULT
	return

EcruteakCity_Theater_EventScript_ZukiBranch::
	call_if_eq VAR_LUGIA_OR_HOOH, 1, EcruteakCity_Theater_EventScript_LugiaBuffer
	call_if_eq VAR_LUGIA_OR_HOOH, 2, EcruteakCity_Theater_EventScript_HoohBuffer
	msgbox EcruteakCity_Theater_Text_ZukiTests, MSGBOX_DEFAULT
	return

EcruteakCity_Theater_EventScript_ZukiNeedsWing::
	msgbox EcruteakCity_Theater_Text_ZukiNeedsWing, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_ZukiNeedsTr::
	msgbox EcruteakCity_Theater_Text_ZukiNeedsTr, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_ZukiNeedsBoth::
	msgbox EcruteakCity_Theater_Text_ZukiNeedsBoth, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_ZukiAfterLegendary::
	msgbox EcruteakCity_Theater_Text_ZukiAfterAll, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_ZukiDuringRocket::
	msgbox EcruteakCity_Theater_Text_KimonoGirlBeaten, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_Text_ZukiTestsNoBranch:
	.string "The KIMONO GIRLS test Trainers\n"
	.string "worthy of the legendary POKéMON.\p"
	.string "BAOBA, at the farm on ROUTE 39,\n"
	.string "can tell you about it.$"

EcruteakCity_Theater_Text_ZukiTests:
	.string "The KIMONO GIRLS test Trainers\n"
	.string "worthy of {STR_VAR_1}.$"

EcruteakCity_Theater_Text_ZukiNeedsWing:
	.string "You still need the WING that the\n"
	.string "Director of the RADIO TOWER holds.$"

EcruteakCity_Theater_Text_ZukiNeedsTr:
	.string "You already carry the WING.\n"
	.string "What you lack is more experience\l"
	.string "as a Trainer.$"

EcruteakCity_Theater_Text_ZukiNeedsBoth:
	.string "You need the WING that the\n"
	.string "Director of the RADIO TOWER holds,\l"
	.string "and more experience as a Trainer.$"

EcruteakCity_Theater_EventScript_SurfGuy::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_SURF, EcruteakCity_Theater_EventScript_SurfGuyAfter
	goto_if_lt VAR_ECRUTEAK_CITY_THEATER, 2, EcruteakCity_Theater_EventScript_SurfGuyDuringRocket
	goto EcruteakCity_Theater_EventScript_SurfGuy_GiveSurf

EcruteakCity_Theater_EventScript_SurfGuyAfter::
	msgbox EcruteakCity_Theater_Text_SurfGuyAfter, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_SurfGuy_GiveSurf::
	msgbox EcruteakCity_Theater_Text_SurfGuyGiveSurf, MSGBOX_DEFAULT
	call EcruteakCity_Theater_EventScript_TryGiveSurf
	goto_if_eq VAR_RESULT, FALSE, EcruteakCity_Theater_EventScript_SurfGuyBagFull
	closemessage
	call EcruteakCity_Theater_EventScript_SurfGivenAfterRocket
	release
	end

@ Gives HM SURF, or, when the player already holds it (WALLY's father in PETALBURG), says so: either way
@ his thanks is done. VAR_RESULT is FALSE only when a full Bag refused it.
EcruteakCity_Theater_EventScript_TryGiveSurf::
	checkitem ITEM_HM_SURF
	goto_if_eq VAR_RESULT, TRUE, EcruteakCity_Theater_EventScript_SurfAlreadyOwned
	giveitem ITEM_HM_SURF
	goto_if_ne VAR_RESULT, FALSE, EcruteakCity_Theater_EventScript_SurfGiven
	return

EcruteakCity_Theater_EventScript_SurfGiven::
	setflag FLAG_RECEIVED_HM_SURF
	msgbox EcruteakCity_Theater_Text_SurfGuyGaveSurf
	setvar VAR_RESULT, TRUE
	return

EcruteakCity_Theater_EventScript_SurfAlreadyOwned::
	bufferitemname STR_VAR_2, ITEM_HM_SURF
	msgbox gText_AlreadyHaveThatItem, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_HM_SURF
	setvar VAR_RESULT, TRUE
	return

@ HM Surf is the Theater Rocket's last step: the Surf state moves 2 -> 3 and
@ nothing else, so a talk that finds the Rocket in any other state, or the
@ ceremony further along, never changes it.
EcruteakCity_Theater_EventScript_SurfGivenAfterRocket::
	goto_if_ne VAR_ECRUTEAK_CITY_THEATER, 2, EcruteakCity_Theater_EventScript_SurfGivenAfterRocketDone
	setvar VAR_ECRUTEAK_CITY_THEATER, 3
EcruteakCity_Theater_EventScript_SurfGivenAfterRocketDone::
	return

@ A full Bag leaves Surf with him: his conversation offers it again.
EcruteakCity_Theater_EventScript_TriggerSurfGuyBagFull::
	call Common_EventScript_BagIsFull
	closemessage
	applymovement LOCALID_SURF_GUY, EcruteakCity_Theater_Movement_SurfGuy2
	waitmovement 0
	release
	end

EcruteakCity_Theater_EventScript_SurfGuyBagFull::
	call Common_EventScript_BagIsFull
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_SurfGuyDuringRocket::
	msgbox EcruteakCity_Theater_Text_SurfGuyRocket, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_TriggerSurfGuy::
	lock
	applymovement LOCALID_SURF_GUY, EcruteakCity_Theater_Movement_SurfGuy1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	msgbox EcruteakCity_Theater_Text_SurfGuyGiveSurf, MSGBOX_DEFAULT
	call EcruteakCity_Theater_EventScript_TryGiveSurf
	goto_if_eq VAR_RESULT, FALSE, EcruteakCity_Theater_EventScript_TriggerSurfGuyBagFull
	closemessage
	call EcruteakCity_Theater_EventScript_SurfGivenAfterRocket
	applymovement LOCALID_SURF_GUY, EcruteakCity_Theater_Movement_SurfGuy2
	waitmovement 0 
	release
	end

EcruteakCity_Theater_EventScript_Psyduck::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PSYDUCK, CRY_MODE_NORMAL
	msgbox EcruteakCity_Theater_Text_Psyduck, MSGBOX_DEFAULT
	waitmoncry
	release
	end


EcruteakCity_Theater_EventScript_Boy::
	lock
	faceplayer
	goto_if_eq VAR_ECRUTEAK_CITY_THEATER, 1, EcruteakCity_Theater_EventScript_BoyDuringRocket
	msgbox EcruteakCity_Theater_Text_Boy, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_BoyDuringRocket::
	msgbox EcruteakCity_Theater_Text_BoyBefore, MSGBOX_DEFAULT
	closemessage
	release
	end


EcruteakCity_Theater_EventScript_Granny::
	lock
	faceplayer
	goto_if_eq VAR_ECRUTEAK_CITY_THEATER, 1, EcruteakCity_Theater_EventScript_GrannyDuringRocket
	msgbox EcruteakCity_Theater_Text_Granny, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_GrannyDuringRocket::
	msgbox EcruteakCity_Theater_Text_GrannyBefore, MSGBOX_DEFAULT
	closemessage
	release
	end


EcruteakCity_Theater_EventScript_Gramps::
	lock
	faceplayer
	goto_if_eq VAR_ECRUTEAK_CITY_THEATER, 1, EcruteakCity_Theater_EventScript_GrampsDuringRocket
	msgbox EcruteakCity_Theater_Text_Gramps, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_GrampsDuringRocket::
	msgbox EcruteakCity_Theater_Text_GrampsBefore, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_Girl::
	lock
	faceplayer
	goto_if_eq VAR_ECRUTEAK_CITY_THEATER, 1, EcruteakCity_Theater_EventScript_GirlDuringRocket
	msgbox EcruteakCity_Theater_Text_Girl, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_GirlDuringRocket::
	msgbox EcruteakCity_Theater_Text_GirlBefore, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_FancyPanel::
	lock
	msgbox EcruteakCity_Theater_Text_FancyPanel, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_Movement_SurfGuy1:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

EcruteakCity_Theater_Movement_SurfGuy2:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

EcruteakCity_Theater_Text_SurfGuyRocket:
	.string "What's the deal with that\n"
	.string "Team Rocket Grunt, messing\l"
	.string "with that KIMONO GIRL?\p"
	.string "You are a Trainer, right?\n"
	.string "Please help her!$"

EcruteakCity_Theater_Text_SurfGuyGiveSurf:
	.string "Wonderful! You were so\n"
	.string "courageous for your age!\p"
	.string "It was a rare sight to see!\n"
	.string "I want you to have this.\p"
	.string "Don't be shy--take it!$"

EcruteakCity_Theater_Text_SurfGuyGaveSurf:
	.string "That's SURF.\n"
	.string "It's a move that lets POKéMON\l"
	.string "swim across water with ease.$"

EcruteakCity_Theater_Text_SurfGuyAfter:
	.string "Not only are the KIMONO GIRLS\n"
	.string "great dancers, they're also\l"
	.string "skilled at POKéMON.\p"
	.string "But they battle only for good\n"
	.string "reasons.\p"
	.string "I don't know if you could beat\n"
	.string "them if they showed their skill...$"

EcruteakCity_Theater_Text_Psyduck:
	.string "PSYDUCK: Dau dau!$"

EcruteakCity_Theater_Text_BoyBefore:
	.string "Eeeeek!$"

EcruteakCity_Theater_Text_Boy:
	.string "I was supposed to be the hero...!\n"
	.string "So much for getting close to\l"
	.string "a KIMONO GIRL!$"

EcruteakCity_Theater_Text_Granny:
	.string "That man's always with his\n"
	.string "PSYDUCK.\p"
	.string "Says he wants a POKéMON that\n"
	.string "can SURF and dance.\p"
	.string "Is he trying to make a POKéMON\n"
	.string "that stars in synchronized\l"
	.string "swimming?$"

EcruteakCity_Theater_Text_GrannyBefore:
	.string "Oh... Ouch...!\n"
	.string "This stomachache!\p"
	.string "I wouldn't let this guy act like\n"
	.string "that if not for this pain...!$"

EcruteakCity_Theater_Text_Gramps:
	.string "The KIMONO GIRLS are so\n"
	.string "beautiful...\p"
	.string "But they have to go through\n"
	.string "rigorous training.\p"
	.string "And they have to learn to follow\n"
	.string "customs before appearing in\l"
	.string "public.\p"
	.string "But if you love something,\n"
	.string "anything is possible.$"

EcruteakCity_Theater_Text_GrampsBefore:
	.string "Oh... Ouch...!\n"
	.string "This back pain!\p"
	.string "I wouldn't let this guy act like\n"
	.string "that if not for this pain...!$"

EcruteakCity_Theater_Text_Girl:
	.string "The KIMONO GIRLS are my big\n"
	.string "sisters! I'll be like them one\l"
	.string "day!$"

EcruteakCity_Theater_Text_GirlBefore:
	.string "I like that funny dance!$"

EcruteakCity_Theater_Text_FancyPanel:
	.string "It's a fancy panel that's\n"
	.string "decorated with flowers.$"

EcruteakCity_Theater_Movement_KimonoSpin:
	face_right
	delay_8
	face_up
	delay_8
	face_left
	delay_8
	face_down
	delay_8
	face_right
	delay_8
	face_up
	delay_8
	face_left
	delay_8
	face_down
	step_end

EcruteakCity_Theater_EventScript_LugiaBuffer::
	bufferspeciesname STR_VAR_1, SPECIES_LUGIA
	return
EcruteakCity_Theater_EventScript_HoohBuffer::
	bufferspeciesname STR_VAR_1, SPECIES_HO_OH
	return
EcruteakCity_Theater_EventScript_LegendaryCutscene::
	call_if_eq VAR_LUGIA_OR_HOOH, 1, EcruteakCity_Theater_EventScript_LugiaBuffer
	call_if_eq VAR_LUGIA_OR_HOOH, 2, EcruteakCity_Theater_EventScript_HoohBuffer 
	msgbox EcruteakCity_Theater_Text_ZukiWelcome, MSGBOX_DEFAULT
	@ The Mystery Egg's journey is Zuki's memory only for a Johto-origin player whose egg Elm took.
	specialvar VAR_RESULT, WayfarerIsJohtoOrigin
	goto_if_eq VAR_RESULT, FALSE, EcruteakCity_Theater_EventScript_ZukiFirstMeeting
	@ "I met you previously in VIOLET CITY" recalls the Violet Kimono Girl's scene, not the lab.
	goto_if_ne VAR_VIOLET_CITY_KIMONO_GIRL, 2, EcruteakCity_Theater_EventScript_ZukiFirstMeeting
	msgbox EcruteakCity_Theater_Text_ZukiMetInVioletEgg, MSGBOX_DEFAULT
	msgbox EcruteakCity_Theater_Text_ZukiBringBack, MSGBOX_DEFAULT
	msgbox EcruteakCity_Theater_Text_ZukiEggPassed, MSGBOX_DEFAULT
	goto EcruteakCity_Theater_EventScript_ZukiPure
EcruteakCity_Theater_EventScript_ZukiFirstMeeting::
	msgbox EcruteakCity_Theater_Text_ZukiFirstMeeting, MSGBOX_DEFAULT
	msgbox EcruteakCity_Theater_Text_ZukiBringBack, MSGBOX_DEFAULT
EcruteakCity_Theater_EventScript_ZukiPure::
	msgbox EcruteakCity_Theater_Text_ZukiPure, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_M_PETAL_DANCE
	@ The Kimono Girls appear for the trial and stay afterwards.
	clearflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_KIMONOS
	addobject LOCALID_ECRUTEAK_NAOKO
	addobject LOCALID_ECRUTEAK_MIKI
	addobject LOCALID_ECRUTEAK_SAYO
	addobject LOCALID_ECRUTEAK_KUNI
	applymovement2 LOCALID_ECRUTEAK_ZUKI, EcruteakCity_Theater_Movement_KimonoSpin
	waitmovement 0
	setvar_forward VAR_WAYFARER_JOHTO_KIMONO_CEREMONY_STATE, KIMONO_CEREMONY_STARTED
EcruteakCity_Theater_EventScript_ZukiBattle::
	@ The trial ends in the branch's Bell, a one-time handoff that the ceremony state and the Ho-Oh route
	@ depend on: the trial only starts with room for it. A talk with Zuki offers it again.
	goto_if_eq VAR_LUGIA_OR_HOOH, 1, EcruteakCity_Theater_EventScript_ZukiRoomTidal
	goto_if_eq VAR_LUGIA_OR_HOOH, 2, EcruteakCity_Theater_EventScript_ZukiRoomClear
EcruteakCity_Theater_EventScript_ZukiRoomOk::
	msgbox EcruteakCity_Theater_Text_ZukiSeenAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, EcruteakCity_Theater_EventScript_LegendaryDenied
	call_if_eq VAR_FACING, DIR_SOUTH, EcruteakCity_Theater_Movement_SouthCorrection
	call_if_eq VAR_FACING, DIR_WEST, EcruteakCity_Theater_Movement_WestCorrection
	call_if_eq VAR_FACING, DIR_EAST, EcruteakCity_Theater_Movement_EastCorrection
	settotemboost B_POSITION_OPPONENT_LEFT, 0, 0, 1, 2, 0, 0
	trainerbattle_no_intro TRAINER_ZUKI_HNS, EcruteakCity_Theater_Text_KimonoGirlBeaten
	applymovement2 LOCALID_ECRUTEAK_ZUKI, EcruteakCity_Theater_Movement_ZukiWalkUp
	waitmovement 0
EcruteakCity_Theater_EventScript_NaokoBattle::
	playse SE_M_PETAL_DANCE
	applymovement2 LOCALID_ECRUTEAK_NAOKO, EcruteakCity_Theater_Movement_KimonoSpin
	waitmovement 0
	applymovement2 LOCALID_ECRUTEAK_NAOKO, EcruteakCity_Theater_Movement_NaokoWalkToPlayer
	waitmovement 0
	msgbox EcruteakCity_Theater_Text_NaokoStrong, MSGBOX_DEFAULT
	call_if_eq VAR_ILEX_FOREST_FARFETCHD, 4, EcruteakCity_Theater_EventScript_NaokoIlex
	msgbox EcruteakCity_Theater_Text_NaokoName, MSGBOX_DEFAULT
	call_if_ge VAR_WAYFARER_JOHTO_SLOWPOKE_WELL_STATE, 3, EcruteakCity_Theater_EventScript_NaokoWell
	msgbox EcruteakCity_Theater_Text_NaokoChallenge, MSGBOX_DEFAULT
	settotemboost B_POSITION_OPPONENT_LEFT, 0, 1, 0, 1, 1, 0
	trainerbattle_no_intro TRAINER_NAOKO_HNS, EcruteakCity_Theater_Text_KimonoGirlBeaten
	applymovement2 LOCALID_ECRUTEAK_NAOKO, EcruteakCity_Theater_Movement_NaokoWalkBack
	waitmovement 0
EcruteakCity_Theater_EventScript_MikiBattle::
	playse SE_M_PETAL_DANCE
	applymovement2 LOCALID_ECRUTEAK_MIKI, EcruteakCity_Theater_Movement_KimonoSpin
	waitmovement 0
	applymovement2 LOCALID_ECRUTEAK_MIKI, EcruteakCity_Theater_Movement_MikiWalkToPlayer
	waitmovement 0
	msgbox EcruteakCity_Theater_Text_MikiTrainer, MSGBOX_DEFAULT
	call_if_ge VAR_ECRUTEAK_CITY_THEATER, 2, EcruteakCity_Theater_EventScript_MikiRocket
	msgbox EcruteakCity_Theater_Text_MikiName, MSGBOX_DEFAULT
	settotemboost B_POSITION_OPPONENT_LEFT, 0, 0, 0, 1, 2, 0
	trainerbattle_no_intro TRAINER_MIKI_HNS, EcruteakCity_Theater_Text_KimonoGirlBeaten
	applymovement2 LOCALID_ECRUTEAK_MIKI, EcruteakCity_Theater_Movement_MikiWalkBack
	waitmovement 0
EcruteakCity_Theater_EventScript_SayoBattle::
	playse SE_M_PETAL_DANCE
	applymovement2 LOCALID_ECRUTEAK_SAYO, EcruteakCity_Theater_Movement_KimonoSpin
	waitmovement 0
	applymovement2 LOCALID_ECRUTEAK_SAYO, EcruteakCity_Theater_Movement_SayoWalkToPlayer
	waitmovement 0
	msgbox EcruteakCity_Theater_Text_SayoSpirit, MSGBOX_DEFAULT
	call_if_ge VAR_ICE_PATH_STATE, 1, EcruteakCity_Theater_EventScript_SayoIce
	msgbox EcruteakCity_Theater_Text_SayoName, MSGBOX_DEFAULT
	call_if_set FLAG_WAYFARER_JOHTO_ELM_MASTER_BALL_OWED, EcruteakCity_Theater_EventScript_SayoDen
	msgbox EcruteakCity_Theater_Text_SayoChallenge, MSGBOX_DEFAULT
	settotemboost B_POSITION_OPPONENT_LEFT, 0, 0, 2, 1, 0, 0
	trainerbattle_no_intro TRAINER_SAYO_HNS, EcruteakCity_Theater_Text_KimonoGirlBeaten
	applymovement2 LOCALID_ECRUTEAK_SAYO, EcruteakCity_Theater_Movement_SayoWalkBack
	waitmovement 0
EcruteakCity_Theater_EventScript_KuniBattle::
	playse SE_M_PETAL_DANCE
	applymovement2 LOCALID_ECRUTEAK_KUNI, EcruteakCity_Theater_Movement_KimonoSpin
	waitmovement 0
	applymovement2 LOCALID_ECRUTEAK_KUNI, EcruteakCity_Theater_Movement_KuniWalkToPlayer
	waitmovement 0
	msgbox EcruteakCity_Theater_Text_KuniSeen, MSGBOX_DEFAULT
	settotemboost B_POSITION_OPPONENT_LEFT, 0, 2, 0, 0, 1, 0
	trainerbattle_no_intro TRAINER_KUNI_HNS, EcruteakCity_Theater_Text_KimonoGirlBeaten
	applymovement2 LOCALID_ECRUTEAK_KUNI, EcruteakCity_Theater_Movement_KuniWalkBack
	waitmovement 0
EcruteakCity_Theater_EventScript_BeatGauntlet::
	applymovement2 LOCALID_ECRUTEAK_ZUKI, Common_Movement_WalkDown1
	waitmovement 0
	msgbox EcruteakCity_Theater_Text_ZukiDone, MSGBOX_DEFAULT
	goto_if_eq VAR_LUGIA_OR_HOOH, 1, EcruteakCity_Theater_EventScript_Lugia
	goto_if_eq VAR_LUGIA_OR_HOOH, 2, EcruteakCity_Theater_EventScript_Hooh

	EcruteakCity_Theater_Movement_SouthCorrection::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkRight1
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown1
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown1
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkLeft1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	turnobject LOCALID_ECRUTEAK_ZUKI, DIR_SOUTH
	return

	EcruteakCity_Theater_Movement_WestCorrection::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown1
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkLeft1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	turnobject LOCALID_ECRUTEAK_ZUKI, DIR_SOUTH
	return

	EcruteakCity_Theater_Movement_EastCorrection::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown1
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkRight1
	waitmovement 0
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	turnobject LOCALID_ECRUTEAK_ZUKI, DIR_SOUTH
	return

EcruteakCity_Theater_EventScript_ZukiRoomTidal::
	checkitemspace ITEM_TIDAL_BELL
	goto_if_eq VAR_RESULT, TRUE, EcruteakCity_Theater_EventScript_ZukiRoomOk
	goto EcruteakCity_Theater_EventScript_ZukiNoRoom

EcruteakCity_Theater_EventScript_ZukiRoomClear::
	checkitemspace ITEM_CLEAR_BELL
	goto_if_eq VAR_RESULT, TRUE, EcruteakCity_Theater_EventScript_ZukiRoomOk
EcruteakCity_Theater_EventScript_ZukiNoRoom::
	call Common_EventScript_BagIsFull
	closemessage
	release
	end

EcruteakCity_Theater_EventScript_Lugia::
	giveitem ITEM_TIDAL_BELL
	goto_if_eq VAR_RESULT, FALSE, EcruteakCity_Theater_EventScript_ZukiNoRoom
	closemessage
	playse SE_M_RAZOR_WIND
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 20  @ num shakes
	setvar VAR_0x8007, 6  @ shake delay
	special ShakeCamera
	waitstate
	addobject LOCALID_ECRUTEAK_SISTER
	applymovement2 LOCALID_ECRUTEAK_SISTER, EcruteakCity_Theater_Movement_Sister
	waitmovement 0
	turnobject LOCALID_ECRUTEAK_ZUKI, DIR_WEST
	msgbox EcruteakCity_Theater_Text_GirlLugia, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_ECRUTEAK_ZUKI, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_ECRUTEAK_ZUKI
	turnobject LOCALID_ECRUTEAK_ZUKI, DIR_SOUTH
	msgbox EcruteakCity_Theater_Text_ZukiLugia, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK

	removeobject LOCALID_ECRUTEAK_ZUKI
	removeobject LOCALID_ECRUTEAK_MIKI
	removeobject LOCALID_ECRUTEAK_NAOKO
	removeobject LOCALID_ECRUTEAK_KUNI
	removeobject LOCALID_ECRUTEAK_SAYO
	removeobject LOCALID_ECRUTEAK_MIKI

	removeobject LOCALID_ECRUTEAK_SISTER
	@ removeobject hides her through the theater NPCs' shared flag; give it back.
	clearflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_NPCS
	playse SE_EXIT
	delay 120
	fadescreenswapbuffers FADE_FROM_BLACK
	clearflag FLAG_HIDE_WHIRL_ISLANDS_KIMONO_GIRLS
	clearflag FLAG_HIDE_WHIRL_ISLANDS_TENTACRUEL
	setvar_forward VAR_COMPLETED_LUGIA, 2
	setflag FLAG_HIDE_WHIRL_ISLANDS_TENTACRUEL
	setflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_ZUKI
	setflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_KIMONOS
	setvar_forward VAR_WAYFARER_JOHTO_KIMONO_CEREMONY_STATE, KIMONO_CEREMONY_DONE
	release
	end
EcruteakCity_Theater_EventScript_Hooh::
	giveitem ITEM_CLEAR_BELL
	goto_if_eq VAR_RESULT, FALSE, EcruteakCity_Theater_EventScript_ZukiNoRoom
	closemessage
	playse SE_M_RAZOR_WIND
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 20  @ num shakes
	setvar VAR_0x8007, 6  @ shake delay
	special ShakeCamera
	waitstate
	addobject LOCALID_ECRUTEAK_SISTER
	applymovement2 LOCALID_ECRUTEAK_SISTER, EcruteakCity_Theater_Movement_Sister
	waitmovement 0
	msgbox EcruteakCity_Theater_Text_GirlHooh, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_ECRUTEAK_ZUKI, Common_Movement_ExclamationMark
	delay 55
	waitmovement LOCALID_ECRUTEAK_ZUKI
	turnobject LOCALID_ECRUTEAK_ZUKI, DIR_SOUTH
	msgbox EcruteakCity_Theater_Text_ZukiHooh, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK

	removeobject LOCALID_ECRUTEAK_ZUKI
	removeobject LOCALID_ECRUTEAK_MIKI
	removeobject LOCALID_ECRUTEAK_NAOKO
	removeobject LOCALID_ECRUTEAK_KUNI
	removeobject LOCALID_ECRUTEAK_SAYO
	removeobject LOCALID_ECRUTEAK_MIKI

	removeobject LOCALID_ECRUTEAK_SISTER
	@ removeobject hides her through the theater NPCs' shared flag; give it back.
	clearflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_NPCS
	playse SE_EXIT
	delay 120
	fadescreenswapbuffers FADE_FROM_BLACK

	clearflag FLAG_HIDE_TINTOWER_GUARD
	clearflag FLAG_HIDE_TIN_TOWER_KIMONO_GIRLS
	setvar_forward VAR_COMPLETED_HO_OH, 2
	setflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_ZUKI
	setflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_KIMONOS
	setvar_forward VAR_WAYFARER_JOHTO_KIMONO_CEREMONY_STATE, KIMONO_CEREMONY_DONE
	release
	end

EcruteakCity_Theater_Movement_Sister:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_right
	step_end

@ Callbacks: each plays only when its event happened (Kuni's two always have).
EcruteakCity_Theater_EventScript_NaokoIlex::
	msgbox EcruteakCity_Theater_Text_NaokoIlex, MSGBOX_DEFAULT
	return

EcruteakCity_Theater_EventScript_NaokoWell::
	msgbox EcruteakCity_Theater_Text_NaokoWell, MSGBOX_DEFAULT
	return

EcruteakCity_Theater_EventScript_MikiRocket::
	msgbox EcruteakCity_Theater_Text_MikiRocket, MSGBOX_DEFAULT
	return

EcruteakCity_Theater_EventScript_SayoIce::
	msgbox EcruteakCity_Theater_Text_SayoIce, MSGBOX_DEFAULT
	return

EcruteakCity_Theater_EventScript_SayoDen::
	msgbox EcruteakCity_Theater_Text_SayoDen, MSGBOX_DEFAULT
	return

EcruteakCity_Theater_EventScript_LegendaryDenied::
	msgbox EcruteakCity_Theater_Text_ZukiNo, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Theater_Movement_ZukiWalkUp:
	lock_facing_direction
	walk_up
	unlock_facing_direction
	step_end
EcruteakCity_Theater_Movement_NaokoWalkToPlayer:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_down
	step_end
EcruteakCity_Theater_Movement_NaokoWalkBack:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_down
	step_end
EcruteakCity_Theater_Movement_MikiWalkToPlayer:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_down
	step_end
EcruteakCity_Theater_Movement_MikiWalkBack:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_down
	step_end

EcruteakCity_Theater_Movement_SayoWalkToPlayer:
	walk_down
	walk_right
	walk_right
	walk_right
	face_down
	step_end
EcruteakCity_Theater_Movement_SayoWalkBack:
	walk_left
	walk_left
	walk_left
	walk_up
	face_down
	step_end

EcruteakCity_Theater_Movement_KuniWalkToPlayer:
	walk_down
	walk_left
	walk_left
	walk_left
	face_down
	step_end
EcruteakCity_Theater_Movement_KuniWalkBack:
	walk_right
	walk_right
	walk_right
	walk_up
	face_down
	step_end

EcruteakCity_Theater_Text_KimonoGirlBeaten:
	.string "...$"

EcruteakCity_Theater_Text_ZukiWelcome:
	.string "Welcome. My name is ZUKI.$"

EcruteakCity_Theater_Text_ZukiMetInVioletEgg:
	.string "I met you previously in VIOLET\n"
	.string "CITY.$"

EcruteakCity_Theater_Text_ZukiFirstMeeting:
	.string "I am pleased to meet you.$"

EcruteakCity_Theater_Text_ZukiBringBack:
	.string "To bring back {STR_VAR_1}, we\n"
	.string "needed someone with the right bond\l"
	.string "with POKéMON.$"

EcruteakCity_Theater_Text_ZukiEggPassed:
	.string "We asked MR. POKéMON to give this\n"
	.string "MYSTERY EGG to\l"
	.string "whoever showed potential.\p"
	.string "The EGG went from MR. POKéMON\n"
	.string "to PROF.ELM, then to you.$"

EcruteakCity_Theater_Text_ZukiPure:
	.string "But being pure alone is not enough\n"
	.string "to face the power of this POKéMON.$"

EcruteakCity_Theater_Text_ZukiSeenAgain:
	.string "I will test you to see if you are\n"
	.string "a good Trainer.\p"
	.string "Are you ready, {PLAYER}?$"

EcruteakCity_Theater_Text_ZukiNo:
	.string "That is fine...\n"
	.string "I will wait for you to get\l"
	.string "ready.$"

EcruteakCity_Theater_Text_NaokoStrong:
	.string "You are quite strong.$"

EcruteakCity_Theater_Text_NaokoIlex:
	.string "You helped me in the ILEX FOREST.$"

EcruteakCity_Theater_Text_NaokoName:
	.string "I'm NAOKO--not so good with\n"
	.string "directions.$"

EcruteakCity_Theater_Text_NaokoWell:
	.string "I saw you defeat Team Rocket\n"
	.string "when KURT was in trouble at\l"
	.string "the SLOWPOKE WELL.$"

EcruteakCity_Theater_Text_NaokoChallenge:
	.string "Let me challenge you and your\n"
	.string "POKéMON!$"

EcruteakCity_Theater_Text_MikiTrainer:
	.string "You're quite the Trainer.$"

EcruteakCity_Theater_Text_MikiRocket:
	.string "I remember you chased off that\n"
	.string "Rocket Grunt from right here.\p"
	.string "Thank you for that.$"

EcruteakCity_Theater_Text_MikiName:
	.string "I'm a Trainer too.\n"
	.string "She who knows the most speaks\l"
	.string "the least!\p"
	.string "I am MIKI--the KIMONO GIRL!\p"
	.string "Let me challenge you and your\n"
	.string "POKéMON!$"

EcruteakCity_Theater_Text_SayoSpirit:
	.string "Excellent spirit!$"

EcruteakCity_Theater_Text_SayoIce:
	.string "You got me off the ice by\n"
	.string "pushing me.$"

EcruteakCity_Theater_Text_SayoName:
	.string "I skate in sandals.\n"
	.string "I am SAYO--the KIMONO GIRL!$"

EcruteakCity_Theater_Text_SayoDen:
	.string "I listened in the DRAGON'S DEN\n"
	.string "when you passed the Elder's test.$"

EcruteakCity_Theater_Text_SayoChallenge:
	.string "Let me challenge you and your\n"
	.string "POKéMON!$"

EcruteakCity_Theater_Text_KuniSeen:
	.string "I'm the last one.\p"
	.string "You were dependable at the\n"
	.string "GOLDENROD TUNNEL.\p"
	.string "I'm the one who twirls even\n"
	.string "underground--KUNI!\p"
	.string "I saw you thwart Rocket's\n"
	.string "plan to take the Radio Tower.\p"
	.string "Now show me your strength!\n"
	.string "Let me challenge you and your\l"
	.string "POKéMON!$"

EcruteakCity_Theater_Text_ZukiDone:
	.string "We were not wrong about you.\n"
	.string "You are indeed worthy of this...\p"
	.string "Please take it.$"

EcruteakCity_Theater_Text_GirlHooh:
	.string "Big sisters! I just saw the\n"
	.string "big shadow of a POKéMON over\l"
	.string "the TIN TOWER!\p"
	.string "It could be...$"

EcruteakCity_Theater_Text_GirlLugia:
	.string "Big sisters! I just saw the\n"
	.string "big shadow of a POKéMON in the\l"
	.string "WHIRL ISLANDS' waters!\p"
	.string "It could be...$"

EcruteakCity_Theater_Text_ZukiHooh:
	.string "ZUKI: {PLAYER}!\n"
	.string "We'll be at the TIN TOWER.\n"
	.string "See you there!$"

EcruteakCity_Theater_Text_ZukiLugia:
	.string "ZUKI: {PLAYER}!\n"
	.string "We'll be at the WHIRL ISLANDS.\l"
	.string "See you there!$"

EcruteakCity_Theater_Text_KimonoDone:
	.string "We are rehearsing a dance.$"

EcruteakCity_Theater_Text_ZukiAfterAll:
	.string "Thank you for your help the\n"
	.string "other day.\p"
	.string "You've shown the bond between\n"
	.string "people can grow with POKéMON...\p"
	.string "We appreciate how you lived up\n"
	.string "to our hopes, {PLAYER}!\p"
	.string "If you learned anything from\n"
	.string "this, thank MR. POKéMON and\l"
	.string "PROF.ELM...$"

EcruteakCity_Theater_Text_KimonoGirlsBeforeBattle:
	.string "Talk to ZUKI in the middle\n"
	.string "when you are ready.$"
