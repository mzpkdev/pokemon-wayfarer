Route9_PokemonCenter_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route9_PokemonCenter_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Route9_PokemonCenter_OnTransition::
	setflag FLAG_VISITED_ROUTE10
	setrespawn HEAL_LOCATION_ROUTE10_HNS
	call Route9_PokemonCenter_EventScript_HideAideUnlessKanto
	end

@ PROF. OAK's aide is a Kanto home beat: other origins never meet him.
Route9_PokemonCenter_EventScript_HideAideUnlessKanto::
#if IS_WAYFARER
	specialvar VAR_RESULT, WayfarerKanto_IsPalletOrigin
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
#endif
	setflag FLAG_TEMP_1
	return

Route9_PokemonCenter_EventScript_Engineer1::
	msgbox Route9_PokemonCenter_Text_Engineer1, MSGBOX_NPC
	end

Route9_PokemonCenter_EventScript_Engineer2::
	msgbox Route9_PokemonCenter_Text_Engineer2, MSGBOX_NPC
	end

Route9_PokemonCenter_Text_Engineer1:
	.string "Sometimes us engineers come here\n"
	.string "for our break. Or just to get away\l"
	.string "from our MANAGER.\p"
	.string "That guy is crazy.$"

Route9_PokemonCenter_Text_Engineer2:
	.string "The POWER PLANT is very remote, so\n"
	.string "I travel far for work.$"

@ The FRLG Route 10 aide: PROF. OAK's EVERSTONE for twenty kinds caught in the
@ KANTO POKéDEX, the Kanto counterpart of ELM's EVERSTONE.
.equ ROUTE10_AIDE_REQUIRED_OWNED_MONS, 20

Route9_PokemonCenter_EventScript_Aide::
	lock
	faceplayer
	call Route9_PokemonCenter_EventScript_GetAideRequestInfo
	goto_if_set FLAG_GOT_ROUTE10_EVERSTONE, Route9_PokemonCenter_EventScript_AideAlreadyGaveEverstone
	msgbox Route9_PokemonCenter_Text_GiveEverstoneIfCaught20Mons, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route9_PokemonCenter_EventScript_AideDeclineCheckMons
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, GetFrlgPokedexCount
	buffernumberstring STR_VAR_3, VAR_0x8006
	call Route9_PokemonCenter_EventScript_GetAideRequestInfo
	goto_if_lt VAR_0x8006, ROUTE10_AIDE_REQUIRED_OWNED_MONS, Route9_PokemonCenter_EventScript_AideHaventCaughtEnough
	msgbox Route9_PokemonCenter_Text_GreatHereYouGo, MSGBOX_DEFAULT
	checkitem ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, TRUE, Route9_PokemonCenter_EventScript_AideEverstoneAlreadyOwned
	additem ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, FALSE, Route9_PokemonCenter_EventScript_AideNoRoomForEverstone
	msgreceiveditem Route9_PokemonCenter_Text_ReceivedEverstoneFromAide, ITEM_EVERSTONE
	setflag FLAG_GOT_ROUTE10_EVERSTONE
	msgbox Route9_PokemonCenter_Text_ExplainEverstone, MSGBOX_DEFAULT
	release
	end

@ An EVERSTONE already in the Bag: the aide says so and his errand is done.
Route9_PokemonCenter_EventScript_AideEverstoneAlreadyOwned::
	bufferitemname STR_VAR_2, ITEM_EVERSTONE
	msgbox gText_AlreadyHaveThatItem, MSGBOX_DEFAULT
	setflag FLAG_GOT_ROUTE10_EVERSTONE
	msgbox Route9_PokemonCenter_Text_ExplainEverstone, MSGBOX_DEFAULT
	release
	end

Route9_PokemonCenter_EventScript_AideAlreadyGaveEverstone::
	msgbox Route9_PokemonCenter_Text_ExplainEverstone, MSGBOX_DEFAULT
	release
	end

Route9_PokemonCenter_EventScript_AideHaventCaughtEnough::
	msgbox Route9_PokemonCenter_Text_AideHaventCaughtEnough, MSGBOX_DEFAULT
	release
	end

Route9_PokemonCenter_EventScript_AideNoRoomForEverstone::
	msgbox Route9_PokemonCenter_Text_AideNoRoomForEverstone, MSGBOX_DEFAULT
	release
	end

Route9_PokemonCenter_EventScript_AideDeclineCheckMons::
	msgbox Route9_PokemonCenter_Text_AideComeBackForEverstone, MSGBOX_DEFAULT
	release
	end

Route9_PokemonCenter_EventScript_GetAideRequestInfo::
	buffernumberstring STR_VAR_1, ROUTE10_AIDE_REQUIRED_OWNED_MONS
	bufferitemname STR_VAR_2, ITEM_EVERSTONE
	return

Route9_PokemonCenter_Text_GiveEverstoneIfCaught20Mons:
	.string "Oh… {PLAYER}!\n"
	.string "I've been looking for you!\p"
	.string "It's me, one of the ever-present\n"
	.string "AIDES to PROF. OAK.\p"
	.string "If your POKéDEX has complete data\n"
	.string "on twenty species, I'm supposed to\l"
	.string "give you a reward from PROF. OAK.\p"
	.string "He entrusted me with this\n"
	.string "EVERSTONE.\p"
	.string "So, {PLAYER}, let me ask you.\p"
	.string "Have you gathered data on at least\n"
	.string "twenty kinds of POKéMON?$"

Route9_PokemonCenter_Text_GreatHereYouGo:
	.string "Great! You have caught or owned\n"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "Congratulations!\n"
	.string "Here you go!$"

Route9_PokemonCenter_Text_ReceivedEverstoneFromAide:
	.string "{PLAYER} received the EVERSTONE\n"
	.string "from the AIDE.$"

Route9_PokemonCenter_Text_ExplainEverstone:
	.string "Making POKéMON evolve certainly\n"
	.string "can add to the POKéDEX.\p"
	.string "However, at times, you may not\n"
	.string "want a certain POKéMON to evolve.\p"
	.string "In that case, give the EVERSTONE\n"
	.string "to that POKéMON.\p"
	.string "It will prevent evolution according\n"
	.string "to the PROFESSOR.$"

Route9_PokemonCenter_Text_AideHaventCaughtEnough:
	.string "Let's see…\n"
	.string "Uh-oh! You have caught only\l"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "You need {STR_VAR_1} kinds\n"
	.string "if you want the {STR_VAR_2}.$"

Route9_PokemonCenter_Text_AideComeBackForEverstone:
	.string "…Oh. I see.\p"
	.string "When you get {STR_VAR_1} kinds of POKéMON,\n"
	.string "come back for the {STR_VAR_2}.$"

Route9_PokemonCenter_Text_AideNoRoomForEverstone:
	.string "Oh! I see you don't have any\n"
	.string "room for the {STR_VAR_2}.$"
