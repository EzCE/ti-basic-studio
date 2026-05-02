;--------------------------------------
;
; TI-BASIC Studio Source Code - rodata.asm
; By RoccoLox Programs and TIny_Hacker
; Copyright 2022 - 2026
; License: GPL-3.0
;
;--------------------------------------

    .assume adl=1

    .section .rodata

    .include "src/asm/include/equates.inc"

    .global _rodata_characters
    .global _rodata_sizeOfCharsLUT

_rodata_characters:
    ; numbers
    .db ti.tEnter               ; ENTER
    .db '+-*/^', 0, 0           ; + - × ÷ ^ undef undef
    .db '-369)', 0, 0, 0        ; (-) 3 6 9 ) TAN VARS undef
    .db '.258(', 0, 0, 0        ; . 2 5 8 ( COS PRGM STAT
    .db '0147,', 0, 0, 'X', 0   ; 0 1 4 7 , SIN APPS XT?n undef
    .db 0, 0, 0, 0, 0, 0        ; STO LN LOG x2 x-1 MATH

    .set _rodata_sizeOfCharsLUT, . - _rodata_characters

    ; uppercase letters
    .db ti.tEnter               ; ENTER
    .db 34, 'WRMH', 0, 0        ; + - × ÷ ^ undef undef
    .db '?', 0, 'VQLG', 0, 0    ; (-) 3 6 9 ) TAN VARS undef
    .db ':ZUPKFC', 0            ; . 2 5 8 ( COS PRGM STAT
    .db ' YTOJEBX', 0           ; 0 1 4 7 , SIN APPS XT?n undef
    .db 'XSNIDA'                ; STO LN LOG x2 x-1 MATH

    ; lowercase letters
    .db ti.tEnter               ; ENTER
    .db 34, 'wrmh', 0, 0        ; + - × ÷ ^ undef undef
    .db '?', 0, 'vqlg', 0, 0    ; (-) 3 6 9 ) TAN VARS undef
    .db ':zupkfc', 0            ; . 2 5 8 ( COS PRGM STAT
    .db ' ytojebX', 0           ; 0 1 4 7 , SIN APPS XT?n undef
    .db 'xsnida'   
