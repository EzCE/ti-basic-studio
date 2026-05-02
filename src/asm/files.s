;--------------------------------------
;
; TI-BASIC Studio Source Code - files.asm
; By RoccoLox Programs and TIny_Hacker
; Copyright 2022 - 2026
; License: GPL-3.0
;
;--------------------------------------

    .assume adl=1

    .include "src/asm/include/equates.inc"

    .global _asm_files_ReadFile
    .type   _asm_files_ReadFile, @function
    .global _asm_files_WriteFile
    .type   _asm_files_WriteFile, @function
    .global _asm_files_CheckFileExists
    .type   _asm_files_CheckFileExists, @function
    .global _asm_files_CountLines
    .type   _asm_files_CountLines, @function
    .global _asm_files_LineStart
    .type   _asm_files_LineStart, @function
    .global _asm_files_NextLine
    .type   _asm_files_NextLine, @function
    .global _asm_files_PreviousLine
    .type   _asm_files_PreviousLine, @function
    .global _asm_files_InsertChar
    .type   _asm_files_InsertChar, @function
    .global _asm_files_DeleteChar
    .type   _asm_files_DeleteChar, @function
    .global _asm_files_CreateProg
    .type   _asm_files_CreateProg, @function
    .global _asm_files_FindPrgms
    .type   _asm_files_FindPrgms, @function

;--------------------------------------

.section .text._asm_files_ReadFile

_asm_files_ReadFile:
    pop de
    ex (sp), hl
    push de
    ex de, hl
    ld hl, ti.OP1
    ld (hl), ti.ProgObj
    inc hl
    ld bc, 8
    ex de, hl
    ldir ; move name to OP1
    call ti.ChkFindSym
    res 0, a
    ret c
    push de
    push bc
    ld hl, editBuffer
    call _asm_misc_ClearBuffer + 3
    pop bc
    pop de
    call ti.ChkInRam
    ex de, hl
    jr z, _asm_files_ReadFile.inRam
    ld de, 10
    add hl, de
    ld a, c
    ld bc, 0
    ld c, a
    add hl, bc

_asm_files_ReadFile.inRam:
    ld bc, 0
    ld c, (hl)
    inc hl
    ld b, (hl) ; get file size
    inc hl
    ld de, editBuffer

_asm_files_ReadFile.loop:
    ld a, b
    or a, c
    jr z, _asm_files_ReadFile.return
    ldir

_asm_files_ReadFile.return:
    ld a, 1
    ret

;--------------------------------------

.section .text._asm_files_WriteFile

_asm_files_WriteFile:
    ld iy, 0
    add iy, sp
    ld de, (iy + 6)
    ld hl, 128 ; be safe
    add hl, de
    call ti.EnoughMem
    jr nc, _asm_files_WriteFile.continue
    xor a, a
    ret

_asm_files_WriteFile.continue:
    pop de
    ex (sp), hl
    push de
    ex de, hl
    push de
    ld iy, ti.flags
    ld hl, ti.OP1
    ld (hl), ti.ProgObj
    inc hl
    ld bc, 8
    ex de, hl
    ldir ; move name to OP1
    call ti.ChkFindSym
    jr c, _asm_files_WriteFile.createFile
    call ti.DelVarArc

_asm_files_WriteFile.createFile:
    pop de
    ld hl, ti.OP1
    ld (hl), ti.ProgObj
    inc hl
    ld bc, 8
    ex de, hl
    ldir ; move name to OP1
    ld iy, 0
    add iy, sp
    ld hl, (iy + 6)
    call ti.CreateProg
    inc de
    inc de
    ld hl, editBuffer
    ldir
    ld iy, ti.flags
    ld a, 1
    ret

;--------------------------------------

.section .text._asm_files_CheckFileExists

_asm_files_CheckFileExists:
    ld iy, 0
    add iy, sp
    ld de, (iy + 3) ; name of file
    ld a, (iy + 6) ; type of file
    ld hl, ti.OP1
    ld (hl), a
    inc hl
    ld bc, 8
    ex de, hl
    ldir ; move name to OP1
    call ti.ChkFindSym
    ld a, 0
    ret c
    inc a
    ret

;--------------------------------------

.section .text._asm_files_CountLines

_asm_files_CountLines:
    ld iy, 0
    add iy, sp
    push ix
    ld hl, (iy + 9) ; end of file
    ld (EOF), hl
    ld hl, editBuffer ; data start
    push iy ; save this for later
    ld de, 1 ; line count
    ld bc, 1 ; newline count
    xor a, a ; character count
    ld iy, ti.flags

_asm_files_CountLines.loop:
    ld ixl, a
    push bc
    push hl
    push hl
    pop bc
    call _checkEOF
    pop hl
    pop bc
    jr z, _asm_files_CountLines.return
    ld a, ti.tEnter
    cp a, (hl)
    jr z, _asm_files_CountLines.hitNewline
    push bc
    push de
    call ti.Get_Tok_Strng
    pop de
    pop bc
    add a, ixl
    push af
    call _GetTokSize
    call ti.AddHLAndA
    pop af
    sub a, 38
    jr nc, _asm_files_CountLines.hitMaxChars
    add a, 38
    jr _asm_files_CountLines.loop

_asm_files_CountLines.hitMaxChars:
    inc de
    jr _asm_files_CountLines.loop

_asm_files_CountLines.hitNewline:
    inc bc
    inc de
    xor a, a
    inc hl
    jr _asm_files_CountLines.loop

_asm_files_CountLines.return:
    pop iy
    ld hl, (iy + 3)
    ld (hl), bc
    ld hl, (iy + 6)
    ld (hl), de
    pop ix
    ret

;--------------------------------------

.section .text._asm_files_LineStart

_asm_files_LineStart:
    ld iy, ti.flags
    push ix
    ld ix, 3
    add ix, sp
    ld hl, (ix + 3) ; current address
    dec hl
    ld de, editBuffer
    or a, a
    sbc hl, de
    push hl
    pop bc
    add hl, de
    jr c, _asm_files_LineStart.next

_asm_files_LineStart.findStart:
    ld a, ti.tEnter
    cpdr
    jr nz, _asm_files_LineStart.next ; hit start of file
    call ti.Isa2ByteTok
    jr z, _asm_files_LineStart.findStart
    inc hl
    inc hl ; skip newline

_asm_files_LineStart.next:
    push hl
    ld de, (ix + 3)
    xor a, a
    push de

_asm_files_LineStart.loop:
    pop de
    ld b, a
    or a, a
    sbc hl, de
    jr z, _asm_files_LineStart.return
    push de
    add hl, de
    push bc
    call ti.Get_Tok_Strng
    push af
    call _GetTokSize
    call ti.AddHLAndA
    pop af
    pop bc
    add a, b
    sub a, 38
    jr nc, _asm_files_LineStart.line
    add a, 38
    jr _asm_files_LineStart.loop

_asm_files_LineStart.line:
    push hl
    ld hl, (ix + 6)
    dec (hl)
    pop hl
    jr _asm_files_LineStart.loop

_asm_files_LineStart.return:
    pop hl
    pop ix
    ret

;--------------------------------------

.section .text._asm_files_NextLine

_asm_files_NextLine:
    ld iy, ti.flags
    pop de
    pop hl
    pop bc
    push bc
    push hl
    push de
    ld hl, (hl)
    ld a, c
    neg

_asm_files_NextLine.loop:
    ld b, a
    ld a, ti.tEnter
    cp a, (hl)
    jr z, _asm_files_NextLine.hitNewline
    push bc
    call ti.Get_Tok_Strng
    pop bc
    add a, b
    sub a, 38
    jr nc, _asm_files_NextLine.return
    add a, 38
    push af
    call _GetTokSize
    call ti.AddHLAndA
    pop af
    jr _asm_files_NextLine.loop

_asm_files_NextLine.hitNewline:
    xor a, a
    inc hl

_asm_files_NextLine.return:
    pop iy
    ex de, hl
    pop hl
    ld (hl), de
    push hl
    or a, a
    jr z, _asm_files_NextLine.done
    ld b, a
    push bc
    ex de, hl
    call ti.Get_Tok_Strng
    pop bc
    sub a, b

_asm_files_NextLine.done:
    jp (iy)

;--------------------------------------

.section .text._asm_files_PreviousLine

_asm_files_PreviousLine:
    ld iy, ti.flags
    push ix
    ld ix, 0
    add ix, sp
    ld hl, (ix + 6) ; current address
    ld hl, (hl)
    ld (oldLineStart), hl
    xor a, a
    ld (currentOfs), a
    dec hl
    dec hl
    ld de, editBuffer
    sbc hl, de
    push hl
    pop bc
    add hl, de
    jr c, _asm_files_PreviousLine.next

_asm_files_PreviousLine.findStart:
    ld a, ti.tEnter
    cpdr
    jr nz, _asm_files_PreviousLine.next ; hit start of file
    call ti.Isa2ByteTok
    jr z, _asm_files_PreviousLine.findStart
    inc hl
    inc hl ; skip newline

_asm_files_PreviousLine.next:
    xor a, a
    ld (currentLineStart), hl

_asm_files_PreviousLine.loop:
    ld b, a
    ld a, ti.tEnter
    cp a, (hl)
    jr z, _asm_files_PreviousLine.hitNewline
    push bc
    call ti.Get_Tok_Strng
    pop bc
    add a, b
    sub a, 38
    jr nc, _asm_files_PreviousLine.loopNext
    add a, 38
    push af
    call _GetTokSize
    call ti.AddHLAndA
    pop af
    jr _asm_files_PreviousLine.loop

_asm_files_PreviousLine.loopNext:
    ld de, (oldLineStart)
    or a, a
    sbc hl, de
    add hl, de
    jr nc, _asm_files_PreviousLine.return
    ld (currentLineStart), hl
    ld (currentOfs), a
    or a, a
    jr z, _asm_files_PreviousLine.loop
    ld b, a
    call _GetTokSize
    call ti.AddHLAndA
    ld a, b
    jr _asm_files_PreviousLine.loop

_asm_files_PreviousLine.hitNewline:
    xor a, a

_asm_files_PreviousLine.return:
    ld de, (currentLineStart)
    ld hl, (ix + 6)
    ld (hl), de
    ex de, hl
    ld a, (currentOfs)
    pop ix
    or a, a
    ret z
    push af
    call ti.Get_Tok_Strng
    pop bc
    sub a, b
    ret

;--------------------------------------

.section .text._asm_files_InsertChar

_asm_files_InsertChar:
    ld iy, 0
    add iy, sp
    ld hl, (iy + 6) ; end of file
    ld bc, (iy + 9) ; size to copy
    push hl
    pop de
    inc de

_asm_files_InsertChar.loop:
    ld a, b
    or a, c
    jr z, _asm_files_InsertChar.return
    ldd
    jr _asm_files_InsertChar.loop

_asm_files_InsertChar.return:
    ld a, (iy + 3) ; character
    inc hl
    ld (hl), a
    ret

;--------------------------------------

.section .text._asm_files_DeleteChar

_asm_files_DeleteChar:
    ld iy, 0
    add iy, sp
    ld hl, (iy + 3) ; what to start deleting
    ld bc, (iy + 6) ; size to copy
    push hl
    pop de
    inc hl

_asm_files_DeleteChar.loop:
    ld a, b
    or a, c
    jr z, _asm_files_DeleteChar.return
    ldi
    jr _asm_files_DeleteChar.loop

_asm_files_DeleteChar.return:
    dec hl
    ld (hl), 0
    ret

;--------------------------------------

.section .text._asm_files_CreateProg

_asm_files_CreateProg:
    pop de
    pop bc
    ex (sp), hl
    push bc
    push de
    call ti.SetBCUTo0
    push bc
    dec hl
    call ti.Mov9ToOP1
    ld a, ti.ProtProgObj
    ld (ti.OP1), a
    pop bc
    push bc
    ld hl, 128
    add hl, bc
    call ti.EnoughMem
    ld a, 2
    pop bc
    ret c
    push bc
    call ti.ChkFindSym
    call nc, ti.DelVarArc
    pop hl
    push hl
    call ti.CreateProtProg
    pop bc
    ld hl, ti.vRam
    inc de
    inc de
    ldir
    xor a, a
    ret

;--------------------------------------

.section .text._checkEOF

_checkEOF: ; bc = current address being read; destroys hl and a
    ld hl, (EOF)
    inc hl
    or a, a
    sbc hl, bc
    ret nc
    cp a, a
    ret

;--------------------------------------

.section .text._asm_files_FindPrgms

_asm_files_FindPrgms:
    push ix
    ld ix, ti.pixelShadow
    ld iy, 0
    ld hl, (ti.progPtr)

_asm_files_FindPrgms.searchLoop:
    ld de, (ti.pTemp)
    or a, a
    sbc hl, de
    jr z, _asm_files_FindPrgms.exit
    jr c, _asm_files_FindPrgms.exit
    add hl, de
    ld a, (hl)
    and a, $1F
    cp a, ti.ProgObj
    jr z, _asm_files_FindPrgms.isProgram
    cp a, ti.ProtProgObj
    jr nz, _asm_files_FindPrgms.skipEntry

_asm_files_FindPrgms.isProgram:
    call _checkIfBasic
    jr z, _asm_files_FindPrgms.skipEntry
    ld de, -6
    add hl, de
    ld b, (hl)
    dec hl
    push ix

_asm_files_FindPrgms.storeName:
    ld a, (hl)
    ld (ix), a
    dec hl
    inc ix
    djnz _asm_files_FindPrgms.storeName
    ld (ix), 0
    pop ix
    lea ix, ix + 9
    inc iy
    jr _asm_files_FindPrgms.searchLoop

_asm_files_FindPrgms.skipEntry:
    ld de, -6
    add hl, de
    ld a, (hl)
    inc a
    neg
    ld e, a
    add hl, de
    jr _asm_files_FindPrgms.searchLoop

_asm_files_FindPrgms.exit:
    pop ix
    lea hl, iy - 2 ; remove ! and # programs
    ret

;--------------------------------------

.section .text._checkIfBasic

_checkIfBasic:
    push hl
    ld de, -6
    add hl, de
    ld c, (hl)
    inc hl
    ld a, (hl)
    ld (ti.scrapMem + 2), a
    ld de, (ti.scrapMem)
    inc hl
    ld d, (hl)
    inc hl
    ld e, (hl)
    call ti.ChkInRam
    jr z, _checkIfBasic.inRam
    ld hl, 10
    add hl, de
    ld a, c
    ld bc, 0
    ld c, a
    add hl, bc
    ex de, hl

_checkIfBasic.inRam:
    pop hl
    inc de
    inc de
    ld a, (de)
    cp a, ti.tExtTok
    ret nz
    inc de
    ld a, (de)
    cp a, ti.tAsm84CeCmp
    ret
