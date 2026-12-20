PalletTown_RedsHouse_1F_hns_MapScripts::
#if IS_WAYFARER
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_RedsHouse_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PalletTown_RedsHouse_1F_OnFrame
#endif
	.byte 0

#if IS_WAYFARER
@ VAR_TEMP_1 is 1 while a Kanto-origin player still has to get Mom's Pokégear and Running Shoes.
PalletTown_RedsHouse_1F_OnTransition:
	specialvar VAR_TEMP_1, WayfarerKanto_NeedsHomeEquipment
	end

PalletTown_RedsHouse_1F_OnFrame:
	map_script_2 VAR_TEMP_1, 1, PalletTown_RedsHouse_1F_EventScript_KantoMomHandoff
	.2byte 0

@ The first trip downstairs, as in New Bark: Mom stops the player and hands over the Pokégear and
@ the Running Shoes. It runs on arrival, so the player can't walk past it.
PalletTown_RedsHouse_1F_EventScript_KantoMomHandoff::
	lockall
	playse SE_PIN
	applymovement LOCALID_REDS_HOUSE_1F_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_REDS_HOUSE_1F_MOM, PalletTown_RedsHouse_1F_Movement_MomFacePlayer
	waitmovement 0
	msgbox PalletTown_RedsHouse_1F_Text_KantoMomBeforeYouGo, MSGBOX_DEFAULT
	call PalletTown_RedsHouse_1F_EventScript_GiveHomeEquipment
	applymovement LOCALID_REDS_HOUSE_1F_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setvar VAR_TEMP_1, 0
	releaseall
	end

@ Shared with Pallet Town, which catches a save from before this scene the next time it arrives.
PalletTown_RedsHouse_1F_EventScript_GiveHomeEquipment::
	playfanfare MUS_REGISTER_MATCH_CALL
	message PalletTown_RedsHouse_1F_Text_ObtainedPokegear
	waitfanfare
	special WayfarerKanto_GrantHomeEquipment
	msgbox PalletTown_RedsHouse_1F_Text_ExplainPokegear, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message PalletTown_RedsHouse_1F_Text_SwitchShoesWithRunningShoes
	waitfanfare
	msgbox PalletTown_RedsHouse_1F_Text_ExplainRunningShoes, MSGBOX_DEFAULT
	closemessage
	return

PalletTown_RedsHouse_1F_Movement_MomFacePlayer:
	face_player
	step_end
#endif

PalletTown_RedsHouse_1F_EventScript_Mom::
	lock
	faceplayer
#if IS_WAYFARER
	specialvar VAR_RESULT, WayfarerKanto_IsPalletOrigin
	goto_if_eq VAR_RESULT, TRUE, PalletTown_RedsHouse_1F_EventScript_KantoMom
#endif
	goto_if_ge VAR_TEMP_0, 1, PalletTown_RedsHouse_1F_EventScript_MomAfter
	msgbox RedsHouse_Text_Mom1, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_0, 1
	release
	end

#if IS_WAYFARER
@ FRLG PalletTown_PlayersHouse_1F_EventScript_Mom. FLAG_BEAT_RIVAL_IN_OAKS_LAB is
@ the Wayfarer first-battle receipt, set on either battle outcome.
PalletTown_RedsHouse_1F_EventScript_KantoMom::
	setvar VAR_0x8004, PALLET_RECEIPT_FIRST_BATTLE
	specialvar VAR_RESULT, WayfarerKanto_HasReceipt
	goto_if_eq VAR_RESULT, TRUE, PalletTown_RedsHouse_1F_EventScript_KantoMomHeal
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PalletTown_RedsHouse_1F_EventScript_KantoMomOakLookingForYouMale
	call_if_eq VAR_RESULT, FEMALE, PalletTown_RedsHouse_1F_EventScript_KantoMomOakLookingForYouFemale
	closemessage
	applymovement LOCALID_REDS_HOUSE_1F_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PalletTown_RedsHouse_1F_EventScript_KantoMomOakLookingForYouMale:
	msgbox PalletTown_RedsHouse_1F_Text_AllBoysLeaveOakLookingForYou
	return

PalletTown_RedsHouse_1F_EventScript_KantoMomOakLookingForYouFemale:
	msgbox PalletTown_RedsHouse_1F_Text_AllGirlsLeaveOakLookingForYou
	return

PalletTown_RedsHouse_1F_EventScript_KantoMomHeal:
	specialvar VAR_RESULT, IsPokecenterChallengeActivated
	goto_if_eq VAR_RESULT, TRUE, PalletTown_RedsHouse_1F_EventScript_KantoMomSavingsOnly
	msgbox PalletTown_RedsHouse_1F_Text_YouShouldTakeQuickRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	incrementgamestat GAME_STAT_RESTED_AT_HOME
	msgbox PalletTown_RedsHouse_1F_Text_LookingGreatTakeCare
	call MomSavings_EventScript_Menu
	release
	end

PalletTown_RedsHouse_1F_EventScript_KantoMomSavingsOnly:
	msgbox PalletTown_RedsHouse_1F_Text_KantoMomPokecenterChallenge
	call MomSavings_EventScript_Menu
	release
	end

@ FRLG PalletTown_PlayersHouse_1F_EventScript_TV. HNS geometry only exposes the
@ screen from the south, so the wrong-side branch is kept but unreachable. It plays until a
@ Kanto-origin player's first battle; after that the TV shows POKéMON NEWS like any other.
PalletTown_RedsHouse_1F_EventScript_KantoTV:
	lockall
	goto_if_eq VAR_FACING, DIR_NORTH, PalletTown_RedsHouse_1F_EventScript_KantoTVScreen
	msgbox PalletTown_RedsHouse_1F_Text_OopsWrongSide
	releaseall
	end

PalletTown_RedsHouse_1F_EventScript_KantoTVScreen:
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PalletTown_RedsHouse_1F_EventScript_KantoTVScreenMale
	call_if_eq VAR_RESULT, FEMALE, PalletTown_RedsHouse_1F_EventScript_KantoTVScreenFemale
	releaseall
	end

PalletTown_RedsHouse_1F_EventScript_KantoTVScreenMale:
	msgbox PalletTown_RedsHouse_1F_Text_MovieOnTVFourBoysOnRailroad
	return

PalletTown_RedsHouse_1F_EventScript_KantoTVScreenFemale:
	msgbox PalletTown_RedsHouse_1F_Text_MovieOnTVGirlOnBrickRoad
	return

PalletTown_RedsHouse_1F_Text_AllBoysLeaveOakLookingForYou:
	.string "MOM: …Right.\n"
	.string "All boys leave home someday.\l"
	.string "It said so on TV.\p"
	.string "Oh, yes. PROF. OAK, next door, was\n"
	.string "looking for you.$"

PalletTown_RedsHouse_1F_Text_AllGirlsLeaveOakLookingForYou:
	.string "MOM: …Right.\n"
	.string "All girls dream of traveling.\l"
	.string "It said so on TV.\p"
	.string "Oh, yes. PROF. OAK, next door, was\n"
	.string "looking for you.$"

PalletTown_RedsHouse_1F_Text_KantoMomBeforeYouGo:
	.string "MOM: Oh, {PLAYER}, you're up!\n"
	.string "Before you go anywhere…\p"
	.string "Your POKéGEAR is back from the\n"
	.string "repair shop. Here you go!$"

PalletTown_RedsHouse_1F_Text_ObtainedPokegear:
	.string "{PLAYER} obtained the POKéGEAR.$"

PalletTown_RedsHouse_1F_Text_ExplainPokegear:
	.string "MOM: It has a phone, so you can\n"
	.string "call me any time.\p"
	.string "I've already registered my number.\p"
	.string "And take these RUNNING SHOES.\n"
	.string "You'll want them on the road!$"

PalletTown_RedsHouse_1F_Text_SwitchShoesWithRunningShoes:
	.string "{PLAYER} switched shoes with the\n"
	.string "RUNNING SHOES.$"

PalletTown_RedsHouse_1F_Text_ExplainRunningShoes:
	.string "MOM: Press the B Button while\n"
	.string "wearing them to run fast!$"

PalletTown_RedsHouse_1F_Text_KantoMomPokecenterChallenge:
	.string "MOM: Sorry, honey, you're playing\n"
	.string "with the POKéCENTER challenge!$"

PalletTown_RedsHouse_1F_Text_YouShouldTakeQuickRest:
	.string "MOM: {PLAYER}!\n"
	.string "You should take a quick rest.$"

PalletTown_RedsHouse_1F_Text_LookingGreatTakeCare:
	.string "MOM: Oh, good! You and your\n"
	.string "POKéMON are looking great.\l"
	.string "Take care now!$"

PalletTown_RedsHouse_1F_Text_MovieOnTVFourBoysOnRailroad:
	.string "There's a movie on TV.\n"
	.string "Four boys are walking on railroad\l"
	.string "tracks.\p"
	.string "…I better go, too.$"

PalletTown_RedsHouse_1F_Text_MovieOnTVGirlOnBrickRoad:
	.string "There's a movie on TV.\n"
	.string "A girl with her hair in pigtails is\l"
	.string "walking up a brick road.\p"
	.string "…I better go, too.$"

PalletTown_RedsHouse_1F_Text_OopsWrongSide:
	.string "Oops, wrong side…$"
#endif

PalletTown_RedsHouse_1F_EventScript_MomAfter::
	msgbox RedsHouse_Text_Mom2, MSGBOX_DEFAULT
	closemessage
	release
	end

PalletTown_RedsHouse_1F_EventScript_TV::
#if IS_WAYFARER
	specialvar VAR_RESULT, WayfarerKanto_IsPalletOrigin
	goto_if_eq VAR_RESULT, FALSE, EventScript_TV
	setvar VAR_0x8004, PALLET_RECEIPT_FIRST_BATTLE
	specialvar VAR_RESULT, WayfarerKanto_HasReceipt
	goto_if_eq VAR_RESULT, TRUE, EventScript_TV
	goto PalletTown_RedsHouse_1F_EventScript_KantoTV
#else
	msgbox RedsHouse_Text_TV, MSGBOX_SIGN
#endif
	end

RedsHouse_Text_Mom1:
	.string "Hi!\p"
	.string "RED's been away for a long time.\p"
	.string "He hasn't called either, so I have\n"
	.string "no idea where he is or what he's\l"
	.string "been doing.\p"
	.string "They say that no word is proof that\n"
	.string "he's doing fine, but I do worry\l"
	.string "about him.$"

RedsHouse_Text_Mom2:
	.string "I worry about RED getting hurt or\n"
	.string "sick, but he's a boy.\p"
	.string "I'm proud that he is doing what he\n"
	.string "wants to do.$"

RedsHouse_Text_TV:
	.string "They have programs that aren't\n"
	.string "shown in JOHTO…$"
