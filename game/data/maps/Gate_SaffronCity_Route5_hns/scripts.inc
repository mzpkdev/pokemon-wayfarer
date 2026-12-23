Gate_SaffronCity_Route5_hns_MapScripts::
	.byte 0

Gate_SaffronCity_Route5_EventScript_Guard::
	msgbox Route5_Text_SaffronGateOfficer, MSGBOX_NPC
	end

Route5_Text_SaffronGateOfficer:
#if IS_WAYFARER
	@ True for any origin and order of play (.product/specs/wayfarer-regional-start-choice.md#origin-neutral-townsfolk).
	.string "SAFFRON is the heart of KANTO.\p"
	.string "How do you like it here?\n"
	.string "It's nice, don't you agree?$"
#else
	.string "You're from JOHTO, aren't you?\p"
	.string "How do you like KANTO?\n"
	.string "It's nice, don't you agree?$"
#endif
