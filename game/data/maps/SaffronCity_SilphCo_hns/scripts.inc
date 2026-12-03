SaffronCity_SilphCo_hns_MapScripts::
	.byte 0

SaffronCity_SilphCo_EventScript_Receptionist::
#if IS_WAYFARER
	goto WayfarerSilph_EventScript_Receptionist
#endif
	msgbox SilphCo_Text_Receptionist, MSGBOX_NPC
	end
SaffronCity_SilphCo_EventScript_Officer::
#if IS_WAYFARER
	goto WayfarerSilph_EventScript_Officer
#endif
	goto_if_set FLAG_GOT_UP_GRADE, SaffronCity_SilphCo_EventScript_OfficerAfter
	msgbox SilphCo_Text_Officer, MSGBOX_NPC
	giveitem ITEM_UP_GRADE
	setflag FLAG_GOT_UP_GRADE
SaffronCity_SilphCo_EventScript_OfficerAfter::
	msgbox SilphCo_Text_Officer_GotUpGrade, MSGBOX_NPC
	end

SaffronCity_SilphCo_EventScript_Sign1::
	msgbox SilphCo_Text_Sign1, MSGBOX_SIGN
	end

SaffronCity_SilphCo_EventScript_Sign2::
#if IS_WAYFARER
	goto WayfarerSilph_EventScript_ElevatorSign
#endif
	msgbox SilphCo_Text_Sign2, MSGBOX_SIGN
	end

SilphCo_Text_Sign1:
	.string "SILPH CO.\n"
	.string "1F RECEPTION.$"

SilphCo_Text_Sign2:
	.string "SILPH CO.\n"
	.string "ELEVATOR OUT OF SERVICE$"

SilphCo_Text_Receptionist:
	.string "Welcome. This is SILPH CO.'s HEAD\n"
	.string "OFFICE BUILDING.$"

SilphCo_Text_Officer:
	.string "Only employees are permitted to\n"
	.string "go upstairs.\p"
	.string "But since you came such a long\n"
	.string "way,\p"
	.string "have this neat little souvenir.$"

SilphCo_Text_Officer_GotUpGrade:
	.string "It's SILPH CO.'s latest product.\p"
	.string "It's not for sale anywhere yet.$"
