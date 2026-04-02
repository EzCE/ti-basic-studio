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

#include "menu.h"
#include "ui.h"
#include "utility.h"
#include "asm/files.h"
#include "asm/misc.h"
#include "asm/spi.h"

#include <graphx.h>
#include <fontlibc.h>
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

    char *input = util_StringInputBox(175, 210, 5, INPUT_NUMBERS, kb_KeyZoom);

    /* if (input != NULL) {
        int targetLine = asm_misc_StringToInt(input) - 1;

        if (targetLine >= 0 && (unsigned int)targetLine < studioContext.newlineCount) {
            studioContext.row = 0;
            studioContext.column = 0;

            while (studioContext.newlineStart != (unsigned int)targetLine) {
                if ((unsigned int)targetLine < studioContext.newlineStart) {
                    studioContext.newlineStart -= ((*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE) || !(studioContext.lineStart));
                    studioContext.lineStart--;
                    // studioContext.pagePtr = asm_files_PreviousLine(studioContext.pagePtr, studioContext.eofPtr);
                    studioContext.rowDataStart = studioContext.pagePtr;
                    studioContext.rowLength = asm_files_GetLineLength(studioContext.rowDataStart, studioContext.eofPtr);
                } else if (studioContext.lineStart + 14 < studioContext.totalLines) {
                    studioContext.lineStart++;
                    // studioContext.pagePtr = asm_files_NextLine(studioContext.pagePtr);
                    studioContext.rowDataStart = studioContext.pagePtr;
                    studioContext.rowLength = asm_files_GetLineLength(studioContext.rowDataStart, studioContext.eofPtr);
                    studioContext.newlineStart += (*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE);
                } else {
                    for (unsigned int currentLine = studioContext.newlineStart; currentLine < (unsigned int)targetLine;) {
                        studioContext.row++;
                        // studioContext.rowDataStart = asm_files_NextLine(studioContext.rowDataStart);
                        studioContext.rowLength = asm_files_GetLineLength(studioContext.rowDataStart, studioContext.eofPtr);
                        currentLine += (*(studioContext.rowDataStart - 1) == OS_TOK_NEWLINE);
                    }

                    break; // Ensure it doesn't get stuck in an infinite loop if line is right at the end
                }
            }
        }
    } */

    if (!kb_IsDown(kb_KeyClear)) {
        if (kb_IsDown(kb_KeyZoom)) { // Ensure the menu doesn't get opened again immediately
            asm_spi_BeginFrame();
            ui_DrawUIMain(3);
            asm_spi_EndFrame();
        }

        while (kb_AnyKey());
    }
}
