@ Notable trainer talks and the friendship number handover (Wayfarer only).
@ Specs: notable-trainers.md#friendship, notable-spots.md#talk-flow, notable-world-simulation.md#interactions.
@ C side: src/notable_talk.c, src/notable_friendship.c. See include/notable_talk.h for how a Gym script calls
@ the greeting and the farewell around its own line.

@ A walker actor the player talked to: greeting by friendship, the line of the activity it is doing or heading for,
@ at most one offer (notable-interactions.md#the-offer), and the farewell. Talking adds no friendship. Attached to
@ walker actors in field_control_avatar.c.
NotableTalk_EventScript_WalkerTalk::
	lock
	faceplayer
	specialvar VAR_RESULT, NotableTalk_PrepareWalker
	goto_if_eq VAR_RESULT, FALSE, NotableTalk_EventScript_WalkerTalkEnd
	call NotableInteractions_EventScript_GreetingBeat
	call NotableTalk_EventScript_Greeting
	special NotableTalk_BufferWalkerActivityLine
	msgbox gStringVar4, MSGBOX_DEFAULT
	specialvar VAR_RESULT, NotableInteractions_PickOffer
	switch VAR_RESULT
	case NOTABLE_OFFER_HEAL, NotableInteractions_EventScript_Heal
	case NOTABLE_OFFER_WALK, NotableInteractions_EventScript_Walk
	case NOTABLE_OFFER_GIFT, NotableInteractions_EventScript_Gift
	case NOTABLE_OFFER_SPAR, NotableInteractions_EventScript_Spar
NotableTalk_EventScript_WalkerFarewell:
	call NotableTalk_EventScript_Farewell
NotableTalk_EventScript_WalkerTalkEnd:
	release
	end

@ The greeting beat (notable-interactions.md#the-greeting-beat): the ace comes out beside the trainer, cries and
@ shows a bubble; with the player's following Pokémon out, the two face each other and both show one.
NotableInteractions_EventScript_GreetingBeat:
	specialvar VAR_RESULT, NotableInteractions_AceOut
	goto_if_eq VAR_RESULT, FALSE, NotableInteractions_EventScript_GreetingBeatEnd
	delay 16
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
	special NotableInteractions_AceEmote
	waitmoncry
	delay 48
	specialvar VAR_RESULT, NotableInteractions_FollowerEmote
	goto_if_eq VAR_RESULT, FALSE, NotableInteractions_EventScript_AceIn
	delay 64
NotableInteractions_EventScript_AceIn:
	special NotableInteractions_AceIn
NotableInteractions_EventScript_GreetingBeatEnd:
	return

@ Heal: a Friend at a spot, with a party Pokémon fainted or under half HP.
NotableInteractions_EventScript_Heal:
	msgbox NotableInteractions_Text_OfferHeal, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, NotableTalk_EventScript_WalkerFarewell
	closemessage
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	msgbox NotableInteractions_Text_Healed, MSGBOX_DEFAULT
	goto NotableTalk_EventScript_WalkerFarewell

@ Walk with me: a Friend out walking. The following Pokémon steps back as the trainer joins.
NotableInteractions_EventScript_Walk:
	msgbox NotableInteractions_Text_OfferWalk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, NotableTalk_EventScript_WalkerFarewell
	msgbox NotableInteractions_Text_WalkAccepted, MSGBOX_DEFAULT
	closemessage
	hidefollower
	special NotableInteractions_StartWalk
	release
	end

@ Gift: a Friend at a shop spot, once a day. A full Bag keeps the gift for another time.
NotableInteractions_EventScript_Gift:
	msgbox NotableInteractions_Text_OfferGift, MSGBOX_DEFAULT
	special NotableInteractions_BufferGift
	giveitem VAR_0x8005
	goto_if_eq VAR_RESULT, FALSE, NotableTalk_EventScript_WalkerFarewell
	special NotableInteractions_MarkGiftGiven
	goto NotableTalk_EventScript_WalkerFarewell

@ Spar: met before, at a train spot. No money, no experience, no friendship; a loss doesn't white out.
NotableInteractions_EventScript_Spar:
	msgbox NotableInteractions_Text_OfferSpar, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, NotableTalk_EventScript_WalkerFarewell
	specialvar VAR_RESULT, NotableInteractions_SetUpSpar
	goto_if_eq VAR_RESULT, FALSE, NotableTalk_EventScript_WalkerFarewell
	closemessage
	special PlayTrainerEncounterMusic
	dotrainerbattle
	specialvar VAR_RESULT, NotableInteractions_EndSpar
	goto_if_eq VAR_RESULT, TRUE, NotableInteractions_EventScript_SparWon
	msgbox NotableInteractions_Text_SparLost, MSGBOX_DEFAULT
	goto NotableTalk_EventScript_WalkerFarewell

NotableInteractions_EventScript_SparWon:
	msgbox NotableInteractions_Text_SparWon, MSGBOX_DEFAULT
	goto NotableTalk_EventScript_WalkerFarewell

@ Talking to the trainer walking with the player: they ask whether to part. Parting, they say goodbye, and the
@ walker picks up their routine from the follower's tile; the following Pokémon comes back out.
NotableInteractions_EventScript_PartnerTalk::
	lock
	special NotableInteractions_PreparePartnerTalk
	facefollowernpc
	msgbox NotableInteractions_Text_OfferPart, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, NotableInteractions_EventScript_PartnerStays
	call NotableTalk_EventScript_Farewell
	destroyfollowernpc
	special NotableInteractions_EndWalk
	release
	end

NotableInteractions_EventScript_PartnerStays:
	msgbox NotableInteractions_Text_KeepWalking, MSGBOX_DEFAULT
	release
	end

@ The offers' lines are shared, like the activity lines; personality stays in the voice bits. Placeholders.
NotableInteractions_Text_OfferHeal:
	.string "Your team looks worn out.\n"
	.string "Want me to patch them up?$"

NotableInteractions_Text_Healed:
	.string "There you go. All better!$"

NotableInteractions_Text_OfferWalk:
	.string "Heading somewhere? Mind if I\n"
	.string "tag along for a while?$"

NotableInteractions_Text_WalkAccepted:
	.string "Great! Lead the way.$"

NotableInteractions_Text_OfferGift:
	.string "I picked up a little extra.\n"
	.string "Here, this is for you.$"

NotableInteractions_Text_OfferSpar:
	.string "Up for a practice battle?\n"
	.string "No stakes, just for fun.$"

NotableInteractions_Text_SparWon:
	.string "You've gotten strong!$"

NotableInteractions_Text_SparLost:
	.string "That was fun. Let's go again\n"
	.string "sometime.$"

NotableInteractions_Text_OfferPart:
	.string "Want to go our separate ways\n"
	.string "for now?$"

NotableInteractions_Text_KeepWalking:
	.string "Let's keep going, then!$"

@ The stage greeting of the character in VAR_0x8004 (MEET or HEARD for a Stranger, AGAIN, HELLO, CLOSE).
NotableTalk_EventScript_Greeting::
	specialvar VAR_RESULT, NotableTalk_BufferGreeting
	goto_if_eq VAR_RESULT, FALSE, NotableTalk_EventScript_NothingToSay
	msgbox gStringVar4, MSGBOX_DEFAULT
	return

@ A story scene's introduction of the character in VAR_0x8004 (notable-story-continuity.md#2-introductions), used
@ through the notable_introduce macro, which also puts the scene's first-meeting text in the script data register.
@ A trainer the player has not met yet plays that text and is marked introduced. One already known gives their
@ stage greeting (AGAIN or warmer) in its place. The scene then plays its shared remainder.
NotableStory_EventScript_Introduce::
	goto_if_eq VAR_0x8004, NOTABLE_TRAINER_BLUE, NotableStory_EventScript_IntroduceBlue
	specialvar VAR_RESULT, NotableStory_IsIntroduced
	goto_if_eq VAR_RESULT, TRUE, NotableTalk_EventScript_Greeting
	callstd MSGBOX_DEFAULT
	special NotableStory_MarkIntroduced
	return

@ BLUE grew up beside a player from PALLET TOWN, as their rival: he introduces himself to nobody from there. They
@ count as introduced without a word; everyone else is introduced as usual.
NotableStory_EventScript_IntroduceBlue::
	specialvar VAR_RESULT, WayfarerKanto_IsPalletOrigin
	goto_if_eq VAR_RESULT, TRUE, NotableStory_EventScript_RivalKnown
	specialvar VAR_RESULT, NotableStory_IsIntroduced
	goto_if_eq VAR_RESULT, TRUE, NotableTalk_EventScript_Greeting
	callstd MSGBOX_DEFAULT
	special NotableStory_MarkIntroduced
	return

NotableStory_EventScript_RivalKnown:
	special NotableStory_MarkIntroduced
	return

@ The farewell (BYE) of the character in VAR_0x8004, then the message closes.
NotableTalk_EventScript_Farewell::
	specialvar VAR_RESULT, NotableTalk_BufferFarewell
	goto_if_eq VAR_RESULT, FALSE, NotableTalk_EventScript_NothingToSay
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	return

NotableTalk_EventScript_NothingToSay:
	return

@ The number handover: shown by the field when it has control while a trainer at Friend or above is still owed the
@ line. NotableFriendship_TryStartPendingNumberScript puts the character in VAR_0x8004. The saved number-shown bit is
@ set once the line has played, so a save or reset before then shows it again later.
NotableFriendship_EventScript_NumberRegistered::
	lockall
	special NotableFriendship_BufferTrainerName
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox NotableFriendship_Text_NumberRegistered, MSGBOX_DEFAULT
	waitfanfare
	special NotableFriendship_MarkNumberShown
	closemessage
	delay 30
	releaseall
	end

NotableFriendship_Text_NumberRegistered:
	.string "Registered {STR_VAR_1}'s number\n"
	.string "in the POKéGEAR.$"

@ The haunt pick screens: VAR conventions and the lesson post-selection script.
	.include "data/scripts/wayfarer_haunt_picks.inc"

@ Gym Leader rematches, called from the Gyms after this file's greeting.
	.include "data/scripts/wayfarer_gym_rematch.inc"
