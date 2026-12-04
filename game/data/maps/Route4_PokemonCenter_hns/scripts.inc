.set ROUTE4_MAGIKARP_PRICE, 500

Route4_PokemonCenter_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route4_PokemonCenter_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Route4_PokemonCenter_OnTransition::
	setflag FLAG_VISITED_ROUTE4
	setrespawn HEAL_LOCATION_ROUTE4_HNS
	end

@ The FRLG MAGIKARP salesman, for every origin. The money is taken only once the POKéMON is given.
Route4_PokemonCenter_EventScript_MagikarpSalesman::
	lock
	faceplayer
	goto_if_set FLAG_BOUGHT_ROUTE4_MAGIKARP, Route4_PokemonCenter_EventScript_AlreadyBoughtMagikarp
	showmoneybox 0, 0
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, Route4_PokemonCenter_EventScript_AskBuyMagikarpFemale
	msgbox Route4_PokemonCenter_Text_LaddieBuyMagikarpForJust500, MSGBOX_YESNO
	goto Route4_PokemonCenter_EventScript_TryBuyMagikarp

Route4_PokemonCenter_EventScript_AskBuyMagikarpFemale::
	msgbox Route4_PokemonCenter_Text_SweetieBuyMagikarpForJust500, MSGBOX_YESNO
Route4_PokemonCenter_EventScript_TryBuyMagikarp::
	goto_if_eq VAR_RESULT, NO, Route4_PokemonCenter_EventScript_DeclineMagikarp
	checkmoney ROUTE4_MAGIKARP_PRICE
	goto_if_eq VAR_RESULT, FALSE, Route4_PokemonCenter_EventScript_NotEnoughMoneyForMagikarp
	@HnS gift pokemon setup
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_MAGIKARP
	bufferspeciesname STR_VAR_1, SPECIES_MAGIKARP
	givemon SPECIES_MAGIKARP, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Route4_PokemonCenter_EventScript_NoRoomForMagikarp
	removemoney ROUTE4_MAGIKARP_PRICE
	updatemoneybox
	setflag FLAG_BOUGHT_ROUTE4_MAGIKARP
	msgbox Route4_PokemonCenter_Text_PaidOutrageouslyForMagikarp, MSGBOX_DEFAULT
	hidemoneybox
	call Common_EventScript_GiftMon
	release
	end

Route4_PokemonCenter_EventScript_DeclineMagikarp::
	msgbox Route4_PokemonCenter_Text_OnlyDoingThisAsFavorToYou, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route4_PokemonCenter_EventScript_NotEnoughMoneyForMagikarp::
	msgbox Route4_PokemonCenter_Text_YoullNeedMoreMoney, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route4_PokemonCenter_EventScript_NoRoomForMagikarp::
	msgbox Route4_PokemonCenter_Text_NoRoomForMorePokemon, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

Route4_PokemonCenter_EventScript_AlreadyBoughtMagikarp::
	msgbox Route4_PokemonCenter_Text_IDontGiveRefunds, MSGBOX_DEFAULT
	release
	end

Route4_PokemonCenter_Text_LaddieBuyMagikarpForJust500:
	.string "MAN: Hello there, laddie!\n"
	.string "Have I got a deal just for you!\p"
	.string "I'll let you have a secret POKéMON\n"
	.string "- a MAGIKARP - for just ¥500!\p"
	.string "So, you'll buy it, am I right?$"

Route4_PokemonCenter_Text_SweetieBuyMagikarpForJust500:
	.string "MAN: Hello there, sweetie pie!\n"
	.string "Have I got a deal just for you!\p"
	.string "I'll let you have a secret POKéMON\n"
	.string "- a MAGIKARP - for just ¥500!\p"
	.string "So, you'll buy it, am I right?$"

Route4_PokemonCenter_Text_PaidOutrageouslyForMagikarp:
	.string "{PLAYER} paid an outrageous ¥500\n"
	.string "and bought the MAGIKARP…$"

Route4_PokemonCenter_Text_OnlyDoingThisAsFavorToYou:
	.string "No? You say no? I'm only doing this\n"
	.string "as a favor to you!$"

Route4_PokemonCenter_Text_NoRoomForMorePokemon:
	.string "There's no more room for any more\n"
	.string "POKéMON, it looks like.$"

Route4_PokemonCenter_Text_YoullNeedMoreMoney:
	.string "You'll need more money than that!$"

Route4_PokemonCenter_Text_IDontGiveRefunds:
	.string "MAN: Well, I don't give refunds.\n"
	.string "You knew what you were getting!$"
