/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - menu.c
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#include "menu.h"
#include "utility.h"
#include "ui.h"
#include "asm/misc.h"
#include "asm/spi.h"

#include <graphx.h>
#include <fontlibc.h>

void menu_Error(struct error_t error) {
    asm_spi_BeginFrame();
    gfx_SetColor(OUTLINE);
    gfx_FillRectangle_NoClip(81, 94, 148, 34);
    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(83, 110, 144, 16);
    fontlib_SetForegroundColor(TEXT_DEFAULT);

    if (error.code) {
        if (error.line) {
            fontlib_SetCursorPosition(96, 96);
        } else {
            fontlib_SetCursorPosition(137, 96);
        }

        fontlib_DrawString("Error");

        if (error.line) {
            fontlib_DrawString(" (Line ");
            fontlib_DrawUInt(error.line, 4);
            fontlib_DrawGlyph(')');
        }
    } else {
        fontlib_SetCursorPosition(130, 96);
        fontlib_DrawString("Success");
    }

    switch (error.code) {
        case ERROR_SUCCESS:
            fontlib_SetCursorPosition(90, 112);
            fontlib_DrawString("Operation complete.");
            break;
        case ERROR_UNKNOWN:
            fontlib_SetCursorPosition(128, 112);
            fontlib_DrawString("Unknown.");
            break;
        case ERROR_NO_MEM:
            fontlib_SetCursorPosition(93, 112);
            fontlib_DrawString("Not enough memory.");
            break;
        case ERROR_INVAL_TOK:
            fontlib_SetCursorPosition(86, 112);
            fontlib_DrawString("Invalid instruction.");
            break;
        case ERROR_INVAL_SYMBOL:
            fontlib_SetCursorPosition(103, 112);
            fontlib_DrawString("Invalid symbol.");
            break;
        case ERROR_MAX_SYMBOLS:
            fontlib_SetCursorPosition(96, 112);
            fontlib_DrawString("Too many symbols.");
            break;
        case ERROR_TOO_LARGE:
            fontlib_SetCursorPosition(96, 112);
            fontlib_DrawString("Output too large.");
            break;
        case ERROR_RANGE:
            fontlib_SetCursorPosition(111, 112);
            fontlib_DrawString("Out of range.");
            break;
        default:
            break;
    }

    asm_spi_EndFrame();

    while(kb_AnyKey());
    while (!kb_IsDown(kb_KeyClear)) {
        kb_Scan();
    }
}

bool menu_Warning(uint8_t warning) {
    asm_spi_BeginFrame();
    gfx_SetColor(OUTLINE);
    gfx_FillRectangle_NoClip(80, 68, 150, 87);
    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(82, 84, 146, 69);
    fontlib_SetForegroundColor(TEXT_DEFAULT);
    fontlib_SetCursorPosition(130, 70);
    fontlib_DrawString("Warning");

    switch (warning) {
        case WARNING_UNSAVED:
            fontlib_SetCursorPosition(85, 85);
            fontlib_DrawString("The currently opened");
            fontlib_SetCursorPosition(85, 96);
            fontlib_DrawString("file has unsaved");
            fontlib_SetCursorPosition(85, 108);
            fontlib_DrawString("changes. Do you wish");
            fontlib_SetCursorPosition(85, 121);
            fontlib_DrawString("to discard them?");
            break;
        case WARNING_EXISTS:
            fontlib_SetCursorPosition(85, 85);
            fontlib_DrawString("A program with this");
            fontlib_SetCursorPosition(85, 96);
            fontlib_DrawString("name already exists.");
            fontlib_SetCursorPosition(85, 108);
            fontlib_DrawString("Do you wish to");
            fontlib_SetCursorPosition(85, 121);
            fontlib_DrawString("overwrite it?");
            break;
    }

    asm_spi_EndFrame();

    return menu_YesNo(83, 136, 71);
}

static void menu_YesNoRedraw(bool returnVal, unsigned int x, uint8_t y, uint8_t buttonWidth) {
    asm_spi_BeginFrame();
    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(x, y, buttonWidth * 2 + 2, 16);
    gfx_SetColor(OUTLINE);
    gfx_FillRectangle_NoClip(x + (buttonWidth + 2) * !returnVal, y, buttonWidth, 16);
    fontlib_SetCursorPosition(x + (buttonWidth - 21) / 2, y + 2);
    fontlib_DrawString("Yes");
    fontlib_SetCursorPosition(x + buttonWidth + 2 + (buttonWidth - 14) / 2, y + 2);
    fontlib_DrawString("No");
    asm_spi_EndFrame();
}

bool menu_YesNo(unsigned int x, uint8_t y, uint8_t buttonWidth) {
    bool returnVal = true;
    menu_YesNoRedraw(returnVal, x, y, buttonWidth);

    while(kb_AnyKey());

    while (!kb_IsDown(kb_KeyClear) && !kb_IsDown(kb_KeyEnter) && !kb_IsDown(kb_Key2nd)) {
        kb_Scan();

        if (kb_IsDown(kb_KeyLeft) || kb_IsDown(kb_KeyRight)) {
            returnVal = !returnVal;
            menu_YesNoRedraw(returnVal, x, y, buttonWidth);
            while(kb_AnyKey());
        }
    }

    if (kb_IsDown(kb_KeyClear)) {
        while(kb_AnyKey());
        return false;
    }

    while(kb_AnyKey());

    return returnVal;
}

bool menu_MiniMenu(bool *initialOption, unsigned int x, uint8_t y, unsigned int width, char *option1, char *option2) {
    const char *options[2] = {option1, option2};

    struct menu_t menu = {
        .option = !(*initialOption),
        .totalOptions = 2,
        .options = options,
        .callback = NULL,
    };

    ui_DrawMenuBox(x, y, width, &menu);

    while (!kb_IsDown(kb_KeyClear) && !kb_IsDown(kb_KeyEnter) && !kb_IsDown(kb_Key2nd) && !kb_IsDown(kb_KeyLeft)) {
        kb_Scan();

        if (kb_IsDown(kb_KeyUp) || kb_IsDown(kb_KeyDown)) {
            menu.option = !menu.option;
            ui_DrawMenuBox(x, y, width, &menu);
            while (kb_AnyKey());
        }
    }

    if (kb_IsDown(kb_Key2nd) || kb_IsDown(kb_KeyEnter)) {
        while (kb_AnyKey());
        *initialOption = !menu.option; // Not sure why it had to be ! but who knows
        return true; // Something was changed
    }

    return false; // Something was not changed
}

void menu_Open(unsigned int x, uint8_t y, unsigned int width, struct menu_t *menu, kb_lkey_t exitKey) {
    bool keyPressed = false;
    clock_t clockOffset = clock();

    asm_spi_BeginFrame();
    ui_DrawUIMain(0);
    ui_DrawMenuBox(x, y, width, menu);
    asm_spi_EndFrame();

    while (!kb_IsDown(kb_KeyClear) && !kb_IsDown(exitKey)) {
        kb_Scan();

        if (!kb_AnyKey()) {
            keyPressed = false;
            clockOffset = clock();
        }

        if ((kb_IsDown(kb_KeyUp) || kb_IsDown(kb_KeyDown)) && (!keyPressed || clock() - clockOffset > CLOCKS_PER_SEC / 16)) {
            if (kb_IsDown(kb_KeyUp)) {
                if (menu->option == 0) { // Loop the cursor
                    menu->option = menu->totalOptions - 1;
                } else {
                    menu->option -= 1;
                }
            } else if (kb_IsDown(kb_KeyDown)) {
                if (menu->option == menu->totalOptions - 1) { // Loop the cursor
                    menu->option = 0;
                } else {
                    menu->option += 1;
                }
            }

            asm_spi_BeginFrame();
            ui_DrawMenuBox(x, y, width, menu);
            asm_spi_EndFrame();

            util_WaitBeforeKeypress(&clockOffset, &keyPressed);
        } else if (kb_IsDown(kb_Key2nd) || kb_IsDown(kb_KeyEnter) || kb_IsDown(kb_KeyLeft) || kb_IsDown(kb_KeyRight)) {
            if (menu->callback(menu)) {
                return;
            }

            asm_spi_BeginFrame();
            ui_DrawMenuBox(x, y, width, menu);
            asm_spi_EndFrame();
        }
    }
}

/*
void menu_CharsRedraw(uint8_t selected, const char *chars) {
    gfx_SetColor(OUTLINE);
    gfx_FillRectangle_NoClip(165, 178, 117, 45);
    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(167, 194, 113, 29);
    fontlib_SetCursorPosition(167, 180);
    fontlib_SetForegroundColor(TEXT_DEFAULT);
    fontlib_DrawString("Insert Character");
    gfx_SetColor(OUTLINE);

    unsigned int drawX = 168;
    uint8_t drawY = 195;

    for (uint8_t drawing = 0; drawing < 16; drawing++) {
        if (selected == drawing) {
            gfx_FillRectangle_NoClip(drawX, drawY, 13, 13);
        }

        fontlib_SetCursorPosition(drawX + 3, drawY);
        fontlib_DrawGlyph(chars[drawing]);

        if (drawing == 7) {
            drawX = 168;
            drawY = 209;
        } else {
            drawX += 14;
        }
    }
}

char menu_Chars(void) {
    asm_spi_BeginFrame();
    ui_DrawUIMain(4);
    asm_spi_EndFrame();

    while (kb_AnyKey()); // Wait for key to be released

    bool keyPressed = false;
    uint8_t selected = 0;
    static const char chars[16] = {'\'', '`', ';', '@', '$', '~', '_', '!', '|', '<', '=', '>', '%', '\\', '#', '&'};

    asm_spi_BeginFrame();
    menu_CharsRedraw(0, chars);
    asm_spi_EndFrame();

    clock_t clockOffset = clock();

    while (!kb_IsDown(kb_KeyClear) && !kb_IsDown(kb_KeyTrace)) {
        kb_Scan();

        if (!kb_AnyKey()) {
            keyPressed = false;
            clockOffset = clock();
        }

        if (kb_Data[7] && (!keyPressed || clock() - clockOffset > CLOCKS_PER_SEC / 16)) {
            if (kb_IsDown(kb_KeyUp) || kb_IsDown(kb_KeyDown)) {
                if (selected > 7) {
                    selected -= 8;
                } else {
                    selected += 8;
                }
            }

            if (kb_IsDown(kb_KeyLeft)) {
                if (selected) {
                    selected--;
                } else {
                    selected = 15;
                }
            } else if (kb_IsDown(kb_KeyRight)) {
                if (selected < 15) {
                    selected++;
                } else {
                    selected = 0;
                }
            }

            asm_spi_BeginFrame();
            menu_CharsRedraw(selected, chars);
            asm_spi_EndFrame();

            util_WaitBeforeKeypress(&clockOffset, &keyPressed);
        } else if (kb_IsDown(kb_Key2nd) || kb_IsDown(kb_KeyEnter)) {
            while (kb_AnyKey());
            return chars[selected];
        }
    }

    if (!kb_IsDown(kb_KeyClear)) {
        if (kb_IsDown(kb_KeyTrace)) { // Ensure the menu doesn't get opened again immediately
            asm_spi_BeginFrame();
            ui_DrawUIMain(4);
            asm_spi_EndFrame();
        }

        while (kb_AnyKey());
    }

    return '\0';
}
*/
