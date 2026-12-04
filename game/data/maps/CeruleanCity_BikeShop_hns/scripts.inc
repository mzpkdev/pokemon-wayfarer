CeruleanCity_BikeShop_hns_MapScripts::
	.byte 0

@ The FRLG BIKE SHOP, open for Kanto-origin players only (CeruleanCity_hns opens its door
@ on load). The clerk trades the Fan Club chairman's BIKE VOUCHER for a BICYCLE. The
@ BICYCLE counts as the one bike every shop checks (FLAG_RECEIVED_BIKE), and the
@ voucher leaves the Bag only once the BICYCLE is in it.
CeruleanCity_BikeShop_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set FLAG_GOT_CERULEAN_BICYCLE, CeruleanCity_BikeShop_EventScript_AlreadyGotBicycle
	checkitem ITEM_BIKE_VOUCHER
	goto_if_eq VAR_RESULT, TRUE, CeruleanCity_BikeShop_EventScript_ExchangeBikeVoucher
	showmoneybox 0, 0
	message CeruleanCity_BikeShop_Text_WelcomeToBikeShop
	waitmessage
	multichoice 11, 0, MULTI_BIKE_SHOP, FALSE
	switch VAR_RESULT
	case 0, CeruleanCity_BikeShop_EventScript_TryPurchaseBicycle
	goto CeruleanCity_BikeShop_EventScript_ClerkGoodbye
	end

@ As in FRLG, the BICYCLE's price is out of every player's reach.
CeruleanCity_BikeShop_EventScript_TryPurchaseBicycle::
	msgbox CeruleanCity_BikeShop_Text_SorryYouCantAffordIt, MSGBOX_DEFAULT
	goto CeruleanCity_BikeShop_EventScript_ClerkGoodbye
	end

CeruleanCity_BikeShop_EventScript_ClerkGoodbye::
	msgbox CeruleanCity_BikeShop_Text_ThankYouComeAgain, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

CeruleanCity_BikeShop_EventScript_ExchangeBikeVoucher::
	msgbox CeruleanCity_BikeShop_Text_OhBikeVoucherHereYouGo, MSGBOX_DEFAULT
	goto_if_set FLAG_RECEIVED_BIKE, CeruleanCity_BikeShop_EventScript_BicycleAlreadyOwned
	checkitem ITEM_BICYCLE
	goto_if_eq VAR_RESULT, TRUE, CeruleanCity_BikeShop_EventScript_BicycleAlreadyOwned
	additem ITEM_BICYCLE
	goto_if_eq VAR_RESULT, FALSE, CeruleanCity_BikeShop_EventScript_NoRoomForBicycle
	msgreceiveditem CeruleanCity_BikeShop_Text_ExchangedVoucherForBicycle, ITEM_BICYCLE, 1, MUS_RG_OBTAIN_KEY_ITEM
	removeitem ITEM_BIKE_VOUCHER
	setflag FLAG_GOT_CERULEAN_BICYCLE
	setflag FLAG_RECEIVED_BIKE
	msgbox CeruleanCity_BikeShop_Text_ThankYouComeAgain, MSGBOX_DEFAULT
	release
	end

@ A BICYCLE from elsewhere: no second bike, and the voucher stays.
CeruleanCity_BikeShop_EventScript_BicycleAlreadyOwned::
	bufferitemname STR_VAR_2, ITEM_BICYCLE
	msgbox gText_AlreadyHaveThatItem, MSGBOX_DEFAULT
	release
	end

CeruleanCity_BikeShop_EventScript_AlreadyGotBicycle::
	msgbox CeruleanCity_BikeShop_Text_HowDoYouLikeNewBicycle, MSGBOX_DEFAULT
	release
	end

CeruleanCity_BikeShop_EventScript_NoRoomForBicycle::
	msgbox CeruleanCity_BikeShop_Text_MakeRoomForBicycle, MSGBOX_DEFAULT
	release
	end

CeruleanCity_BikeShop_EventScript_Woman::
	msgbox CeruleanCity_BikeShop_Text_CityBikeGoodEnoughForMe, MSGBOX_NPC
	end

CeruleanCity_BikeShop_EventScript_Youngster::
	lock
	faceplayer
	goto_if_set FLAG_GOT_CERULEAN_BICYCLE, CeruleanCity_BikeShop_EventScript_YoungsterHaveBike
	msgbox CeruleanCity_BikeShop_Text_BikesCoolButExpensive, MSGBOX_DEFAULT
	release
	end

CeruleanCity_BikeShop_EventScript_YoungsterHaveBike::
	msgbox CeruleanCity_BikeShop_Text_WowYourBikeIsCool, MSGBOX_DEFAULT
	release
	end

CeruleanCity_BikeShop_Text_WelcomeToBikeShop:
	.string "Hi!\n"
	.string "Welcome to our BIKE SHOP.\p"
	.string "Have we got just the BIKE for\n"
	.string "you!$"

CeruleanCity_BikeShop_Text_SorryYouCantAffordIt:
	.string "Sorry!\n"
	.string "You can't afford it!$"

CeruleanCity_BikeShop_Text_OhBikeVoucherHereYouGo:
	.string "Oh, that's…\p"
	.string "A BIKE VOUCHER!$"

CeruleanCity_BikeShop_Text_ExchangedVoucherForBicycle:
	.string "Okay!\n"
	.string "Here you go!\p"
	.string "{PLAYER} exchanged the\n"
	.string "BIKE VOUCHER for a BICYCLE.$"

CeruleanCity_BikeShop_Text_ThankYouComeAgain:
	.string "Thank you!\n"
	.string "Come back again sometime!$"

CeruleanCity_BikeShop_Text_HowDoYouLikeNewBicycle:
	.string "How do you like your new BICYCLE?\n"
	.string "Do you like how it rides?\p"
	.string "You can take it out on CYCLING\n"
	.string "ROAD and even into caves!$"

CeruleanCity_BikeShop_Text_MakeRoomForBicycle:
	.string "You better make room for your\n"
	.string "BICYCLE!$"

CeruleanCity_BikeShop_Text_CityBikeGoodEnoughForMe:
	.string "A plain city bike is good enough\n"
	.string "for me.\p"
	.string "After all, you can't put a shopping\n"
	.string "basket on a mountain bike.$"

CeruleanCity_BikeShop_Text_BikesCoolButExpensive:
	.string "These bikes are cool, but they're\n"
	.string "way expensive!$"

CeruleanCity_BikeShop_Text_WowYourBikeIsCool:
	.string "Wow.\n"
	.string "Your BIKE is really cool!$"
