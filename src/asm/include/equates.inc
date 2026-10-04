;--------------------------------------
;
; TI-BASIC Studio Source Code - equates.inc
; By RoccoLox Programs and TIny_Hacker
; Copyright 2022 - 2026
; License: GPL-3.0
;
;--------------------------------------

.include "src/asm/include/ti84pceg.inc"

; Flags

.equ sortFlag, 0x21
.equ sortFirstItemFound, 0
.equ sortFirstHidden, 1
.equ sortSecondHidden, 2

; Editor

.equ editBuffer, 0xD40000 + 320 * 240

; Menus

.equ tokMenu, 1     ; Menu with single token options
.equ submenuMenu, 2 ; Menu with submenu options
.equ prgmMenu, 3    ; Menu with programs
.equ listMenu, 4    ; Menu with lists

; Assembler

.equ symbolTableStart, editBuffer + 65500 + 128

; SPI

.equ spiValid, 8

; use cursorImage RAM for these variables
;-----------------------------------------

.equ EOF, 0xE30800

.equ currentLineStart, EOF + 3
.equ oldLineStart, currentLineStart + 3
.equ currentOfs, oldLineStart + 3

.equ findType, currentOfs + 3

; VAT / Filesystem

.equ sortFirstItemFoundPtr, 0xE30800
.equ sortEndOfPartPtr, 0xE30800 + 3
.equ sortVatEntrySize, 0xE30800 + 6
.equ sortVatEntryNewLoc, 0xE30800 + 9
.equ sortVatEntryTempEnd, 0xE30800 + 12 + 15
