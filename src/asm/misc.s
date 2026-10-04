;--------------------------------------
;
; TI-BASIC Studio Source Code - misc.s
; By RoccoLox Programs and TIny_Hacker
; Copyright 2022 - 2026
; License: GPL-3.0
;
;--------------------------------------

    .assume adl=1

    .include "src/asm/include/equates.inc"

    .global _asm_misc_GetTokSize
    .type   _asm_misc_GetTokSize, @function
    .global _GetTokSize
    .type   _GetTokSize, @function
    .global _asm_misc_GetPrevTokSize
    .type   _asm_misc_GetPrevTokSize, @function
    .global _asm_misc_TokToString
    .type   _asm_misc_TokToString, @function
    .global _asm_misc_StringToInt
    .type   _asm_misc_StringToInt, @function
    .global _asm_misc_ClearBuffer
    .type   _asm_misc_ClearBuffer, @function
    .global _asm_misc_GetTokFromKey
    .type   _asm_misc_GetTokFromKey, @function
    .global _asm_misc_ReverseCopy
    .type   _asm_misc_ReverseCopy, @function
    .global _asm_misc_FindSymbol
    .type   _asm_misc_FindSymbol, @function
    .global _asm_misc_CopyForward
    .type   _asm_misc_CopyForward, @function
    .global _asm_misc_CopyBackward
    .type   _asm_misc_CopyBackward, @function

;--------------------------------------

    .section .text

_asm_misc_GetTokSize:
    pop de
    ex (sp), hl
    push de

_GetTokSize:
    ld a, (hl)
    call ti.Isa2ByteTok
    ld a, 1
    ret nz
    inc a
    ret

;--------------------------------------

_asm_misc_GetPrevTokSize:
    pop de
    ex (sp), hl
    push de
    dec hl
    dec hl
    ld a, (hl)
    call ti.Isa2ByteTok
    ld a, 1
    ret nz
    inc a
    ret

;--------------------------------------

_asm_misc_TokToString:
    pop de
    ex (sp), hl
    push de
    ld iy, ti.flags
    jp ti.Get_Tok_Strng

;--------------------------------------

_asm_misc_StringToInt:
    pop de
    ex (sp), hl ; beginning of string
    push de
    ex de, hl
    ld hl, 0
    ld a, (de)
    or a, a
    ret z

_asm_misc_StringToInt.loop:
    cp a, '0'
    jr c, _asm_misc_StringToInt.notANumber
    cp a, '9' + 1
    jr nc, _asm_misc_StringToInt.notANumber
    sub a, '0'
    ld bc, 0
    ld c, a
    add hl, bc
    inc de
    ld a, (de)
    or a, a
    ret z
    add hl, hl
    push hl
    pop bc
    add hl, hl
    add hl, hl
    add hl, bc
    jr _asm_misc_StringToInt.loop

_asm_misc_StringToInt.notANumber:
    ld hl, -1
    ret

;--------------------------------------

_asm_misc_ClearBuffer:
    pop de
    ex (sp), hl ; get address to clear
    push de
    ld bc, ti.lcdWidth * ti.lcdHeight
    jp ti.MemClear

;--------------------------------------

_asm_misc_GetTokFromKey: ; Scans for a keypress and converts it to a character
    di
    ld hl, $F50200
    ld (hl), h
    xor a, a

_asm_misc_GetTokFromKey.loop:
    cp a, (hl)
    jr nz, _asm_misc_GetTokFromKey.loop
    ld hl, ti.mpKeyRange + ti.keyData
    ld bc, 56 << 8

_asm_misc_GetTokFromKey.getKeyLoop:
    ld a, b
    and a, 7
    jr nz, _asm_misc_GetTokFromKey.sameGroup
    inc hl
    inc hl
    ld e, (hl)

_asm_misc_GetTokFromKey.sameGroup:
    sla e
    jr nc, _asm_misc_GetTokFromKey.loopCode
    xor a, a
    cp a, c
    jr nz, _asm_misc_GetTokFromKey.return
    ld c, b

_asm_misc_GetTokFromKey.loopCode:
    djnz _asm_misc_GetTokFromKey.getKeyLoop

_asm_misc_GetTokFromKey.return:
    pop de
    ex (sp), hl
    push de
    ld h, _rodata_sizeOfCharsLUT
    mlt hl
    ld de, _rodata_characters
    add hl, de
    ld a, c
    sub a, 9
    ld bc, 0
    jr c, _asm_misc_GetTokFromKey.skip
    ld c, a
    add hl, bc
    add hl, bc
    add hl, bc
    ret

_asm_misc_GetTokFromKey.skip:
    push bc
    pop hl
    ret

;--------------------------------------

_asm_misc_ReverseCopy:
    ld iy, 0
    add iy, sp
    ld bc, (iy + 9)
    ld hl, (iy + 3)
    add hl, bc
    ex de, hl
    ld hl, (iy + 6)
    add hl, bc
    dec hl
    dec de
    lddr
    ret

;--------------------------------------

_asm_misc_FindSymbol:
    ld iy, 0
    add iy, sp
    ld de, (iy + 3)
    ld hl, (iy + 6)

_asm_misc_FindSymbol.search:
    push de
    push hl

_asm_misc_FindSymbol.compare:
    ld a, (hl)
    or a, a
    jr nz, _asm_misc_FindSymbol.check
    ld a, (de)
    or a, a
    jr z, _asm_misc_FindSymbol.found
    pop de
    pop de
    inc hl
    jr _asm_misc_FindSymbol.skipData

_asm_misc_FindSymbol.check:
    ld a, (de)
    cp a, (hl)
    inc hl
    inc de
    jr z, _asm_misc_FindSymbol.compare
    pop de
    pop de
    xor a, a
    ld bc, 256
    cpir

_asm_misc_FindSymbol.skipData:
    ld bc, 0
    ld c, (hl)
    add hl, bc
    inc hl
    ld a, (hl)
    or a, a ; reached the end of the table's entries
    jr z, _asm_misc_FindSymbol.notFound
    jr _asm_misc_FindSymbol.search

_asm_misc_FindSymbol.found:
    pop hl
    pop de
    ret

_asm_misc_FindSymbol.notFound:
    or a, a
    sbc hl, hl
    ret

;--------------------------------------

_asm_misc_CopyForward:
    ld iy, 0
    add iy, sp
    ld de, (iy + 3)
    ld hl, (iy + 6)
    ld bc, (iy + 9)
    ld a, b
    or a, c
    ret z
    ldir
    ret

;--------------------------------------

_asm_misc_CopyBackward:
    ld iy, 0
    add iy, sp
    ld de, (iy + 3)
    ld hl, (iy + 6)
    ld bc, (iy + 9)
    ld a, b
    or a, c
    ret z
    lddr
    ret

;--------------------------------------

.extern _rodata_characters
.extern _rodata_sizeOfCharsLUT
