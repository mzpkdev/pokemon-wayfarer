SaffronCity_FightingDojo_hns_MapScripts::
	.byte 0

@ The FRLG KARATE MASTER, for every origin. Beat him, then take one of his two
@ prized FIGHTING POKéMON. As in FRLG, the ball taken is gone and the other stays:
@ "Better not get greedy…".
SaffronCity_FightingDojo_EventScript_KarateMaster::
	trainerbattle_single TRAINER_SAFFRON_DOJO_KOICHI_HNS, SaffronCity_FightingDojo_Text_MasterKoichiIntro, SaffronCity_FightingDojo_Text_MasterKoichiDefeat
	goto_if_set FLAG_GOT_SAFFRON_DOJO_HITMON, SaffronCity_FightingDojo_EventScript_MasterKoichiAlreadyGotHitmon
	msgbox SaffronCity_FightingDojo_Text_ChoosePrizedFightingMon, MSGBOX_AUTOCLOSE
	end

SaffronCity_FightingDojo_EventScript_MasterKoichiAlreadyGotHitmon::
	msgbox SaffronCity_FightingDojo_Text_StayAndTrainWithUs, MSGBOX_AUTOCLOSE
	end

SaffronCity_FightingDojo_EventScript_HitmonleeBall::
	lock
	faceplayer
	goto_if_not_defeated TRAINER_SAFFRON_DOJO_KOICHI_HNS, SaffronCity_FightingDojo_EventScript_BallBeforeMaster
	goto_if_set FLAG_GOT_SAFFRON_DOJO_HITMON, SaffronCity_FightingDojo_EventScript_AlreadyGotHitmon
	showmonpic SPECIES_HITMONLEE, 10, 3
	applymovement LOCALID_SAFFRON_DOJO_KARATE_MASTER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SaffronCity_FightingDojo_Text_YouWantHitmonlee, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, SaffronCity_FightingDojo_EventScript_DeclineHitmon
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_HITMONLEE
	bufferspeciesname STR_VAR_1, SPECIES_HITMONLEE
	givemon SPECIES_HITMONLEE, 25
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	removeobject LOCALID_SAFFRON_DOJO_HITMONLEE_BALL
	setflag FLAG_HIDE_SAFFRON_DOJO_HITMONLEE_BALL
	goto SaffronCity_FightingDojo_EventScript_ReceivedHitmon
	end

SaffronCity_FightingDojo_EventScript_HitmonchanBall::
	lock
	faceplayer
	goto_if_not_defeated TRAINER_SAFFRON_DOJO_KOICHI_HNS, SaffronCity_FightingDojo_EventScript_BallBeforeMaster
	goto_if_set FLAG_GOT_SAFFRON_DOJO_HITMON, SaffronCity_FightingDojo_EventScript_AlreadyGotHitmon
	showmonpic SPECIES_HITMONCHAN, 10, 3
	applymovement LOCALID_SAFFRON_DOJO_KARATE_MASTER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SaffronCity_FightingDojo_Text_YouWantHitmonchan, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, SaffronCity_FightingDojo_EventScript_DeclineHitmon
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_HITMONCHAN
	bufferspeciesname STR_VAR_1, SPECIES_HITMONCHAN
	givemon SPECIES_HITMONCHAN, 25
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	removeobject LOCALID_SAFFRON_DOJO_HITMONCHAN_BALL
	setflag FLAG_HIDE_SAFFRON_DOJO_HITMONCHAN_BALL
	goto SaffronCity_FightingDojo_EventScript_ReceivedHitmon
	end

@ The gift is in the party or a BOX before the choice is recorded.
SaffronCity_FightingDojo_EventScript_ReceivedHitmon::
	setflag FLAG_GOT_SAFFRON_DOJO_HITMON
	call Common_EventScript_GiftMon
	release
	end

SaffronCity_FightingDojo_EventScript_DeclineHitmon::
	release
	end

SaffronCity_FightingDojo_EventScript_AlreadyGotHitmon::
	msgbox SaffronCity_FightingDojo_Text_BetterNotGetGreedy, MSGBOX_DEFAULT
	release
	end

SaffronCity_FightingDojo_EventScript_BallBeforeMaster::
	msgbox SaffronCity_FightingDojo_Text_MasterGuardsBalls, MSGBOX_DEFAULT
	release
	end

SaffronCity_FightingDojo_Text_MasterKoichiIntro:
	.string "Grunt!\p"
	.string "I am the KARATE MASTER!\n"
	.string "I am the LEADER here!\p"
	.string "You wish to challenge us?\n"
	.string "Expect no mercy!\p"
	.string "Fwaaa!$"

SaffronCity_FightingDojo_Text_MasterKoichiDefeat:
	.string "Hwa!\n"
	.string "Arrgh! Beaten!$"

SaffronCity_FightingDojo_Text_ChoosePrizedFightingMon:
	.string "Indeed, I have lost!\p"
	.string "But, I beseech you, do not take\n"
	.string "our emblem as your trophy!\p"
	.string "In return, I will give you a prized\n"
	.string "FIGHTING POKéMON!\p"
	.string "Choose whichever one you like!$"

SaffronCity_FightingDojo_Text_StayAndTrainWithUs:
	.string "Grunt!\n"
	.string "Stay and train at karate with us!$"

SaffronCity_FightingDojo_Text_YouWantHitmonlee:
	.string "You want the hard-kicking\n"
	.string "HITMONLEE?$"

SaffronCity_FightingDojo_Text_YouWantHitmonchan:
	.string "You want the piston-punching\n"
	.string "HITMONCHAN?$"

SaffronCity_FightingDojo_Text_BetterNotGetGreedy:
	.string "Better not get greedy…$"

SaffronCity_FightingDojo_Text_MasterGuardsBalls:
	.string "Those are the KARATE MASTER's\n"
	.string "prized FIGHTING POKéMON.\p"
	.string "Only one who defeats him\n"
	.string "may choose one!$"

SaffronCity_FightingDojo_EventScript_StatueLeft::
	msgbox SaffronCity_FightingDojo_Text_Sign1, MSGBOX_SIGN
	end
SaffronCity_FightingDojo_EventScript_StatueRight::
	msgbox SaffronCity_FightingDojo_Text_Sign2, MSGBOX_SIGN
	end

SaffronCity_FightingDojo_EventScript_BlackBelt::
	msgbox SaffronCity_FightingDojo_Text_BlackBelt, MSGBOX_NPC
	end

SaffronCity_FightingDojo_EventScript_Cooltrainer::
	msgbox SaffronCity_FightingDojo_Text_Cooltrainer, MSGBOX_NPC
	end

SaffronCity_FightingDojo_EventScript_Refused::
	closemessage
	release
	end

SaffronCity_FightingDojo_EventScript_Lickilicky_EV_HP::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_LICKILICKY, CRY_MODE_NORMAL
	msgbox SaffronCity_FightingDojo_Text_Lickilicky, MSGBOX_DEFAULT
	delay 20
	closemessage
	goto_if_set FLAG_TEMP_1, SaffronCity_FightingDojo_EventScript_BattleLickilicky_EV_HP
	delay 30
	bufferspeciesname STR_VAR_1, SPECIES_LICKILICKY
	bufferstring STR_VAR_2, SaffronCity_FightingDojo_Text_HP
	msgbox SaffronCity_FightingDojo_Text_WouldYouLikeToBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_FightingDojo_EventScript_Refused
SaffronCity_FightingDojo_EventScript_BattleLickilicky_EV_HP::
	setflag FLAG_NO_WILD_CATCHING
	setflag FLAG_NO_SHINY
	setwildbattle SPECIES_LICKILICKY, 1, ITEM_NONE
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	clearflag FLAG_NO_SHINY
	setflag FLAG_TEMP_1
	release
	end
	
SaffronCity_FightingDojo_Text_Lickilicky:
	.string "LICKILICKY: LIIIIICK!$"

SaffronCity_FightingDojo_EventScript_Machamp_EV_Attack::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHAMP, CRY_MODE_NORMAL
	msgbox SaffronCity_FightingDojo_Text_Machamp, MSGBOX_DEFAULT
	delay 20
	closemessage
	goto_if_set FLAG_TEMP_2, SaffronCity_FightingDojo_EventScript_BattleMachamp_EV_Attack
	delay 30
	bufferspeciesname STR_VAR_1, SPECIES_MACHAMP
	bufferstring STR_VAR_2, SaffronCity_FightingDojo_Text_Attack
	msgbox SaffronCity_FightingDojo_Text_WouldYouLikeToBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_FightingDojo_EventScript_Refused
SaffronCity_FightingDojo_EventScript_BattleMachamp_EV_Attack::
	setflag FLAG_NO_WILD_CATCHING
	setflag FLAG_NO_SHINY
	setwildbattle SPECIES_MACHAMP, 1, ITEM_NONE
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	clearflag FLAG_NO_SHINY
	setflag FLAG_TEMP_2
	release
	end

SaffronCity_FightingDojo_Text_Machamp:
	.string "MACHAMP: CHAMP!$"

SaffronCity_FightingDojo_EventScript_Steelix_EV_Defense::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_STEELIX, CRY_MODE_NORMAL
	msgbox SaffronCity_FightingDojo_Text_Steelix, MSGBOX_DEFAULT
	delay 20
	closemessage
	goto_if_set FLAG_TEMP_3, SaffronCity_FightingDojo_EventScript_BattleSteelix_EV_Defense
	delay 30
	bufferspeciesname STR_VAR_1, SPECIES_STEELIX
	bufferstring STR_VAR_2, SaffronCity_FightingDojo_Text_Defense
	msgbox SaffronCity_FightingDojo_Text_WouldYouLikeToBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_FightingDojo_EventScript_Refused
SaffronCity_FightingDojo_EventScript_BattleSteelix_EV_Defense::
	setflag FLAG_NO_WILD_CATCHING
	setflag FLAG_NO_SHINY
	setwildbattle SPECIES_STEELIX, 1, ITEM_NONE
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	clearflag FLAG_NO_SHINY
	setflag FLAG_TEMP_3
	release
	end

SaffronCity_FightingDojo_Text_Steelix:
	.string "STEELIX: GRRRIND!$"

SaffronCity_FightingDojo_EventScript_Alakazam_EV_SpecialAttack::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ALAKAZAM, CRY_MODE_NORMAL
	msgbox SaffronCity_FightingDojo_Text_Alakazam, MSGBOX_DEFAULT
	delay 20
	closemessage
	goto_if_set FLAG_TEMP_4, SaffronCity_FightingDojo_EventScript_BattleAlakazam_EV_SpecialAttack
	delay 30
	bufferspeciesname STR_VAR_1, SPECIES_ALAKAZAM
	bufferstring STR_VAR_2, SaffronCity_FightingDojo_Text_SpecialAttack
	msgbox SaffronCity_FightingDojo_Text_WouldYouLikeToBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_FightingDojo_EventScript_Refused
SaffronCity_FightingDojo_EventScript_BattleAlakazam_EV_SpecialAttack::
	setflag FLAG_NO_WILD_CATCHING
	setflag FLAG_NO_SHINY
	setwildbattle SPECIES_ALAKAZAM, 1, ITEM_NONE
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	clearflag FLAG_NO_SHINY
	setflag FLAG_TEMP_4
	release
	end

SaffronCity_FightingDojo_Text_Alakazam:
	.string "ALAKAZAM: ZAM!$"

SaffronCity_FightingDojo_EventScript_Slowking_EV_SpecialDefense::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SLOWKING, CRY_MODE_NORMAL
	msgbox SaffronCity_FightingDojo_Text_Slowking, MSGBOX_DEFAULT
	delay 20
	closemessage
	goto_if_set FLAG_TEMP_5, SaffronCity_FightingDojo_EventScript_BattleSlowking_EV_SpecialDefense
	delay 30
	bufferspeciesname STR_VAR_1, SPECIES_SLOWKING
	bufferstring STR_VAR_2, SaffronCity_FightingDojo_Text_SpecialDefense
	msgbox SaffronCity_FightingDojo_Text_WouldYouLikeToBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_FightingDojo_EventScript_Refused
SaffronCity_FightingDojo_EventScript_BattleSlowking_EV_SpecialDefense::
	setflag FLAG_NO_WILD_CATCHING
	setflag FLAG_NO_SHINY
	setwildbattle SPECIES_SLOWKING, 1, ITEM_NONE
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	clearflag FLAG_NO_SHINY
	setflag FLAG_TEMP_5
	release
	end

SaffronCity_FightingDojo_Text_Slowking:
	.string "SLOWKING: HMMM...$"

SaffronCity_FightingDojo_EventScript_Pidgeot_EV_Speed::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIDGEOT, CRY_MODE_NORMAL
	msgbox SaffronCity_FightingDojo_Text_Pidgeot, MSGBOX_DEFAULT
	delay 20
	closemessage
	goto_if_set FLAG_TEMP_6, SaffronCity_FightingDojo_EventScript_BattlePidgeot_EV_Speed
	delay 30
	bufferspeciesname STR_VAR_1, SPECIES_PIDGEOT
	bufferstring STR_VAR_2, SaffronCity_FightingDojo_Text_Speed
	msgbox SaffronCity_FightingDojo_Text_WouldYouLikeToBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_FightingDojo_EventScript_Refused
SaffronCity_FightingDojo_EventScript_BattlePidgeot_EV_Speed::
	setflag FLAG_NO_WILD_CATCHING
	setflag FLAG_NO_SHINY
	setwildbattle SPECIES_PIDGEOT, 1, ITEM_NONE
	dowildbattle
	clearflag FLAG_NO_WILD_CATCHING
	clearflag FLAG_NO_SHINY
	setflag FLAG_TEMP_6
	release
	end

SaffronCity_FightingDojo_Text_Pidgeot:
	.string "PIDGEOT: GEEEE!$"

SaffronCity_FightingDojo_Text_HP:
	.string "HP$"
SaffronCity_FightingDojo_Text_Attack:
	.string "ATK$"
SaffronCity_FightingDojo_Text_Defense:
	.string "DEF$"
SaffronCity_FightingDojo_Text_SpecialAttack:
	.string "SP.ATK$"
SaffronCity_FightingDojo_Text_SpecialDefense:
	.string "SP.DEF$"
SaffronCity_FightingDojo_Text_Speed:
	.string "SPD$"

SaffronCity_FightingDojo_Text_WouldYouLikeToBattle:
	.string "Battle {STR_VAR_1} for 3 {STR_VAR_2} EVs?$"

SaffronCity_FightingDojo_Text_BlackBelt:
	.string "You enter the FIGHTING DOJO!\p"
	.string "Here, you may hone the stats of\n"
	.string "of your POKéMON by battle!$"

SaffronCity_FightingDojo_Text_Sign1:
	.string "Left: HP, DEFENSE, SPECIAL DEFENSE$"

SaffronCity_FightingDojo_Text_Sign2:
	.string "RIGHT: ATTACK, SPECIAL ATTACK, SPEED$"

SaffronCity_FightingDojo_Text_Cooltrainer::
	.string "Only trainers with all KANTO badges\n"
	.string "may enter the VIP lounge.$"

@Ability swapper

SaffronCity_FightingDojo_Ability_Man::
	lock
	faceplayer
	msgbox SaffronCity_FightingDojo_Ability_Text1, MSGBOX_YESNO
	waitmessage
	compare VAR_RESULT, YES
	goto_if_eq SaffronCity_FightingDojo_Ability_CheckMoney
	compare VAR_RESULT, NO
	goto_if_eq SaffronCity_FightingDojo_Ability_No
	end

SaffronCity_FightingDojo_Ability_No:
	msgbox SaffronCity_FightingDojo_Ability_Text_No, MSGBOX_DEFAULT
	waitmessage
	release
	end

SaffronCity_FightingDojo_SetZeroNoMoney::
	msgbox SaffronCity_FightingDojo_SetZeroTextNoMoney, MSGBOX_DEFAULT
	waitmessage
	release
	end

SaffronCity_FightingDojo_Ability_CheckMoney:
	checkmoney 25000, 0
	compare VAR_RESULT, TRUE
	goto_if_eq SaffronCity_FightingDojo_Ability_Continue
	compare VAR_RESULT, FALSE
	goto_if_eq SaffronCity_FightingDojo_SetZeroNoMoney
	end

SaffronCity_FightingDojo_Ability_Continue:
	closemessage
	special ChoosePartyMon
	waitstate
	@special SwitchMonAbility
	@compare VAR_RESULT, TRUE
	goto_if_eq SaffronCity_FightingDojo_Ability_Finish
	compare VAR_RESULT, FALSE
	goto_if_eq SaffronCity_FightingDojo_Ability_Cant
	end

SaffronCity_FightingDojo_Ability_Cant:
	msgbox SaffronCity_FightingDojo_Ability_Text_Cant, MSGBOX_DEFAULT
	waitmessage
	release
	end

SaffronCity_FightingDojo_Ability_Finish:
	fadescreen 0x1
	delay 100
	fadescreen 0x0
	faceplayer
	waitse
	playse SE_EXP_MAX
	msgbox SaffronCity_FightingDojo_Ability_Finish_Text, MSGBOX_DEFAULT
	removemoney 25000, 0
	closemessage
	release
	end

SaffronCity_FightingDojo_Ability_Finish_Text:
	.string "That's it! You're welcome!$"

SaffronCity_FightingDojo_Ability_Text1:
	.string "Welcome! I'm the ABILITY EXPERT!\p"
	.string "I can swap POKéMON's abilities in\n"
	.string "a heartbeat, only for 25.000¥!\p"
	.string "Would you like me to swap any\n"
	.string "POKéMON's ability?$"

SaffronCity_FightingDojo_Ability_Text_No:
	.string "Sure. I'll be here if you need me.$"

SaffronCity_FightingDojo_Ability_Text_Cant:
	.string "I cannot do that. This POKéMON\n"
	.string "does not have a second ABILITY!$"

SaffronCity_FightingDojo_Ability_Text_NoChampion:
	.string "Welcome! I'm the ABILITY EXPERT!\p"
	.string "I can swap POKéMON's abilities\n"
	.string "in a heartbeat.\p"
	.string "Unfortunately, my back hurts and\n"
	.string "I can't work today.\p"
	.string "Come again later!$"

SaffronCity_FightingDojo_SetZeroTextNoMoney:
	.string "You don't have enough money.\p"
	.string "Come back when you have.$"

