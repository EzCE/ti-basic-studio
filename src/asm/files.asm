;--------------------------------------
;
; TI-BASIC Studio Source Code - files.asm
; By RoccoLox Programs and TIny_Hacker
; Copyright 2022 - 2026
; License: GPL-3.0
;
;--------------------------------------

    assume adl=1

    section .text

include 'include/equates.inc'

    public _asm_files_ReadFile
    public _asm_files_WriteFile
    public _asm_files_CheckFileExists
    public _asm_files_CountLines
    public _asm_files_LineStart
    public _asm_files_NextLine
    public _asm_files_PreviousLine
    public _asm_files_InsertChar
    public _asm_files_DeleteChar
    public _asm_files_CreateProg
    public _asm_files_findPrgms

    extern _GetTokSize
    extern _asm_misc_ClearBuffer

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
    jr z, .inRam
    ld de, 10
    add hl, de
    ld a, c
    ld bc, 0
    ld c, a
    add hl, bc

.inRam:
    ld bc, 0
    ld c, (hl)
    inc hl
    ld b, (hl) ; get file size
    inc hl
    ld de, editBuffer

.loop:
    ld a, b
    or a, c
    jr z, .return
    ldir

.return:
    ld a, 1
    ret

_asm_files_WriteFile:
    ld iy, 0
    add iy, sp
    ld de, (iy + 6)
    ld hl, 128 ; be safe
    add hl, de
    call ti.EnoughMem
    jr nc, .continue
    xor a, a
    ret

.continue:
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
    jr c, .createFile
    call ti.DelVarArc

.createFile:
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

.loop:
    ld ixl, a
    push bc
    push hl
    push hl
    pop bc
    call _checkEOF
    pop hl
    pop bc
    jr z, .return
    ld a, ti.tEnter
    cp a, (hl)
    jr z, .hitNewline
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
    jr nc, .hitMaxChars
    add a, 38
    jr .loop

.hitMaxChars:
    inc de
    jr .loop

.hitNewline:
    inc bc
    inc de
    xor a, a
    inc hl
    jr .loop

.return:
    pop iy
    ld hl, (iy + 3)
    ld (hl), bc
    ld hl, (iy + 6)
    ld (hl), de
    pop ix
    ret

_asm_files_LineStart:
    ld hl, -1
    ld (hl), 2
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
    jr c, .next

.findStart:
    ld a, ti.tEnter
    cpdr
    jr nz, .next ; hit start of file
    call ti.Isa2ByteTok
    jr z, .findStart
    inc hl
    inc hl ; skip newline

.next:
    push hl
    ld de, (ix + 3)
    xor a, a
    push de

.loop:
    pop de
    ld b, a
    or a, a
    sbc hl, de
    jr z, .return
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
    jr nc, .line
    add a, 38
    jr .loop

.line:
    push hl
    ld hl, (ix + 6)
    dec (hl)
    pop hl
    jr .loop

.return:
    pop hl
    pop ix
    ret

_asm_files_NextLine:
    ld iy, ti.flags
    pop de
    pop hl
    push hl
    push de
    ld hl, (hl)
    xor a, a

.loop:
    ld b, a
    ld a, ti.tEnter
    cp a, (hl)
    jr z, .hitNewline
    call ti.Get_Tok_Strng
    push af
    call _GetTokSize
    call ti.AddHLAndA
    pop af
    add a, b
    sub a, 38
    jr nc, .return
    add a, 38
    jr .loop

.hitNewline:
    xor a, a
    inc hl

.return:
    pop iy
    pop hl
    ld (hl), de
    push hl
    ld b, a
    push bc
    call ti.Get_Tok_Strng
    pop bc
    sub a, b
    jp (iy)

_asm_files_PreviousLine:
    ld hl, -1
    ld (hl), 2
    ld iy, ti.flags
    push ix
    ld ix, 0
    add ix, sp
    ld hl, (ix + 9) ; end of file
    ld (EOF), hl
    ld hl, (ix + 6) ; current address
    ld hl, (hl)
    ld (oldLineStart), hl
    ld (currentLineStart), hl
    xor a, a
    ld (currentOfs), a
    dec hl
    dec hl
    ld de, editBuffer
    sbc hl, de
    push hl
    pop bc
    add hl, de

.findStart:
    ld a, ti.tEnter
    cpdr
    jr nz, .next ; hit start of file
    ; dec hl
    ; dec bc
    call ti.Isa2ByteTok
    jr z, .findStart
    inc hl

.next:
    inc hl ; skip newline
    xor a, a
    ld (currentLineStart), hl

.loop:
    ld b, a
    ld a, ti.tEnter
    cp a, (hl)
    jr z, .hitNewline
    push hl
    push bc
    push hl
    pop bc
    call _checkEOF
    pop bc
    pop hl
    jr z, .return
    push bc
    call ti.Get_Tok_Strng
    pop bc
    add a, b
    cp a, 39
    jr nc, .ofs
    push af
    call _GetTokSize
    call ti.AddHLAndA
    pop af

.ofs:
    sub a, 38
    jr nc, .loopNext
    add a, 38
    jr .loop

.loopNext:
    push hl
    ld de, (oldLineStart)
    or a, a
    sbc hl, de
    pop hl
    jr nc, .return
    ld (currentLineStart), hl
    ld (currentOfs), a
    or a, a
    jr z, .loop
    ld b, a
    call _GetTokSize
    call ti.AddHLAndA
    ld a, b
    jr .loop

.hitNewline:
    xor a, a

.return:
    ld de, (currentLineStart)
    ld hl, (ix + 6)
    ld (hl), de
    ex de, hl
    ld a, (currentOfs)
    push af
    call ti.Get_Tok_Strng
    pop bc
    sub a, b
    pop ix
    ret

.checkFileStart:
    ex de, hl
    ld hl, editBuffer - 1
    or a, a
    sbc hl, de
    ex de, hl
    ret

_asm_files_InsertChar:
    ld iy, 0
    add iy, sp
    ld hl, (iy + 6) ; end of file
    ld bc, (iy + 9) ; size to copy
    push hl
    pop de
    inc de

.loop:
    ld a, b
    or a, c
    jr z, .return
    ldd
    jr .loop

.return:
    ld a, (iy + 3) ; character
    inc hl
    ld (hl), a
    ret

_asm_files_DeleteChar:
    ld iy, 0
    add iy, sp
    ld hl, (iy + 3) ; what to start deleting
    ld bc, (iy + 6) ; size to copy
    push hl
    pop de
    inc hl

.loop:
    ld a, b
    or a, c
    jr z, .return
    ldi
    jr .loop

.return:
    dec hl
    ld (hl), 0
    ret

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

_checkEOF: ; bc = current address being read; destroys hl and a
    ld hl, (EOF)
    inc hl
    or a, a
    sbc hl, bc
    ret nc
    cp a, a
    ret

_asm_files_findPrgms:
    push ix
    ld ix, ti.pixelShadow
    ld iy, 0
    ld hl, (ti.progPtr)

.searchLoop:
    ld de, (ti.pTemp)
    or a, a
    sbc hl, de
    jr z, .exit
    jr c, .exit
    add hl, de
    ld a, (hl)
    and a, $1F
    cp a, ti.ProgObj
    jr z, .isProgram
    cp a, ti.ProtProgObj
    jr nz, .skipEntry

.isProgram:
    call _checkIfBasic
    jr z, .skipEntry
    ld de, -6
    add hl, de
    ld b, (hl)
    dec hl
    push ix

.storeName:
    ld a, (hl)
    ld (ix), a
    dec hl
    inc ix
    djnz .storeName
    ld (ix), 0
    pop ix
    lea ix, ix + 9
    inc iy
    jr .searchLoop

.skipEntry:
    ld de, -6
    add hl, de
    ld a, (hl)
    inc a
    neg
    ld e, a
    add hl, de
    jr .searchLoop

.exit:
    pop ix
    lea hl, iy - 2 ; remove ! and # programs
    ret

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
    jr z, .inRam
    ld hl, 10
    add hl, de
    ld a, c
    ld bc, 0
    ld c, a
    add hl, bc
    ex de, hl

.inRam:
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
