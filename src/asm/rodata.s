;--------------------------------------
;
; TI-BASIC Studio Source Code - rodata.s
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

    .extern menuZoom
    .extern menuMode
    .extern menuStat
    .extern menuMath
    .extern menuPrgm
    .extern menuVars
    .extern menuStatPlot
    .extern menuTableSetup
    .extern menuFormat
    .extern menuList
    .extern menuTest
    .extern menuAngle
    .extern menuDraw
    .extern menuDistr
    .extern menuMatrix
    .extern menuMem
    .extern menuCatalog

_rodata_characters:
    ; default
    .d24 ti.tEnter                  ; enter
    .d24 ti.tAdd                    ; +
    .d24 ti.tSub                    ; -
    .d24 ti.tMul                    ; ×
    .d24 ti.tDiv                    ; ÷
    .d24 ti.tPower                  ; ^
    .d24 0                          ; clear
    .d24 0                          ; undef

    .d24 ti.tChs                    ; (-)
    .d24 ti.t3                      ; 3
    .d24 ti.t6                      ; 6
    .d24 ti.t9                      ; 9
    .d24 ti.tRParen                 ; )
    .d24 ti.tTan                    ; tan
    .d24 menuVars                   ; vars
    .d24 0                          ; undef

    .d24 ti.tDecPt                  ; .
    .d24 ti.t2                      ; 2
    .d24 ti.t5                      ; 5
    .d24 ti.t8                      ; 8
    .d24 ti.tLParen                 ; (
    .d24 ti.tCos                    ; cos
    .d24 menuPrgm                   ; prgm
    .d24 menuStat                   ; stat

    .d24 ti.t0                      ; 0
    .d24 ti.t1                      ; 1
    .d24 ti.t4                      ; 4
    .d24 ti.t7                      ; 7
    .d24 ti.tComma                  ; ,
    .d24 ti.tSin                    ; sin
    .d24 0                          ; apps
    .d24 ti.tX                      ; X,T,θ,n

    .d24 0                          ; undef
    .d24 ti.tStore                  ; sto→
    .d24 ti.tLn                     ; ln
    .d24 ti.tLog                    ; log
    .d24 ti.tSqr                    ; x²
    .d24 ti.tRecip                  ; x⁻¹
    .d24 menuMath                   ; math
    .d24 0                          ; alpha

    .d24 0                          ; graph
    .d24 0                          ; trace
    .d24 0                          ; zoom
    .d24 0                          ; window
    .d24 0                          ; y=
    .d24 0                          ; 2nd
    .d24 0                          ; mode (backspace)
    .d24 0                          ; del

    .equ _rodata_sizeOfCharsLUT, . - _rodata_characters

    ; 2nd
    .d24 0                          ; entry
    .d24 menuMem                    ; mem
    .d24 ti.tRBrack                 ; ]
    .d24 ti.tLBrack                 ; [
    .db ti.t2ByteTok, ti.tConste, 0 ; e
    .d24 ti.tPi                     ; π
    .d24 0                          ; clear
    .d24 0                          ; undef

    .d24 ti.tAns                    ; ans
    .db ti.tVarLst, ti.tL3, 0       ; L3
    .db ti.tVarLst, ti.tL6, 0       ; L6
    .db ti.tVarequ, ti.twn, 0       ; w
    .d24 ti.tRBrace                 ; }
    .d24 ti.tATan                   ; tan⁻¹
    .d24 menuDistr                  ; distr
    .d24 0                          ; undef

    .d24 ti.tii                     ; i
    .db ti.tVarLst, ti.tL2, 0       ; L2
    .db ti.tVarLst, ti.tL5, 0       ; L5
    .db ti.tVarequ, ti.tvn, 0       ; v
    .d24 ti.tLBrace                 ; {
    .d24 ti.tACos                   ; cos⁻¹
    .d24 menuDraw                   ; draw
    .d24 menuList                   ; list

    .d24 menuCatalog                ; catalog
    .db ti.tVarLst, ti.tL1, 0       ; L1
    .db ti.tVarLst, ti.tL4, 0       ; L4
    .db ti.tVarequ, ti.tun, 0       ; u
    .d24 ti.tee                     ; EE
    .d24 ti.tASin                   ; sin⁻¹
    .d24 menuAngle                  ; angle
    .d24 0                          ; link

    .d24 0                          ; undef
    .d24 0                          ; rcl
    .d24 ti.tExp                    ; e^x
    .d24 ti.tALog                   ; log
    .d24 ti.tSqrt                   ; √
    .d24 menuMatrix                 ; matrix
    .d24 menuTest                   ; test
    .d24 0                          ; A-lock

    .d24 0                          ; table
    .d24 0                          ; calc
    .d24 menuFormat                 ; format
    .d24 menuTableSetup             ; tblset
    .d24 menuStatPlot               ; stat plot
    .d24 0                          ; 2nd
    .d24 0                          ; quit
    .d24 0                          ; ins

    ; uppercase
    .d24 0                          ; solve
    .d24 ti.tString                 ; "
    .d24 ti.tW                      ; W
    .d24 ti.tR                      ; R
    .d24 ti.tM                      ; M
    .d24 ti.tH                      ; H
    .d24 0                          ; undef
    .d24 0                          ; undef
    
    .d24 ti.tQuest                  ; ?
    .d24 ti.tTheta                  ; θ
    .d24 ti.tV                      ; V
    .d24 ti.tQ                      ; Q
    .d24 ti.tL                      ; L
    .d24 ti.tG                      ; G
    .d24 0                          ; undef
    .d24 0                          ; undef

    .d24 ti.tColon                  ; :
    .d24 ti.tZ                      ; Z
    .d24 ti.tU                      ; U
    .d24 ti.tP                      ; P
    .d24 ti.tK                      ; K
    .d24 ti.tF                      ; F
    .d24 ti.tC                      ; C
    .d24 0                          ; undef

    .d24 ti.tSpace                  ; _
    .d24 ti.tY                      ; Y
    .d24 ti.tT                      ; T
    .d24 ti.tO                      ; O
    .d24 ti.tJ                      ; J
    .d24 ti.tE                      ; E
    .d24 ti.tB                      ; B
    .db ti.tExtTok, ti.tFracSlash, 0; /

    .d24 0                          ; undef
    .d24 ti.tX                      ; X
    .d24 ti.tS                      ; S
    .d24 ti.tN                      ; N
    .d24 ti.tI                      ; I
    .d24 ti.tD                      ; D
    .d24 ti.tA                      ; A
    .d24 0                          ; alpha

    .d24 0                          ; f5
    .d24 0                          ; f4
    .d24 menuZoom                   ; f3 (zoom)
    .d24 0                          ; f2
    .d24 0                          ; f1
    .d24 0                          ; 2nd
    .d24 menuMode                   ; mode
    .d24 0                          ; del

    ; lowercase
    .d24 0                          ; solve
    .d24 ti.tString                 ; "
    .db ti.t2ByteTok, ti.tLw, 0     ; w
    .db ti.t2ByteTok, ti.tLsmallr, 0; r
    .db ti.t2ByteTok, ti.tLm, 0     ; m
    .db ti.t2ByteTok, ti.tLh, 0     ; h
    .d24 0                          ; undef
    .d24 0                          ; undef

    .d24 ti.tQuest                  ; ?
    .d24 ti.tTheta                  ; θ
    .db ti.t2ByteTok, ti.tLv, 0     ; v
    .db ti.t2ByteTok, ti.tLq, 0     ; q
    .db ti.t2ByteTok, ti.tLl, 0     ; l
    .db ti.t2ByteTok, ti.tLsmallg, 0; g
    .d24 0                          ; undef
    .d24 0                          ; undef

    .d24 ti.tColon                  ; :
    .db ti.t2ByteTok, ti.tLz, 0     ; z
    .db ti.t2ByteTok, ti.tLu, 0     ; u
    .db ti.t2ByteTok, ti.tLp, 0     ; p
    .db ti.t2ByteTok, ti.tLk, 0     ; k
    .db ti.t2ByteTok, ti.tLf, 0     ; f
    .db ti.t2ByteTok, ti.tLc, 0     ; c
    .d24 0                          ; undef

    .d24 ti.tSpace                  ; _
    .db ti.t2ByteTok, ti.tLy, 0     ; y
    .db ti.t2ByteTok, ti.tLsmallt, 0; t
    .db ti.t2ByteTok, ti.tLo, 0     ; o
    .db ti.t2ByteTok, ti.tLj, 0     ; j
    .db ti.t2ByteTok, ti.tLsmalle, 0; e
    .db ti.t2ByteTok, ti.tLb, 0     ; b
    .db ti.tExtTok, ti.tFracSlash, 0; /

    .d24 0                          ; undef
    .db ti.t2ByteTok, ti.tLx, 0     ; x
    .db ti.t2ByteTok, ti.tLs, 0     ; s
    .db ti.t2ByteTok, ti.tLsmalln, 0; n
    .db ti.t2ByteTok, ti.tLi, 0     ; i
    .db ti.t2ByteTok, ti.tLd, 0     ; d
    .db ti.t2ByteTok, ti.tLa, 0     ; a
    .d24 0                          ; alpha

    .d24 0                          ; f5
    .d24 0                          ; f4
    .d24 menuZoom                   ; f3 (zoom)
    .d24 0                          ; f2
    .d24 0                          ; f1
    .d24 0                          ; 2nd
    .d24 menuMode                   ; mode
    .d24 0                          ; del
