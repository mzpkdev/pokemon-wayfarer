VermilionCity_PortOutside_hns_MapScripts::
	.byte 0

VermilionCity_PortOutside_EventScript_Fisher::
	msgbox VermilionCity_PortOutside_Text_Fisher, MSGBOX_NPC
	end

VermilionCity_PortOutside_Text_Fisher::
#if IS_WAYFARER
	@ True for any origin and order of play (.product/specs/wayfarer-regional-start-choice.md#origin-neutral-townsfolk).
	.string "Ships come in here from all over.\n"
	.string "I ask every sailor how the\l"
	.string "fishin' is back home…\p"
	.string "…\p"
	.string "JOHTO has RED GYARADOS?!$"
#else
	.string "You just came from JOHTO?\n"
	.string "How's the fishin' over there\l"
	.string "...\p"
	.string "JOHTO has RED GYARADOS?!$"
#endif
