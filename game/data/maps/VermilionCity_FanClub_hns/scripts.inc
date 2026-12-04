VermilionCity_FanClub_hns_MapScripts::
	.byte 0

VermilionCity_FanClub_EventScript_Chairman::
	lock
	faceplayer
#if IS_WAYFARER
	specialvar VAR_RESULT, WayfarerKanto_IsPalletOrigin
	goto_if_eq VAR_RESULT, TRUE, VermilionCity_FanClub_EventScript_KantoChairman
#endif
	goto_if_eq VAR_FAN_CLUB_GUY, 1, VermilionCity_FanClub_EventScript_ChairmanAfter
	msgbox PokemonFanClub_Text_Chairman_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_FanClub_EventScript_ChairmanRefused
	msgbox PokemonFanClub_Text_Chairman_Rapidash, MSGBOX_DEFAULT
	msgbox PokemonFanClub_Text_Chairman_Gift, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setvar VAR_FAN_CLUB_GUY, 1
	msgbox PokemonFanClub_Text_Chairman_Candy, MSGBOX_DEFAULT
	closemessage
	release
	end

@ Kanto origin: the FRLG chairman, whose story earns a BIKE VOUCHER for the
@ CERULEAN BIKE SHOP. A player who already owns a BICYCLE gets the HGSS RARE
@ CANDY instead, so the beat still pays and no second bike can come of it.
VermilionCity_FanClub_EventScript_KantoChairman::
	goto_if_set FLAG_RECEIVED_BIKE_VOUCHER, VermilionCity_FanClub_EventScript_KantoAlreadyHeardStory
	goto_if_eq VAR_FAN_CLUB_GUY, 1, VermilionCity_FanClub_EventScript_KantoAlreadyHeardStory
	msgbox VermilionCity_FanClub_Text_DidYouComeToHearAboutMyMons, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VermilionCity_FanClub_EventScript_KantoRefused
	msgbox VermilionCity_FanClub_Text_ChairmansStory, MSGBOX_DEFAULT
	goto_if_set FLAG_RECEIVED_BIKE, VermilionCity_FanClub_EventScript_KantoBicycleOwned
	checkitem ITEM_BICYCLE
	goto_if_eq VAR_RESULT, TRUE, VermilionCity_FanClub_EventScript_KantoBicycleOwned
	checkitemspace ITEM_BIKE_VOUCHER
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_FanClub_EventScript_KantoNoRoomForVoucher
	additem ITEM_BIKE_VOUCHER
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_FanClub_EventScript_KantoNoRoomForVoucher
	msgreceiveditem VermilionCity_FanClub_Text_ReceivedBikeVoucherFromChairman, ITEM_BIKE_VOUCHER, 1, MUS_RG_OBTAIN_KEY_ITEM
	setflag FLAG_RECEIVED_BIKE_VOUCHER
	msgbox VermilionCity_FanClub_Text_ExplainBikeVoucher, MSGBOX_DEFAULT
	release
	end

VermilionCity_FanClub_EventScript_KantoBicycleOwned::
	bufferitemname STR_VAR_2, ITEM_BICYCLE
	msgbox gText_AlreadyHaveThatItem, MSGBOX_DEFAULT
	msgbox VermilionCity_FanClub_Text_HaveThisInstead, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setvar VAR_FAN_CLUB_GUY, 1
	msgbox PokemonFanClub_Text_Chairman_Candy, MSGBOX_DEFAULT
	closemessage
	release
	end

VermilionCity_FanClub_EventScript_KantoNoRoomForVoucher::
	msgbox VermilionCity_FanClub_Text_MakeRoomForThis, MSGBOX_DEFAULT
	release
	end

VermilionCity_FanClub_EventScript_KantoRefused::
	msgbox VermilionCity_FanClub_Text_ComeBackToHearStory, MSGBOX_DEFAULT
	release
	end

VermilionCity_FanClub_EventScript_KantoAlreadyHeardStory::
	msgbox VermilionCity_FanClub_Text_DidntComeToSeeAboutMonsAgain, MSGBOX_DEFAULT
	release
	end

VermilionCity_FanClub_EventScript_ChairmanRefused::
	msgbox PokemonFanClub_Text_Chairman_Disappointed, MSGBOX_DEFAULT
	closemessage
	release
	end

VermilionCity_FanClub_EventScript_ChairmanAfter::
	msgbox PokemonFanClub_Text_Chairman_MoreTales, MSGBOX_DEFAULT
	closemessage
	release
	end

VermilionCity_FanClub_EventScript_Woman1::
	msgbox PokemonFanClub_Text_Receptionist, MSGBOX_NPC
	end

VermilionCity_FanClub_EventScript_Woman2::
	msgbox PokemonFanClub_Text_Teacher, MSGBOX_NPC
	end

VermilionCity_FanClub_EventScript_ClefairyGuy::
	lock
	faceplayer
	msgbox PokemonFanClub_Text_ClefairyGuy_Adorable, MSGBOX_DEFAULT
	goto_if_eq VAR_FAN_CLUB_CLEFAIRY, 1, VermilionCity_FanClub_EventScript_ClefairyGiveDoll
	goto_if_ge VAR_FAN_CLUB_CLEFAIRY, 2, VermilionCity_FanClub_EventScript_ClefairyAfter
	msgbox PokemonFanClub_Text_ClefairyGuy_MakingDo, MSGBOX_DEFAULT
	closemessage
	release
	end

VermilionCity_FanClub_EventScript_ClefairyGiveDoll::
	checkitem ITEM_LOST_ITEM
	goto_if_eq VAR_RESULT, TRUE, VermilionCity_FanClub_EventScript_ClefairyCommitDoll
	checkitemspace ITEM_LOST_ITEM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox PokemonFanClub_Text_ClefairyGuy_ReturnDoll, MSGBOX_DEFAULT
	giveitem ITEM_LOST_ITEM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	checkitem ITEM_LOST_ITEM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull

VermilionCity_FanClub_EventScript_ClefairyCommitDoll::
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HIDE_FAN_CLUB_CLEFAIRY_DOLL
	removeobject LOCALID_FAN_CLUB_CLEFAIRY_DOLL
	fadescreenswapbuffers FADE_FROM_BLACK
	setvar VAR_FAN_CLUB_CLEFAIRY, 2
	msgbox PokemonFanClub_Text_ClefairyGuy_GoingToGetOne, MSGBOX_DEFAULT
	closemessage
	release
	end

VermilionCity_FanClub_EventScript_ClefairyAfter::
	msgbox PokemonFanClub_Text_ClefairyGuy_GoingToGetOne, MSGBOX_DEFAULT
	closemessage
	release
	end

VermilionCity_FanClub_EventScript_Bayleef::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BAYLEEF, CRY_MODE_NORMAL
	msgbox PokemonFanClub_Text_Bayleef, MSGBOX_DEFAULT
	waitmoncry
	release
	end


PokemonFanClub_Text_Chairman_Intro:
	.string "I'm the CHAIRMAN of the POKéMON\n"
	.string "FAN CLUB.\p"
	.string "I've raised over 150 POKéMON.\p"
	.string "I'm very fussy when it comes to\n"
	.string "POKéMON.\p"
	.string "Did you visit just to hear about\n"
	.string "my POKéMON?$"

PokemonFanClub_Text_Chairman_Rapidash:
	.string "Good! Then listen up!\p"
	.string "So… my favorite RAPIDASH…\p"
	.string "It… cute… lovely… smart…\n"
	.string "unbearably…\l"
	.string "plus… amazing… oh… you think\l"
	.string "so?…\l"
	.string "Too much… wild… beautiful…\l"
	.string "kindly…\l"
	.string "love it!\p"
	.string "Hug it… when… sleeping… warm\n"
	.string "and cuddly…\l"
	.string "Oh, and… spectacular…\l"
	.string "ravishing… simply divine…\p"
	.string "Oops! Look at the time!\n"
	.string "I've kept you too long!$"

PokemonFanClub_Text_Chairman_Gift:
	.string "Thanks for hearing me out.\n"
	.string "I want you to have this!$"

PokemonFanClub_Text_Chairman_Candy:
	.string "It's a RARE CANDY that makes\n"
	.string "POKéMON stronger.\p"
	.string "I prefer making my POKéMON\n"
	.string "stronger by battling, so you\l"
	.string "can have it.$"

PokemonFanClub_Text_Chairman_MoreTales:
	.string "Hello, {PLAYER}!\p"
	.string "Did you come see me about my\n"
	.string "POKéMON again?\p"
	.string "No? Oh… I had more tales to\n"
	.string "tell…$"

PokemonFanClub_Text_Chairman_Disappointed:
	.string "How disappointing…\p"
	.string "Come back if you want to listen.$"

PokemonFanClub_Text_Receptionist:
	.string "Our CHAIRMAN is very vocal when\n"
	.string "it comes to POKéMON…$"

@=Clefairy=Guy=========================================================================================================
PokemonFanClub_Text_ClefairyGuy_Adorable:
	.string "I love the way CLEFAIRY waggles\n"
	.string "its finger when it's trying to\l"
	.string "use METRONOME.\p"
	.string "It's so adorable!$"

PokemonFanClub_Text_ClefairyGuy_MakingDo:
	.string "I love CLEFAIRY, but I could\n"
	.string "never catch one.\p"
	.string "So I'm making do with a\n"
	.string "POKé DOLL that I found.$"

PokemonFanClub_Text_ClefairyGuy_ReturnDoll:
	.string "Oh, I see now. The girl who lost\n"
	.string "this POKé DOLL is sad…\p"
	.string "OK. Could you take this POKé DOLL\n"
	.string "back to that poor little girl?\p"
	.string "I'll befriend a real CLEFAIRY on\n"
	.string "my own one day. No worries!$"

PokemonFanClub_Text_ClefairyGuy_GoingToGetOne:
	.string "You watch. I'm going to get a\n"
	.string "real CLEFAIRY as my friend.$"

@============================================================================================================================

PokemonFanClub_Text_Teacher:
	.string "Look at my darling BAYLEEF!\p"
	.string "The leaf on its head is so cute!$"

PokemonFanClub_Text_ClefairyDoll:
	.string "It's a CLEFAIRY! Huh?\p"
	.string "Oh, right. It's a CLEFAIRY POKé\n"
	.string "DOLL.$"

PokemonFanClub_Text_Bayleef:
	.string "BAYLEEF: Li liif!$"

PokemonFanClub_Text_Listen:
	.string "Let's all listen politely to\n"
	.string "other trainers.$"

PokemonFanClub_Text_Bragging:
	.string "If someone brags, brag right\n"
	.string "back!$"

@=Kanto=chairman=(FRLG)=======================================================================================================
VermilionCity_FanClub_Text_DidYouComeToHearAboutMyMons:
	.string "I chair the POKéMON Fan Club!\p"
	.string "I raise more than a hundred\n"
	.string "POKéMON!\p"
	.string "I'm very fussy when it comes to\n"
	.string "POKéMON! I surely am!\p"
	.string "So…\p"
	.string "Did you come visit to hear about\n"
	.string "my POKéMON?$"

VermilionCity_FanClub_Text_ChairmansStory:
	.string "Good!\n"
	.string "Then listen up!\p"
	.string "My favorite RAPIDASH…\p"
	.string "It's…cute…lovely…smart… \n"
	.string "plus…amazing…you think so?…\l"
	.string "oh yes…it's…stunning…\l"
	.string "kindly…love it!\p"
	.string "Hug it…when…sleeping…warm\n"
	.string "and cuddly…spectacular…\l"
	.string "ravishing…\l"
	.string "…Oops! Look at the time!\l"
	.string "I kept you too long!\p"
	.string "Thanks for hearing me out!\n"
	.string "I want you to have this!$"

VermilionCity_FanClub_Text_ReceivedBikeVoucherFromChairman:
	.string "{PLAYER} received a BIKE VOUCHER\n"
	.string "from the CHAIRMAN.$"

VermilionCity_FanClub_Text_ExplainBikeVoucher:
	.string "Take that BIKE VOUCHER to the\n"
	.string "BIKE SHOP in CERULEAN CITY.\p"
	.string "Exchange that for a BICYCLE\n"
	.string "free of charge!\p"
	.string "Don't worry, my favorite FEAROW\n"
	.string "will FLY me anywhere I need to go.\p"
	.string "So, I have no need for a BICYCLE.\p"
	.string "I hope you like cycling!$"

VermilionCity_FanClub_Text_HaveThisInstead:
	.string "Then I want you to have this\n"
	.string "instead!$"

VermilionCity_FanClub_Text_ComeBackToHearStory:
	.string "Oh. Come back when you want to\n"
	.string "hear my story!$"

VermilionCity_FanClub_Text_DidntComeToSeeAboutMonsAgain:
	.string "Hello, {PLAYER}!\p"
	.string "Did you come see me about my\n"
	.string "POKéMON again?\p"
	.string "No?\n"
	.string "Too bad!$"

VermilionCity_FanClub_Text_MakeRoomForThis:
	.string "Make room for this!$"
