@ A haunt's placed trainer and buddy (Wayfarer only). Spec: notable haunts, "Talk flow" and "Presentation".
@ C side: src/notable_haunt_talk.c. Both scripts are attached to the haunt's runtime objects in field_control_avatar.c.

@ The talk: the greeting by friendship stage, then the quest proposal (ASK, the proposal line, YES / NO, then the
@ trainer's YES or NO) while the quest is open this placement, or QUIRK once it has paid out, then BYE. The trainer's
@ name shows in the namebox. Talking adds no friendship. Quests don't start yet: YES and NO only answer, and the next
@ talk proposes again.
NotableHaunt_EventScript_Talk::
	lock
	faceplayer
	specialvar VAR_RESULT, NotableHaunt_PrepareTalk
	goto_if_eq VAR_RESULT, HAUNT_TALK_NONE, NotableHaunt_EventScript_TalkEnd
	copyvar VAR_0x8007, VAR_RESULT
	special NotableHaunt_SetSpeaker
	call NotableTalk_EventScript_Greeting
	goto_if_eq VAR_0x8007, HAUNT_TALK_PROPOSAL, NotableHaunt_EventScript_Proposal
	setvar VAR_0x8006, HAUNT_VOICE_QUIRK
	call NotableHaunt_EventScript_Voice
NotableHaunt_EventScript_Farewell:
	special NotableHaunt_SetSpeaker
	call NotableTalk_EventScript_Farewell
NotableHaunt_EventScript_TalkEnd:
	release
	end

NotableHaunt_EventScript_Proposal:
	setvar VAR_0x8006, HAUNT_VOICE_ASK
	call NotableHaunt_EventScript_Voice
	special NotableHaunt_SetSpeaker
	special NotableHaunt_BufferProposal
	msgbox gStringVar4, MSGBOX_YESNO
	setvar VAR_0x8006, HAUNT_VOICE_YES
	goto_if_eq VAR_RESULT, YES, NotableHaunt_EventScript_Answer
	setvar VAR_0x8006, HAUNT_VOICE_NO
NotableHaunt_EventScript_Answer:
	call NotableHaunt_EventScript_Voice
	goto NotableHaunt_EventScript_Farewell

@ The voice bit in VAR_0x8006, spoken by the trainer in VAR_0x8004.
NotableHaunt_EventScript_Voice:
	special NotableHaunt_SetSpeaker
	special NotableHaunt_BufferVoice
	msgbox gStringVar4, MSGBOX_DEFAULT
	return

@ The buddy POKéMON: its cry, as the Dojo's rematch room POKéMON do.
NotableHaunt_EventScript_Buddy::
	lock
	specialvar VAR_RESULT, NotableHaunt_PrepareBuddy
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_BuddyEnd
	faceplayer
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
	waitmoncry
NotableHaunt_EventScript_BuddyEnd:
	release
	end
