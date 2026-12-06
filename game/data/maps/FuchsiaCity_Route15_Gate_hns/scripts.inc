FuchsiaCity_Route15_Gate_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route15_Gate_OnTransition
	.byte 0

Route15_Gate_OnTransition::
	call Route15_Gate_EventScript_HideAide
	end

@ PROF. OAK's aide is a Kanto home beat, and his only role is the EXP. SHARE: other origins never meet him,
@ and a Kanto player who already has one (every new game starts with it) doesn't either, until he has given it.
Route15_Gate_EventScript_HideAide::
#if IS_WAYFARER
	specialvar VAR_RESULT, WayfarerKanto_IsPalletOrigin
	goto_if_eq VAR_RESULT, FALSE, Route15_Gate_EventScript_HideAideNow
	goto_if_set FLAG_GOT_ROUTE15_EXP_SHARE, Common_EventScript_NopReturn
	checkitem ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
#endif
Route15_Gate_EventScript_HideAideNow::
	setflag FLAG_TEMP_1
	return

Route15_EventScript_Officer::
	msgbox Route15FuchsiaGate_Text_Officer, MSGBOX_NPC
	end

Route15FuchsiaGate_Text_Officer:
	.string "You're working on a POKéDEX? That's\n"
	.string "really something.\p"
	.string "Don't give up!$"

@ The FRLG Route 15 aide: PROF. OAK's EXP. SHARE for fifty kinds caught in the KANTO POKéDEX, the Kanto
@ counterpart of ELM's aide in Violet City and Devon's in Rustboro.
.equ ROUTE15_AIDE_REQUIRED_OWNED_MONS, 50

Route15_Gate_EventScript_Aide::
	lock
	faceplayer
	call Route15_Gate_EventScript_GetAideRequestInfo
	goto_if_set FLAG_GOT_ROUTE15_EXP_SHARE, Route15_Gate_EventScript_AideAlreadyGaveExpShare
	msgbox Route15_Gate_Text_GiveExpShareIfCaughtEnough, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route15_Gate_EventScript_AideDeclineCheckMons
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, GetFrlgPokedexCount
	buffernumberstring STR_VAR_3, VAR_0x8006
	call Route15_Gate_EventScript_GetAideRequestInfo
	goto_if_lt VAR_0x8006, ROUTE15_AIDE_REQUIRED_OWNED_MONS, Route15_Gate_EventScript_AideHaventCaughtEnough
	msgbox Route15_Gate_Text_GreatHereYouGo, MSGBOX_DEFAULT
	checkitem ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, TRUE, Route15_Gate_EventScript_AideExpShareAlreadyOwned
	additem ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, Route15_Gate_EventScript_AideNoRoomForExpShare
	msgreceiveditem Route15_Gate_Text_ReceivedExpShareFromAide, ITEM_EXP_SHARE
	setflag FLAG_GOT_ROUTE15_EXP_SHARE
	msgbox Route15_Gate_Text_ExplainExpShare, MSGBOX_DEFAULT
	release
	end

@ An EXP. SHARE already in the Bag: the aide says so and his errand is done.
Route15_Gate_EventScript_AideExpShareAlreadyOwned::
	bufferitemname STR_VAR_2, ITEM_EXP_SHARE
	msgbox gText_AlreadyHaveThatItem, MSGBOX_DEFAULT
	setflag FLAG_GOT_ROUTE15_EXP_SHARE
	msgbox Route15_Gate_Text_ExplainExpShare, MSGBOX_DEFAULT
	release
	end

Route15_Gate_EventScript_AideAlreadyGaveExpShare::
	msgbox Route15_Gate_Text_ExplainExpShare, MSGBOX_DEFAULT
	release
	end

Route15_Gate_EventScript_AideHaventCaughtEnough::
	msgbox Route15_Gate_Text_AideHaventCaughtEnough, MSGBOX_DEFAULT
	release
	end

Route15_Gate_EventScript_AideNoRoomForExpShare::
	msgbox Route15_Gate_Text_AideNoRoomForExpShare, MSGBOX_DEFAULT
	release
	end

Route15_Gate_EventScript_AideDeclineCheckMons::
	msgbox Route15_Gate_Text_AideComeBackForExpShare, MSGBOX_DEFAULT
	release
	end

Route15_Gate_EventScript_GetAideRequestInfo::
	buffernumberstring STR_VAR_1, ROUTE15_AIDE_REQUIRED_OWNED_MONS
	bufferitemname STR_VAR_2, ITEM_EXP_SHARE
	return

Route15_Gate_Text_GiveExpShareIfCaughtEnough:
	.string "Hi! Remember me?\n"
	.string "I'm one of PROF. OAK's AIDES.\p"
	.string "If your POKéDEX has complete data\n"
	.string "on {STR_VAR_1} species, I'm supposed to\l"
	.string "give you a reward.\p"
	.string "PROF. OAK entrusted me with the\n"
	.string "{STR_VAR_2} for you.\p"
	.string "So, {PLAYER}, let me ask you.\p"
	.string "Have you gathered data on at least\n"
	.string "{STR_VAR_1} kinds of POKéMON?$"

Route15_Gate_Text_GreatHereYouGo:
	.string "Great! You have caught or owned\n"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "Congratulations!\n"
	.string "Here you go!$"

Route15_Gate_Text_ReceivedExpShareFromAide:
	.string "{PLAYER} received the {STR_VAR_2}\n"
	.string "from the AIDE.$"

Route15_Gate_Text_ExplainExpShare:
	.string "Turn the EXP. SHARE on from your\n"
	.string "BAG, and the POKéMON that didn't\l"
	.string "battle get a share of the EXP.\l"
	.string "Points too.\p"
	.string "You can turn it off at any time.$"

Route15_Gate_Text_AideHaventCaughtEnough:
	.string "Let's see…\n"
	.string "Uh-oh! You have caught only\l"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "You need {STR_VAR_1} kinds\n"
	.string "if you want the {STR_VAR_2}.$"

Route15_Gate_Text_AideComeBackForExpShare:
	.string "…Oh. I see.\p"
	.string "When you get {STR_VAR_1} kinds of POKéMON,\n"
	.string "come back for the {STR_VAR_2}.$"

Route15_Gate_Text_AideNoRoomForExpShare:
	.string "Oh! I see you don't have any\n"
	.string "room for the {STR_VAR_2}.$"
