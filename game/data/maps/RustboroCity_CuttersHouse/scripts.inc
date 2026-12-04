RustboroCity_CuttersHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_CuttersHouse_OnTransition
	.byte 0

RustboroCity_CuttersHouse_OnTransition:
	call RustboroCity_CuttersHouse_EventScript_HideCutterIfCutOwned
	end

@ The CUTTER is only here to give HM CUT: a player who got it elsewhere never meets him, so his
@ HM tutorial plays only when CUT comes from him (hm-field-use.md).
RustboroCity_CuttersHouse_EventScript_HideCutterIfCutOwned::
	goto_if_set FLAG_RECEIVED_HM_CUT, Common_EventScript_NopReturn
	checkitem ITEM_HM_CUT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_TEMP_1
	return

RustboroCity_CuttersHouse_EventScript_Cutter::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_CUT, RustboroCity_CuttersHouse_EventScript_ExplainCut
	msgbox RustboroCity_CuttersHouse_Text_YouCanPutThisHMToGoodUse, MSGBOX_DEFAULT
	giveitem ITEM_HM_CUT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_HM_CUT
	msgbox RustboroCity_CuttersHouse_Text_ExplainCut, MSGBOX_DEFAULT
	release
	end

RustboroCity_CuttersHouse_EventScript_ExplainCut::
	msgbox RustboroCity_CuttersHouse_Text_ExplainCut, MSGBOX_DEFAULT
	release
	end

RustboroCity_CuttersHouse_EventScript_Lass::
	msgbox RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees, MSGBOX_NPC
	end

RustboroCity_CuttersHouse_Text_YouCanPutThisHMToGoodUse:
	.string "That determined expression…\n"
	.string "That limber way you move…\l"
	.string "And your well-trained POKéMON…\p"
	.string "You're obviously a skilled TRAINER!\p"
	.string "No, wait, don't say a word.\n"
	.string "I can tell just by looking at you.\p"
	.string "I'm sure that you can put this\n"
	.string "HIDDEN MACHINE to good use.\p"
	.string "No need to be modest or shy.\n"
	.string "Go on, take it!$"

RustboroCity_CuttersHouse_Text_ExplainCut:
	.string "That HIDDEN MACHINE, or HM for\n"
	.string "short, is CUT.\p"
	.string "CUT can chop down thin trees.\n"
	.string "The HM can be used more than once.\p"
	.string "You don't need a BADGE to use an\n"
	.string "HM move in the field.\p"
	.string "With its HM in your BAG, a\n"
	.string "compatible POKéMON in your party\l"
	.string "can use the move without\l"
	.string "learning it.\p"
	.string "EGGS can't use HM moves.\p"
	.string "Teaching the move is optional.\n"
	.string "If you do, it can be forgotten or\l"
	.string "replaced like any other move.$"

RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees:
	.string "When they were expanding the city of\n"
	.string "RUSTBORO, my dad helped out.\p"
	.string "He made his POKéMON use CUT to clear\n"
	.string "the land of trees.$"
