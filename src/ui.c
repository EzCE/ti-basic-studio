/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - ui.c
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#include "defines.h"
#include "utility.h"
#include "asm/files.h"
#include "asm/misc.h"
#include "asm/spi.h"

#include <fontlibc.h>
#include <graphx.h>
#include <stdint.h>
#include <string.h>
#include <ti/real.h>
#include <ti/tokens.h>

// Draw scrollbar
void ui_DrawScrollbar(unsigned int x, uint8_t y, uint8_t boxHeight, unsigned int totalLines, unsigned int startLine, uint8_t linesPerPage) {
    if (startLine > totalLines - linesPerPage && linesPerPage <= totalLines) {
        startLine = totalLines - linesPerPage;
    }

    unsigned int scrollBarLength = (float)boxHeight / ((float)totalLines / (float)linesPerPage) + 1;
    uint8_t scrollOffset = (float)boxHeight / (float)totalLines * (float)startLine;

    if (scrollOffset + scrollBarLength > boxHeight) {
        scrollBarLength -= (scrollOffset + scrollBarLength) - boxHeight;
    }

    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(x, y, 8, boxHeight);
    gfx_SetColor(CURSOR);
    gfx_FillRectangle_NoClip(x, y + scrollOffset, 8, scrollBarLength);
}

// Draw icon showing the current keypad input mode
void ui_DrawInputModeGlyph(uint8_t inputMode) {
    gfx_SetColor(BACKGROUND);
    fontlib_SetForegroundColor(TEXT_DEFAULT);
    gfx_FillRectangle_NoClip(312, 2, 5, 8);

    if (inputMode) {
        fontlib_SetCursorPosition(311, 0);

        if (inputMode & INPUT_2ND) {
            fontlib_DrawGlyph('\x1E'); // 2nd arrow
        } else if (inputMode & INPUT_LOWER) {
            fontlib_DrawGlyph('\x61'); // Upper alpha
        } else {
            fontlib_DrawGlyph('\x41'); // Lower alpha
        }
    }
}

// Draw the main UI elements
void ui_DrawUIMain(uint8_t button) {
    // Clear area behind buttons and scrollbar
    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(0, 225, 320, 15);

    if (studioContext.fileIsOpen) {
        gfx_FillRectangle_NoClip(312, 14, 8, 209);
    }

    // If a menu button is pressed, highlight it
    if (button) {
        gfx_SetColor(CURSOR);
        gfx_FillRectangle_NoClip(0 + (button - 1) * 65 - (button - 2), 225, 63, 15);
    }

    // Draw the borders around the buttons and scrollbar
    gfx_SetColor(OUTLINE);
    gfx_Rectangle_NoClip(0, 223, 320, 2);
    gfx_Rectangle_NoClip(63, 225, 2, 15);
    gfx_Rectangle_NoClip(127, 225, 2, 15);
    gfx_Rectangle_NoClip(191, 225, 2, 15);
    gfx_Rectangle_NoClip(255, 225, 2, 15);

    if (studioContext.fileIsOpen) {
        gfx_Rectangle_NoClip(310, 13, 2, 210);
        gfx_Rectangle_NoClip(0, 13, 320, 2);
    }

    // Button text
    fontlib_SetForegroundColor(TEXT_DEFAULT);
    fontlib_SetCursorPosition(18, 227);
    fontlib_DrawString("File");
    fontlib_SetCursorPosition(78, 227);
    fontlib_DrawString("Tools");
    fontlib_SetCursorPosition(146, 227);
    fontlib_DrawString("Goto");
    fontlib_SetCursorPosition(210, 227);
    fontlib_DrawString("Clip");
    fontlib_SetCursorPosition(260, 227);
    fontlib_DrawString("Settings");

    if (studioContext.fileIsOpen) {
        ui_DrawScrollbar(312, 15, 208, studioContext.totalLines, studioContext.lineStart, MAX_ROW);
    }
}

// Draw a box with the menu items/cursor
void ui_DrawMenuBox(int x, uint8_t y, uint8_t width, struct menu_t *menu) {
    uint8_t height = menu->totalOptions * 17 + 6; // 17 px per option + 6 px border

    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(x, y + 2, width - 2, height - 4);

    gfx_SetColor(OUTLINE);
    gfx_FillRectangle_NoClip(x + 3, y + 3 + (menu->option * 17), width - 6, 17);

    // Menu outline
    gfx_FillRectangle_NoClip(x, y, width, 2);

    if (x > 0) {
        gfx_FillRectangle_NoClip(x, y + 2, 2, height - 2);
    }

    if (x + width < 320) {
        gfx_FillRectangle_NoClip(x + width - 2, y + 2, 2, height - 2);
    }

    if (y + height < 223) {
        gfx_FillRectangle_NoClip(x, y + height - 2, width, 2);
    }

    fontlib_SetForegroundColor(TEXT_DEFAULT);

    y += 6;

    for (uint8_t i = 0; i < menu->totalOptions; i++) {
        fontlib_SetCursorPosition(x + 6, y + i * 17);
        fontlib_DrawString(menu->options[i]);
    }
}

// Do this when no file is open
void ui_NoFile(void) {
    gfx_ZeroScreen();
    ui_DrawUIMain(0);
    fontlib_SetCursorPosition(87, 98);
    fontlib_DrawString("Open or create a file");
    fontlib_SetCursorPosition(109, 110);
    fontlib_DrawString("to get started.");
}

static bool ui_CheckIsString(uint8_t *dataStart) {
    bool isString = false;

    while (*dataStart != OS_TOK_NEWLINE) {
        if (*dataStart == OS_TOK_DOUBLE_QUOTE) {
            isString = !isString;
        } else if (*dataStart == OS_TOK_STO) {
            isString = false;
        }

        if (dataStart == EDIT_BUFFER) {
            break;
        }

        dataStart -= asm_misc_GetPrevTokSize(dataStart);
    }

    return isString;
}

static bool ui_CheckIsList(uint8_t *dataStart) {
    bool isList = true;

    for (unsigned int i = 0; i < 5; i++) {
        if (*dataStart == OS_TOK_LIST_L) {
            isList = true;
            break;
        }

        if (!((*dataStart >= OS_TOK_A && *dataStart <= OS_TOK_THETA) ||
            (*dataStart >= OS_TOK_0 && *dataStart <= OS_TOK_9))) {

            isList = false;
            break;
        }

        dataStart -= asm_misc_GetPrevTokSize(dataStart);
    }

    if (*dataStart != OS_TOK_LIST_L) {
        isList = false;
    }

    if ((*(dataStart + 1) >= OS_TOK_0 && *(dataStart + 1) <= OS_TOK_9)) {
        isList = false;
    }

    return isList;
}

static bool ui_CheckIsPrgm(uint8_t *dataStart) {
    bool isPrgm = true;

    for (unsigned int i = 0; i < 8; i++) {
        if (*dataStart == OS_TOK_PRGM) {
            isPrgm = true;
            break;
        }

        if (!((*dataStart >= OS_TOK_A && *dataStart <= OS_TOK_THETA) ||
            (*dataStart >= OS_TOK_0 && *dataStart <= OS_TOK_9))) {

            isPrgm = false;
            break;
        }

        dataStart -= asm_misc_GetPrevTokSize(dataStart);
    }

    if (*dataStart != OS_TOK_PRGM) {
        isPrgm = false;
    }

    if ((*(dataStart + 1) >= OS_TOK_0 && *(dataStart + 1) <= OS_TOK_9)) {
        isPrgm = false;
    }

    return isPrgm;
}

static bool ui_CheckIsLabel(uint8_t *dataStart) {
    bool isLabel = true;

    for (unsigned int i = 0; i < 2; i++) {
        if (i && (*dataStart == OS_TOK_LBL || *dataStart == OS_TOK_GOTO)) {
            isLabel = true;
            break;
        }

        if (!((*dataStart >= OS_TOK_A && *dataStart <= OS_TOK_THETA) ||
            (*dataStart >= OS_TOK_0 && *dataStart <= OS_TOK_9))) {

            isLabel = false;
            break;
        }

        dataStart -= asm_misc_GetPrevTokSize(dataStart);
    }

    if (*dataStart != OS_TOK_LBL && *dataStart != OS_TOK_GOTO) {
        isLabel = false;
    }

    return isLabel;
}

static void ui_HighlightBrace(char c, int8_t *openBraces) {
    uint8_t type = 0;
    bool rightBrace = false;

    switch (c) {
        case ')':
            rightBrace = true;
        case '(':
            type = BRACE_PAREN;
            break;
        case '}':
            rightBrace = true;
        case '{':
            type = BRACE_CURLY;
            break;
        case ']':
            rightBrace = true;
        case '\xC1': // [
            type = BRACE_SQUARE;
            break;
        case ':':
        case '\x1C': // ->
            memset(openBraces, 0, 3);
        default:
            return;
    }

    if (rightBrace) {
        if (--openBraces[type] < 0) {
            openBraces[type] = 0;
            fontlib_SetForegroundColor(TEXT_ERROR);
        } else {
            fontlib_SetForegroundColor(TEXT_BRACE_1 + (openBraces[type] % 3));
        }
    } else {
        fontlib_SetForegroundColor(TEXT_BRACE_1 + (openBraces[type]++ % 3));
    }
}

// Print a line
static uint8_t *ui_PrintLine(uint8_t *data, uint8_t *row, unsigned int line) {
    bool isString = ui_CheckIsString(data);
    bool isPrgm = isString ? false : ui_CheckIsPrgm(data);
    bool isLabel = isString ? false : ui_CheckIsLabel(data);
    bool isList = isString ? false : ui_CheckIsList(data);
    uint8_t *highlightStart = studioContext.selectionStart < studioContext.selectionEnd ? studioContext.selectionStart : studioContext.selectionEnd;
    uint8_t *highlightEnd = studioContext.selectionEnd > studioContext.selectionStart ? studioContext.selectionEnd : studioContext.selectionStart;
    int8_t openBraces[3] = {0, 0, 0};

    fontlib_SetCursorPosition(0, 17 + *row * 16);
    fontlib_SetForegroundColor(TEXT_DEFAULT);

    if ((*(data - 1) == OS_TOK_NEWLINE) || data == EDIT_BUFFER) {
        fontlib_DrawInt(line, 4);
        fontlib_DrawString(": ");
    } else {
        fontlib_ShiftCursorPosition(42, 0);
    }

    while (*data != OS_TOK_NEWLINE && data < studioContext.eofPtr) {
        uint8_t tokLength = asm_misc_TokToString(data);
        uint8_t i = (data == studioContext.pagePtr) ? studioContext.charOfs : 0;

        if (*data == OS_TOK_STO) {
            isString = false;
        }

        if (studioContext.selectionActive) {
            if (data >= highlightStart && data < highlightEnd) {
                fontlib_SetTransparency(false);
            } else {
                fontlib_SetTransparency(true);
            }
        }

        if (studioPreferences.highlighting) {
            if (isString || *data == OS_TOK_DOUBLE_QUOTE) {
                fontlib_SetForegroundColor(TEXT_STRING);
            } else {
                fontlib_SetForegroundColor(util_GetTokColor(data));

                if (isPrgm) {
                    if (ui_CheckIsPrgm(data)) {
                        fontlib_SetForegroundColor(TEXT_LABEL);
                    } else {
                        isPrgm = false;
                    }
                } else if (isLabel) {
                    if (ui_CheckIsLabel(data)) {
                        fontlib_SetForegroundColor(TEXT_LABEL);
                    } else {
                        isLabel = false;
                    }
                } else if (isList) {
                    if (ui_CheckIsList(data)) {
                        fontlib_SetForegroundColor(TEXT_VARIABLE);
                    } else {
                        isList = true;
                    }
                }
            }
        }

        for (; i < tokLength; i++) {
            if (fontlib_GetCursorX() > 302) {
                *row += 1;

                if (*row == MAX_ROW) {
                    return NULL;
                }

                fontlib_SetCursorPosition(42, 17 + *row * 16);
            }

            if (!isString && *data != OS_TOK_MATRIX && studioPreferences.highlighting) { // Don't highlight braces in strings or matrix names
                if (i == tokLength - 1 && !(tokLength > 1 && TOKEN_STRING[i] == ')')) {
                    ui_HighlightBrace(TOKEN_STRING[i], openBraces);
                }
            }

            fontlib_DrawGlyph(TOKEN_STRING[i]);
        }

        data += asm_misc_GetTokSize(data);

        if (*data == OS_TOK_DOUBLE_QUOTE) {
            isString = !isString;
        } else if (*data == OS_TOK_PRGM) {
            isPrgm = true;
        } else if (*data == OS_TOK_LBL || *data == OS_TOK_GOTO) {
            isLabel = true;
        } else if (*data == OS_TOK_LIST_L) {
            isList = true;
        }
    }

    return data + 1;
}

void ui_DrawCursor(bool cursorActive, bool erase) {
    asm_spi_BeginFrame();

    if (erase) {
        gfx_SetColor(BACKGROUND);
    } else {
        gfx_SetColor(CURSOR);
    }

    gfx_FillRectangle_NoClip(0, 16 + studioContext.row * 16, 310, 1); // Highlight currently selected row
    gfx_FillRectangle_NoClip(0, 29 + studioContext.row * 16, 310, 1);

    unsigned int cursorX = 41 + studioContext.column * 7;
    uint8_t cursorY = 18 + studioContext.row * 16;

    if (!cursorActive || erase) {
        gfx_SetColor(gfx_GetPixel(cursorX, cursorY - 1));
        gfx_VertLine_NoClip(cursorX, cursorY, 10);
        gfx_SetColor(gfx_GetPixel(cursorX + 1, cursorY - 1));
        gfx_VertLine_NoClip(cursorX + 1, cursorY, 10);
    } else {
        gfx_FillRectangle_NoClip(cursorX, cursorY, 2, 10); // Cursor
    }
}

void ui_DrawFileName(char *name) {
    if (name[0] < 'A') {
        fontlib_DrawGlyph(name[0] + 64);
        name++;
    }

    fontlib_DrawString(name);
}

void ui_DrawStatusBar(void) {
    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(0, 0, 320, 13);
    fontlib_SetForegroundColor(TEXT_DEFAULT);
    fontlib_SetCursorPosition(2, 0);
    fontlib_DrawUInt(studioContext.cursorPtr - EDIT_BUFFER, 1);
    fontlib_DrawGlyph('/');
    fontlib_DrawUInt(studioContext.eofPtr - EDIT_BUFFER, 1);
    fontlib_DrawGlyph('B');
    fontlib_SetCursorPosition(160 - (((strlen(studioContext.fileName) + (studioContext.fileIsSaved ? 0 : 1)) * 7) / 2), 0);
    ui_DrawFileName(studioContext.fileName);

    if (!studioContext.fileIsSaved) {
        unsigned int x = fontlib_GetCursorX();

        gfx_SetColor(TEXT_DEFAULT);
        gfx_FillRectangle_NoClip(x + 3, 5, 4, 2);
        gfx_FillRectangle_NoClip(x + 4, 4, 2, 4);
    }

    ui_DrawInputModeGlyph(studioContext.inputMode);
}

void ui_UpdateText(void) {
    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(0, 15, 310, 208);

    unsigned int currentLine = studioContext.newlineStart + 1;
    uint8_t *textStart = studioContext.pagePtr;

    for (uint8_t row = 0; row < MAX_ROW; row++) {
        textStart = ui_PrintLine(textStart, &row, currentLine);
        fontlib_SetTransparency(true);

        if (textStart == NULL) {
            break;
        }

        currentLine += (*(textStart - 1) == OS_TOK_NEWLINE);

        if (textStart > studioContext.eofPtr) {
            break;
        }
    }
}

void ui_FixBGHighlight(uint8_t *pCursor, int8_t pRow, int8_t pCol, uint8_t *nCursor, int8_t nRow, int8_t nCol) {
    uint8_t *startCursor = pCursor;
    uint8_t *endCursor = nCursor;
    unsigned int x = 42 + 7 * pCol;
    uint8_t y = 17 + 16 * pRow;

    if (nCursor < pCursor) {
        startCursor = nCursor;
        endCursor = pCursor;
        x = 42 + 7 * nCol;
        y = 17 + 16 * nRow;
    }

    while (startCursor < endCursor) {
        if (*startCursor == OS_TOK_NEWLINE || x >= 308) {
            if (*startCursor == OS_TOK_NEWLINE) {
                startCursor++;
            }

            x = 42;
            y += 16;
            continue;
        }

        unsigned int width = asm_misc_TokToString(startCursor) * 7;

        if (x + width > 308) {
            asm_misc_ToggleBGHighlight(x, y, 308 - x);
            asm_misc_ToggleBGHighlight(42, y + 16, width - (308 - x));
        } else {
            asm_misc_ToggleBGHighlight(x, y, width);
        }

        startCursor += asm_misc_GetTokSize(startCursor);
        x += width;
    }
}
