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
#include <math.h>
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

        if (targetLine < 0 || (unsigned int)targetLine >= studioContext.newlineCount) goto exit;

        while ((int)studioContext.newlineStart > targetLine - 1) {
            int charCount = 0;

            do {
                if (*studioContext.pagePtr != OS_TOK_NEWLINE) {
                    charCount += asm_misc_TokToString(studioContext.pagePtr);
                }

                if (studioContext.pagePtr != EDIT_BUFFER) {
                    studioContext.pagePtr -= asm_misc_GetPrevTokSize(studioContext.pagePtr);
                } else {
                    break;
                }
            } while (studioContext.pagePtr >= EDIT_BUFFER && *studioContext.pagePtr != OS_TOK_NEWLINE);

            if (charCount) {
                studioContext.lineStart -= ceil(charCount / 38.0);
            } else {
                studioContext.lineStart -= 1;
            }

            if (studioContext.pagePtr == EDIT_BUFFER) break;
            studioContext.newlineStart -= 1;
        }

        while (studioContext.newlineStart < (unsigned int)targetLine) {
            studioContext.charOfs = edit_NextLine(&(studioContext.pagePtr), studioContext.charOfs);
            studioContext.lineStart += 1;

            if (*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE) {
                studioContext.newlineStart += 1;
            }
        }

        if (studioContext.newlineStart == 0) studioContext.lineStart = 0;

        studioContext.cursorPtr = studioContext.pagePtr;
        studioContext.column = 0;
        studioContext.row = 0;
        studioContext.charOfs = 0;
    }

exit:
    if (!kb_IsDown(kb_KeyClear)) {
        if (kb_IsDown(kb_KeyZoom)) { // Ensure the menu doesn't get opened again immediately
            asm_spi_BeginFrame();
            ui_DrawUIMain(3);
            asm_spi_EndFrame();
        }

        while (kb_AnyKey());
    }
}
