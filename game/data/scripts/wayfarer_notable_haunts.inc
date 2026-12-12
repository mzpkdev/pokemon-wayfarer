@ A haunt's placed trainer and buddy (Wayfarer only). Spec: notable haunts, "Talk flow", "Quests", "Rewards and claims"
@ and "Presentation". C side: src/notable_haunt_talk.c (the talk), src/notable_haunt_quests.c (quests and rewards),
@ src/notable_one_on_one.c and src/notable_quiz.c. The talk and the buddy scripts are attached to the haunt's runtime
@ objects in field_control_avatar.c.

@ The talk: the greeting by friendship stage, then the quest proposal (ASK, the proposal line, YES / NO, then the
@ trainer's YES or NO) while the quest is open this placement, the done flow once a found keepsake waits, or QUIRK once
@ it has paid out, then BYE. YES runs the haunt's quest: a walk starts (no BYE: the trainer follows the player), a
@ search opens, and the quests below run. At a Catch me one haunt whose species was asked for, the showing takes the
@ proposal's place. The trainer's name shows in the namebox. Talking adds no friendship.
NotableHaunt_EventScript_Talk::
	lock
	faceplayer
	specialvar VAR_RESULT, NotableHaunt_PrepareTalk
	goto_if_eq VAR_RESULT, HAUNT_TALK_NONE, NotableHaunt_EventScript_TalkEnd
	copyvar VAR_0x8007, VAR_RESULT
	special NotableHaunt_SetSpeaker
	call NotableTalk_EventScript_Greeting
	goto_if_eq VAR_0x8007, HAUNT_TALK_PROPOSAL, NotableHaunt_EventScript_Proposal
	goto_if_eq VAR_0x8007, HAUNT_TALK_SHOW, NotableHaunt_EventScript_CatchMeOneShow
	goto_if_eq VAR_0x8007, HAUNT_TALK_DONE, NotableHaunt_EventScript_TalkDone
	goto_if_eq VAR_0x8007, HAUNT_TALK_FOLLOW_UP, NotableHaunt_EventScript_FollowUp
	goto_if_eq VAR_0x8007, HAUNT_TALK_OWED, NotableHaunt_EventScript_Owed
	goto_if_eq VAR_0x8007, HAUNT_TALK_CALLBACK, NotableHaunt_EventScript_HandicapCallback
	goto_if_eq VAR_0x8007, HAUNT_TALK_GATE, NotableHaunt_EventScript_HandicapGate
	goto_if_eq VAR_0x8007, HAUNT_TALK_NO_OFFER, NotableHaunt_EventScript_WantedNoOffer
NotableHaunt_EventScript_Quirk:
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
	goto_if_eq VAR_RESULT, NO, NotableHaunt_EventScript_No
	call NotableHaunt_EventScript_KeepTalk
	@ A walk starts, or Lost something's search opens; a walk with no able POKéMON is NOT_READY.
	specialvar VAR_0x8007, NotableHaunt_AcceptQuest
	goto_if_eq VAR_0x8007, HAUNT_ACCEPT_NOT_READY, NotableHaunt_EventScript_NotReady
	setvar VAR_0x8006, HAUNT_VOICE_YES
	call NotableHaunt_EventScript_Voice
	goto_if_eq VAR_0x8007, HAUNT_ACCEPT_WALK, NotableHaunt_EventScript_StartWalk
	specialvar VAR_RESULT, NotableHaunt_GetQuest
	switch VAR_RESULT
	case HAUNT_QUEST_CATCH_ME_ONE, NotableHaunt_EventScript_CatchMeOneAsk
	case HAUNT_QUEST_QUIZ, NotableHaunt_EventScript_Quiz
	case HAUNT_QUEST_ONE_ON_ONE, NotableHaunt_EventScript_OneOnOne
	case HAUNT_QUEST_BRING_ME, NotableHaunt_EventScript_BringMe
	case HAUNT_QUEST_SWAP_BATTLE, NotableHaunt_EventScript_SwapBattle
	case HAUNT_QUEST_HANDICAP, NotableHaunt_EventScript_Handicap
	case HAUNT_QUEST_EGG_SITTING, NotableHaunt_EventScript_EggSitting
	case HAUNT_QUEST_COURIER, NotableHaunt_EventScript_CourierGive
	case HAUNT_QUEST_TRADE, NotableHaunt_EventScript_Trade
	case HAUNT_QUEST_WANTED, NotableHaunt_EventScript_Wanted
	@ Lost something's search is open, and the other quests aren't built yet: YES only answers.
	goto NotableHaunt_EventScript_Farewell

NotableHaunt_EventScript_No:
	setvar VAR_0x8006, HAUNT_VOICE_NO
	call NotableHaunt_EventScript_Voice
	goto NotableHaunt_EventScript_Farewell

@ YES to a walk: the trainer's YES, then they follow the player.
NotableHaunt_EventScript_StartWalk:
	closemessage
	special NotableHaunt_BeginWalk
	release
	end

@ A found keepsake waits: the done flow, then BYE.
NotableHaunt_EventScript_TalkDone:
	call NotableHaunt_EventScript_QuestDone
	goto NotableHaunt_EventScript_Farewell

@ A completed quest, for the trainer in VAR_0x8004 at the haunt in VAR_0x8005 (from the talk, or from the field at a
@ walk's exit): the done line, PRAISE and the reward (NotableHaunt_EventScript_Complete). The caller says BYE. A
@ reward that waits leaves the claim clear, so the trainer proposes again.
NotableHaunt_EventScript_QuestDone:
	call NotableHaunt_EventScript_KeepTalk
	call NotableHaunt_EventScript_Complete
	return

@ ---- Walk with me ----

@ The walk's exit, before its warp (VAR_0x8004 and VAR_0x8005 set by the field): the done flow and BYE, the follower
@ leaves (the trainer is back at their haunt), then the player steps through.
NotableHaunt_EventScript_WalkExit::
	lockall
	call NotableHaunt_EventScript_QuestDone
	special NotableHaunt_SetSpeaker
	call NotableTalk_EventScript_Farewell
	special NotableHaunt_EndWalk
	goto NotableHaunt_EventScript_TakeWalkWarp

@ A wrong exit: YES gives up (the trainer's NO, the walk ends unpaid, and the player leaves); NO steps the player
@ back one tile and the walk goes on.
NotableHaunt_EventScript_WrongExit::
	lockall
	msgbox NotableHaunt_Text_GiveUp, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NotableHaunt_EventScript_StepBack
	setvar VAR_0x8006, HAUNT_VOICE_NO
	call NotableHaunt_EventScript_Voice
	closemessage
	special NotableHaunt_EndWalk
NotableHaunt_EventScript_TakeWalkWarp:
	specialvar VAR_RESULT, NotableHaunt_TakeWalkWarp
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_WalkReleaseAll
	waitstate
	end

@ The follower behind the player steps onto the player's tile as the player steps back (VAR_0x8006, DIR_NONE when it
@ stands elsewhere), so the two swap tiles.
NotableHaunt_EventScript_StepBack:
	closemessage
	specialvar VAR_RESULT, NotableHaunt_GetStepBack
	call_if_eq VAR_0x8006, DIR_NORTH, NotableHaunt_EventScript_FollowerUp
	call_if_eq VAR_0x8006, DIR_SOUTH, NotableHaunt_EventScript_FollowerDown
	call_if_eq VAR_0x8006, DIR_WEST, NotableHaunt_EventScript_FollowerLeft
	call_if_eq VAR_0x8006, DIR_EAST, NotableHaunt_EventScript_FollowerRight
	switch VAR_RESULT
	case DIR_NORTH, NotableHaunt_EventScript_StepBackUp
	case DIR_SOUTH, NotableHaunt_EventScript_StepBackDown
	case DIR_WEST, NotableHaunt_EventScript_StepBackLeft
	case DIR_EAST, NotableHaunt_EventScript_StepBackRight
NotableHaunt_EventScript_WalkReleaseAll:
	releaseall
	end

NotableHaunt_EventScript_StepBackUp:
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	goto NotableHaunt_EventScript_StepBackDone

NotableHaunt_EventScript_StepBackDown:
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	goto NotableHaunt_EventScript_StepBackDone

NotableHaunt_EventScript_StepBackLeft:
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	goto NotableHaunt_EventScript_StepBackDone

NotableHaunt_EventScript_StepBackRight:
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
NotableHaunt_EventScript_StepBackDone:
	waitmovement LOCALID_PLAYER
	goto_if_eq VAR_0x8006, DIR_NONE, NotableHaunt_EventScript_StepBackReleased
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
NotableHaunt_EventScript_StepBackReleased:
	releaseall
	end

NotableHaunt_EventScript_FollowerUp:
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, Common_Movement_WalkUp
	return

NotableHaunt_EventScript_FollowerDown:
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, Common_Movement_WalkDown
	return

NotableHaunt_EventScript_FollowerLeft:
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, Common_Movement_WalkLeft
	return

NotableHaunt_EventScript_FollowerRight:
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, Common_Movement_WalkRight
	return

@ Talking to the walk's follower: "Giving up on the walk?" (YES: the trainer's NO, and the walk ends unpaid), or
@ aboard at sea the bed's question, the trainer's cabin standing in for one the player hasn't earned.
NotableHaunt_EventScript_WalkerTalk::
	lock
	specialvar VAR_RESULT, NotableHaunt_PrepareWalkerTalk
	goto_if_eq VAR_RESULT, HAUNT_WALKER_NONE, NotableHaunt_EventScript_WalkRelease
	goto_if_eq VAR_RESULT, HAUNT_WALKER_SLEEP, Ferry_EventScript_SleepAsk
	msgbox NotableHaunt_Text_GiveUp, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NotableHaunt_EventScript_WalkRelease
	setvar VAR_0x8006, HAUNT_VOICE_NO
	call NotableHaunt_EventScript_Voice
	closemessage
	special NotableHaunt_EndWalk
NotableHaunt_EventScript_WalkRelease:
	release
	end

@ By sea, the exit sailor aboard, called before going ashore: at the ship's next port the walk completes (the done flow
@ and BYE, and the follower leaves); at the port it started from, "Giving up on the walk?" (NO stays aboard).
NotableHaunt_EventScript_WalkAshore::
	specialvar VAR_RESULT, NotableHaunt_GetWalkAshore
	goto_if_eq VAR_RESULT, HAUNT_ASHORE_DONE, NotableHaunt_EventScript_WalkAshoreDone
	goto_if_eq VAR_RESULT, HAUNT_ASHORE_GIVE_UP, NotableHaunt_EventScript_WalkAshoreGiveUp
	return

NotableHaunt_EventScript_WalkAshoreDone:
	call NotableHaunt_EventScript_QuestDone
	special NotableHaunt_SetSpeaker
	call NotableTalk_EventScript_Farewell
	special NotableHaunt_EndWalk
	return

NotableHaunt_EventScript_WalkAshoreGiveUp:
	msgbox NotableHaunt_Text_GiveUp, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, NotableHaunt_EventScript_WalkRelease
	setvar VAR_0x8006, HAUNT_VOICE_NO
	call NotableHaunt_EventScript_Voice
	closemessage
	special NotableHaunt_EndWalk
	return

NotableHaunt_Text_GiveUp:
	.string "Giving up on the walk?$"

@ ---- Lost something ----

@ The active lost spot, faced while its search is open: the keepsake is found, and the next talk completes the quest.
NotableHaunt_EventScript_FoundKeepsake::
	lockall
	special NotableHaunt_FindKeepsake
	playfanfare MUS_OBTAIN_ITEM
	message NotableHaunt_Text_FoundKeepsake
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	releaseall
	end

NotableHaunt_Text_FoundKeepsake:
	.string "{PLAYER} found the lost keepsake!$"

@ The voice bit in VAR_0x8006, spoken by the trainer in VAR_0x8004.
NotableHaunt_EventScript_Voice:
	special NotableHaunt_SetSpeaker
	special NotableHaunt_BufferVoice
	msgbox gStringVar4, MSGBOX_DEFAULT
	return

@ The talk's trainer and haunt, kept while a pick screen, a battle or the reward borrows VAR_0x8004 and VAR_0x8005.
NotableHaunt_EventScript_KeepTalk:
	copyvar VAR_HAUNT_CHARACTER, VAR_0x8004
	copyvar VAR_HAUNT_NUMBER, VAR_0x8005
	return

NotableHaunt_EventScript_RestoreTalk:
	copyvar VAR_0x8004, VAR_HAUNT_CHARACTER
	copyvar VAR_0x8005, VAR_HAUNT_NUMBER
	return

NotableHaunt_EventScript_NotReady:
	call NotableHaunt_EventScript_RestoreTalk
	setvar VAR_0x8006, HAUNT_VOICE_NOT_READY
	call NotableHaunt_EventScript_Voice
	goto NotableHaunt_EventScript_Farewell

@ A failed attempt: the haunt's loss line, else NOT_READY, then BYE. The quest stays open.
NotableHaunt_EventScript_Lost:
	call NotableHaunt_EventScript_RestoreTalk
	specialvar VAR_RESULT, NotableHaunt_BufferLossLine
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_NotReady
	special NotableHaunt_SetSpeaker
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto NotableHaunt_EventScript_Farewell

@ The quest is done: the haunt's done line (if it has one), PRAISE, then the reward. VAR_RESULT TRUE once the reward
@ is given; FALSE when it waits, which leaves the quest open.
NotableHaunt_EventScript_Complete:
	call NotableHaunt_EventScript_RestoreTalk
	specialvar VAR_RESULT, NotableHaunt_BufferDoneLine
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_Praise
	special NotableHaunt_SetSpeaker
	msgbox gStringVar4, MSGBOX_DEFAULT
NotableHaunt_EventScript_Praise:
	setvar VAR_0x8006, HAUNT_VOICE_PRAISE
	call NotableHaunt_EventScript_Voice
	call NotableHaunt_EventScript_Reward
	return

@ --- Catch me one (spec "Catch me one") ---------------------------------------------------------------------------

@ YES: the asked bit; the showing comes at a later talk.
NotableHaunt_EventScript_CatchMeOneAsk:
	special NotableHaunt_SetAsked
	goto NotableHaunt_EventScript_Farewell

@ The showing: the storage screen over the party and the boxes, every POKéMON but the species dimmed. A match is
@ shown, never handed over. A cancel or a dimmed pick changes nothing.
NotableHaunt_EventScript_CatchMeOneShow:
	call NotableHaunt_EventScript_KeepTalk
	special NotableHaunt_PrepareQuestArg
	checkboxmonselectable SELECT_PC_MON_SPECIES_ANY_FORM
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_NotReady
	closemessage
	chooseboxmon SELECT_PC_MON_SPECIES_ANY_FORM
	waitstate
	call NotableHaunt_EventScript_RestoreTalk
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_Farewell
	call NotableHaunt_EventScript_Complete
	goto NotableHaunt_EventScript_Farewell

@ --- Quiz (spec "Quiz") -------------------------------------------------------------------------------------------

@ Three questions, one at a time, from the trainer's aces now. A wrong answer ends the attempt at once.
NotableHaunt_EventScript_Quiz:
	setvar VAR_0x8005, 0
NotableHaunt_EventScript_QuizQuestion:
	special NotableQuiz_PrepareQuestion
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_QuizEnd
	special NotableHaunt_SetSpeaker
	message gStringVar4
	waitmessage
	dynmultistack 0, 0, TRUE, 4, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_0x8006, VAR_RESULT
	specialvar VAR_RESULT, NotableQuiz_IsAnswerCorrect
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_Lost
	addvar VAR_0x8005, 1
	goto_if_lt VAR_0x8005, HAUNT_QUIZ_QUESTIONS, NotableHaunt_EventScript_QuizQuestion
	call NotableHaunt_EventScript_Complete
NotableHaunt_EventScript_QuizEnd:
	call NotableHaunt_EventScript_RestoreTalk
	goto NotableHaunt_EventScript_Farewell

@ --- One on one (spec "One on one") -------------------------------------------------------------------------------

@ One able POKéMON on the choose-party screen against the trainer's lead ace: no prize money, no whiteout. A cancel
@ starts nothing. A loss plays the haunt's loss line (or NOT_READY) and leaves the quest open.
NotableHaunt_EventScript_OneOnOne:
	specialvar VAR_RESULT, NotableHaunt_HasAblePick
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_NotReady
	closemessage
	fadescreen FADE_TO_BLACK
	special NotableOneOnOne_ChooseMon
	waitstate
	call NotableHaunt_EventScript_RestoreTalk
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_Farewell
	specialvar VAR_RESULT, NotableOneOnOne_SetUp
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_NotReady
	special PlayTrainerEncounterMusic
	dotrainerbattle
	specialvar VAR_RESULT, NotableOneOnOne_End
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_Lost
	call NotableHaunt_EventScript_Complete
	goto NotableHaunt_EventScript_Farewell

@ --- Swap battle (spec "Swap battle") -------------------------------------------------------------------------------

@ The pick on One on one's choose-one screen, then the set-up and the reveal, then the battle with the sides
@ swapped: the player fights with the trainer's ace, the trainer with a healed copy of the pick. SetUp, the battle
@ and End run with no save point between them, and the party comes back untouched. Cancelling the pick ends the
@ talk with nothing lost; a refused set-up gives NOT_READY before any reveal.
NotableHaunt_EventScript_SwapBattle:
	specialvar VAR_RESULT, NotableHaunt_HasAblePick
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_NotReady
	closemessage
	fadescreen FADE_TO_BLACK
	special NotableOneOnOne_ChooseMon
	waitstate
	call NotableHaunt_EventScript_RestoreTalk
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_Farewell
	@ Set up before the reveal, so the twist never promises a battle that can't run.
	special NotableHaunt_PrepareSwap
	specialvar VAR_RESULT, NotableSwap_SetUp
	call NotableHaunt_EventScript_RestoreTalk
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_NotReady
	special NotableHaunt_SetSpeaker
	special NotableHaunt_BufferSwapReveal
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	special PlayTrainerEncounterMusic
	dotrainerbattle
	specialvar VAR_RESULT, NotableSwap_End
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_Lost
	call NotableHaunt_EventScript_Complete
	goto NotableHaunt_EventScript_Farewell

@ --- Handicap (spec "Handicap") ---------------------------------------------------------------------------------

@ The whole party against the trainer's lone, boosted ace, at once after YES. The attempt is spent as the battle ends,
@ win or lose, and both pay: the outcome line, PRAISE after a win only, then the reward. The reward is owed from the
@ battle's end until it is given, so one that waits plays again at the next talk.
NotableHaunt_EventScript_Handicap:
	closemessage
	copyvar VAR_0x8006, VAR_HAUNT_NUMBER
	specialvar VAR_RESULT, NotableHandicap_SetUp
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_NotReady
	special PlayTrainerEncounterMusic
	dotrainerbattle
	specialvar VAR_RESULT, NotableHandicap_End
	@ Owed only once the battle has spent the attempt; a battle that never ran pays nothing.
	specialvar VAR_RESULT, NotableHaunt_SetOwed
	call NotableHaunt_EventScript_RestoreTalk
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_Farewell
NotableHaunt_EventScript_HandicapOutcome:
	call NotableHaunt_EventScript_RestoreTalk
	specialvar VAR_RESULT, NotableHaunt_BufferHandicapOutcome
	copyvar VAR_0x8007, VAR_RESULT
	special NotableHaunt_SetSpeaker
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto_if_eq VAR_0x8007, FALSE, NotableHaunt_EventScript_HandicapReward
	setvar VAR_0x8006, HAUNT_VOICE_PRAISE
	call NotableHaunt_EventScript_Voice
NotableHaunt_EventScript_HandicapReward:
	call NotableHaunt_EventScript_Reward
	goto NotableHaunt_EventScript_Farewell

@ After the attempt: the callback by win or loss, then BYE with no QUIRK. It sets the claim, so it plays once.
NotableHaunt_EventScript_HandicapCallback:
	special NotableHaunt_HandicapCallback
	special NotableHaunt_SetSpeaker
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto NotableHaunt_EventScript_Farewell

@ The trainer is no longer far enough ahead: the gate line, QUIRK and BYE. Nothing is spent.
NotableHaunt_EventScript_HandicapGate:
	special NotableHaunt_BufferHandicapGate
	special NotableHaunt_SetSpeaker
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto NotableHaunt_EventScript_Quirk

@ A reward that waited after an outcome: the outcome again, then the reward. The talk step sends only quests whose
@ owed completion is built: Handicap's, and Trade's, which Wanted shares.
NotableHaunt_EventScript_Owed:
	call NotableHaunt_EventScript_KeepTalk
	specialvar VAR_RESULT, NotableHaunt_GetQuest
	goto_if_eq VAR_RESULT, HAUNT_QUEST_HANDICAP, NotableHaunt_EventScript_HandicapOutcome
	goto_if_eq VAR_RESULT, HAUNT_QUEST_TRADE, NotableHaunt_EventScript_TradeDone
	goto_if_eq VAR_RESULT, HAUNT_QUEST_WANTED, NotableHaunt_EventScript_TradeDone
	goto NotableHaunt_EventScript_Farewell

@ --- Trade (spec "Trade") ------------------------------------------------------------------------------------------

@ After YES: the engine's refusals, the party-only pick, the value check (none on a trade-back), the held item, then
@ the scene and the traded-slot record, with no save point between them. The trade specials read the character in
@ VAR_0x8006 and the pick in VAR_0x8004, so no voice line plays from the pick to the record. Once traded, the reward
@ is owed until it is given, so one that waits plays the done flow again at the next talk.
NotableHaunt_EventScript_Trade::
	copyvar VAR_0x8006, VAR_HAUNT_CHARACTER
	specialvar VAR_RESULT, NotableTrade_SetUp
	goto_if_ne VAR_RESULT, NOTABLE_TRADE_REFUSAL_NONE, NotableHaunt_EventScript_NotReady
	closemessage
	chooseboxmon SELECT_PC_MON_NOTABLE_TRADE
	waitstate
@ The pick's result in VAR_0x8004; the mechanics tests start here.
NotableHaunt_EventScript_TradePicked::
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, NotableHaunt_EventScript_TradeCancelled
	specialvar VAR_RESULT, NotableTrade_CheckValue
	goto_if_eq VAR_RESULT, NOTABLE_TRADE_PICK_UNFAIR, NotableHaunt_EventScript_TradeUnfair
	goto_if_eq VAR_RESULT, NOTABLE_TRADE_PICK_FUSED, NotableHaunt_EventScript_TradeFused
	specialvar VAR_RESULT, NotableTrade_TakeHeldItem
	goto_if_eq VAR_RESULT, NOTABLE_TRADE_ITEM_BAG_FULL, NotableHaunt_EventScript_TradeBagFull
	goto_if_eq VAR_RESULT, NOTABLE_TRADE_ITEM_MAILBOX_FULL, NotableHaunt_EventScript_TradeMailboxFull
	special NotableTrade_Prepare
	special DoInGameTradeScene
	waitstate
	special NotableTrade_Finish
	specialvar VAR_RESULT, NotableHaunt_SetOwed
NotableHaunt_EventScript_TradeDone:
	call NotableHaunt_EventScript_Complete
	goto NotableHaunt_EventScript_Farewell

NotableHaunt_EventScript_TradeCancelled:
	call NotableHaunt_EventScript_RestoreTalk
	goto NotableHaunt_EventScript_Farewell

@ The value check refused the pick: the trainer's line, then their NO. Nothing is lost, and the quest stays open.
NotableHaunt_EventScript_TradeUnfair:
	call NotableHaunt_EventScript_RestoreTalk
	special NotableHaunt_SetSpeaker
	setvar VAR_0x8006, HAUNT_TRADE_LINE_UNFAIR
	special NotableHaunt_BufferTradeLine
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto NotableHaunt_EventScript_No

NotableHaunt_EventScript_TradeFused:
	setvar VAR_0x8006, HAUNT_TRADE_LINE_FUSED
	goto NotableHaunt_EventScript_TradeSystemLine

NotableHaunt_EventScript_TradeBagFull:
	setvar VAR_0x8006, HAUNT_TRADE_LINE_BAG_FULL
	goto NotableHaunt_EventScript_TradeSystemLine

NotableHaunt_EventScript_TradeMailboxFull:
	setvar VAR_0x8006, HAUNT_TRADE_LINE_MAILBOX_FULL
@ A system line that ends the talk with nothing traded: BYE, and the quest stays open.
NotableHaunt_EventScript_TradeSystemLine:
	call NotableHaunt_EventScript_RestoreTalk
	special NotableHaunt_ClearSpeaker
	special NotableHaunt_BufferTradeLine
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto NotableHaunt_EventScript_Farewell

@ --- Wanted (spec "Wanted") ----------------------------------------------------------------------------------------

@ After YES: Trade's flow with Wanted's own specials, which take the trade-back's path while the trainer holds a traded
@ slot. The talk step derived the wanted species into VAR_0x8009 (SPECIES_NONE on a trade-back), and nothing in the
@ talk writes it again: SetUp checks it against the haunt's once more, and the pick, the check and the trade read it.
@ The offer line names the filler, then the screen opens over the party with only the wanted species to pick. Its
@ refusals, the held item, the scene, the record and the completion are Trade's.
NotableHaunt_EventScript_Wanted::
	copyvar VAR_0x8006, VAR_HAUNT_CHARACTER
	specialvar VAR_RESULT, NotableWanted_SetUp
	goto_if_ne VAR_RESULT, NOTABLE_TRADE_REFUSAL_NONE, NotableHaunt_EventScript_NotReady
	goto_if_eq VAR_0x8009, SPECIES_NONE, NotableHaunt_EventScript_WantedPick
	@ SetUp buffered {WANTED} and {FILLER}; the line borrows VAR_0x8006, the trade specials' character.
	special NotableHaunt_SetSpeaker
	setvar VAR_0x8006, HAUNT_TRADE_LINE_WANTED_OFFER
	special NotableHaunt_BufferTradeLine
	msgbox gStringVar4, MSGBOX_DEFAULT
	copyvar VAR_0x8006, VAR_HAUNT_CHARACTER
NotableHaunt_EventScript_WantedPick:
	closemessage
	chooseboxmon SELECT_PC_MON_NOTABLE_WANTED
	waitstate
@ The pick's result in VAR_0x8004; the mechanics tests start here.
NotableHaunt_EventScript_WantedPicked::
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, NotableHaunt_EventScript_TradeCancelled
	specialvar VAR_RESULT, NotableWanted_CheckPick
	goto_if_eq VAR_RESULT, NOTABLE_TRADE_PICK_UNFAIR, NotableHaunt_EventScript_TradeUnfair
	goto_if_eq VAR_RESULT, NOTABLE_TRADE_PICK_FUSED, NotableHaunt_EventScript_TradeFused
	specialvar VAR_RESULT, NotableTrade_TakeHeldItem
	goto_if_eq VAR_RESULT, NOTABLE_TRADE_ITEM_BAG_FULL, NotableHaunt_EventScript_TradeBagFull
	goto_if_eq VAR_RESULT, NOTABLE_TRADE_ITEM_MAILBOX_FULL, NotableHaunt_EventScript_TradeMailboxFull
	@ No offer left to hand over: nothing is built, and the scene never plays (the held item stays in the Bag).
	specialvar VAR_RESULT, NotableWanted_Prepare
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_NotReady
	special DoInGameTradeScene
	waitstate
	@ Finish answers FALSE only with no record to write, which can't follow a scene that ran: SetUp found the record
	@ free (or the trade-back's own), and the scene hands over the filler Prepare built, which Finish finds by its
	@ personality and OT. The trade stands either way, so the talk completes.
	specialvar VAR_RESULT, NotableWanted_Finish
	specialvar VAR_RESULT, NotableHaunt_SetOwed
	goto NotableHaunt_EventScript_TradeDone

@ Nothing fair to offer, in the proposal's place: the trainer's no-offer line, NOT_READY, then BYE; the claim stays
@ clear.
NotableHaunt_EventScript_WantedNoOffer::
	special NotableHaunt_SetSpeaker
	bufferspeciesname STR_VAR_1, VAR_0x8009
	setvar VAR_0x8006, HAUNT_TRADE_LINE_WANTED_NO_FAIR
	special NotableHaunt_BufferTradeLine
	msgbox gStringVar4, MSGBOX_DEFAULT
	setvar VAR_0x8006, HAUNT_VOICE_NOT_READY
	call NotableHaunt_EventScript_Voice
	goto NotableHaunt_EventScript_Farewell

@ --- Follow-ups (spec "Talk flow") --------------------------------------------------------------------------------

@ A quest from an earlier meeting takes the talk's second step: Courier's delivery, else Egg sitting's, else Courier's
@ trail.
NotableHaunt_EventScript_FollowUp:
	specialvar VAR_RESULT, NotableHaunt_GetFollowUp
	goto_if_eq VAR_RESULT, HAUNT_FOLLOW_UP_DELIVERY, NotableHaunt_EventScript_CourierDelivery
	goto_if_eq VAR_RESULT, HAUNT_FOLLOW_UP_EGG, NotableHaunt_EventScript_EggFollowUp
	goto_if_eq VAR_RESULT, HAUNT_FOLLOW_UP_TRAIL, NotableHaunt_EventScript_CourierTrail
	goto NotableHaunt_EventScript_Farewell

@ Courier's YES (spec "Giving the parcel"): the PARCEL, the courier state and the claim, with no reward; with no room
@ in Key Items nothing is given, NOT_READY, and the quest stays open.
NotableHaunt_EventScript_CourierGive:
	specialvar VAR_RESULT, NotableCourier_Give
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_NotReady
	special NotableHaunt_ClearSpeaker
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message NotableHaunt_Text_ReceivedParcel
	waitmessage
	waitfanfare
	waitbuttonpress
	goto NotableHaunt_EventScript_Farewell

NotableHaunt_Text_ReceivedParcel:
	.string "{PLAYER} received the PARCEL.$"

@ The recipient's delivery (spec "Delivery"), through the shared Courier script: the line, PRAISE and the reward with
@ no haunt, then the parcel settles. The talk step offers it only while the reward can be given now.
NotableHaunt_EventScript_CourierDelivery:
	call NotableCourier_EventScript_Deliver
	goto NotableHaunt_EventScript_Farewell

@ The sender's trail (spec "Refreshing the trail"): where the recipient is, once, until a recompute can have moved them.
NotableHaunt_EventScript_CourierTrail:
	special NotableHaunt_SetSpeaker
	specialvar VAR_RESULT, NotableCourier_BufferTrail
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_Farewell
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto NotableHaunt_EventScript_Farewell

@ --- Egg sitting (spec "Egg sitting") -----------------------------------------------------------------------------

@ YES gives the egg, to the PC with a full party; with the PC full too, NOT_READY and the quest stays open. Giving
@ it sets the claim and the follow-up bit, with no reward: the reward waits for the hatched follow-up.
NotableHaunt_EventScript_EggSitting:
	specialvar VAR_RESULT, NotableEgg_Give
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, NotableHaunt_EventScript_NotReady
	copyvar VAR_0x8007, VAR_RESULT
	special NotableHaunt_EggGiven
	special NotableHaunt_ClearSpeaker
	playfanfare MUS_OBTAIN_ITEM
	setvar VAR_0x8006, HAUNT_EGG_LINE_RECEIVED
	special NotableHaunt_BufferEggLine
	message gStringVar4
	waitmessage
	waitfanfare
	waitbuttonpress
	goto_if_ne VAR_0x8007, MON_GIVEN_TO_PC, NotableHaunt_EventScript_Farewell
	setvar VAR_0x8006, HAUNT_EGG_LINE_TO_PC
	special NotableHaunt_BufferEggLine
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto NotableHaunt_EventScript_Farewell

@ "Still holding on to my egg?", then by what the player has: the hatchling pays the reward with no claim, an egg may
@ be kept or given back, and one that is gone is explained. It plays once per meeting, or as soon as it has hatched
@ and the reward can be given now.
NotableHaunt_EventScript_EggFollowUp:
	special NotableHaunt_SetFollowUpPlayed
	setvar VAR_0x8006, HAUNT_EGG_LINE_ASK
	call NotableHaunt_EventScript_EggLine
	specialvar VAR_RESULT, NotableEgg_Find
	goto_if_eq VAR_RESULT, NOTABLE_EGG_HATCHLING, NotableHaunt_EventScript_EggHatched
	goto_if_eq VAR_RESULT, NOTABLE_EGG_EGG, NotableHaunt_EventScript_EggStill
	special NotableHaunt_ClearSpeaker
	setvar VAR_0x8006, HAUNT_EGG_LINE_EXPLAINED
	special NotableHaunt_BufferEggLine
	msgbox gStringVar4, MSGBOX_DEFAULT
	setvar VAR_0x8006, HAUNT_EGG_LINE_WHAT
	call NotableHaunt_EventScript_EggLine
	setvar VAR_0x8006, HAUNT_EGG_LINE_GOOD_HANDS
	call NotableHaunt_EventScript_EggLine
	special NotableEgg_Settle
	goto NotableHaunt_EventScript_Farewell

NotableHaunt_EventScript_EggHatched:
	setvar VAR_0x8006, HAUNT_EGG_LINE_HATCHED
	call NotableHaunt_EventScript_EggLine
	setvar VAR_0x8006, HAUNT_VOICE_PRAISE
	call NotableHaunt_EventScript_Voice
	@ The reward belongs to no placement: the trainer is paid, and the haunt's own quest stays as it was. Reward keeps
	@ VAR_0x8005 as the haunt, so it is 0 here and after.
	setvar VAR_0x8005, 0
	call NotableHaunt_EventScript_Reward
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_Farewell
	special NotableEgg_Settle
	goto NotableHaunt_EventScript_Farewell

NotableHaunt_EventScript_EggStill:
	special NotableHaunt_SetSpeaker
	setvar VAR_0x8006, HAUNT_EGG_LINE_STILL
	special NotableHaunt_BufferEggLine
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, NotableHaunt_EventScript_EggTakeBack
	setvar VAR_0x8006, HAUNT_VOICE_YES
	call NotableHaunt_EventScript_Voice
	goto NotableHaunt_EventScript_Farewell

NotableHaunt_EventScript_EggTakeBack:
	specialvar VAR_RESULT, NotableEgg_TakeBack
	setvar VAR_0x8006, HAUNT_EGG_LINE_TAKEN_BACK
	call NotableHaunt_EventScript_EggLine
	goto NotableHaunt_EventScript_Farewell

@ The Egg sitting line in VAR_0x8006, spoken by the trainer in VAR_0x8004.
NotableHaunt_EventScript_EggLine:
	special NotableHaunt_SetSpeaker
	special NotableHaunt_BufferEggLine
	msgbox gStringVar4, MSGBOX_DEFAULT
	return

@ --- Bring me (spec "Bring me") -----------------------------------------------------------------------------------

@ The Bag on the kind's pocket. A pick of the kind is handed over once the reward is given; a reward that waits
@ leaves it in the Bag. With none of the kind, NOT_READY and the Bag doesn't open.
NotableHaunt_EventScript_BringMe:
	special NotableHaunt_PrepareQuestArg
	specialvar VAR_RESULT, HasItemOfKind
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_NotReady
	closemessage
	fadescreen FADE_TO_BLACK
	special Bag_ChooseItemOfKind
	waitstate
	call NotableHaunt_EventScript_RestoreTalk
	goto_if_eq VAR_ITEM_ID, ITEM_NONE, NotableHaunt_EventScript_Farewell
	copyvar VAR_0x8009, VAR_ITEM_ID
	call NotableHaunt_EventScript_Complete
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_Farewell
	removeitem VAR_0x8009, 1
	goto NotableHaunt_EventScript_Farewell

@ --- The reward (spec "Rewards and claims") -----------------------------------------------------------------------

@ Called with VAR_0x8004 = character and VAR_0x8005 = haunt, after the done line and PRAISE. The next reward-pool
@ entry: an item through GIFT (a full Bag waits) or a lesson (a cancel waits; nobody able to learn: NOT_READY);
@ else the fallback's prize money. Once given, NotableHaunt_ClaimReward sets the claim, moves the counter for a pool
@ entry, and adds the quest's friendship. VAR_RESULT TRUE once given, FALSE when it waits.
NotableHaunt_EventScript_Reward::
	call NotableHaunt_EventScript_KeepTalk
	specialvar VAR_RESULT, NotableHaunt_PrepareReward
	goto_if_eq VAR_RESULT, HAUNT_REWARD_ITEM, NotableHaunt_EventScript_RewardItem
	goto_if_eq VAR_RESULT, HAUNT_REWARD_LESSON, NotableHaunt_EventScript_RewardLesson
	special NotableHaunt_GiveFallbackMoney
	closemessage
	special NotableHaunt_ClearSpeaker
	playse SE_SHOP
	msgbox NotableHaunt_Text_ReceivedMoney, MSGBOX_DEFAULT
	goto NotableHaunt_EventScript_RewardGiven

NotableHaunt_EventScript_RewardItem:
	setvar VAR_0x8006, HAUNT_VOICE_GIFT
	call NotableHaunt_EventScript_Voice
	closemessage
	special NotableHaunt_ClearSpeaker
	giveitem VAR_0x8008
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_RewardWaits
	goto NotableHaunt_EventScript_RewardGiven

NotableHaunt_EventScript_RewardLesson:
	checkboxmonselectable SELECT_PC_MON_HAUNT_LESSON
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_RewardNotReady
	closemessage
	chooseboxmon SELECT_PC_MON_HAUNT_LESSON
	waitstate
	goto_if_eq VAR_RESULT, FALSE, NotableHaunt_EventScript_RewardWaits
NotableHaunt_EventScript_RewardGiven:
	call NotableHaunt_EventScript_RestoreTalk
	special NotableHaunt_ClaimReward
	setvar VAR_RESULT, TRUE
	return

NotableHaunt_EventScript_RewardNotReady:
	call NotableHaunt_EventScript_RestoreTalk
	setvar VAR_0x8006, HAUNT_VOICE_NOT_READY
	call NotableHaunt_EventScript_Voice
NotableHaunt_EventScript_RewardWaits:
	call NotableHaunt_EventScript_RestoreTalk
	setvar VAR_RESULT, FALSE
	return

NotableHaunt_Text_ReceivedMoney:
	.string "{PLAYER} received ¥{STR_VAR_1}.$"

@ The buddy POKéMON: it faces the player and cries, as a standing overworld POKéMON does.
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

@ Courier (spec notable haunts, Courier: Delivery; Courier engine). C side: src/notable_courier.c.

@ The delivery to the recipient in VAR_0x8004, at a haunt or at their Gym object, after the greeting: their thanks
@ naming the sender, PRAISE, then their reward with no haunt (their next pool entry, counter and +10, claiming no
@ haunt). Once it is given the parcel settles: the PARCEL goes and the sender gets +10. A reward that waits leaves
@ the parcel out, to deliver again at the next talk. VAR_RESULT: TRUE once settled. On every return, the parcel's
@ or not: VAR_0x8004 is still the talk's trainer, VAR_HAUNT_CHARACTER is that trainer too, and VAR_0x8005 and
@ VAR_HAUNT_NUMBER are both 0 (the reward's no-haunt mode), so a caller wanting its haunt back keeps it itself.
NotableCourier_EventScript_Deliver::
	setvar VAR_0x8005, 0
	call NotableHaunt_EventScript_KeepTalk
	specialvar VAR_RESULT, NotableCourier_BufferDelivery
	goto_if_eq VAR_RESULT, FALSE, NotableCourier_EventScript_DeliverEnd
	special NotableHaunt_SetSpeaker
	msgbox gStringVar4, MSGBOX_DEFAULT
	setvar VAR_0x8006, HAUNT_VOICE_PRAISE
	call NotableHaunt_EventScript_Voice
	call NotableHaunt_EventScript_Reward
	goto_if_eq VAR_RESULT, FALSE, NotableCourier_EventScript_DeliverEnd
	special NotableCourier_Settle
	setvar VAR_RESULT, TRUE
NotableCourier_EventScript_DeliverEnd:
	return

@ A Gym Leader's own Gym object while a parcel for them is out, they've been introduced, and their reward can be
@ given now (field_control_avatar.c): the greeting, the delivery and BYE in place of the Gym's script, which the next
@ talk runs as before. Otherwise the Gym's own script runs and the parcel stays out for a later talk. A delivery
@ that waits here (a lesson cancelled) lets the next talk run the Gym once, then delivers again.
NotableCourier_EventScript_GymDelivery::
	lock
	faceplayer
	special NotableCourier_PrepareGymDelivery
	special NotableHaunt_SetSpeaker
	call NotableTalk_EventScript_Greeting
	call NotableCourier_EventScript_Deliver
	goto_if_eq VAR_RESULT, TRUE, NotableCourier_EventScript_GymDeliveryBye
	special NotableCourier_SetGymWaited
NotableCourier_EventScript_GymDeliveryBye:
	special NotableHaunt_SetSpeaker
	call NotableTalk_EventScript_Farewell
	release
	end
