/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - fontCherryTI.c
 * By RoccoLox Programs and TIny_Hacker
 * 
 * Cherry font by turquoise-hexagon
 * Slightly modified from the original to
 * match TI's font layout.
 * 
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#include "fontCherryTI.h"

static const uint8_t fontCherryTIData[] = {
	#include "fontCherryTI.inc"
};

const fontlib_font_t *fontCherryTI = (fontlib_font_t *)fontCherryTIData;
