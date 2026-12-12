OlivineCity_Cafe_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivineCity_Cafe_hns_OnTransition
	.byte 0

OlivineCity_Cafe_hns_OnTransition:
#if !IS_WAYFARER
	call OlivineCity_Cafe_EventScript_ShowJasmineCameo
#endif
	call OlivineCity_Cafe_EventScript_HideStrengthSailorIfOwned
	end

@ The sailor is only here to hand out HM STRENGTH: a player who got it elsewhere never meets him.
OlivineCity_Cafe_EventScript_HideStrengthSailorIfOwned::
	goto_if_set FLAG_RECEIVED_HM_STRENGTH, Common_EventScript_NopReturn
	checkitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_TEMP_1
	return

#if !IS_WAYFARER
@ Jasmine tours Kanto after the player has Jasmine's badge and has reached Vermilion City,
@ as Chuck does. The cameo stands until the player talks to it, which opens the Dojo seat.
OlivineCity_Cafe_EventScript_ShowJasmineCameo::
	goto_if_unset FLAG_VISITED_VERMILION_CITY, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_HIDE_DOJO_JASMINE, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_CAFE_JASMINE
	return
#endif

@ Wayfarer retires the HNS leader cameos: haunts take their place, and no Dojo seat opens.
#if !IS_WAYFARER
OlivineCity_Cafe_EventScript_Jasmine::
	lock
	faceplayer
	msgbox OlivineCity_Cafe_Text_Jasmine, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HIDE_CAFE_JASMINE
	removeobject LOCALID_CAFE_JASMINE
	fadescreenswapbuffers FADE_FROM_BLACK
	clearflag FLAG_HIDE_DOJO_JASMINE
	release
	end

OlivineCity_Cafe_Text_Jasmine:
	.string "Oh... Hello, {PLAYER}.\p"
	.string "These dishes in front of me are\n"
	.string "not all mine...\p"
	.string "Uh...\p"
	.string "Actually, the person who sat here\n"
	.string "before me ate a lot...\p"
	.string "If you'd like to battle again,\n"
	.string "please visit me at the FIGHTING\l"
	.string "DOJO in SAFFRON CITY.$"
#endif

OlivineCity_EventScript_SailorA::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_STRENGTH, OlivineCity_EventScript_SailorA2
	msgbox OlivineCity_Text_CafeSailorStrength, MSGBOX_DEFAULT
	giveitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_HM_STRENGTH
OlivineCity_EventScript_SailorA2::
	msgbox OlivineCity_Text_CafeSailorGotStrength, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_EventScript_Cook::
	lock
	faceplayer
	msgbox OlivineCity_Text_CafeFishingGuru, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_EventScript_SailorB::
	lock
	faceplayer
	msgbox OlivineCity_Text_CafeSailor, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_Text_CafeSailorStrength:
	.string "Hah! Your POKéMON sure look like\n"
	.string "lightweights!\p"
	.string "They don't have the power to\n"
	.string "move boulders aside.\p"
	.string "Here, take this STRENGTH HM!\n"
	.string "Keep it in your BAG and bring a\l"
	.string "compatible POKéMON.$"

OlivineCity_Text_CafeSailorGotStrength:
	.string "On the sea, the only thing you\n"
	.string "can count on is your own self!\p"
	.string "I'm so proud of my buff bod!\n"
	.string "You should train like me!$"

OlivineCity_Text_CafeFishingGuru:
	.string "OLIVINE CAFE's menu is packed\n"
	.string "with hearty fare for beefy\l"
	.string "SAILORS like me!$"

OlivineCity_Text_CafeSailor:
	.string "Whenever I roll into this town,\n"
	.string "I always visit the OLIVINE CAFE.\p"
	.string "Everything on the menu makes me\n"
	.string "feel stronger. I can't stop eating!$"
