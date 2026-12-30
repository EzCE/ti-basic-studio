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

uint8_t *edit_LineStart(uint8_t *cursorPtr, int8_t *row) {
    if (cursorPtr == EDIT_BUFFER) {
        return cursorPtr;
    }

    int charCount = 0;
    uint8_t *newCursorPtr = cursorPtr;

    do {
        if (*newCursorPtr != OS_TOK_NEWLINE) {
            charCount += asm_misc_TokToString(newCursorPtr);
        }

        if (newCursorPtr != EDIT_BUFFER) {
            newCursorPtr -= asm_misc_GetPrevTokSize(newCursorPtr);
        } else {
            newCursorPtr--; // Exit this way so we can return newCursorPtr + 1
        }
    } while (newCursorPtr >= EDIT_BUFFER && *newCursorPtr != OS_TOK_NEWLINE);

    *row -= (charCount - 1) / 38;

    return newCursorPtr + 1;
}

uint8_t edit_NextLine(uint8_t **currentLine, uint8_t charOfs) {
    int8_t newCharOfs = -charOfs;
    uint8_t *currentTok = *currentLine;
    uint8_t currentTokWidth = asm_misc_TokToString(currentTok);

    while (newCharOfs + currentTokWidth <= 38 && *currentTok != OS_TOK_NEWLINE && currentTok < studioContext.eofPtr) {
        newCharOfs += currentTokWidth;
        currentTok += asm_misc_GetTokSize(currentTok);
        currentTokWidth = asm_misc_TokToString(currentTok);
    }

    if (*currentTok == OS_TOK_NEWLINE) {
        *currentLine = currentTok + 1;
        return 0;
    }

    *currentLine = currentTok;

    return 38 - newCharOfs;
}

uint8_t edit_PreviousLine(uint8_t **currentLine) {
    if (*currentLine == EDIT_BUFFER) {
        return 0;
    }

    int8_t newRow = 0;

    if (*(*currentLine - asm_misc_GetPrevTokSize(*currentLine)) == OS_TOK_NEWLINE) {
        *currentLine -= 1;
        newRow -= 1;
    }

    uint8_t *previousLine = edit_LineStart(*currentLine, &newRow);
    uint8_t charOfs = 0;

    while (newRow < -1) {
        charOfs = edit_NextLine(&previousLine, charOfs);
        newRow++;
    }

    *currentLine = previousLine;

    return charOfs;
}

void edit_CursorRight(void) {
    if (studioContext.cursorPtr == studioContext.eofPtr) {
        return;
    }

    studioContext.column += asm_misc_TokToString(studioContext.cursorPtr);

    if (*studioContext.cursorPtr == OS_TOK_NEWLINE) {
        studioContext.column = 0;
        studioContext.row += 1;
        studioContext.cursorPtr += 1;
        return;
    }

    studioContext.cursorPtr += asm_misc_GetTokSize(studioContext.cursorPtr);

    if (studioContext.column >= 38) {
        if (!(studioContext.column == 38 && (*studioContext.cursorPtr == OS_TOK_NEWLINE || studioContext.cursorPtr == studioContext.eofPtr))) {
            studioContext.column -= 38;
            studioContext.row += 1;
        }
    }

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

    studioContext.column = 0;

    if (*prevTok == OS_TOK_NEWLINE) {
        studioContext.row -= 1;
        studioContext.cursorPtr = edit_LineStart(prevTok, &studioContext.row);
    } else {
        studioContext.cursorPtr = edit_LineStart(studioContext.cursorPtr, &studioContext.row);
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

static void edit_ToggleAlpha(void) {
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
}

bool edit_FixPageScroll(void) {
    bool redraw = false;

    while (studioContext.row < 0) {
        redraw = true;

        if (*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE) {
            studioContext.newlineStart -= 1;
        }

        studioContext.charOfs = edit_PreviousLine(&(studioContext.pagePtr));
        studioContext.row += 1;
        studioContext.lineStart -= 1;
    }

    while (studioContext.row >= MAX_ROW) {
        redraw = true;

        studioContext.charOfs = edit_NextLine(&(studioContext.pagePtr), studioContext.charOfs);
        studioContext.row -= 1;
        studioContext.lineStart += 1;

        if (*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE) {
            studioContext.newlineStart += 1;
        }
    }

    return redraw;
}

static uint8_t edit_CharsLeftInLine(uint8_t *cursorPtr) {
    unsigned int chars = 0;

    while (*cursorPtr != OS_TOK_NEWLINE && cursorPtr < studioContext.eofPtr) {
        chars += asm_misc_TokToString(cursorPtr);
        cursorPtr += asm_misc_GetTokSize(cursorPtr);
    }

    return chars;
}

static void edit_Delete(void) {
    studioContext.fileIsSaved = false;

    if (*studioContext.cursorPtr == OS_TOK_NEWLINE) {
        studioContext.newlineCount -= 1;
        studioContext.totalLines -= 1;
    } else {
        int currentCharsLeft = studioContext.column + edit_CharsLeftInLine(studioContext.cursorPtr);
        int newCharsLeft = currentCharsLeft - asm_misc_TokToString(studioContext.cursorPtr);
        studioContext.totalLines += ((newCharsLeft - 1) / 38) - ((currentCharsLeft - 1) / 38);
    }

    uint8_t size = asm_misc_GetTokSize(studioContext.cursorPtr);
    asm_misc_CopyForward(studioContext.cursorPtr, studioContext.cursorPtr + size, studioContext.eofPtr - (studioContext.cursorPtr + size));
    studioContext.eofPtr -= size;
    studioContext.fileSize -= size;

    if (studioContext.column == 0 && (*studioContext.cursorPtr == OS_TOK_NEWLINE || studioContext.cursorPtr == studioContext.eofPtr)) {
        if (studioContext.cursorPtr > EDIT_BUFFER && *(studioContext.cursorPtr - asm_misc_GetPrevTokSize(studioContext.cursorPtr)) != OS_TOK_NEWLINE) {
            studioContext.row -= 1;
            studioContext.column = 38;
            studioContext.totalLines -= 1;
        }
    }
}

bool edit_DeleteTokString(uint8_t *start, uint8_t *end) {
    if (start == end || start == NULL || end == NULL) {
        return false;
    }

    if (end < start) {
        uint8_t *tmp = start;
        start = end;
        end = tmp;
    }

    studioContext.fileIsSaved = false;

    if (studioContext.cursorPtr > start) {
        studioContext.column = 0;

        while (studioContext.cursorPtr > start) {
            studioContext.cursorPtr = edit_LineStart(studioContext.cursorPtr, &studioContext.row) - 1;
            edit_FixPageScroll();
            studioContext.row -= 1;
        }

        studioContext.row += 1;
        studioContext.cursorPtr += 1;

        while (studioContext.cursorPtr < start) {
            edit_CursorRight();
        }
    }

    asm_misc_CopyForward(start, end, (unsigned int)studioContext.eofPtr - (unsigned int)end);

    studioContext.fileSize -= (unsigned int)(end - start);
    studioContext.eofPtr -= (unsigned int)(end - start);

    return true;
}

bool edit_InsertTok(const uint8_t *tok, uint8_t size) {
    if (!size || tok == NULL) {
        return false;
    }

    studioContext.fileIsSaved = false;

    if (studioContext.selectionActive) {
        edit_DeleteTokString(studioContext.selectionStart, studioContext.selectionEnd);
        studioContext.selectionActive = false;
    }

    // Number of characters from the start of the current line to the next newline
    int currentCharsLeft = studioContext.column + edit_CharsLeftInLine(studioContext.cursorPtr);

    asm_misc_CopyBackward(studioContext.eofPtr + size - 1, studioContext.eofPtr - 1, studioContext.eofPtr - studioContext.cursorPtr);
    studioContext.fileSize += size;
    studioContext.eofPtr += size;
    memcpy(studioContext.cursorPtr, tok, size);

    if (*studioContext.cursorPtr == OS_TOK_NEWLINE) {
        studioContext.newlineCount += 1;
        studioContext.totalLines += 1;
    } else {
        int newCharsLeft = currentCharsLeft + asm_misc_TokToString(studioContext.cursorPtr);
        studioContext.totalLines += ((newCharsLeft - 1) / 38) - ((currentCharsLeft - 1) / 38);
    }

    edit_CursorRight();

    return true;
}

bool edit_InsertTokString(uint8_t *str, unsigned int size) {
    if (!size || str == NULL || (studioContext.fileSize + size > MAX_FILE_SIZE)) {
        return false;
    }

    studioContext.fileIsSaved = false;
    bool redraw = false;

    if (size == 2) { // Handle RegEQ
        if (*str == OS_TOK_STAT && *(str + 1) == OS_TOK_STAT_REG_EQ) {
            static const uint8_t regEqName[4] = {OS_TOK_STAT, OS_TOK_STAT_REG_EQ, 0, 0};
            static uint8_t *input = NULL;
            unsigned int rclSize = asm_misc_RclVar(regEqName, &input);
            redraw = edit_InsertTokString(input, rclSize);
            asm_misc_RclVarCleanup();
            return redraw;
        }
    }

    if (studioContext.selectionActive) {
        edit_DeleteTokString(studioContext.selectionStart, studioContext.selectionEnd);
        studioContext.selectionActive = false;
    }

    asm_misc_CopyBackward(studioContext.eofPtr + size - 1, studioContext.eofPtr - 1, studioContext.eofPtr - studioContext.cursorPtr);
    memcpy(studioContext.cursorPtr, str, size);

    uint8_t *targetCursor = studioContext.cursorPtr + size;

    while (studioContext.cursorPtr < targetCursor) {
        if (*studioContext.cursorPtr == OS_TOK_NEWLINE) {
            studioContext.column = 0;
            studioContext.row += 1;
            studioContext.newlineCount += 1;
            studioContext.totalLines += 1;
        } else {
            studioContext.column += asm_misc_TokToString(studioContext.cursorPtr);
        }

        uint8_t tokSize = asm_misc_GetTokSize(studioContext.cursorPtr);
        studioContext.fileSize += tokSize;
        studioContext.eofPtr += tokSize;
        studioContext.cursorPtr += tokSize;

        if (studioContext.column >= 38) {
            if (!(studioContext.column == 38 && (*studioContext.cursorPtr == OS_TOK_NEWLINE || studioContext.cursorPtr == studioContext.eofPtr))) {
                studioContext.column -= 38;
                studioContext.row += 1;
                studioContext.totalLines += 1;
            }
        }

        while (studioContext.row >= MAX_ROW) {
            redraw = true;

            studioContext.charOfs = edit_NextLine(&(studioContext.pagePtr), studioContext.charOfs);
            studioContext.row -= 1;
            studioContext.lineStart += 1;

            if (*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE) {
                studioContext.newlineStart += 1;
            }
        }
    }

    return redraw;
}

static bool edit_ExitEditor(void) {
    if (!studioContext.fileIsSaved) {
        if (menu_Warning(WARNING_UNSAVED)) {
            studioContext.fileIsOpen = false;
            studioContext.fileIsSaved = true;
        } else {
            return true;
            edit_RedrawEditor();
            while (kb_AnyKey());
        }
    } else {
        studioContext.fileIsOpen = false;
    }

    return false;
}

void edit_RedrawEditor(void) {
    asm_spi_BeginFrame();
    gfx_ZeroScreen();

    if (studioContext.fileIsOpen) {
        ui_DrawUIMain(0);
        ui_UpdateText();
        ui_DrawCursor(true, false);
        ui_DrawStatusBar();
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

            uint8_t *pCursor = studioContext.cursorPtr;
            int8_t pRow = studioContext.row;
            int8_t pCol = studioContext.column;

            if (studioContext.fileSize < MAX_FILE_SIZE && !redraw && input != NULL && *(unsigned int *)input) {
                if (*(input + 2)) {
                    input = menu_TokensOpen(*(void **)input);
                    edit_InsertTokString(input, util_GetTokStringLength(input));
                    while (kb_AnyKey());
                    input = NULL;
                    redraw = true;
                } else if (input != NULL) {
                    redraw = edit_InsertTok(input, asm_misc_GetTokSize(input));
                }
            } else if (kb_IsDown(kb_KeyClear)) {
                redraw = edit_ExitEditor();
            } else if (kb_IsDown(kb_KeyYequ)) {
                file_Open();
                edit_RedrawEditor();
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyWindow)) {
                tools_Open();
                edit_RedrawEditor();
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyZoom)) {
                goto_Open();
                edit_RedrawEditor();
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyTrace)) {
                clip_Open();
                edit_RedrawEditor();
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyGraph)) {
                settings_Open();
                edit_RedrawEditor();
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeySto) && (studioContext.inputMode & INPUT_2ND)) {
                uint8_t *rclName = menu_Recall();

                if (rclName != NULL) {
                    unsigned int rclSize = asm_misc_RclVar(rclName, &input);
                    const uint8_t quoteTok = OS_TOK_DOUBLE_QUOTE;

                    if (rclSize && *rclName == OS_TOK_STR) {
                        edit_InsertTok(&quoteTok, 1);
                    }

                    edit_InsertTokString(input, rclSize);

                    if (rclSize && *rclName == OS_TOK_STR) {
                        edit_InsertTok(&quoteTok, 1);
                    }

                    asm_misc_RclVarCleanup();
                    input = NULL;
                }

                studioContext.inputMode = util_GetNextInputMode(studioContext.inputMode);
                redraw = true;
            } else if (kb_IsDown(kb_KeyMode)) {
                if (studioContext.cursorPtr != EDIT_BUFFER) {
                    redraw = true;
                    edit_CursorLeft();
                    edit_Delete();
                }
            } else if (kb_IsDown(kb_KeyUp)) {
                if (studioContext.inputMode & INPUT_ALPHA) {
                    util_GotoLine(studioContext.newlineStart - 10);
                    studioContext.inputMode = util_GetNextInputMode(studioContext.inputMode);
                    redraw = true;
                } else {
                    ui_DrawCursor(cursorActive, true); // Erase old cursor
                    edit_CursorUp();
                }
            } else if (kb_IsDown(kb_KeyDown)) {
                if (studioContext.inputMode & INPUT_ALPHA) {
                    util_GotoLine(studioContext.newlineStart + 10);
                    studioContext.inputMode = util_GetNextInputMode(studioContext.inputMode);
                    redraw = true;
                } else {
                    ui_DrawCursor(cursorActive, true);
                    edit_CursorDown();
                }
            } else if (kb_IsDown(kb_KeyLeft)) {
                if (studioContext.inputMode & INPUT_2ND) {
                    if (studioContext.cursorPtr > EDIT_BUFFER && *(studioContext.cursorPtr - 1) != OS_TOK_NEWLINE) {
                        studioContext.column = 0;
                        studioContext.cursorPtr = edit_LineStart(studioContext.cursorPtr, &studioContext.row);
                    }

                    studioContext.inputMode = util_GetNextInputMode(studioContext.inputMode);
                    redraw = true;
                } else {
                    ui_DrawCursor(cursorActive, true);
                    edit_CursorLeft();
                }
            } else if (kb_IsDown(kb_KeyRight)) {
                if (studioContext.inputMode & INPUT_2ND) {
                    while (studioContext.cursorPtr < studioContext.eofPtr && *studioContext.cursorPtr != OS_TOK_NEWLINE) {
                        edit_CursorRight();
                    }

                    studioContext.inputMode = util_GetNextInputMode(studioContext.inputMode);
                    redraw = true;
                } else {
                    ui_DrawCursor(cursorActive, true);
                    edit_CursorRight();
                }
            } else if (kb_IsDown(kb_KeyDel)) {
                if (studioContext.selectionActive) {
                    edit_DeleteTokString(studioContext.selectionStart, studioContext.selectionEnd);
                    studioContext.selectionActive = false;
                    redraw = true;
                } else if (studioContext.cursorPtr != studioContext.eofPtr) {
                    edit_Delete();
                    redraw = true;
                }
            } else if (kb_IsDown(kb_Key2nd)) {
                studioContext.inputMode ^= INPUT_2ND;
                ui_DrawInputModeGlyph(studioContext.inputMode);
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyAlpha)) {
                edit_ToggleAlpha();
                ui_DrawInputModeGlyph(studioContext.inputMode);
                while (kb_AnyKey());
            }

            redraw = (edit_FixPageScroll() || redraw);

            if (studioContext.selectionActive) {
                if (studioContext.cursorPtr != studioContext.selectionEnd) {
                    if (!redraw) {
                        ui_FixBGHighlight(pCursor, pRow, pCol, studioContext.cursorPtr, studioContext.row, studioContext.column);
                    }

                    studioContext.selectionEnd = studioContext.cursorPtr;
                }
            }

            if (!redraw) {
                ui_DrawCursor(cursorActive, false);
                ui_DrawStatusBar();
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
