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

    .global _rodata_menuDataStart

    .global menuZoom
    .global menuMode
    .global menuStat
    .global menuMath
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

_rodata_menuDataStart:

; Default menus

menuZoom:
    .db 2
    .db 17
    .db 3
    .string "ZOOM"
    .string "MEMORY"
    ; ZOOM items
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
    .db ti.tZoomPrev
    .db ti.tZoomSto
    .db ti.tUsrZm ; ZRcl

menuMode:
    .db 1
    .db 35
    .string "MODE"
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
    .db 4
    .db 14
    .db 18
    .string "EDIT"
    .string "CALC"
    .string "TESTS"
    ; EDIT items
    .db ti.tSortA
    .db ti.tSortD
    .db ti.tClrLst
    .db ti.t2ByteTok, ti.tSetupLst
    ; CALC items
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
    .db 13
    .db 14
    .db 7
    .db 8
    .db 4
    .string "MATH"
    .string "NUM"
    .string "CMPLX"
    .string "PROB"
    .string "FRAC"
    ; MATH items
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
    .db ti.t2ByteTok, ti.tConj
    .db ti.t2ByteTok, ti.tReal
    .db ti.t2ByteTok, ti.tImag
    .db ti.t2ByteTok, ti.tAngle
    .db ti.tAbs
    .db ti.t2ByteTok, ti.tToRect
    .db ti.t2ByteTok, ti.tToPolar
    ; PROB items
    .db ti.tRand
    .db ti.tnPr
    .db ti.tnCr
    .db ti.tFact
    .db ti.t2ByteTok, ti.tRandInt
    .db ti.t2ByteTok, ti.tRandNorm
    .db ti.t2ByteTok, ti.tRandBin
    .db ti.tExtTok, ti.tRandIntNoRep
    ; FRAC items
    .db ti.tExtTok, 0x39 ; n/d
    .db ti.tExtTok, 0x3A ; Un/d
    .db ti.tExtTok, ti.tSwapFracDec
    .db ti.tExtTok, ti.tSwapImProper

; 2nd menus

menuStatPlot:
    .db 3
    .db 5
    .db 6
    .db 4
    .string "PLOTS"
    .string "TYPE"
    .string "MARK"
    ; PLOTS items
    .db ti.tPlot1
    .db ti.tPlot2
    .db ti.tPlot3
    .db ti.tPlotOff
    .db ti.tPlotOn
    ; TYPE items
    .db ti.tScatter
    .db ti.txyLine
    .db ti.tHist
    .db ti.t2ByteTok, ti.tModBox
    .db ti.tBoxPlot
    .db ti.t2ByteTok, ti.tNormProb
    ; MARK items
    .db ti.tBoxIcon
    .db ti.tCrossIcon
    .db ti.tDotIcon
    .db ti.tExtTok, 0x73 ; tiny dot

menuTableSetup:
    .db 1
    .db 4
    .string "TABLE SETUP"
    ; TABLE SETUP items
    .db 0x7A ; IndpntAuto
    .db 0x7B ; IndpntAsk
    .db 0x7C ; DependAuto
    .db 0x7D ; DependAsk

menuFormat:
    .db 1
    .db 18
    .string "FORMAT"
    ; FORMAT items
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
    .db 6
    .db 12
    .db 8
    .string "NAMES"
    .string "OPS"
    .string "MATH"
    ; NAMES items
    .db ti.tVarLst, ti.tL1
    .db ti.tVarLst, ti.tL2
    .db ti.tVarLst, ti.tL3
    .db ti.tVarLst, ti.tL4
    .db ti.tVarLst, ti.tL5
    .db ti.tVarLst, ti.tL6
    ; OPS items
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
    .db 6
    .db 4
    .string "TEST"
    .string "LOGIC"
    ; TEST items
    .db ti.tEQ
    .db ti.tNE
    .db ti.tGT
    .db ti.tGE
    .db ti.tLT
    .db ti.tLE
    ; LOGIC items
    .db ti.tAnd
    .db ti.tOr
    .db ti.tXor
    .db ti.tNot

menuAngle:
    .db 1
    .db 8
    .string "ANGLE"
    ; ANGLE items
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
    .db 11
    .db 7
    .db 4
    .db 2
    .string "DRAW"
    .string "POINTS"
    .string "STO"
    .string "BACKGROUND"
    ; DRAW items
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
    .db ti.tPtOn
    .db ti.tPtOff
    .db ti.tPtChg
    .db ti.tPXOn
    .db ti.tPXOff
    .db ti.tPXChg
    .db ti.tPxTst
    ; STO items
    .db ti.tStPic
    .db ti.tRcPic
    .db ti.tStoDB
    .db ti.tRclDB
    ; BACKGROUND items
    .db ti.tExtTok, ti.tBackgroundOn
    .db ti.tExtTok, ti.tBackgroundOff

menuDistr:
    .db 2
    .db 17
    .db 4
    .string "DISTR"
    .string "DRAW"
    ; DISTR items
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
    .db ti.t2ByteTok, ti.tShadeNorm
    .db ti.t2ByteTok, ti.tShadeT
    .db ti.t2ByteTok, ti.tShadeChi
    .db ti.t2ByteTok, ti.tShadeF

menuMatrix:
    .db 2
    .db 10
    .db 16
    .string "NAMES"
    .string "MATH"
    ; NAMES items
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
    .db 4
    .string "MEMORY"
    ; MEMORY items
    .db ti.t2ByteTok, ti.tDelLast ; Clear Entries
    .db ti.t2ByteTok, ti.tClrAllLst
    .db ti.t2ByteTok, ti.tArchive
    .db ti.t2ByteTok, ti.tUnarchive
