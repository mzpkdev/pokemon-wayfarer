@ Regional starter gifts (.product/specs/regional-starter-gifts.md). Every gifter calls these with
@ its STARTER_GIFT_* id in VAR_0x8004. Each returns to the gifter's talk, which carries on: a gift
@ offer never blocks or replaces a gifter's quest.

@ The offer, when this gift is earned and not taken. With no gift of their own left for this player
@ (taken, or their trio was the opening's), the gifter mentions a colleague instead. An unearned gift
@ returns at once: a gifter whose own gift is still open talks only about that.
StarterGift_EventScript_TryOffer::
	specialvar VAR_RESULT, StarterGift_GetStatus
	goto_if_eq VAR_RESULT, STARTER_GIFT_STATUS_OFFERED, StarterGift_EventScript_Offer
	goto_if_eq VAR_RESULT, STARTER_GIFT_STATUS_NONE, StarterGift_EventScript_TryMention
	return

@ The speaker in VAR_0x8004 names their first colleague in another land whose gift is still open to
@ the player: how they know them, where they live, and what they care about. Nothing is saved; with
@ no one left to name, it returns at once. VAR_0x8004 is kept.
StarterGift_EventScript_TryMention::
	specialvar VAR_RESULT, StarterGift_BufferMention
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox gStringVar4, MSGBOX_DEFAULT
	return

@ The gifter's line, a choice of the trio's names or "Not now", the picked species' picture, cry and
@ confirmation, then the give, the gifter's farewell and their mention of a colleague. "Not now", B,
@ or NO saves nothing.
StarterGift_EventScript_Offer::
	copyvar VAR_0x8009, VAR_0x8004
	setvar VAR_0x8005, STARTER_GIFT_LINE_OFFER
	special StarterGift_BufferLine
	msgbox gStringVar4, MSGBOX_DEFAULT
	special StarterGift_BufferTrio
	dynmultichoice 18, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, StarterGift_Text_Slot1, StarterGift_Text_Slot2, StarterGift_Text_Slot3, StarterGift_Text_NotNow
	goto_if_ge VAR_RESULT, STARTER_GIFT_SLOT_COUNT, StarterGift_EventScript_Later
	copyvar VAR_0x8005, VAR_RESULT
	copyvar VAR_0x8004, VAR_0x8009
	specialvar VAR_0x8006, StarterGift_GetSpecies
	bufferspeciesname STR_VAR_1, VAR_0x8006
	showmonpic VAR_0x8006, 10, 3
	playmoncry VAR_0x8006, CRY_MODE_NORMAL
	msgbox StarterGift_Text_Confirm, MSGBOX_YESNO
	waitmoncry
	hidemonpic
	goto_if_eq VAR_RESULT, NO, StarterGift_EventScript_Later
	@ Set here, not in C: Common_EventScript_TransferredToPC reads the copy the current map's region uses.
	copyvar VAR_TEMP_TRANSFERRED_SPECIES, VAR_0x8006
	copyvar VAR_0x8004, VAR_0x8009
	specialvar VAR_RESULT, StarterGift_Give
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, StarterGift_EventScript_NoRoom
	call Common_EventScript_GiftMon
	copyvar VAR_0x8004, VAR_0x8009
	setvar VAR_0x8005, STARTER_GIFT_LINE_FAREWELL
	special StarterGift_BufferLine
	msgbox gStringVar4, MSGBOX_DEFAULT
	copyvar VAR_0x8004, VAR_0x8009
	call StarterGift_EventScript_TryMention
	copyvar VAR_0x8004, VAR_0x8009
	return

StarterGift_EventScript_Later::
	msgbox StarterGift_Text_Later, MSGBOX_DEFAULT
	copyvar VAR_0x8004, VAR_0x8009
	return

@ Party and PC are both full: nothing is saved and the offer waits.
StarterGift_EventScript_NoRoom::
	msgbox StarterGift_Text_NoRoom, MSGBOX_DEFAULT
	copyvar VAR_0x8004, VAR_0x8009
	return

StarterGift_Text_Slot1:
	.string "{STR_VAR_1}$"

StarterGift_Text_Slot2:
	.string "{STR_VAR_2}$"

StarterGift_Text_Slot3:
	.string "{STR_VAR_3}$"

StarterGift_Text_NotNow:
	.string "Not now$"

StarterGift_Text_Confirm:
	.string "So, you'd like {STR_VAR_1}?$"

StarterGift_Text_Later:
	.string "No hurry. Come back any time.$"

StarterGift_Text_NoRoom:
	.string "Oh! There's no room for another\n"
	.string "POKéMON, not even in your PC.\p"
	.string "Come back once you've made room.$"
