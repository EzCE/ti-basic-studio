/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - settings.c
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#include "edit.h"
#include "menu.h"
#include "ui.h"
#include "utility.h"
#include "asm/files.h"
#include "asm/misc.h"
#include "asm/spi.h"

#include <fontlibc.h>
#include <graphx.h>
#include <ti/tokens.h>

void goto_Open(void) {
    asm_spi_BeginFrame();
    ui_DrawUIMain(3);
    asm_spi_EndFrame();

    while (kb_AnyKey()); // Wait for key to be released

    asm_spi_BeginFrame();
    ui_DrawUIMain(0);
    gfx_SetColor(OUTLINE);
    gfx_FillRectangle_NoClip(101, 207, 71, 16);
    gfx_Rectangle_NoClip(172, 207, 36, 18);
    gfx_Rectangle_NoClip(173, 208, 34, 16);

    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(174, 209, 32, 14);

    fontlib_SetForegroundColor(TEXT_DEFAULT);
    fontlib_SetCursorPosition(104, 210);
    fontlib_DrawString("Goto Line:");
    asm_spi_EndFrame();

    char *input = util_StringInputBox(175, 210, 5, INPUT_DEFAULT, kb_KeyZoom);

    if (input != NULL) {
        int targetLine = asm_misc_StringToInt(input) - 1;

        util_GotoLine(targetLine);
    }

    if (!kb_IsDown(kb_KeyClear)) {
        if (kb_IsDown(kb_KeyZoom)) { // Ensure the menu doesn't get opened again immediately
            asm_spi_BeginFrame();
            ui_DrawUIMain(3);
            asm_spi_EndFrame();
        }

        while (kb_AnyKey());
    }
}
