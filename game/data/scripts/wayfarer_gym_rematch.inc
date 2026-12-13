@ Gym Leader rematches (Wayfarer only). Spec: .product/specs/gym-leader-rematches.md. C side: src/gym_rematch.c.

@ Called from a leader's own Gym object after their greeting, with the leader in VAR_0x8004. When no rematch is
@ offered it returns at once, and the Gym's own post-battle line follows. When one is offered the talk ends here:
@ the leader's offer, YES/NO, and on YES a battle at their rematch encounter for prize money. A win sets the day's
@ bit; a loss whites out as any trainer battle does, and the offer stands. NO plays the leader's NO voice bit.
@ A double the party can't fill (Tate & Liza's) asks the player to come back with two POKéMON instead, with no
@ YES/NO. BufferOffer's results are GYM_REMATCH_OFFER_* (include/constants/gym_rematch.h).
#include "constants/gym_rematch.h"

GymRematch_EventScript_TryOffer::
	specialvar VAR_RESULT, GymRematch_BufferOffer
	goto_if_eq VAR_RESULT, GYM_REMATCH_OFFER_NONE, GymRematch_EventScript_NoOffer
	goto_if_eq VAR_RESULT, GYM_REMATCH_OFFER_NEED_TWO, GymRematch_EventScript_NeedTwo
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GymRematch_EventScript_Declined
	specialvar VAR_RESULT, GymRematch_SetUpBattle
	goto_if_eq VAR_RESULT, FALSE, GymRematch_EventScript_Farewell
	closemessage
	special PlayTrainerEncounterMusic
	dotrainerbattle
	special GymRematch_EndBattle
	goto GymRematch_EventScript_Farewell

GymRematch_EventScript_NeedTwo:
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto GymRematch_EventScript_Farewell

GymRematch_EventScript_Declined:
	special GymRematch_BufferDeclined
	msgbox gStringVar4, MSGBOX_DEFAULT
GymRematch_EventScript_Farewell:
	@ Norman in the native Hoenn household is the player's father: his Gym talk has no greeting or farewell.
	specialvar VAR_RESULT, GymRematch_SaysFarewell
	goto_if_eq VAR_RESULT, FALSE, GymRematch_EventScript_Release
	call NotableTalk_EventScript_Farewell
GymRematch_EventScript_Release:
	release
	end

GymRematch_EventScript_NoOffer:
	return
