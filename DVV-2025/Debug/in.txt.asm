.586
.model flat, stdcall
includelib "../Debug/StaticLibrary.lib"
ExitProcess PROTO :DWORD
.stack 4096


 outlich PROTO : SDWORD
 outrad PROTO : DWORD
 slength PROTO : DWORD, : DWORD
 atoii PROTO : DWORD, : DWORD
 copystr PROTO : DWORD, : DWORD
 compare PROTO : DWORD, : DWORD, : DWORD
 concat PROTO : DWORD, : DWORD, : DWORD
 poww PROTO : DWORD, : DWORD

.const
	newline byte 13, 10, 0
.data
	buffer byte 256 dup(0)
	temp_switch sdword 0

	user_printHeaderh byte 256 dup(0)
	LTRL1 byte '--- START TEST ---', 0
	user_maina sdword 0
	LTRL2 sdword 10
	user_mainb sdword 0
	LTRL3 sdword 5
	user_mainc sdword 0
	user_mainmsg byte 256 dup(0)
	user_mainh sdword 0
	LTRL4 byte '99', 0
	LTRL5 sdword 4
	LTRL6 sdword 2
	user_mainsh sdword 0
	LTRL7 sdword 1
	LTRL8 sdword 3
	LTRL9 sdword 16
	user_mainmod sdword 0
	user_mainp sdword 0
	user_mainstr1 byte 256 dup(0)
	LTRL10 byte 'Alpha', 0
	user_mainstr2 byte 256 dup(0)
	LTRL11 byte 'Beta', 0
	user_mainstr3 byte 256 dup(0)
	user_mainlen sdword 0
	user_maincmp sdword 0
	LTRL12 byte 'A', 0
	user_maincopy byte 256 dup(0)
	LTRL13 byte 'Original', 0
	LTRL14 byte 'a != b', 0
	LTRL15 byte 'a == b', 0
	user_mainchislo sdword 0
	LTRL16 sdword 999
	LTRL17 sdword 1000
	LTRL18 byte '999 >= 1000', 0
	LTRL19 byte '999 < 1000', 0
	user_mainbin sdword 0
	user_maini sdword 0
	LTRL20 sdword 0
	LTRL21 byte 'Case 3', 0
	LTRL22 byte 'Case 4', 0
	LTRL23 byte 'Default ', 0
	user_mainch byte 0, 0
	LTRL24 byte 'R', 0
	user_mainfooter byte 256 dup(0)
	LTRL25 byte '--- END TEST ---', 0
.code

;----------- user_mult ------------

user_mult PROC USES EBX ECX EDX user_multx:DWORD, user_multy:DWORD, user_multz:DWORD, user_multv:DWORD
L_stmt_1:
	push user_multx
	push user_multy
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	push user_multz
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	push user_multv
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	pop eax
	jmp user_mult_end
L_stmt_2:
user_mult_end:
	ret
user_mult ENDP

L_stmt_3:

;----------- user_printHeader ------------

user_printHeader PROC USES EBX ECX EDX
L_stmt_4:
	push offset user_printHeaderh
	pop edx
	push offset LTRL1
	pop eax
	invoke copystr, offset user_printHeaderh, eax
L_stmt_5:
	push offset user_printHeaderh
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_6:
	jmp user_printHeader_end
L_stmt_7:
user_printHeader_end:
	ret
user_printHeader ENDP

L_stmt_8:

;----------- MAIN ------------

main PROC
L_stmt_9:
	call user_printHeader
L_stmt_10:
	push user_maina
	pop edx
	push 10
	pop eax
	mov user_maina, eax
L_stmt_11:
	push user_mainb
	pop edx
	push 5
	pop eax
	mov user_mainb, eax
L_stmt_12:
	push user_mainc
L_stmt_13:
	push offset user_mainmsg
L_stmt_14:
	push user_mainc
	pop edx
	push user_maina
	push user_mainb
	push 5
	pop ebx
	pop eax
	cdq
	idiv ebx
	push eax
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov user_mainc, eax
L_stmt_15:
	push user_mainc
	pop eax
	invoke outlich, eax
	invoke outrad, offset newline
L_stmt_16:
	push user_mainh
L_stmt_17:
	push user_mainh
	pop edx
	push offset LTRL4
	pop ebx
	invoke atoii, offset buffer, ebx
	push eax
	pop eax
	mov user_mainh, eax
L_stmt_18:
	push user_mainc
	pop edx
	push user_maina
	push 5
	push 4
	push user_mainh
	call user_mult
	push eax
	push 2
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov user_mainc, eax
L_stmt_19:
	push user_mainc
	pop eax
	invoke outlich, eax
	invoke outrad, offset newline
L_stmt_20:
	push user_mainsh
L_stmt_21:
	push user_mainsh
	pop edx
	push 1
	push 3
	pop ebx
	pop eax
	mov ecx, ebx
	shl eax, cl
	push eax
	push 2
	pop ebx
	pop eax
	mov ecx, ebx
	shr eax, cl
	push eax
	pop eax
	mov user_mainsh, eax
L_stmt_22:
	push user_mainsh
	pop eax
	invoke outlich, eax
	invoke outrad, offset newline
L_stmt_23:
	push user_mainsh
	pop edx
	push 16
	push 2
	pop ebx
	pop eax
	mov ecx, ebx
	shr eax, cl
	push eax
	pop eax
	mov user_mainsh, eax
L_stmt_24:
	push user_mainsh
	pop eax
	invoke outlich, eax
	invoke outrad, offset newline
L_stmt_25:
	push user_mainmod
L_stmt_26:
	push user_mainmod
	pop edx
	push 10
	push 3
	pop ebx
	pop eax
	cdq
	idiv ebx
	mov eax, edx
	push eax
	pop eax
	mov user_mainmod, eax
L_stmt_27:
	push user_mainmod
	pop eax
	invoke outlich, eax
	invoke outrad, offset newline
L_stmt_28:
	push user_mainp
L_stmt_29:
	push user_mainp
	pop edx
	push 2
	push 5
	pop ebx
	pop ecx
	invoke poww, ecx, ebx
	push eax
	pop eax
	mov user_mainp, eax
L_stmt_30:
	push user_mainp
	pop eax
	invoke outlich, eax
	invoke outrad, offset newline
L_stmt_31:
	push offset user_mainstr1
	pop edx
	push offset LTRL10
	pop eax
	invoke copystr, offset user_mainstr1, eax
L_stmt_32:
	push offset user_mainstr2
	pop edx
	push offset LTRL11
	pop eax
	invoke copystr, offset user_mainstr2, eax
L_stmt_33:
	push offset user_mainstr3
L_stmt_34:
	push offset user_mainstr3
	pop edx
	push offset user_mainstr1
	push offset user_mainstr2
	pop ebx
	pop ecx
	invoke concat, offset buffer, ecx, ebx
	push eax
	pop eax
	invoke copystr, offset user_mainstr3, eax
L_stmt_35:
	push offset user_mainstr3
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_36:
	push user_mainlen
L_stmt_37:
	push user_mainlen
	pop edx
	push offset user_mainstr3
	pop ebx
	invoke slength, offset buffer, ebx
	push eax
	pop eax
	mov user_mainlen, eax
L_stmt_38:
	push user_mainlen
	pop eax
	invoke outlich, eax
	invoke outrad, offset newline
L_stmt_39:
	push user_maincmp
L_stmt_40:
	push user_maincmp
	pop edx
	push offset LTRL12
	push offset LTRL12
	pop ebx
	pop ecx
	invoke compare, offset buffer, ecx, ebx
	push eax
	pop eax
	mov user_maincmp, eax
L_stmt_41:
	push user_maincmp
	pop eax
	invoke outlich, eax
	invoke outrad, offset newline
L_stmt_42:
	push offset user_maincopy
L_stmt_43:
	push offset user_maincopy
	pop edx
	push offset LTRL13
	pop ebx
	invoke copystr, offset buffer, ebx
	push eax
	pop eax
	invoke copystr, offset user_maincopy, eax
L_stmt_44:
	push offset user_maincopy
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_45:
	push user_maina
	push user_mainb
	pop ebx
	pop eax
	cmp eax, ebx
	setne al
	movzx eax, al
	push eax
	pop eax
	cmp eax, 0
	je L_block_false_46
L_stmt_47:
L_stmt_48:
	push offset user_mainmsg
	pop edx
	push offset LTRL14
	pop eax
	invoke copystr, offset user_mainmsg, eax
L_stmt_49:
	push offset user_mainmsg
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_50:
L_stmt_51:
	jmp L_block_end_46
L_block_false_46:
L_stmt_52:
	push offset user_mainmsg
	pop edx
	push offset LTRL15
	pop eax
	invoke copystr, offset user_mainmsg, eax
L_stmt_53:
	push offset user_mainmsg
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_54:
L_stmt_55:
L_block_end_46:
L_stmt_56:
	push user_mainchislo
	pop edx
	push 999
	pop eax
	mov user_mainchislo, eax
L_stmt_57:
	push user_mainchislo
	push 1000
	pop ebx
	pop eax
	cmp eax, ebx
	setge al
	movzx eax, al
	push eax
	pop eax
	cmp eax, 0
	je L_block_false_58
L_stmt_59:
L_stmt_60:
	push offset user_mainmsg
	pop edx
	push offset LTRL18
	pop eax
	invoke copystr, offset user_mainmsg, eax
L_stmt_61:
	push offset user_mainmsg
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_62:
L_stmt_63:
	jmp L_block_end_58
L_block_false_58:
L_stmt_64:
	push offset user_mainmsg
	pop edx
	push offset LTRL19
	pop eax
	invoke copystr, offset user_mainmsg, eax
L_stmt_65:
	push offset user_mainmsg
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_66:
L_stmt_67:
L_block_end_58:
L_stmt_68:
	push user_mainbin
L_stmt_69:
	push user_mainbin
	pop edx
	push 5
	pop eax
	mov user_mainbin, eax
L_stmt_70:
	push user_mainbin
	pop eax
	invoke outlich, eax
	invoke outrad, offset newline
L_stmt_71:
	push user_maini
	pop edx
	push 0
	pop eax
	mov user_maini, eax
L_stmt_72:
	push user_maini
	push 3
	pop ebx
	pop eax
	cmp eax, ebx
	setle al
	movzx eax, al
	push eax
	pop eax
	cmp eax, 0
	je L_block_false_73
L_stmt_74:
L_stmt_75:
	push user_maini
	pop eax
	invoke outlich, eax
	invoke outrad, offset newline
L_stmt_76:
	push user_maini
	pop edx
	push user_maini
	push 1
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov user_maini, eax
L_stmt_77:
L_stmt_78:
	jmp L_stmt_72
L_block_false_73:
L_stmt_79:
	push user_maini
	pop eax
	mov temp_switch, eax
L_stmt_81:
	mov eax, 3
	cmp eax, temp_switch
	jne L_skip_case_82
L_stmt_83:
	push offset user_mainmsg
	pop edx
	push offset LTRL21
	pop eax
	invoke copystr, offset user_mainmsg, eax
L_stmt_84:
	push offset user_mainmsg
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_85:
	jmp L_switch_end_80
L_stmt_86:
L_skip_case_82:
L_stmt_87:
	mov eax, 4
	cmp eax, temp_switch
	jne L_skip_case_88
L_stmt_89:
	push offset user_mainmsg
	pop edx
	push offset LTRL22
	pop eax
	invoke copystr, offset user_mainmsg, eax
L_stmt_90:
	push offset user_mainmsg
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_91:
	jmp L_switch_end_80
L_stmt_92:
L_skip_case_88:
L_stmt_93:
L_stmt_95:
	push offset user_mainmsg
	pop edx
	push offset LTRL23
	pop eax
	invoke copystr, offset user_mainmsg, eax
L_stmt_96:
	push offset user_mainmsg
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_97:
L_skip_case_94:
L_stmt_98:
L_switch_end_80:
L_stmt_99:
	push offset user_mainch
	pop edx
	push offset LTRL24
	pop eax
	invoke copystr, offset user_mainch, eax
L_stmt_100:
	push offset user_mainch
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_101:
	invoke outrad, offset newline
L_stmt_102:
	push offset user_mainfooter
	pop edx
	push offset LTRL25
	pop eax
	invoke copystr, offset user_mainfooter, eax
L_stmt_103:
	push offset user_mainfooter
	pop eax
	invoke outrad, eax
	invoke outrad, offset newline
L_stmt_104:
main_end:
	push 0
	call ExitProcess
main ENDP

end main
