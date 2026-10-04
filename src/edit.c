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

#include <fileioc.h>
#include <fontlibc.h>
#include <graphx.h>
#include <keypadc.h>
#include <string.h>
#include <time.h>
#include <ti/tokens.h>

/*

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

*/

void edit_CursorRight(void) {
    if (studioContext.cursorPtr == studioContext.eofPtr) {
        return;
    }

    studioContext.column += asm_misc_TokToString(studioContext.cursorPtr);

    if (studioContext.column >= 38 || *studioContext.cursorPtr == OS_TOK_NEWLINE) {
        if (studioContext.column >= 38) {
            studioContext.column -= 38;
        } else {
            studioContext.column = 0;
        }

        studioContext.row += 1;
    }

    studioContext.cursorPtr += asm_misc_GetTokSize(studioContext.cursorPtr);

    return;
}

void edit_CursorLeft(void) {
    if (studioContext.cursorPtr == EDIT_BUFFER) {
        return;
    }

    uint8_t *prevTok = studioContext.cursorPtr - asm_misc_GetPrevTokSize(studioContext.cursorPtr);
    studioContext.column -= asm_misc_TokToString(prevTok);

    if ((int8_t)studioContext.column >= 0) {
        studioContext.cursorPtr = prevTok;
        return;
    }

    int8_t row = studioContext.row;
    studioContext.column = 0;
    studioContext.cursorPtr = asm_files_LineStart(studioContext.cursorPtr, &studioContext.row);

    if (row == studioContext.row && row) {
        studioContext.row -= 1;

        if (studioContext.cursorPtr != EDIT_BUFFER) {
            studioContext.cursorPtr = asm_files_LineStart(studioContext.cursorPtr - 1, &studioContext.row);
        }
    }

    while (studioContext.cursorPtr != prevTok) {
        edit_CursorRight();
    }

    return;
}

void edit_CursorUp(void) {
    int8_t tmpRow = studioContext.row;
    int8_t tmpCol = studioContext.column;

    while (studioContext.cursorPtr != EDIT_BUFFER &&
           tmpRow - studioContext.row < 2 &&
           !(tmpRow - studioContext.row == 1 && studioContext.column <= tmpCol)) {

        edit_CursorLeft();
    }

    return;
}

void edit_CursorDown(void) {
    int8_t tmpRow = studioContext.row;
    int8_t tmpCol = studioContext.column;

    while (studioContext.cursorPtr < studioContext.eofPtr &&
           studioContext.row - tmpRow < 2 &&
           !(studioContext.row - tmpRow == 1 && (studioContext.column >= tmpCol || *studioContext.cursorPtr == OS_TOK_NEWLINE))) {

        edit_CursorRight();
    }

    return;
}

static void edit_FixPageScroll(void) {
    bool needRedraw = false;

    while (studioContext.row < 0) {
        needRedraw = true;

        if (*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE) {
            studioContext.newlineStart -= 1;
        }

        studioContext.charOfs = asm_files_PreviousLine(&(studioContext.pagePtr));
        studioContext.row += 1;
        studioContext.lineStart -= 1;
    }

    while (studioContext.row > 13) {
        needRedraw = true;

        studioContext.charOfs = asm_files_NextLine(&(studioContext.pagePtr), studioContext.charOfs);
        studioContext.row -= 1;
        studioContext.lineStart += 1;

        if (*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE) {
            studioContext.newlineStart += 1;
        }
    }

    if (needRedraw) {
        // Placeholder? Maybe fix this / optimize
        ui_DrawScrollbar(312, 14, 209, studioContext.totalLines, studioContext.lineStart, 14);
        ui_UpdateText(UPDATE_ALL);
    }
}

static void edit_Delete(void) {
    if (studioContext.fileIsSaved) {
        studioContext.fileIsSaved = false;
    }

    uint8_t size = asm_misc_GetTokSize(studioContext.cursorPtr);
    asm_misc_CopyForward(studioContext.cursorPtr, studioContext.cursorPtr + size, studioContext.eofPtr - (studioContext.cursorPtr + size));
    studioContext.eofPtr -= size;
    studioContext.fileSize -= size;
    asm_files_CountLines(&(studioContext.newlineCount), &(studioContext.totalLines), studioContext.eofPtr);
}

static bool edit_InsertTok(uint8_t *tok, uint8_t size) {
    if (!size || tok == NULL) {
        return false;
    }

    if (studioContext.fileIsSaved) {
        studioContext.fileIsSaved = false;
    }

    asm_misc_CopyBackward(studioContext.eofPtr + size - 1, studioContext.eofPtr - 1, studioContext.eofPtr - studioContext.cursorPtr);
    studioContext.fileSize += size;
    studioContext.eofPtr += size;
    memcpy(studioContext.cursorPtr, tok, size);
    asm_files_CountLines(&(studioContext.newlineCount), &(studioContext.totalLines), studioContext.eofPtr);
    edit_CursorRight();

    return true;
}

static bool edit_InsertTokString(uint8_t *s) {
    bool redraw = false;

    while (*s != '\0') {
        uint8_t size = asm_misc_GetTokSize(s);

        if (edit_InsertTok(s, size)) {
            redraw = true;
        } else {
            return redraw;
        }

        s += size;
    }

    return redraw;
}

void edit_RedrawEditor(void) {
    asm_spi_BeginFrame();
    gfx_ZeroScreen();

    if (studioContext.fileIsOpen) {
        ui_DrawUIMain(0);
        ui_UpdateText(UPDATE_ALL);
        ui_DrawCursor(true, false);
        ui_DrawInputModeGlyph(studioContext.inputMode);
        gfx_SetColor(OUTLINE);
        gfx_Rectangle_NoClip(312, 12, 8, 2);
    } else {
        ui_NoFile();
    }

    asm_spi_EndFrame();
}

void edit_OpenEditor(void) {
    while (kb_AnyKey());

    bool keyPressed = false;
    bool cursorActive = true;
    bool redraw = false;
    uint8_t *input = NULL;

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

            if (!keyPressed) {
                input = util_GetTokFromKey(&studioContext.inputMode);
            }

            if (studioContext.fileSize < MAX_FILE_SIZE && !redraw && input != NULL && *(unsigned int *)input) {
                if (*(input + 2)) {
                    input = menu_TokensOpen(*(void **)input);
                    edit_InsertTokString(input);
                    while (kb_AnyKey());
                    input = NULL;
                    redraw = true;
                } else if (input != NULL) {
                    redraw = edit_InsertTok(input, asm_misc_GetTokSize(input));
                }
            } else if (kb_IsDown(kb_KeyClear)) {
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
            } else if (kb_IsDown(kb_KeyYequ)) {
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
            } else if (kb_IsDown(kb_KeyMode)) {
                if (studioContext.cursorPtr != EDIT_BUFFER) {
                    redraw = true;
                    edit_CursorLeft();
                    edit_Delete();
                }
            } else if (kb_IsDown(kb_KeyUp)) {
                ui_DrawCursor(cursorActive, true); // Erase old cursor
                edit_CursorUp();
            } else if (kb_IsDown(kb_KeyDown)) {
                ui_DrawCursor(cursorActive, true);
                edit_CursorDown();
            } else if (kb_IsDown(kb_KeyLeft)) {
                ui_DrawCursor(cursorActive, true);
                edit_CursorLeft();
            } else if (kb_IsDown(kb_KeyRight)) {
                ui_DrawCursor(cursorActive, true);
                edit_CursorRight();
            } else if (kb_IsDown(kb_KeyDel)) {
                if (studioContext.cursorPtr != studioContext.eofPtr) {
                    redraw = true;
                    edit_Delete();
                }
            } else if (kb_IsDown(kb_Key2nd)) {
                studioContext.inputMode ^= INPUT_2ND;
                ui_DrawInputModeGlyph(studioContext.inputMode);
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyAlpha)) {
                if (studioContext.inputMode & INPUT_2ND) {
                    studioContext.inputMode |= INPUT_ALOCK;
                    studioContext.inputMode |= INPUT_ALPHA;
                    studioContext.inputMode &= ~INPUT_2ND;
                } else if (studioContext.inputMode & INPUT_ALPHA) {
                    if (studioContext.inputMode & INPUT_LOWER) {
                        studioContext.inputMode = INPUT_DEFAULT;
                    } else {
                        studioContext.inputMode |= INPUT_LOWER;
                    }
                } else {
                    studioContext.inputMode |= INPUT_ALPHA;
                }

                ui_DrawInputModeGlyph(studioContext.inputMode);
                while (kb_AnyKey());
            }

            edit_FixPageScroll();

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
