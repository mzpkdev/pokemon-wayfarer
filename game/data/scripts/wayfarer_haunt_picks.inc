#include "constants/haunt_item_kinds.h"

@ Haunt pick screens (Wayfarer only): notable-haunts.md "Bag kind screen" and "Storage-screen modes".
@ C side: src/haunt_picks.c (the Bag kind screen) and src/chooseboxmon.c (the storage-screen modes).
@
@ Bring me: setvar VAR_0x8005, HAUNT_ITEM_KIND_*; specialvar VAR_RESULT, HasItemOfKind answers the
@ none-owned case; then, as Route 14's berry pick does:
@	fadescreen FADE_TO_BLACK
@	special Bag_ChooseItemOfKind
@	waitstate
@ which leaves an item of the kind in VAR_ITEM_ID, or ITEM_NONE on a cancel, back on the field.
@ Remove it with removeitem VAR_ITEM_ID, 1 only once the reward is given.
@
@ Catch me one: setvar VAR_0x8009, SPECIES_*; checkboxmonselectable SELECT_PC_MON_SPECIES_ANY_FORM
@ answers the none-to-show case; chooseboxmon SELECT_PC_MON_SPECIES_ANY_FORM + waitstate leaves VAR_RESULT
@ TRUE for a match, FALSE for a dimmed pick or a cancel. Branch on VAR_RESULT only: after a dimmed
@ pick VAR_0x8004 still holds the slot.
@
@ A lesson: setvar VAR_0x8006, NOTABLE_TRAINER_*; checkboxmonselectable SELECT_PC_MON_HAUNT_LESSON answers
@ the NOT_READY case; chooseboxmon SELECT_PC_MON_HAUNT_LESSON + waitstate runs the pick and the usual
@ learn-move prompts. VAR_RESULT is TRUE once a move was learned, and VAR_0x8005 holds it; FALSE on a
@ cancel or a refused move.

@ The lesson mode's post-selection script (sPcMonSelectionTypes), as MoveTutor_AfterChooseBoxMon with
@ the move picked from the trainer's move pool.
Haunt_AfterChooseLessonMon::
	waitstate
	special Haunt_PrepareLessonMove
	special CanTeachMoveBoxMon
	waitstate
	return
