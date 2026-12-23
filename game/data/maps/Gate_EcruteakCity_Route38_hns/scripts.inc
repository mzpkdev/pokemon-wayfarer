Gate_EcruteakCity_Route38_hns_MapScripts::
	.byte 0

Route38_EventScript_Officer::
	lock
	faceplayer
	msgbox Route38_Text_EcruteakGateOfficer, MSGBOX_DEFAULT
	closemessage
	release
	end

Route38_Text_EcruteakGateOfficer:
#if IS_WAYFARER
	@ True for any origin and order of play (.product/specs/wayfarer-regional-start-choice.md#origin-neutral-townsfolk).
	.string "ECRUTEAK's right next door.\p"
	.string "It's a fine old city, full of\n"
	.string "history.\p"
	.string "You look like you've been on the\n"
	.string "road a while. Take it easy!$"
#else
	.string "Where did you say you're from?\p"
	.string "NEW BARK TOWN?\p"
	.string "PROF.ELM lives over there,\n"
	.string "right?\p"
	.string "You've come a long way to get\n"
	.string "here.$"
#endif
