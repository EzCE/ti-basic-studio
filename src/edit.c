/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - utility.c
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#include "edit.h"
#include "utility.h"
#include "ui.h"
#include "menu.h"
#include "defines.h"
#include "asm/files.h"
#include "asm/misc.h"
#include "asm/spi.h"

#include <graphx.h>
#include <keypadc.h>
#include <fileioc.h>
#include <fontlibc.h>
#include <time.h>
#include <ti/tokens.h>

void edit_RedrawEditor(void) {
    asm_spi_BeginFrame();
    gfx_ZeroScreen();

    if (studioContext.fileIsOpen) {
        ui_DrawUIMain(0);
        ui_UpdateText(UPDATE_ALL);
        ui_DrawCursor(true, false);
        gfx_SetColor(OUTLINE);
        fontlib_SetForegroundColor(TEXT_DEFAULT);
        fontlib_SetCursorPosition(312, 0);
        fontlib_DrawGlyph("1Aa"[studioContext.inputMode]);
        gfx_Rectangle_NoClip(312, 12, 8, 2);
    } else {
        ui_NoFile();
    }

    asm_spi_EndFrame();
}

static void edit_Scroll(uint8_t direction) {
    gfx_SetClipRegion(0, 0, 310, 223);

    if (direction == UPDATE_TOP) {
        gfx_ShiftDown(16);
    } else {
        gfx_ShiftUp(16);
    }

    ui_UpdateText(direction);
    gfx_SetClipRegion(0, 0, 320, 240);
    ui_DrawScrollbar(312, 14, 209, studioContext.totalLines, studioContext.lineStart, 14);
}

static bool edit_CursorRight(void) {
    /* if (studioContext.cursorPtr == studioContext.eofPtr) {
        return false;
    }

    studioContext.column += asm_misc_TokToString(studioContext.cursorPtr);
    if (studioContext.column > 38 || *studioContext.cursorPtr == OS_TOK_NEWLINE) {
        if (studioContext.column > 38) {
            studioContext.column -= 38;
        } else {
            studioContext.column = 0;
        }

        if (studioContext.row < 13 && studioContext.lineStart + studioContext.row + 1 != studioContext.totalLines) {
            studioContext.row++;
        } else if (studioContext.lineStart + 14 < studioContext.totalLines) {
            studioContext.lineStart++;
            studioContext.charOfs = asm_files_NextLine(&studioContext.pagePtr);
            // studioContext.rowDataStart = asm_files_NextLine(studioContext.rowDataStart);
            studioContext.rowLength = asm_files_GetLineLength(studioContext.rowDataStart, studioContext.eofPtr);
            studioContext.newlineStart += (*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE);
            return true;
        }
    }

    studioContext.cursorPtr += asm_misc_GetTokSize(studioContext.cursorPtr);

    return false; */
}

static void edit_PreviousCursorCol(uint8_t targetCol) {
    /* if (targetCol) {
        asm_files_PreviousLine(&studioContext.cursorPtr, studioContext.eofPtr);
    }

    if (studioContext.cursorPtr == EDIT_BUFFER) {
        studioContext.column = 0;
        return;
    }

    uint8_t ofs = asm_files_PreviousLine(&studioContext.cursorPtr, studioContext.eofPtr);

    if (ofs) {
        studioContext.column = asm_misc_TokToString(studioContext.cursorPtr) - ofs;
        studioContext.cursorPtr += asm_misc_GetTokSize(studioContext.cursorPtr);
    }

    if (studioContext.row) {
        studioContext.row--;
    } else {
        studioContext.pagePtr = studioContext.cursorPtr;
    }

    uint8_t curRow = studioContext.row;

    while (curRow == studioContext.row && studioContext.column <= targetCol) {
        edit_CursorRight();
    }

    if (studioContext.cursorPtr == EDIT_BUFFER) {
        return;
    }

    studioContext.cursorPtr -= asm_misc_GetPrevTokSize(studioContext.cursorPtr);
    studioContext.column -= asm_misc_TokToString(studioContext.cursorPtr); */
}

static bool edit_CursorLeft(void) {
    /* if (studioContext.cursorPtr == EDIT_BUFFER) {
        return false;
    }

    char *prevTok = studioContext.cursorPtr - asm_misc_GetPrevTokSize(studioContext.cursorPtr);
    studioContext.column -= asm_misc_TokToString(prevTok);

    if ((int8_t)studioContext.column < 0) {
        edit_PreviousCursorCol(38);
    } else {
        studioContext.cursorPtr = prevTok;
    }
    if (studioContext.column) {
        studioContext.column--;
    } else {
        if (studioContext.row) {
            studioContext.row--;
            studioContext.rowDataStart = asm_files_PreviousLine(studioContext.rowDataStart, studioContext.eofPtr);
            studioContext.rowLength = asm_files_GetLineLength(studioContext.rowDataStart, studioContext.eofPtr);
            studioContext.column = studioContext.rowLength;
        } else if (studioContext.lineStart) {
            studioContext.lineStart--;
            studioContext.pagePtr = asm_files_PreviousLine(studioContext.pagePtr, studioContext.eofPtr);
            studioContext.rowDataStart = studioContext.pagePtr;
            studioContext.rowLength = asm_files_GetLineLength(studioContext.rowDataStart, studioContext.eofPtr);
            studioContext.column = studioContext.rowLength;
            studioContext.newlineStart -= ((*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE) || !(studioContext.lineStart));
            return true;
        }
    }

    return false; */
}

static void edit_NextCursorCol(uint8_t targetCol) {
    /* uint8_t curRow = studioContext.row;

    while (curRow == studioContext.row) {
        if (studioContext.cursorPtr == studioContext.eofPtr) {
            return;
        }

        edit_CursorRight();
    }

    curRow = studioContext.row;

    while (curRow == studioContext.row && studioContext.column < targetCol) {
        if (studioContext.cursorPtr == studioContext.eofPtr || *studioContext.cursorPtr == OS_TOK_NEWLINE) {
            return;
        }

        edit_CursorRight();
    } */
}

static bool edit_CursorUp(void) {
    /* if (studioContext.row || studioContext.lineStart) {
        edit_PreviousCursorCol(studioContext.column);
    } else {
        studioContext.cursorPtr = EDIT_BUFFER;
        studioContext.column = 0;
    } */

    return false;
}

static bool edit_CursorDown(void) {
    // edit_NextCursorCol(studioContext.column);

    return false;
}

static void edit_Delete(void) {
    /* if (studioContext.fileIsSaved) {
        studioContext.fileIsSaved = false;
    }

    asm_files_DeleteChar(studioContext.rowDataStart + studioContext.column, studioContext.eofPtr - (studioContext.rowDataStart + studioContext.column - 1));
    studioContext.eofPtr--;
    studioContext.fileSize--;

    asm_files_CountLines(&(studioContext.newlineCount), &(studioContext.totalLines), studioContext.eofPtr);

    if (studioContext.lineStart && studioContext.lineStart + 12 >= studioContext.totalLines - 1) {
        studioContext.row++;
        studioContext.lineStart--;
        // studioContext.pagePtr = asm_files_PreviousLine(studioContext.pagePtr, studioContext.eofPtr);
        studioContext.newlineStart -= ((*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE) || !(studioContext.lineStart));
    }

    if (studioContext.rowDataStart != (char *)EDIT_BUFFER && *(studioContext.rowDataStart - 1) != OS_TOK_NEWLINE && *(studioContext.rowDataStart) == OS_TOK_NEWLINE) {
        studioContext.rowDataStart += 1;
    }

    studioContext.rowLength = asm_files_GetLineLength(studioContext.rowDataStart, studioContext.eofPtr); */
}

void edit_OpenEditor(void) {
    while (kb_AnyKey());

    bool keyPressed = false;
    bool cursorActive = true;
    bool redraw = false;

    uint8_t inputChar = '\0';

    studioContext.fileIsSaved = true;

    asm_spi_BeginFrame();
    edit_RedrawEditor();
    asm_spi_EndFrame();

    clock_t clockOffset = clock(); // Keep track of an offset for timer stuff

    while (studioContext.fileIsOpen) {
        kb_Scan();

        if (!kb_AnyKey() && keyPressed) {
            keyPressed = false;
            clockOffset = clock();
        }

        if (kb_AnyKey() && (!keyPressed || clock() - clockOffset > CLOCKS_PER_SEC / 32)) {
            clockOffset = clock();
            cursorActive = true;

            asm_spi_BeginFrame();

            if (kb_IsDown(kb_KeyClear)) {
                if (!studioContext.fileIsSaved) {
                    if (menu_Warning(WARNING_UNSAVED)) {
                        studioContext.fileIsOpen = false;
                        studioContext.fileIsSaved = true;
                    } else {
                        redraw = true;
                        edit_RedrawEditor();
                        while (kb_AnyKey());
                    }
                } else {
                    studioContext.fileIsOpen = false;
                }
            } if (kb_IsDown(kb_KeyYequ)) {
                file_Open();
                edit_RedrawEditor();
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyWindow)) {
                // Tools menu
                edit_RedrawEditor();
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyZoom)) {
                goto_Open();
                edit_RedrawEditor();
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyTrace)) {
                // Clip menu
                edit_RedrawEditor();
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyGraph)) {
                settings_Open();
                edit_RedrawEditor();
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyUp)) {
                ui_DrawCursor(cursorActive, true); // Erase old cursor

                if (edit_CursorUp()) {
                    edit_Scroll(UPDATE_TOP);
                }
            } else if (kb_IsDown(kb_KeyDown)) {
                ui_DrawCursor(cursorActive, true);

                if (edit_CursorDown()) {
                    edit_Scroll(UPDATE_BOTTOM);
                }
            } else if (kb_IsDown(kb_KeyLeft)) {
                ui_DrawCursor(cursorActive, true); // Erase old cursor

                if (edit_CursorLeft()) {
                    edit_Scroll(UPDATE_TOP);
                }
            } else if (kb_IsDown(kb_KeyRight)) {
                ui_DrawCursor(cursorActive, true); // Erase old cursor

                if (edit_CursorRight()) {
                    edit_Scroll(UPDATE_BOTTOM);
                }
            } else if (kb_IsDown(kb_KeyMode)) {
                if (!(studioContext.lineStart == 0 && studioContext.row == 0 && studioContext.column == 0)) {
                    redraw = true;
                    edit_CursorLeft();
                    edit_Delete();
                }
            } else if (kb_IsDown(kb_KeyDel)) {
                /* if (studioContext.rowDataStart + studioContext.column <= studioContext.eofPtr) {
                    redraw = true;
                    edit_Delete();
                } */
            } else if (kb_IsDown(kb_KeyAlpha)) {
                if (studioContext.inputMode == INPUT_LOWERCASE) {
                    studioContext.inputMode = 0;
                } else {
                    studioContext.inputMode += 1;
                }

                gfx_SetColor(BACKGROUND);
                gfx_FillRectangle_NoClip(313, 2, 5, 8);
                fontlib_SetForegroundColor(TEXT_DEFAULT);
                fontlib_SetCursorPosition(312, 0);
                fontlib_DrawGlyph("1Aa"[studioContext.inputMode]);
                while (kb_AnyKey());
            } else if (studioContext.fileSize < MAX_FILE_SIZE && !redraw) {
                if (!keyPressed) {
                    inputChar = asm_misc_GetCharFromKey(studioContext.inputMode);
                }

                redraw = util_InsertChar(inputChar);
            }

            /* if (studioContext.column > studioContext.rowLength) {
                studioContext.column = studioContext.rowLength;
            } */

            if (!redraw) {
                ui_DrawCursor(cursorActive, false);
                asm_spi_EndFrame();
            } else {
                redraw = false;
                edit_RedrawEditor();
            }

            util_WaitBeforeKeypress(&clockOffset, &keyPressed);
        }

        if (clock() - clockOffset > CLOCKS_PER_SEC / 3 && !kb_AnyKey()) {
            ui_DrawCursor(cursorActive, false);
            asm_spi_EndFrame();
            cursorActive = !cursorActive;
            clockOffset = clock();
        }
    }
}
