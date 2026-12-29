;--------------------------------------
;
; TI-BASIC Studio Source Code - menu.s
; By RoccoLox Programs and TIny_Hacker
; Copyright 2022 - 2026
; License: GPL-3.0
;
;--------------------------------------

    .assume adl=1

    .section .rodata

    .include "src/asm/include/equates.inc"

    .global menuZoom
    .global menuMode
    .global menuStat
    .global menuMath
    .global menuPrgm
    .global menuVars
    .global menuStatPlot
    .global menuTableSetup
    .global menuFormat
    .global menuList
    .global menuTest
    .global menuAngle
    .global menuDraw
    .global menuDistr
    .global menuMatrix
    .global menuMem
    .global menuCatalog
    .global _menuChars

; Default menus

menuZoom:
    .db 2
    .dw 17
    .dw 3
    .string "ZOOM"
    .string "MEMORY"
    ; ZOOM items
    .db tokMenu
    .db ti.tZoomBox
    .db ti.tZoomIn
    .db ti.tZoomOut
    .db ti.tZoomDec
    .db ti.tZoomSqr
    .db ti.tZoomStd
    .db ti.tZoomtrg
    .db ti.tZoomInt
    .db ti.tZoomStat
    .db ti.t2ByteTok, ti.tZFit
    .db ti.tExtTok, ti.tZQuadrant
    .db ti.tExtTok, ti.tZFracHalf
    .db ti.tExtTok, ti.tZFracThird
    .db ti.tExtTok, ti.tZFracFourth
    .db ti.tExtTok, ti.tZFracFifth
    .db ti.tExtTok, ti.tZFracEighth
    .db ti.tExtTok, ti.tZFracTenth
    ; MEMORY items
    .db tokMenu
    .db ti.tZoomPrev
    .db ti.tZoomSto
    .db ti.tUsrZm ; ZRcl

menuMode:
    .db 1
    .dw 35
    .string "MODE"
    ; MODE items
    .db tokMenu
    .db ti.tExtTok, ti.tMathPrint
    .db ti.tExtTok, ti.tClassic
    .db ti.tNormF
    .db ti.tSci
    .db ti.tEng
    .db ti.tFloat
    .db ti.tFix
    .db ti.tRad
    .db ti.tDeg
    .db ti.tStndrd
    .db ti.tParam
    .db ti.tPolar
    .db ti.tSeqG
    .db ti.tGFormat, 0x06 ; Thick
    .db ti.tGFormat, 0x07 ; Dot-Thick
    .db ti.tExtTok, ti.tThin
    .db ti.tExtTok, 0x75 ; Dot-Thin
    .db ti.tGFormat, ti.tSeq
    .db ti.tGFormat, ti.tSimulG
    .db ti.t2ByteTok, ti.tRealM
    .db ti.t2ByteTok, ti.tRectM
    .db ti.t2ByteTok, ti.tPolarM
    .db ti.tFullScreen
    .db ti.tSplitOn
    .db ti.t2ByteTok, ti.tMGT
    .db ti.tExtTok, 0x39 ; n/d
    .db ti.tExtTok, 0x3A ; Un/d
    .db ti.tExtTok, ti.tAutoAnswer
    .db ti.tExtTok, ti.tDecAnswer
    .db ti.t2ByteTok, ti.tDiag_off
    .db ti.t2ByteTok, ti.tDiag_on
    .db ti.tExtTok, 0x3F ; STATWIZARD ON
    .db ti.tExtTok, 0x40 ; STATWIZARD OFF
    .db ti.tExtTok, ti.tSetTime
    .db ti.tExtTok, ti.tClockOn
    ; Separate and add time functions later?
    ; .db ti.tExtTok, ti.tSetTmFmt
    ; .db ti.tExtTok, ti.tSetDate
    ; .db ti.tExtTok, ti.tSetDtFmt
    ; .db ti.tExtTok, ti.tClockOff
    ; ...

menuStat:
    .db 3
    .dw 4
    .dw 14
    .dw 18
    .string "EDIT"
    .string "CALC"
    .string "TESTS"
    ; EDIT items
    .db tokMenu
    .db ti.tSortA
    .db ti.tSortD
    .db ti.tClrLst
    .db ti.t2ByteTok, ti.tSetupLst
    ; CALC items
    .db tokMenu
    .db ti.tOneVar
    .db ti.tTwoVar
    .db ti.tMedMed
    .db ti.tLR1
    .db ti.tQuad
    .db ti.tCubicR
    .db ti.tQuartR
    .db ti.tLR
    .db ti.tLRLn
    .db ti.tLRExp
    .db ti.tLRPwr
    .db ti.t2ByteTok, ti.tLogistic
    .db ti.t2ByteTok, ti.tSinReg
    .db ti.tExtTok, ti.tManualFit
    ; TESTS items
    .db tokMenu
    .db ti.t2ByteTok, ti.tZTest
    .db ti.t2ByteTok, ti.tTTest
    .db ti.t2ByteTok, ti.t2SampZTest
    .db ti.t2ByteTok, ti.t2SampTTest
    .db ti.t2ByteTok, ti.t1PropZTest
    .db ti.t2ByteTok, ti.t2PropZTest
    .db ti.t2ByteTok, ti.tZIntVal
    .db ti.t2ByteTok, ti.tTIntVal
    .db ti.t2ByteTok, ti.t2SampZInt
    .db ti.t2ByteTok, ti.t2SampTInt
    .db ti.t2ByteTok, ti.t1PropZInt
    .db ti.t2ByteTok, ti.t2PropZInt
    .db ti.t2ByteTok, ti.tChiTest
    .db ti.tExtTok, ti.tChiSquaredGofTest
    .db ti.t2ByteTok, ti.t2SampFTest
    .db ti.t2ByteTok, ti.tLinRegTTest
    .db ti.tExtTok, ti.tLinRegTInt
    .db ti.t2ByteTok, ti.tANOVA

menuMath:
    .db 5
    .dw 13
    .dw 14
    .dw 7
    .dw 8
    .dw 4
    .string "MATH"
    .string "NUM"
    .string "CMPLX"
    .string "PROB"
    .string "FRAC"
    ; MATH items
    .db tokMenu
    .db ti.tToAbc ; >Frac
    .db ti.tToDEC
    .db ti.tCube
    .db ti.tCubRt
    .db ti.tXRoot
    .db ti.tFmin
    .db ti.tFmax
    .db ti.tNDeriv
    .db ti.tFnInt
    .db ti.tExtTok, ti.tSummationSigma
    .db ti.tExtTok, ti.tLogBase
    .db ti.tExtTok, 0xA6 ; piecewise(
    .db 0x22 ; solve(
    ; NUM items
    .db tokMenu
    .db ti.tAbs
    .db ti.tRound
    .db ti.tIPart
    .db ti.tFPart
    .db ti.tInt
    .db ti.tMin
    .db ti.tMax
    .db ti.t2ByteTok, ti.tLCM
    .db ti.t2ByteTok, ti.tGCD
    .db ti.tExtTok, ti.tRemainder
    .db ti.tExtTok, ti.tSwapImProper
    .db ti.tExtTok, ti.tSwapFracDec
    .db ti.tExtTok, 0x3A ; Un/d
    .db ti.tExtTok, 0x39 ; n/d
    ; CMPLX items
    .db tokMenu
    .db ti.t2ByteTok, ti.tConj
    .db ti.t2ByteTok, ti.tReal
    .db ti.t2ByteTok, ti.tImag
    .db ti.t2ByteTok, ti.tAngle
    .db ti.tAbs
    .db ti.t2ByteTok, ti.tToRect
    .db ti.t2ByteTok, ti.tToPolar
    ; PROB items
    .db tokMenu
    .db ti.tRand
    .db ti.tnPr
    .db ti.tnCr
    .db ti.tFact
    .db ti.t2ByteTok, ti.tRandInt
    .db ti.t2ByteTok, ti.tRandNorm
    .db ti.t2ByteTok, ti.tRandBin
    .db ti.tExtTok, ti.tRandIntNoRep
    ; FRAC items
    .db tokMenu
    .db ti.tExtTok, 0x39 ; n/d
    .db ti.tExtTok, 0x3A ; Un/d
    .db ti.tExtTok, ti.tSwapFracDec
    .db ti.tExtTok, ti.tSwapImProper

menuPrgm:
    .db 4
    .dw 22
    .dw 16
    .dw 15
    .dw 0
    .string "CTL"
    .string "I/O"
    .string "COLOR"
    .string "EXEC"
    ; CTL items
    .db tokMenu
    .db ti.tIf
    .db ti.tThen
    .db ti.tElse
    .db ti.tFor
    .db ti.tWhile
    .db ti.tRepeat
    .db ti.tEnd
    .db ti.tPause
    .db ti.tLbl
    .db ti.tGoto
    .db ti.tExtTok, ti.tWait
    .db ti.tISG
    .db ti.tDSL
    .db ti.tMenu
    .db ti.tProg
    .db ti.tReturn
    .db ti.tStop
    .db ti.t2ByteTok, ti.tDelVar
    .db ti.t2ByteTok, ti.tGraphStyle
    .db ti.tExtTok, ti.tGraphColor
    .db ti.tExtTok, ti.tOpenLib
    .db ti.tExtTok, ti.tExecLib
    ; I/O items
    .db tokMenu
    .db ti.tInput
    .db ti.tPrompt
    .db ti.tDisp
    .db ti.tDispG
    .db ti.tDispTab
    .db ti.tOutput
    .db ti.tGetKey
    .db ti.tClLCD
    .db ti.tClrTbl
    .db ti.t2ByteTok, ti.tGetCalc
    .db ti.tGetMBL
    .db ti.tSendMBL
    .db ti.tExtTok, ti.tEval
    .db ti.t2ByteTok, ti.tExpr
    .db ti.tExtTok, ti.tToString
    .db ti.t2ByteTok, ti.tStrngToequ
    ; COLOR items
    .db tokMenu
    .db ti.tExtTok, ti.tBlue
    .db ti.tExtTok, ti.tRed
    .db ti.tExtTok, ti.tBlack
    .db ti.tExtTok, ti.tMagenta
    .db ti.tExtTok, ti.tGreen
    .db ti.tExtTok, ti.tOrange
    .db ti.tExtTok, ti.tBrown
    .db ti.tExtTok, ti.tNavy
    .db ti.tExtTok, ti.tLtBlue
    .db ti.tExtTok, ti.tYellow
    .db ti.tExtTok, ti.tWhite
    .db ti.tExtTok, ti.tLtGray
    .db ti.tExtTok, ti.tMedGray
    .db ti.tExtTok, ti.tGray
    .db ti.tExtTok, ti.tDarkGray
    ; EXEC items
    .db prgmMenu

menuVars:
    .db 3
    .dw 7
    .dw 4
    .dw 15
    .string "VARS"
    .string "Y-VARS"
    .string "COLOR"
    ; VARS item
    .db submenuMenu
    .d24 menuVarsWindowTitle
    .d24 menuVarsZoomTitle
    .d24 menuVarsGDBTitle
    .d24 menuVarsPicTitle
    .d24 menuVarsStatTitle
    .d24 menuVarsTableTitle
    .d24 menuVarsStringTitle
    ; Y-VARS item
    .db submenuMenu
    .d24 menuVarsFunctionTitle
    .d24 menuVarsParametricTitle
    .d24 menuVarsPolarTitle
    .d24 menuVarsOnOffTitle
    ; COLOR item
    .db tokMenu
    .db ti.tExtTok, ti.tBlue
    .db ti.tExtTok, ti.tRed
    .db ti.tExtTok, ti.tBlack
    .db ti.tExtTok, ti.tMagenta
    .db ti.tExtTok, ti.tGreen
    .db ti.tExtTok, ti.tOrange
    .db ti.tExtTok, ti.tBrown
    .db ti.tExtTok, ti.tNavy
    .db ti.tExtTok, ti.tLtBlue
    .db ti.tExtTok, ti.tYellow
    .db ti.tExtTok, ti.tWhite
    .db ti.tExtTok, ti.tLtGray
    .db ti.tExtTok, ti.tMedGray
    .db ti.tExtTok, ti.tGray
    .db ti.tExtTok, ti.tDarkGray

menuVarsWindowTitle:
    .string "Window"

menuVarsWindow:
    .db 3
    .dw 12
    .dw 6
    .dw 7
    .string "X/Y"
    .string "T/\x5B" ; \x5B = θ
    .string "U/V/W"
    ; X/Y items
    .db tokMenu
    .db ti.tVarSys, ti.tXmin
    .db ti.tVarSys, ti.tXmax
    .db ti.tVarSys, ti.tXscl
    .db ti.tVarSys, ti.tYmin
    .db ti.tVarSys, ti.tYmax
    .db ti.tVarSys, ti.tYscl
    .db ti.tVarSys, ti.tXres
    .db ti.tVarSys, ti.tDeltaX
    .db ti.tVarSys, ti.tDeltaY
    .db ti.tVarSys, ti.tXFact
    .db ti.tVarSys, ti.tYFact
    .db ti.tVarSys, 0x38 ; TraceStep
    ; T/θ items
    .db tokMenu
    .db ti.tVarSys, ti.tTmin
    .db ti.tVarSys, ti.tTmax
    .db ti.tVarSys, ti.tTStep
    .db ti.tVarSys, ti.tThetaMin
    .db ti.tVarSys, ti.tThetaMax
    .db ti.tVarSys, ti.tThetaStep
    ; U/V/W items
    .db tokMenu
    .db ti.tVarSys, ti.tRecuru0
    .db ti.tVarSys, ti.tRecurv0
    .db ti.tVarSys, ti.tRecurw0
    .db ti.tVarSys, ti.tnMin
    .db ti.tVarSys, ti.tnMax
    .db ti.tVarSys, ti.tPlotStart
    .db ti.tVarSys, ti.tPlotStep

menuVarsZoomTitle:
    .string "Zoom"

menuVarsZoom:
    .db 3
    .dw 7
    .dw 6
    .dw 7
    .string "ZX/ZY"
    .string "ZT/Z\x5B" ; \x5B = θ
    .string "ZU"
    ; ZX/ZY items
    .db tokMenu
    .db ti.tVarSys, ti.tuXmin
    .db ti.tVarSys, ti.tuXmax
    .db ti.tVarSys, ti.tuXscl
    .db ti.tVarSys, ti.tuYmin
    .db ti.tVarSys, ti.tuYmax
    .db ti.tVarSys, ti.tuYscl
    .db ti.tVarSys, ti.tuXres
    ; ZT/Zθ items
    .db tokMenu
    .db ti.tVarSys, ti.tuTmin
    .db ti.tVarSys, ti.tuTmax
    .db ti.tVarSys, ti.tuTStep
    .db ti.tVarSys, ti.tuThetMin
    .db ti.tVarSys, ti.tuThetMax
    .db ti.tVarSys, ti.tuThetStep
    ; ZU items
    .db tokMenu
    .db ti.tVarSys, ti.tuRecuru0
    .db ti.tVarSys, ti.tuRecurv0
    .db ti.tVarSys, ti.tuRecurw0
    .db ti.tVarSys, ti.tunMin
    .db ti.tVarSys, ti.tunMax
    .db ti.tVarSys, ti.tuPlotStart
    .db ti.tVarSys, ti.tuPlotStep

menuVarsGDBTitle:
    .string "GDB"

menuVarsGDB:
    .db 1
    .dw 10
    .string "GRAPH DATABASE"
    ; GRAPH DATABASE items
    .db tokMenu
    .db ti.tVarGDB, ti.tGDB1
    .db ti.tVarGDB, ti.tGDB2
    .db ti.tVarGDB, ti.tGDB3
    .db ti.tVarGDB, ti.tGDB4
    .db ti.tVarGDB, ti.tGDB5
    .db ti.tVarGDB, ti.tGDB6
    .db ti.tVarGDB, ti.tGDB7
    .db ti.tVarGDB, ti.tGDB8
    .db ti.tVarGDB, ti.tGDB9
    .db ti.tVarGDB, ti.tGDB0

menuVarsPicTitle:
    .string "Picture & Background"

menuVarsPic:
    .db 2
    .dw 10
    .dw 10
    .string "PICTURE"
    .string "BACKGROUND"
    ; PICTURE items
    .db tokMenu
    .db ti.tVarPict, ti.tPic1
    .db ti.tVarPict, ti.tPic2
    .db ti.tVarPict, ti.tPic3
    .db ti.tVarPict, ti.tPic4
    .db ti.tVarPict, ti.tPic5
    .db ti.tVarPict, ti.tPic6
    .db ti.tVarPict, ti.tPic7
    .db ti.tVarPict, ti.tPic8
    .db ti.tVarPict, ti.tPic9
    .db ti.tVarPict, ti.tPic0
    ; BACKGROUND items
    .db tokMenu
    .db ti.tExtTok, 0x50 ; Image1
    .db ti.tExtTok, 0x51 ; Image2
    .db ti.tExtTok, 0x52 ; Image3
    .db ti.tExtTok, 0x53 ; Image4
    .db ti.tExtTok, 0x54 ; Image5
    .db ti.tExtTok, 0x55 ; Image6
    .db ti.tExtTok, 0x56 ; Image7
    .db ti.tExtTok, 0x57 ; Image8
    .db ti.tExtTok, 0x58 ; Image9
    .db ti.tExtTok, 0x59 ; Image0

menuVarsStatTitle:
    .string "Statistics"

menuVarsStat:
    .db 5
    .dw 11
    .dw 5
    .dw 9
    .dw 19
    .dw 9
    .string "XY"
    .string "\xC6" ; \xC6 = Σ
    .string "EQ"
    .string "TEST"
    .string "PTS"
    ; XY items
    .db tokMenu
    .db ti.tVarOut, ti.tStatN
    .db ti.tVarOut, ti.tXMean
    .db ti.tVarOut, ti.tStdX
    .db ti.tVarOut, ti.tStdPX
    .db ti.tVarOut, ti.tYmean
    .db ti.tVarOut, ti.tStdY
    .db ti.tVarOut, ti.tStdPY
    .db ti.tVarOut, ti.tMinX
    .db ti.tVarOut, ti.tMaxX
    .db ti.tVarOut, ti.tMinY
    .db ti.tVarOut, ti.tMaxY
    ; Σ items
    .db tokMenu
    .db ti.tVarOut, ti.tSumX
    .db ti.tVarOut, ti.tSumXSqr
    .db ti.tVarOut, ti.tSumY
    .db ti.tVarOut, ti.tSumYSqr
    .db ti.tVarOut, ti.tSumXY
    ; EQ items
    .db tokMenu
    .db ti.tVarOut, ti.tRegEq
    .db ti.tVarOut, ti.tQuadA
    .db ti.tVarOut, ti.tQuadB
    .db ti.tVarOut, ti.tQuadC
    .db ti.tVarOut, ti.tCubeD
    .db ti.tVarOut, ti.tQuartE
    .db ti.tVarOut, ti.tCorr
    .db ti.tVarOut, ti.tLRSqr
    .db ti.tVarOut, ti.tBRSqr
    ; TEST items
    .db tokMenu
    .db ti.tVarOut, ti.tStatP
    .db ti.tVarOut, ti.tStatZ
    .db ti.tVarOut, ti.tStatT
    .db ti.tVarOut, ti.tStatChi
    .db ti.tVarOut, ti.tStatF
    .db ti.tVarOut, ti.tStatDF
    .db ti.tVarOut, ti.tStatPhat
    .db ti.tVarOut, ti.tStatPhat1
    .db ti.tVarOut, ti.tStatPhat2
    .db ti.tVarOut, ti.tStat_s
    .db ti.tVarOut, ti.tStatMeanX1
    .db ti.tVarOut, ti.tStatMeanX2
    .db ti.tVarOut, ti.tStatStdX1
    .db ti.tVarOut, ti.tStatStdX2
    .db ti.tVarOut, ti.tStatStdXP
    .db ti.tVarOut, ti.tStatN1
    .db ti.tVarOut, ti.tStatN2
    .db ti.tVarOut, ti.tStatLower
    .db ti.tVarOut, ti.tStatUpper
    ; PTS items
    .db tokMenu
    .db ti.tVarOut, ti.tMedX1
    .db ti.tVarOut, ti.tMedY1
    .db ti.tVarOut, ti.tMedX2
    .db ti.tVarOut, ti.tMedY2
    .db ti.tVarOut, ti.tMedX3
    .db ti.tVarOut, ti.tMedY3
    .db ti.tVarOut, ti.tQ1
    .db ti.tVarOut, ti.tMedX
    .db ti.tVarOut, ti.tQ3

menuVarsTableTitle:
    .string "Table"

menuVarsTable:
    .db 1
    .dw 3
    .string "TABLE"
    ; TABLE items
    .db tokMenu
    .db ti.tVarSys, ti.tTblMin
    .db ti.tVarSys, ti.tTblStep
    .db ti.tVarSys, ti.tTblInput

menuVarsStringTitle:
    .string "String"

menuVarsString:
    .db 1
    .dw 10
    .string "STRING"
    ; STRING items
    .db tokMenu
    .db ti.tVarStrng, ti.tStr1
    .db ti.tVarStrng, ti.tStr2
    .db ti.tVarStrng, ti.tStr3
    .db ti.tVarStrng, ti.tStr4
    .db ti.tVarStrng, ti.tStr5
    .db ti.tVarStrng, ti.tStr6
    .db ti.tVarStrng, ti.tStr7
    .db ti.tVarStrng, ti.tStr8
    .db ti.tVarStrng, ti.tStr9
    .db ti.tVarStrng, ti.tStr0

menuVarsFunctionTitle:
    .string "Function"

menuVarsFunction:
    .db 1
    .dw 10
    .string "FUNCTION"
    ; FUNCTION items
    .db tokMenu
    .db ti.tVarequ, ti.tY1
    .db ti.tVarequ, ti.tY2
    .db ti.tVarequ, ti.tY3
    .db ti.tVarequ, ti.tY4
    .db ti.tVarequ, ti.tY5
    .db ti.tVarequ, ti.tY6
    .db ti.tVarequ, ti.tY7
    .db ti.tVarequ, ti.tY8
    .db ti.tVarequ, ti.tY9
    .db ti.tVarequ, ti.tY0

menuVarsParametricTitle:
    .string "Parametric"

menuVarsParametric:
    .db 1
    .dw 12
    .string "PARAMETRIC"
    ; PARAMETRIC items
    .db tokMenu
    .db ti.tVarequ, ti.tX1T
    .db ti.tVarequ, ti.tY1T
    .db ti.tVarequ, ti.tX2T
    .db ti.tVarequ, ti.tY2T
    .db ti.tVarequ, ti.tX3T
    .db ti.tVarequ, ti.tY3T
    .db ti.tVarequ, ti.tX4T
    .db ti.tVarequ, ti.tY4T
    .db ti.tVarequ, ti.tX5T
    .db ti.tVarequ, ti.tY5T
    .db ti.tVarequ, ti.tX6T
    .db ti.tVarequ, ti.tY6T

menuVarsPolarTitle:
    .string "Polar"

menuVarsPolar:
    .db 1
    .dw 6
    .string "POLAR"
    ; POLAR items
    .db tokMenu
    .db ti.tVarequ, ti.tR1
    .db ti.tVarequ, ti.tR2
    .db ti.tVarequ, ti.tR3
    .db ti.tVarequ, ti.tR4
    .db ti.tVarequ, ti.tR5
    .db ti.tVarequ, ti.tR6

menuVarsOnOffTitle:
    .string "On/Off"

menuVarsOnOff:
    .db 1
    .dw 2
    .string "ON/OFF"
    ; ON/OFF items
    .db tokMenu
    .db ti.tYOff
    .db ti.tYOn

; 2nd menus

menuStatPlot:
    .db 3
    .dw 5
    .dw 6
    .dw 4
    .string "PLOTS"
    .string "TYPE"
    .string "MARK"
    ; PLOTS items
    .db tokMenu
    .db ti.tPlot1
    .db ti.tPlot2
    .db ti.tPlot3
    .db ti.tPlotOff
    .db ti.tPlotOn
    ; TYPE items
    .db tokMenu
    .db ti.tScatter
    .db ti.txyLine
    .db ti.tHist
    .db ti.t2ByteTok, ti.tModBox
    .db ti.tBoxPlot
    .db ti.t2ByteTok, ti.tNormProb
    ; MARK items
    .db tokMenu
    .db ti.tBoxIcon
    .db ti.tCrossIcon
    .db ti.tDotIcon
    .db ti.tExtTok, 0x73 ; tiny dot

menuTableSetup:
    .db 1
    .dw 4
    .string "TABLE SETUP"
    ; TABLE SETUP items
    .db tokMenu
    .db 0x7A ; IndpntAuto
    .db 0x7B ; IndpntAsk
    .db 0x7C ; DependAuto
    .db 0x7D ; DependAsk

menuFormat:
    .db 1
    .dw 18
    .string "FORMAT"
    ; FORMAT items
    .db tokMenu
    .db ti.tGFormat, ti.tRectG
    .db ti.tGFormat, ti.tPolarG
    .db ti.tGFormat, ti.tCoordOn
    .db ti.tGFormat, ti.tCoordOff
    .db ti.tGFormat, ti.tGridOff
    .db ti.tGFormat, ti.tGridOn ; GridDot
    .db ti.tExtTok, 0x5A ; GridLine
    .db ti.tGFormat, ti.tAxisOn
    .db ti.tGFormat, ti.tAxisOff
    .db ti.tGFormat, ti.tLblOff
    .db ti.tGFormat, ti.tLblOn
    .db ti.t2ByteTok, ti.tExprOn
    .db ti.t2ByteTok, ti.tExprOff
    .db ti.tExtTok, ti.tBorderColor
    .db ti.tExtTok, ti.tBackgroundOn
    .db ti.tExtTok, ti.tBackgroundOff
    .db ti.tExtTok, 0x6A ; DetectAsymOn
    .db ti.tExtTok, 0x6B ; DetectAsymOff

menuList:
    .db 3
    .dw 0
    .dw 12
    .dw 8
    .string "NAMES"
    .string "OPS"
    .string "MATH"
    ; NAMES items
    .db listMenu
    ; OPS items
    .db tokMenu
    .db ti.tSortA
    .db ti.tSortD
    .db ti.tDim
    .db ti.tConst; Fill(
    .db ti.tSeries
    .db ti.t2ByteTok, ti.tCumSum
    .db ti.t2ByteTok, ti.tDeltaLst
    .db ti.t2ByteTok, ti.tSelect
    .db ti.tAug
    .db ti.t2ByteTok, ti.tLstToMat
    .db ti.t2ByteTok, ti.tMatToLst
    .db ti.tListName
    ; MATH items
    .db tokMenu
    .db ti.tMin
    .db ti.tMax
    .db ti.tMean
    .db ti.tMedian
    .db ti.tSum
    .db ti.tProd
    .db ti.t2ByteTok, ti.tStdDev
    .db ti.t2ByteTok, ti.tVariance

menuTest:
    .db 2
    .dw 6
    .dw 4
    .string "TEST"
    .string "LOGIC"
    ; TEST items
    .db tokMenu
    .db ti.tEQ
    .db ti.tNE
    .db ti.tGT
    .db ti.tGE
    .db ti.tLT
    .db ti.tLE
    ; LOGIC items
    .db tokMenu
    .db ti.tAnd
    .db ti.tOr
    .db ti.tXor
    .db ti.tNot

menuAngle:
    .db 1
    .dw 8
    .string "ANGLE"
    ; ANGLE items
    .db tokMenu
    .db ti.tFromDeg
    .db ti.tAPost
    .db ti.tFromRad
    .db ti.tToDMS
    .db ti.tRToPr
    .db ti.tRToPo
    .db ti.tPToRx
    .db ti.tPToRy

menuDraw:
    .db 4
    .dw 11
    .dw 7
    .dw 4
    .dw 2
    .string "DRAW"
    .string "POINTS"
    .string "STO"
    .string "BG"
    ; DRAW items
    .db tokMenu
    .db ti.tClDrw
    .db ti.tLine
    .db ti.tHorz
    .db ti.tVert
    .db ti.tTanLn
    .db ti.tDrawF
    .db ti.tShade
    .db ti.tDrInv
    .db ti.tCircl
    .db ti.tText
    .db ti.tExtTok, ti.tTextColor
    ; POINTS items
    .db tokMenu
    .db ti.tPtOn
    .db ti.tPtOff
    .db ti.tPtChg
    .db ti.tPXOn
    .db ti.tPXOff
    .db ti.tPXChg
    .db ti.tPxTst
    ; STO items
    .db tokMenu
    .db ti.tStPic
    .db ti.tRcPic
    .db ti.tStoDB
    .db ti.tRclDB
    ; BACKGROUND items
    .db tokMenu
    .db ti.tExtTok, ti.tBackgroundOn
    .db ti.tExtTok, ti.tBackgroundOff

menuDistr:
    .db 2
    .dw 17
    .dw 4
    .string "DISTR"
    .string "DRAW"
    ; DISTR items
    .db tokMenu
    .db ti.t2ByteTok, ti.tNormalPDF
    .db ti.t2ByteTok, ti.tDNormal ; normalcdf(
    .db ti.t2ByteTok, ti.tInvNorm
    .db ti.tExtTok, ti.tInvT
    .db ti.t2ByteTok, ti.tTPDF
    .db ti.t2ByteTok, ti.tDT ; tcdf(
    .db ti.t2ByteTok, ti.tChiPDF
    .db ti.t2ByteTok, ti.tChI ; X^2cdf(
    .db ti.t2ByteTok, ti.tFPDF
    .db ti.t2ByteTok, ti.tDF ; Fcdf(
    .db ti.t2ByteTok, ti.tBINPDF
    .db ti.t2ByteTok, ti.tBINCDF
    .db ti.tExtTok, ti.tInvBinom
    .db ti.t2ByteTok, ti.tPOIPDF
    .db ti.t2ByteTok, ti.tPOICDF
    .db ti.t2ByteTok, ti.tGEOPDF
    .db ti.t2ByteTok, ti.tGEOCDF
    ; DRAW items
    .db tokMenu
    .db ti.t2ByteTok, ti.tShadeNorm
    .db ti.t2ByteTok, ti.tShadeT
    .db ti.t2ByteTok, ti.tShadeChi
    .db ti.t2ByteTok, ti.tShadeF

menuMatrix:
    .db 2
    .dw 10
    .dw 16
    .string "NAMES"
    .string "MATH"
    ; NAMES items
    .db tokMenu
    .db ti.tVarMat, ti.tMatA
    .db ti.tVarMat, ti.tMatB
    .db ti.tVarMat, ti.tMatC
    .db ti.tVarMat, ti.tMatD
    .db ti.tVarMat, ti.tMatE
    .db ti.tVarMat, ti.tMatF
    .db ti.tVarMat, ti.tMatG
    .db ti.tVarMat, ti.tMatH
    .db ti.tVarMat, ti.tMatI
    .db ti.tVarMat, ti.tMatJ
    ; MATH items
    .db tokMenu
    .db ti.tDet
    .db ti.tTrnspos
    .db ti.tDim
    .db ti.tConst ; Fill(
    .db ti.tIdent
    .db ti.tRandM
    .db ti.tAug
    .db ti.t2ByteTok, ti.tMatToLst
    .db ti.t2ByteTok, ti.tLstToMat
    .db ti.t2ByteTok, ti.tCumSum
    .db ti.t2ByteTok, ti.tRef
    .db ti.t2ByteTok, ti.tRRef
    .db ti.tRowSwap
    .db ti.tRowPlus
    .db ti.tmRow
    .db ti.tmRowPlus

menuMem:
    .db 1
    .dw 4
    .string "MEMORY"
    ; MEMORY items
    .db tokMenu
    .db ti.t2ByteTok, ti.tDelLast ; Clear Entries
    .db ti.t2ByteTok, ti.tClrAllLst
    .db ti.t2ByteTok, ti.tArchive
    .db ti.t2ByteTok, ti.tUnarchive

menuCatalog:
    .db 1
    .dw 389
    .string "CATALOG"
    ; CATALOG items
    .db tokMenu
    .db ti.tAbs ; 0 (A)
    .db ti.tAnd
    .db ti.t2ByteTok, ti.tAngle
    .db ti.t2ByteTok, ti.tANOVA
    .db ti.tAns
    .db ti.t2ByteTok, ti.tArchive
    .db ti.t2ByteTok, ti.tasm
    .db ti.t2ByteTok, ti.tasmComp
    .db ti.tExtTok, ti.tAsm84CePrgm
    .db ti.tAug
    .db ti.tExtTok, ti.tAutoAnswer
    .db ti.tGFormat, ti.tAxisOff
    .db ti.tGFormat, ti.tAxisOn
    .db ti.t2ByteTok, ti.tRectM
    .db ti.tExtTok, ti.tBackgroundOff ; 14 (B)
    .db ti.tExtTok, ti.tBackgroundOn
    .db ti.t2ByteTok, ti.tFinBAL
    .db ti.t2ByteTok, ti.tBINCDF
    .db ti.t2ByteTok, ti.tBINPDF
    .db ti.tExtTok, ti.tBorderColor
    .db ti.tBoxPlot
    .db ti.tExtTok, ti.tCENTER ; 21 (C)
    .db ti.tExtTok, ti.tCheckTmr
    .db ti.t2ByteTok, ti.tChI ; X^2cdf(
    .db ti.t2ByteTok, ti.tChiPDF
    .db ti.t2ByteTok, ti.tChiTest
    .db ti.tExtTok, ti.tChiSquaredGofTest
    .db ti.tCircl
    .db ti.tExtTok, ti.tClassic
    .db ti.t2ByteTok, ti.tDelLast ; Clear Entries
    .db ti.tExtTok, ti.tClockOff
    .db ti.tExtTok, ti.tClockOn
    .db ti.t2ByteTok, ti.tClrAllLst
    .db ti.tClDrw
    .db ti.tClLCD
    .db ti.tClrLst
    .db ti.tClrTbl
    .db ti.t2ByteTok, ti.tConj
    .db ti.tGFormat, ti.tCoordOff
    .db ti.tGFormat, ti.tCoordOn
    .db ti.tCos
    .db ti.tACos
    .db ti.tCoshH
    .db ti.tACosH
    .db ti.tCubicR
    .db ti.t2ByteTok, ti.tCumSum
    .db ti.tExtTok, ti.tDayOfWk ; 46 (D)
    .db ti.t2ByteTok, ti.tFinDBD
    .db ti.tExtTok, ti.tDecAnswer
    .db ti.tToDEC
    .db ti.tDeg
    .db ti.t2ByteTok, ti.tDelVar
    .db 0x7D ; DependAsk
    .db 0x7C ; DependAuto
    .db ti.tDet
    .db ti.tExtTok, 0x6B ; DetectAsymOff
    .db ti.tExtTok, 0x6A ; DetectAsymOn
    .db ti.t2ByteTok, ti.tDiag_off
    .db ti.t2ByteTok, ti.tDiag_on
    .db ti.tDim
    .db ti.tDisp
    .db ti.tDispG
    .db ti.tDispTab
    .db ti.tToDMS
    .db ti.tGFormat, 0x07 ; Dot-Thick
    .db ti.tExtTok, 0x75 ; Dot-Thin
    .db ti.tDrawF
    .db ti.tDrInv
    .db ti.tDSL
    .db ti.t2ByteTok, ti.tConste ; 69 (E)
    .db ti.tExp
    .db ti.tee
    .db ti.t2ByteTok, ti.tFinToEff
    .db ti.tElse
    .db ti.tEnd
    .db ti.tEng
    .db ti.t2ByteTok, ti.tEquToStrng
    .db ti.tExtTok, ti.tEval
    .db ti.tExtTok, ti.tExecLib
    .db ti.t2ByteTok, ti.tExpr
    .db ti.tLRExp
    .db ti.t2ByteTok, ti.tExprOff
    .db ti.t2ByteTok, ti.tExprOn
    .db ti.t2ByteTok, ti.tDF ; 83 (F)
    .db ti.tExtTok, ti.tSwapFracDec
    .db ti.tConst ; Fill(
    .db ti.tFix
    .db ti.tFloat
    .db ti.tFmax
    .db ti.tFmin
    .db ti.tFnInt
    .db ti.tYOff
    .db ti.tYOn
    .db ti.tFor
    .db ti.tFPart
    .db ti.t2ByteTok, ti.tFPDF
    .db ti.tToAbc
    .db ti.tFullScreen
    .db ti.tStndrd
    .db ti.t2ByteTok, ti.tGarbagec ; 99 (G)
    .db ti.t2ByteTok, ti.tGCD
    .db ti.t2ByteTok, ti.tGEOCDF
    .db ti.t2ByteTok, ti.tGEOPDF
    .db ti.tGetMBL
    .db ti.t2ByteTok, ti.tGetCalc
    .db ti.tExtTok, ti.tGetDate
    .db ti.tExtTok, ti.tGtDtFmt
    .db ti.tExtTok, ti.tGetDtStr
    .db ti.tExtTok, ti.tGetTime
    .db ti.tExtTok, ti.tGetTmFmt
    .db ti.tExtTok, ti.tGetTmStr
    .db ti.tGetKey
    .db ti.tGoto
    .db ti.tExtTok, ti.tGraphColor
    .db ti.t2ByteTok, ti.tGraphStyle
    .db ti.tGFormat, ti.tGridOn
    .db ti.tExtTok, 0x5A
    .db ti.tGFormat, ti.tGridOff
    .db ti.t2ByteTok, ti.tMGT
    .db ti.tHist ; 119 (H)
    .db ti.tSplitOn
    .db ti.tHorz
    .db ti.tii ; 122 (I)
    .db ti.tIdent
    .db ti.tIf
    .db ti.t2ByteTok, ti.tImag
    .db 0x7B ; IndpntAsk
    .db 0x7A ; IndpntAuto
    .db ti.tInput
    .db ti.t2ByteTok, ti.tInStrng
    .db ti.tInt
    .db ti.t2ByteTok, ti.tFinINT
    .db ti.tExtTok, ti.tInvBinom
    .db ti.t2ByteTok, ti.tInvNorm
    .db ti.tExtTok, ti.tInvT
    .db ti.tIPart
    .db ti.t2ByteTok, ti.tFinIRR
    .db ti.tExtTok, ti.tIsClockOn
    .db ti.tISG
    .db ti.tListName ; 139 (J, K, L)
    .db ti.tGFormat, ti.tLblOff
    .db ti.tGFormat, ti.tLblOn
    .db ti.tLbl
    .db ti.t2ByteTok, ti.tLCM
    .db ti.tExtTok, ti.tLEFT
    .db ti.t2ByteTok, ti.tLength
    .db ti.tLine
    .db ti.tLR
    .db ti.tLR1
    .db ti.tExtTok, ti.tLinRegTInt
    .db ti.t2ByteTok, ti.tLinRegTTest
    .db ti.t2ByteTok, ti.tDeltaLst
    .db ti.t2ByteTok, ti.tLstToMat
    .db ti.tLn
    .db ti.tLRLn
    .db ti.tLog
    .db ti.tExtTok, ti.tLogBase
    .db ti.t2ByteTok, ti.tLogistic
    .db ti.tExtTok, ti.tManualFit ; 158 (M)
    .db ti.tExtTok, ti.tMathPrint
    .db ti.t2ByteTok, ti.tMatToLst
    .db ti.tMax
    .db ti.tMean
    .db ti.tMedian
    .db ti.tMedMed
    .db ti.tMenu
    .db ti.tMin
    .db ti.t2ByteTok, ti.tModBox
    .db ti.tVarOut, ti.tRecurn ; 168 (N)
    .db ti.tnCr
    .db ti.tExtTok, 0x39 ; n/d
    .db ti.tNDeriv
    .db ti.tExtTok, ti.tSwapImProper
    .db ti.t2ByteTok, ti.tFinToNom
    .db ti.tNormF
    .db ti.t2ByteTok, ti.tDNormal ; normalcdf(
    .db ti.t2ByteTok, ti.tNormalPDF
    .db ti.t2ByteTok, ti.tNormProb
    .db ti.tNot
    .db ti.tnPr
    .db ti.t2ByteTok, ti.tFinNPV
    .db ti.tExtTok, ti.tOpenLib ; 181 (O)
    .db ti.tOr
    .db ti.tOutput
    .db ti.tParam ; 184 (P)
    .db ti.tPause
    .db ti.tExtTok, 0xA6 ; piecewise(
    .db ti.tPlot1
    .db ti.tPlot2
    .db ti.tPlot3
    .db ti.tPlotOff
    .db ti.tPlotOn
    .db ti.t2ByteTok, ti.tFinPMTbeg
    .db ti.t2ByteTok, ti.tFinPMTend
    .db ti.t2ByteTok, ti.tPOICDF
    .db ti.t2ByteTok, ti.tPOIPDF
    .db ti.tPolar
    .db ti.t2ByteTok, ti.tToPolar
    .db ti.tGFormat, ti.tPolarG
    .db ti.tProg
    .db ti.t2ByteTok, ti.tFinPRN
    .db ti.tProd
    .db ti.tPrompt
    .db ti.t2ByteTok, ti.t1PropZInt
    .db ti.t2ByteTok, ti.t2PropZInt
    .db ti.t2ByteTok, ti.t1PropZTest
    .db ti.t2ByteTok, ti.t2PropZTest
    .db ti.tPtChg
    .db ti.tPtOff
    .db ti.tPtOn
    .db ti.tLRPwr
    .db ti.tPXChg
    .db ti.tPXOff
    .db ti.tPXOn
    .db ti.tPxTst
    .db ti.tPToRx
    .db ti.tPToRy
    .db ti.tQuad ; 217 (Q)
    .db ti.tQuartR
    .db ti.tRad ; 219 (R)
    .db ti.tRand
    .db ti.t2ByteTok, ti.tRandBin
    .db ti.t2ByteTok, ti.tRandInt
    .db ti.tExtTok, ti.tRandIntNoRep
    .db ti.tRandM
    .db ti.t2ByteTok, ti.tRandNorm
    .db ti.t2ByteTok, ti.tPolarM
    .db ti.t2ByteTok, ti.tRealM
    .db ti.t2ByteTok, ti.tReal
    .db ti.tRclDB
    .db ti.tRcPic
    .db ti.t2ByteTok, ti.tToRect
    .db ti.tGFormat, ti.tRectG
    .db ti.t2ByteTok, ti.tRef
    .db ti.tExtTok, ti.tRemainder
    .db ti.tRepeat
    .db ti.tReturn
    .db ti.tExtTok, ti.tRIGHT
    .db ti.tRound
    .db ti.tmRow
    .db ti.tRowPlus
    .db ti.tmRowPlus
    .db ti.tRowSwap
    .db ti.t2ByteTok, ti.tRRef
    .db ti.tRToPr
    .db ti.tRToPo
    .db ti.t2ByteTok, ti.t2SampFTest ; 246 (S)
    .db ti.t2ByteTok, ti.t2SampTInt
    .db ti.t2ByteTok, ti.t2SampTTest
    .db ti.t2ByteTok, ti.t2SampZInt
    .db ti.t2ByteTok, ti.t2SampZTest
    .db ti.tScatter
    .db ti.tSci
    .db ti.t2ByteTok, ti.tSelect
    .db ti.tSendMBL
    .db ti.tSeries
    .db ti.tSeqG
    .db ti.tExtTok, 0x8F ; SEQ(n)
    .db ti.tExtTok, 0x90 ; SEQ(n+1)
    .db ti.tExtTok, 0x91 ; SEQ(n+2)
    .db ti.tGFormat, ti.tSeq
    .db ti.tExtTok, ti.tSetDate
    .db ti.tExtTok, ti.tSetDtFmt
    .db ti.tExtTok, ti.tSetTime
    .db ti.tExtTok, ti.tSetTmFmt
    .db ti.t2ByteTok, ti.tSetupLst
    .db ti.tShade
    .db ti.t2ByteTok, ti.tShadeChi
    .db ti.t2ByteTok, ti.tShadeF
    .db ti.t2ByteTok, ti.tShadeNorm
    .db ti.t2ByteTok, ti.tShadeT
    .db ti.tGFormat, ti.tSimulG
    .db ti.tSin
    .db ti.tASin
    .db ti.tSinH
    .db ti.tASinH
    .db ti.t2ByteTok, ti.tSinReg
    .db 0x22 ; solve(
    .db ti.tSortA
    .db ti.tSortD
    .db ti.tExtTok, ti.tStartTmr
    .db ti.tExtTok, 0x40 ; STATWIZARD OFF
    .db ti.tExtTok, 0x3F ; STATWIZARD ON
    .db ti.t2ByteTok, ti.tStdDev
    .db ti.tStop
    .db ti.tStoDB
    .db ti.tStPic
    .db ti.t2ByteTok, ti.tStrngToequ
    .db ti.t2ByteTok, ti.tSubStrng
    .db ti.tSum
    .db ti.tExtTok, ti.tSummationSigma
    .db ti.tTan ; 291 (T)
    .db ti.tATan
    .db ti.tTanLn
    .db ti.tTanH
    .db ti.tATanH
    .db ti.t2ByteTok, ti.tDT ; tcdf(
    .db ti.tText
    .db ti.tExtTok, ti.tTextColor
    .db ti.tThen
    .db ti.tGFormat, 0x06 ; Thick
    .db ti.tExtTok, ti.tThin
    .db ti.tGFormat, 0x0F ; Time
    .db ti.tExtTok, ti.tTimeCnv
    .db ti.t2ByteTok, ti.tTIntVal
    .db ti.tExtTok, ti.tToString
    .db ti.t2ByteTok, ti.tTPDF
    .db ti.tTrace
    .db ti.t2ByteTok, ti.tTTest
    .db ti.t2ByteTok, ti.tFinFFV
    .db ti.t2ByteTok, ti.tFinFI
    .db ti.t2ByteTok, ti.tFinFN
    .db ti.t2ByteTok, ti.tFinFPMT
    .db ti.t2ByteTok, ti.tFinFPV
    .db ti.t2ByteTok, ti.tUnarchive ; 314 (U)
    .db ti.tExtTok, 0x3A ; Un/d
    .db ti.tGFormat, 0x10 ; uvAxes
    .db ti.tGFormat, 0x12 ; uwAxes
    .db ti.tOneVar ; 318 (V)
    .db ti.tTwoVar
    .db ti.t2ByteTok, ti.tVariance
    .db ti.tVert
    .db ti.tGFormat, 0x11 ; vwAxes
    .db ti.tExtTok, ti.tWait ; 323 (W)
    .db ti.tGFormat, 0x0E ; Web
    .db ti.tWhile
    .db ti.tXor ; 326 (X)
    .db ti.txyLine
    .db ti.tZoomBox ; 328 (Y, Z)
    .db ti.tZoomDec
    .db ti.tExtTok, ti.tZFracHalf
    .db ti.tExtTok, ti.tZFracThird
    .db ti.tExtTok, ti.tZFracFourth
    .db ti.tExtTok, ti.tZFracFifth
    .db ti.tExtTok, ti.tZFracEighth
    .db ti.tExtTok, ti.tZFracTenth
    .db ti.tZoomInt
    .db ti.t2ByteTok, ti.tZIntVal
    .db ti.tZoomIn
    .db ti.tZoomOut
    .db ti.t2ByteTok, ti.tZFit
    .db ti.tUsrZm ; ZRcl
    .db ti.tZoomStat
    .db ti.tZoomSto
    .db ti.tZoomPrev
    .db ti.tExtTok, ti.tZQuadrant
    .db ti.tZoomSqr
    .db ti.tZoomStd
    .db ti.t2ByteTok, ti.tZTest
    .db ti.tZoomtrg
    .db ti.tFact ; 350 (Theta)
    .db ti.tFromDeg
    .db ti.tFromRad
    .db ti.tTrnspos
    .db ti.tXRoot
    .db ti.tCube
    .db ti.tCubRt
    .db ti.tEQ
    .db ti.tNE
    .db ti.tLT
    .db ti.tGT
    .db ti.tLE
    .db ti.tGE
    .db ti.tBoxIcon
    .db ti.tCrossIcon
    .db ti.tDotIcon
    .db ti.tExtTok, 0x73 ; tiny dot
    .db ti.tRecip
    .db ti.tSqr
    .db ti.tPower
    .db ti.tChs
    .db 0xC1 ; 10^(
    .db ti.tSqrt
    .db ti.tMul
    .db ti.tDiv
    .db ti.tAdd
    .db ti.tSub
    .db ti.tLBrace
    .db ti.tLBrack
    .db ti.tLParen
    .db ti.tRBrace
    .db ti.tRBrack
    .db ti.tRParen
    .db ti.tComma
    .db ti.t2ByteTok, 0xD0 ; '
    .db ti.tString
    .db ti.tColon
    .db ti.tPi
    .db ti.tQuest

_menuChars:
    .db 3
    .dw 44
    .dw 16
    .dw 47
    .string "DIACRITICS"
    .string "GREEK"
    .string "SYMBOLS"
    ; DIACRITICS items
    .db tokMenu
    .db ti.t2ByteTok, ti.tLcapAAcute ; Á
    .db ti.t2ByteTok, ti.tLcapAGrave ; À
    .db ti.t2ByteTok, ti.tLcapACaret ; Â
    .db ti.t2ByteTok, ti.tLcapADier ; Ä
    .db ti.t2ByteTok, ti.tLaAcute ; á
    .db ti.t2ByteTok, ti.tLaGrave ; à
    .db ti.t2ByteTok, ti.tLaCaret ; â
    .db ti.t2ByteTok, ti.tLaDier ; ä
    .db ti.t2ByteTok, ti.tLcapEAcute ; É
    .db ti.t2ByteTok, ti.tLcapEGrave ; È
    .db ti.t2ByteTok, ti.tLcapECaret ; Ê
    .db ti.t2ByteTok, ti.tLcapEDier ; Ë
    .db ti.t2ByteTok, ti.tLeAcute ; é
    .db ti.t2ByteTok, ti.tLeGrave ; è
    .db ti.t2ByteTok, ti.tLeCaret ; ê
    .db ti.t2ByteTok, ti.tLeDier ; ë
    .db ti.t2ByteTok, ti.tLcapIAcute ; Í
    .db ti.t2ByteTok, ti.tLcapIGrave ; Ì
    .db ti.t2ByteTok, ti.tLcapICaret ; Î
    .db ti.t2ByteTok, ti.tLcapIDier ; Ï
    .db ti.t2ByteTok, ti.tLiAcute ; í
    .db ti.t2ByteTok, ti.tLiGrave ; ì
    .db ti.t2ByteTok, ti.tLiCaret ; î
    .db ti.t2ByteTok, ti.tLiDier ; ï
    .db ti.t2ByteTok, ti.tLcapOAcute ; Ó
    .db ti.t2ByteTok, ti.tLcapOGrave ; Ò
    .db ti.t2ByteTok, ti.tLcapOCaret ; Ô
    .db ti.t2ByteTok, ti.tLcapODier ; Ö
    .db ti.t2ByteTok, ti.tLoAcute ; ó
    .db ti.t2ByteTok, ti.tLoGrave ; ò
    .db ti.t2ByteTok, ti.tLoCaret ; ô
    .db ti.t2ByteTok, ti.tLoDier ; ö
    .db ti.t2ByteTok, ti.tLcapUAcute ; Ú
    .db ti.t2ByteTok, ti.tLcapUGrave ; Ù
    .db ti.t2ByteTok, ti.tLcapUCaret ; Û
    .db ti.t2ByteTok, ti.tLcapUDier ; Ü
    .db ti.t2ByteTok, ti.tLuAcute ; ú
    .db ti.t2ByteTok, ti.tLuGrave ; ù
    .db ti.t2ByteTok, ti.tLuCaret ; û
    .db ti.t2ByteTok, ti.tLuDier ; ü
    .db ti.t2ByteTok, ti.tLcapCCed ; Ç
    .db ti.t2ByteTok, ti.tLcCed ; ç
    .db ti.t2ByteTok, ti.tLcapNTilde ; Ñ
    .db ti.t2ByteTok, ti.tLnTilde ; ñ
    ; GREEK items
    .db tokMenu
    .db ti.t2ByteTok, ti.tLalpha
    .db ti.t2ByteTok, ti.tLbeta
    .db ti.t2ByteTok, ti.tLgamma
    .db ti.t2ByteTok, ti.tLcapDelta
    .db ti.t2ByteTok, ti.tLdelta
    .db ti.t2ByteTok, ti.tLepsilon
    .db ti.t2ByteTok, ti.tLlambda
    .db ti.t2ByteTok, ti.tLmu
    .db ti.t2ByteTok, ti.tLpi
    .db ti.t2ByteTok, ti.tLrho
    .db ti.t2ByteTok, ti.tLcapSigma
    .db ti.t2ByteTok, ti.tLsigma
    .db ti.t2ByteTok, ti.tLtau
    .db ti.t2ByteTok, ti.tLphi
    .db ti.t2ByteTok, ti.tLchi
    .db ti.t2ByteTok, ti.tLcapOmega
    ; SYMBOLS items
    .db tokMenu
    .db ti.t2ByteTok, ti.tLaccent
    .db ti.t2ByteTok, ti.tLgrave
    .db ti.t2ByteTok, ti.tLdieresis
    .db ti.t2ByteTok, ti.tLquesDown
    .db ti.t2ByteTok, ti.tLexclamDown
    .db ti.t2ByteTok, ti.tLphat
    .db ti.t2ByteTok, ti.tLstatF
    .db ti.t2ByteTok, 0xCF ; ~
    .db ti.t2ByteTok, 0xD0 ; '
    .db ti.t2ByteTok, 0xD1 ; @
    .db ti.t2ByteTok, 0xD2 ; #
    .db ti.t2ByteTok, 0xD3 ; $
    .db ti.t2ByteTok, 0xD4 ; &
    .db ti.t2ByteTok, 0xD5 ; `
    .db ti.t2ByteTok, 0xD6 ; ;
    .db ti.t2ByteTok, 0xD7 ; \
    .db ti.t2ByteTok, 0xD8 ; |
    .db ti.t2ByteTok, 0xD9 ; _
    .db ti.t2ByteTok, 0xDA ; %
    .db ti.t2ByteTok, 0xDB ; …
    .db ti.t2ByteTok, 0xDC ; ∠
    .db ti.t2ByteTok, 0xDD ; ß
    .db ti.t2ByteTok, 0xDE ; ˣ
    .db ti.t2ByteTok, 0xDF ; ᴛ
    .db ti.t2ByteTok, 0xE0 ; ₀
    .db ti.t2ByteTok, 0xE1 ; ₁
    .db ti.t2ByteTok, 0xE2 ; ₂
    .db ti.t2ByteTok, 0xE3 ; ₃
    .db ti.t2ByteTok, 0xE4 ; ₄
    .db ti.t2ByteTok, 0xE5 ; ₅
    .db ti.t2ByteTok, 0xE6 ; ₆
    .db ti.t2ByteTok, 0xE7 ; ₇
    .db ti.t2ByteTok, 0xE8 ; ₈
    .db ti.t2ByteTok, 0xE9 ; ₉
    .db ti.t2ByteTok, 0xEA ; ₁₀
    .db ti.t2ByteTok, 0xEB ; ◄
    .db ti.t2ByteTok, 0xEC ; ►
    .db ti.t2ByteTok, 0xED ; ↑
    .db ti.t2ByteTok, 0xEE ; ↓
    .db ti.t2ByteTok, 0xF0 ; ×
    .db ti.t2ByteTok, 0xF1 ; ∫
    .db ti.t2ByteTok, 0xF2 ; 🡁
    .db ti.t2ByteTok, 0xF3 ; 🠿
    .db ti.t2ByteTok, 0xF4 ; √
    .db ti.t2ByteTok, 0xF5 ; ⌸
    .db ti.tExtTok, 0x1E ; ⬚
    .db ti.tVarSys, ti.tFinN
