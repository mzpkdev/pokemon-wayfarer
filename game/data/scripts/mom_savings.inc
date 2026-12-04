EventScript_MomGiftCall_Item::
	lockall
	pokenavcall Mom_Text_GiftCall_Item
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

EventScript_MomGiftCall_Berry::
	lockall
	pokenavcall Mom_Text_GiftCall_Berry
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

EventScript_MomGiftCall_Decoration::
	lockall
	pokenavcall Mom_Text_GiftCall_Decoration
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

Mom_Text_GiftCall_Item:
	.string "MOM: Hi, sweetie!\p"
	.string "I bought something nice\n"
	.string "for you with your savings!\p"
	.string "I sent it to your PC.\n"
	.string "Take care!$"

Mom_Text_GiftCall_Berry:
	.string "MOM: Hi, sweetie!\p"
	.string "I found some nice BERRIES\n"
	.string "at the store for you!\p"
	.string "I sent them to your PC.\n"
	.string "Take care!$"

Mom_Text_GiftCall_Decoration:
	.string "MOM: Hi, sweetie!\p"
	.string "I bought a cute POKé DOLL\n"
	.string "for your room!\p"
	.string "Check your DECORATIONS when you\n"
	.string "come home. Take care!$"

@ Mom's savings bank, shared by the player's own Mom in every home: New Bark (Johto origin),
@ Pallet (Kanto origin) and Littleroot (Hoenn origin). The bank is one save struct
@ (src/mom_savings.c), so each Mom keeps the same balance, gift ladder and auto-deposit setting.
@ Call it after Mom's own greeting and heal; it returns after the goodbye line.
MomSavings_EventScript_Menu::
	special Special_MomEnsureInitialized
	msgbox MomSavings_Text_MomAnythingElse, MSGBOX_DEFAULT
	multichoice 0, 0, MULTI_MOM_MENU, FALSE
	switch VAR_RESULT
	case 0, MomSavings_EventScript_CheckSavings
	case 1, MomSavings_EventScript_Deposit
	case 2, MomSavings_EventScript_Withdraw
	case 3, MomSavings_EventScript_ToggleSaving
	case 4, MomSavings_EventScript_ExitSavings
	case MULTI_B_PRESSED, MomSavings_EventScript_ExitSavings
	end

MomSavings_EventScript_CheckSavings::
	special Special_MomGetBalance
	msgbox MomSavings_Text_CurrentSavings, MSGBOX_DEFAULT
	goto MomSavings_EventScript_Menu
	end

MomSavings_EventScript_Deposit::
	checkmoney 1
	compare VAR_RESULT, FALSE
	goto_if_eq MomSavings_EventScript_DepositFailed
	closemessage
	special Special_MomOpenDepositInput
	waitstate
	compare VAR_0x8000, 0
	goto_if_eq MomSavings_EventScript_Menu
	msgbox MomSavings_Text_DepositSuccess, MSGBOX_DEFAULT
	goto MomSavings_EventScript_Menu
	end

MomSavings_EventScript_DepositFailed::
	msgbox MomSavings_Text_NoMoneyToDeposit, MSGBOX_DEFAULT
	goto MomSavings_EventScript_Menu
	end

MomSavings_EventScript_Withdraw::
	special Special_MomGetBalance
	compare VAR_RESULT, 0
	goto_if_eq MomSavings_EventScript_WithdrawFailed
	closemessage
	special Special_MomOpenWithdrawInput
	waitstate
	compare VAR_0x8000, 0
	goto_if_eq MomSavings_EventScript_Menu
	msgbox MomSavings_Text_WithdrawSuccess, MSGBOX_DEFAULT
	goto MomSavings_EventScript_Menu
	end

MomSavings_EventScript_WithdrawFailed::
	msgbox MomSavings_Text_NoMoneyToWithdraw, MSGBOX_DEFAULT
	goto MomSavings_EventScript_Menu
	end

MomSavings_EventScript_ToggleSaving::
	special Special_MomIsSavingEnabled
	compare VAR_RESULT, TRUE
	goto_if_eq MomSavings_EventScript_DisableSaving
	msgbox MomSavings_Text_EnableSaving, MSGBOX_YESNO
	compare VAR_RESULT, YES
	goto_if_eq MomSavings_EventScript_ConfirmEnable
	goto MomSavings_EventScript_Menu
	end

MomSavings_EventScript_ConfirmEnable::
	special Special_MomEnableSaving
	msgbox MomSavings_Text_SavingEnabled, MSGBOX_DEFAULT
	goto MomSavings_EventScript_Menu
	end

MomSavings_EventScript_DisableSaving::
	msgbox MomSavings_Text_DisableSaving, MSGBOX_YESNO
	compare VAR_RESULT, YES
	goto_if_eq MomSavings_EventScript_ConfirmDisable
	goto MomSavings_EventScript_Menu
	end

MomSavings_EventScript_ConfirmDisable::
	special Special_MomDisableSaving
	msgbox MomSavings_Text_SavingDisabled, MSGBOX_DEFAULT
	goto MomSavings_EventScript_Menu
	end

MomSavings_EventScript_ExitSavings::
	msgbox MomSavings_Text_Goodbye, MSGBOX_DEFAULT
	return

MomSavings_Text_MomAnythingElse:
	.string "Is there anything else I can\n"
	.string "help you with, sweetie?$"

MomSavings_Text_CurrentSavings:
	.string "I'm holding {STR_VAR_2}\n"
	.string "for you right now.$"

MomSavings_Text_EnableSaving:
	.string "Do you want me to save some of the\n"
	.string "money you earn?$"

MomSavings_Text_SavingEnabled:
	.string "Okay! I'll save 25% of\n"
	.string "the money you earn from battles.$"

MomSavings_Text_DisableSaving:
	.string "Would you like me to stop\n"
	.string "saving for you?$"

MomSavings_Text_SavingDisabled:
	.string "Okay, I'll stop saving for now.$"

MomSavings_Text_Goodbye:
	.string "Take care, sweetie!$"

MomSavings_Text_DepositSuccess:
	.string "MOM: Sounds good! I'll put that in\n"
	.string "savings for you.$"

MomSavings_Text_WithdrawSuccess:
	.string "MOM: Here you go!$"

MomSavings_Text_NoMoneyToDeposit:
	.string "MOM: You don't have any money to\n"
	.string "deposit right now, sweetie.$"

MomSavings_Text_NoMoneyToWithdraw:
	.string "MOM: I haven't saved any money\n"
	.string "for you yet, honey.$"
