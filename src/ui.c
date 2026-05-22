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
#include <ti/real.h>
#include <ti/tokens.h>

// Draw scrollbar
void ui_DrawScrollbar(unsigned int x, uint8_t y, uint8_t boxHeight, unsigned int totalLines, unsigned int startLine, uint8_t linesPerPage) {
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
    gfx_FillRectangle_NoClip(313, 2, 5, 8);

    if (inputMode) {
        fontlib_SetCursorPosition(312, 0);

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
    gfx_FillRectangle_NoClip(312, 14, 8, 209);

    // If a menu button is pressed, highlight it
    if (button) {
        gfx_SetColor(CURSOR);
        gfx_FillRectangle_NoClip(0 + (button - 1) * 65 - (button - 2), 225, 63, 15);
    }

    // Draw the borders around the buttons and scrollbar
    gfx_SetColor(OUTLINE);
    gfx_Rectangle_NoClip(0, 223, 320, 2);
    gfx_Rectangle_NoClip(310, 0, 2, 223);
    gfx_Rectangle_NoClip(63, 225, 2, 15);
    gfx_Rectangle_NoClip(127, 225, 2, 15);
    gfx_Rectangle_NoClip(191, 225, 2, 15);
    gfx_Rectangle_NoClip(255, 225, 2, 15);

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
        ui_DrawScrollbar(312, 14, 209, studioContext.totalLines, studioContext.lineStart, 14);
    }
}

// Draw a box with the menu items/cursor
void ui_DrawMenuBox(unsigned int x, uint8_t y, uint8_t width, struct menu_t *menu) {
    uint8_t height = menu->totalOptions * 17 + 6; // 17 px per option + 6 px border

    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(x, y + 2, width - 2, height - 4);

    gfx_SetColor(OUTLINE);
    gfx_FillRectangle_NoClip(x + 1 + (2 * (x > 0)), y + 3 + (menu->option * 17), width - 4 - (2 * ((x > 0) && (x + width < 310))), 17);

    // Menu outline
    gfx_FillRectangle_NoClip(x, y, width, 2);

    if (x > 0) {
        gfx_FillRectangle_NoClip(x, y + 2, 2, height - 2);
    }

    if (x + width < 310) {
        gfx_FillRectangle_NoClip(x + width - 2, y + 2, 2, height - 2);
    }

    if (y + height < 223) {
        gfx_FillRectangle_NoClip(x, y + height - 2, width, 2);
    }

    fontlib_SetForegroundColor(TEXT_DEFAULT);

    y += 6;

    for (uint8_t i = 0; i < menu->totalOptions; i++) {
        fontlib_SetCursorPosition(x + 4 + (2 * (x > 0)), y + i * 17);
        fontlib_DrawString(menu->options[i]);
    }
}

// Do this when no file is open
void ui_NoFile(void) {
    gfx_ZeroScreen();
    ui_DrawUIMain(0);
    fontlib_SetCursorPosition(81, 98);
    fontlib_DrawString("Open or create a file");
    fontlib_SetCursorPosition(103, 110);
    fontlib_DrawString("to get started.");
}

// Check if top line was a highlightComment, string, etc.
static bool ui_CheckIsComment(char *dataStart) {
    while (dataStart >= (char *)EDIT_BUFFER && *dataStart != OS_TOK_NEWLINE) {
        if (*dataStart == ';') {
            return true; // No need to keep searching
        }

        dataStart--;
    }

    return false;
}

static bool ui_CheckIsString(char *dataStart) {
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

// Print a line
static char *ui_PrintLine(char *data, uint8_t *row, unsigned int line) {
    bool isString = ui_CheckIsString(data); // TODO handle custom lists, program names similarly
    fontlib_SetCursorPosition(0, 2 + *row * 16);
    fontlib_SetForegroundColor(TEXT_DEFAULT);

    if ((*(data - 1) == OS_TOK_NEWLINE) || (!(studioContext.lineStart) && *row == 0)) {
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

        if (studioPreferences.highlighting) {
            if (isString || *data == OS_TOK_DOUBLE_QUOTE) {
                fontlib_SetForegroundColor(TEXT_STRING);
            } else {
                fontlib_SetForegroundColor(util_GetTokColor(data));
            }
        }

        for (; i < tokLength; i++) {
            if (fontlib_GetCursorX() > 302) {
                *row += 1;

                if (*row == 14) {
                    return NULL;
                }

                fontlib_SetCursorPosition(42, 2 + *row * 16);
            }
            fontlib_DrawGlyph(TOKEN_STRING[i]);
        }

        data += asm_misc_GetTokSize(data);

        if (*data == OS_TOK_DOUBLE_QUOTE) {
            isString = !isString;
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

    gfx_FillRectangle_NoClip(0, 1 + studioContext.row * 16, 310, 1); // Highlight currently selected row
    gfx_FillRectangle_NoClip(0, 14 + studioContext.row * 16, 310, 1);

    if (!cursorActive) {
        gfx_SetColor(BACKGROUND);
    }

    gfx_FillRectangle_NoClip(41 + studioContext.column * 7, 3 + studioContext.row * 16, 2, 10); // Cursor
}

void ui_UpdateText(uint8_t drawMode) {
    gfx_SetColor(BACKGROUND);

    switch (drawMode) {
        case UPDATE_ALL:
            gfx_FillRectangle_NoClip(0, 0, 310, 223);
            break;
        case UPDATE_TOP:
            gfx_FillRectangle_NoClip(0, 1, 310, 14);
            break;
        case UPDATE_BOTTOM:
            gfx_FillRectangle_NoClip(0, 209, 310, 14);
            break;
        default:
            break;
    }

    unsigned int currentLine = studioContext.newlineStart + 1;
    char *textStart = studioContext.pagePtr;

    for (uint8_t row = 0; row < 14; row++) {
        if (row == 13 || drawMode != UPDATE_BOTTOM) {
            textStart = ui_PrintLine(textStart, &row, currentLine);
        } else {
            // textStart = asm_files_NextLine(textStart);
        }

        if (drawMode == UPDATE_TOP) {
            return;
        }

        currentLine += (*(textStart - 1) == OS_TOK_NEWLINE);

        if (textStart > studioContext.eofPtr) {
            break;
        }
    }
}
