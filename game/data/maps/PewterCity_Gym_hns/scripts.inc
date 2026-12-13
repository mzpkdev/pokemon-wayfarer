PewterCity_Gym_hns_MapScripts::
	.byte 0



PewterCity_Gym_EventScript_Jerry::
	trainerbattle_single TRAINER_JERRY_HNS, PewterCity_Gym_Text_CamperJerry_Seen, PewterCity_Gym_Text_CamperJerry_Beaten
	msgbox PewterCity_Gym_Text_CamperJerry_AfterBattle, MSGBOX_AUTOCLOSE
	end

PewterCity_Gym_EventScript_Brock::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_PEWTER_GYM, PewterCity_Gym_EventScript_Brock_Defeated
#if IS_WAYFARER
	notable_introduce NOTABLE_TRAINER_BROCK, PewterCity_Gym_Text_Brock_Intro
	msgbox PewterCity_Gym_Text_Brock_Before, MSGBOX_DEFAULT
#else
	msgbox PewterCity_Gym_Text_Brock_Intro, MSGBOX_DEFAULT
#endif
	trainerbattle_no_intro TRAINER_BROCK_HNS, PewterCity_Gym_Text_Brock_WinLoss
	message PewterCity_Gym_Text_ReceivedBoulderBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox PewterCity_Gym_Text_Brock_GiveTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_ROCK_SLIDE
	msgbox PewterCity_Gym_Text_Brock_ExplainTM, MSGBOX_DEFAULT
	setflag FLAG_BADGE09_GET
	setflag FLAG_DEFEATED_PEWTER_GYM
	addvar VAR_NUM_BADGES, 1
	setvar VAR_0x8008, 9
	call Common_EventScript_SetGymTrainers_hns
#if !IS_WAYFARER
	clearflag FLAG_HIDE_DIGLETT_BROCK
#endif
	closemessage
	release
	end

PewterCity_Gym_EventScript_Brock_Defeated::
#if IS_WAYFARER
@ Brock offers his trade from his badge on, since the Dojo seat that opened it in HNS is retired.
@ Once it's done he talks as every leader does after the badge.
	goto_if_unset FLAG_PEWTER_GYM_NPC_TRADE_COMPLETED, PewterCity_Gym_EventScript_Brock_Trade
#else
	goto_if_unset FLAG_HIDE_DOJO_BROCK, PewterCity_Gym_EventScript_Brock_Trade
#endif
#if IS_WAYFARER
	setvar VAR_0x8004, NOTABLE_TRAINER_BROCK
	call NotableTalk_EventScript_Greeting
	call GymRematch_EventScript_TryOffer
#endif
	msgbox PewterCity_Gym_Text_Brock_FightDone, MSGBOX_DEFAULT
#if IS_WAYFARER
	call NotableTalk_EventScript_Farewell
#endif
	closemessage
	release
	end


PewterCity_Gym_Text_Brock_Intro:
#if IS_WAYFARER
	.string "BROCK: I'm BROCK,\n"
	.string "the PEWTER GYM LEADER.$"

PewterCity_Gym_Text_Brock_Before:
	.string "It's not often that we get a real\n"
	.string "challenger.\p"
#else
	.string "BROCK: Wow, it's not often that we get a\n"
	.string "challenger from JOHTO.\p"
	.string "I'm BROCK, the PEWTER GYM LEADER.\p"
#endif
	.string "I'm an expert on ROCK-type POKéMON.\p"
	.string "My POKéMON are impervious to most\n"
	.string "physical attacks. You'll have a hard\l"
	.string "time inflicting any damage.\p"
	.string "Come on!$"

PewterCity_Gym_Text_Brock_WinLoss:
	.string "BROCK: Your POKéMON's powerful attacks\n"
	.string "overcame my rock-hard defense…\p"
	.string "You're stronger than I expected…\p"
	.string "Go ahead--take this BADGE.$"

PewterCity_Gym_Text_ReceivedBoulderBadge:
	.string "{PLAYER} received BOULDERBADGE.$"

PewterCity_Gym_Text_Brock_GiveTM:
	.string "Here, take this TM with you.$"

PewterCity_Gym_Text_Brock_ExplainTM:
	.string "It contains ROCK SLIDE.\p"
	.string "It drops rocks on your opponents\n"
	.string "with a chance to cause flinching.\p"
	.string "Use it to stop them in their tracks.$"

PewterCity_Gym_Text_Brock_BoulderBadge:
	.string "BROCK: {PLAYER}, thanks. I enjoyed\n"
	.string "battling you, even though I am a bit\l"
	.string "upset.\p"
	.string "That BOULDERBADGE will make your\n"
	.string "POKéMON even more powerful.$"

#if IS_WAYFARER
PewterCity_Gym_Text_BrockRematch::
	.string "BROCK: I can tell you've been\n"
	.string "training hard.\p"
	.string "So have my rock-hard POKéMON!\p"
	.string "Want to have a rematch with me?$"

PewterCity_Gym_Text_BrockRematchDefeat::
	.string "BROCK: Your determination is\n"
	.string "rock solid. You win again!$"
#endif

PewterCity_Gym_Text_Brock_FightDone:
	.string "BROCK: The world is huge. There are\n"
	.string "still many strong trainers like you.\p"
	.string "Just wait and see. I'm going to become\n"
	.string "a lot stronger too.$"

PewterCity_Gym_Text_CamperJerry_Seen:
	.string "The trainers of this GYM use ROCK-type\n"
	.string "POKéMON.\p"
	.string "The ROCK-type has high DEFENSE.\p"
	.string "Battles could end up going a long time.\n"
	.string "Are you ready for this?$"

PewterCity_Gym_Text_CamperJerry_Beaten:
	.string "I have to win these battles…$"

PewterCity_Gym_Text_CamperJerry_AfterBattle:
	.string "Hey, you! Trainer! BROCK is\n"
	.string "tough. He'll punish you if you don't\l"
	.string "take him seriously.$"

PewterCity_Gym_Text_Guide:
	.string "Yo! CHAMP in making! You're really\n"
	.string "rocking.\p"
	.string "Are you battling the GYM LEADERS of\n"
	.string "KANTO?\p"
	.string "They're strong and dedicated people,\n"
	.string "every one of them.$"

PewterCity_Gym_Text_Guide_Win:
	.string "Yo! CHAMP in making! That GYM didn't\n"
	.string "give you much trouble.\p"
	.string "The way you took charge was really\n"
	.string "inspiring. I mean that seriously.$"

PewterCity_Gym_EventScript_GymGuy::
	goto_if_set FLAG_DEFEATED_PEWTER_GYM, PewterCity_Gym_EventScript_GymGuyAfter
	msgbox PewterCity_Gym_Text_Guide, MSGBOX_NPC
	end

PewterCity_Gym_EventScript_GymGuyAfter::
	msgbox PewterCity_Gym_Text_Guide_Win, MSGBOX_NPC
	end


PewterCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE09_GET, PewterCity_Gym_EventScript_GymStatuePostVictory
	msgbox PewterCity_Gym_Text_GymStatue
	releaseall
	end

PewterCity_Gym_EventScript_GymStatuePostVictory::
	msgbox PewterCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

PewterCity_Gym_Text_GymStatue::
    .string "PEWTER POKéMON GYM\n"
    .string "LEADER: BROCK\p"
	.string "WINNING TRAINERS:\n"
	.string "BLUE, RED$"

PewterCity_Gym_Text_GymStatuePlayerWon::
    .string "PEWTER POKéMON GYM\n"
    .string "LEADER: BROCK\p"
    .string "WINNING TRAINERS:\n"
	.string "BLUE, RED, {PLAYER}$"

PewterCity_Gym_EventScript_Brock_Trade::
	goto_if_set FLAG_PEWTER_GYM_NPC_TRADE_COMPLETED, PewterCity_Gym_EventScript_BrockTradeCompleted
	ingame_trade INGAME_TRADE_BONSLY, PewterCity_Gym_Text_BrockWantToTrade, PewterCity_Gym_EventScript_BrockDeclineTrade, PewterCity_Gym_EventScript_BrockNotRequestedMon, PewterCity_Gym_Text_BrockTakeCare
	setflag FLAG_PEWTER_GYM_NPC_TRADE_COMPLETED
	release
	end

PewterCity_Gym_EventScript_BrockDeclineTrade::
	msgbox PewterCity_Gym_Text_BrockDeclineTrade, MSGBOX_DEFAULT
#if IS_WAYFARER
	@ A NO or a cancelled pick ends as his other post-badge talks do. The pick leaves its result in VAR_0x8004.
	setvar VAR_0x8004, NOTABLE_TRAINER_BROCK
	@ Turning the trade down, the player can still be offered the day's rematch.
	call GymRematch_EventScript_TryOffer
	call NotableTalk_EventScript_Farewell
#endif
	release
	end

PewterCity_Gym_EventScript_BrockNotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox PewterCity_Gym_Text_BrockNotRequestedMon, MSGBOX_DEFAULT
#if IS_WAYFARER
	@ So does a pick of the wrong species, the day's rematch offer included.
	setvar VAR_0x8004, NOTABLE_TRAINER_BROCK
	call GymRematch_EventScript_TryOffer
	call NotableTalk_EventScript_Farewell
#endif
	release
	end

PewterCity_Gym_EventScript_BrockTradeCompleted::
#if IS_WAYFARER
	setvar VAR_0x8004, NOTABLE_TRAINER_BROCK
	call NotableTalk_EventScript_Greeting
#endif
	msgbox PewterCity_Gym_Text_BrockTradeCompleted, MSGBOX_DEFAULT
#if IS_WAYFARER
	call NotableTalk_EventScript_Farewell
#endif
	release
	end

PewterCity_Gym_Text_BrockWantToTrade:
	.string "BROCK: Hey, {PLAYER}. I found this\n"
	.string "little BONSLY while training in the\l"
	.string "mountains.\p"
	.string "It's cute, but I think it needs\n"
	.string "a different kind of trainer.\p"
	.string "Would you trade a {STR_VAR_1}\n"
	.string "for my {STR_VAR_2}?$"

PewterCity_Gym_Text_BrockTakeCare:
	.string "BROCK: Thanks! Take good care of\n"
	.string "WOODY for me!$"

PewterCity_Gym_Text_BrockDeclineTrade:
	.string "BROCK: No? That's okay.\n"
	.string "WOODY and I will keep training.$"

PewterCity_Gym_Text_BrockNotRequestedMon:
	.string "BROCK: That's not a {STR_VAR_1}.\n"
	.string "That's not what I'm after.$"

PewterCity_Gym_Text_BrockTradeCompleted:
	.string "BROCK: How's WOODY doing?\n"
	.string "BONSLY are tougher than they look!$"
