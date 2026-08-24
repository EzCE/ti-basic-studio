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

#include <fontlibc.h>
#include <graphx.h>
#include <string.h>

void menu_Error(uint8_t err) {
    asm_spi_BeginFrame();
    gfx_SetColor(OUTLINE);
    gfx_FillRectangle_NoClip(81, 94, 148, 34);
    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(83, 110, 144, 16);
    fontlib_SetForegroundColor(TEXT_DEFAULT);

    if (err) {
        fontlib_SetCursorPosition(137, 96);
        fontlib_DrawString("Error");
    } else {
        fontlib_SetCursorPosition(130, 96);
        fontlib_DrawString("Success");
    }

    switch (err) {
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
        case ERROR_INVAL_NAME:
            fontlib_SetCursorPosition(111, 112);
            fontlib_DrawString("Invalid name.");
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

void menu_Open(unsigned int x, uint8_t y, unsigned int width, struct menu_t *menu, kb_lkey_t exitKey) {
    bool keyPressed = false;
    clock_t clockOffset = clock();

    asm_spi_BeginFrame();
    ui_DrawUIMain(0);
    ui_DrawMenuBox(x, y, width, menu);
    asm_spi_EndFrame();
    while (kb_AnyKey());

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

    while (kb_AnyKey());
}

static void menu_TokensRedraw(void *menu, void *menudat, uint8_t submenu, uint8_t start, uint8_t selected) {
    unsigned int x = 38;
    uint8_t y = 24;
    unsigned int width = 244;
    uint8_t height = 176;
    uint8_t submenus = *(uint8_t *)menu;
    uint8_t total = ((uint8_t *)(menu + 1))[submenu];
    uint8_t titleWidth = (width - 4) / submenus;

    gfx_SetColor(OUTLINE);
    gfx_FillRectangle_NoClip(x, y, width, height);

    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(x + 2, y + 20, width - 14, height - 22);
    gfx_FillRectangle_NoClip(x + 2, y + 2, width - 4, 16);

    gfx_SetColor(OUTLINE);
    gfx_FillRectangle_NoClip(x + 3, y + 21 + (17 * (selected - start)), width - 16, 16);
    gfx_FillRectangle_NoClip(x + 2 + submenu * titleWidth, y + 2, titleWidth, 16);

    ui_DrawScrollbar(x + width - 10, y + 20, 154, total, start, 9);

    uint8_t textY = y + 23;
    menudat = util_SeekTok(menudat, start);
    char *title = (char *)(menu + 1 + submenus);

    for (uint8_t i = 0; i < submenus; i++) {
        fontlib_SetCursorPosition(x + 2 + i * titleWidth + ((titleWidth - fontlib_GetStringWidth(title)) / 2), y + 4);
        fontlib_DrawString(title);
        title += 1 + strlen(title);
    }

    for (uint8_t i = start; i < start + 9 && i < total; i++) {
        fontlib_SetCursorPosition(x + 6, textY);

        if (i < 9) {
            fontlib_DrawGlyph('1' + i);
        } else if (i == 9) {
            fontlib_DrawGlyph('0');
        } else {
            fontlib_DrawGlyph('A' + (i - 10));
        }

        fontlib_DrawString(": ");

        asm_misc_TokToString(menudat);
        fontlib_DrawString((char *)os_OP3);
        menudat += asm_misc_GetTokSize(menudat);
        textY += 17;
    }
}

uint8_t *menu_TokensOpen(void *menu) {
    bool keyPressed = false;
    clock_t clockOffset = clock();

    uint8_t submenu = 0;
    uint8_t start = 0;
    uint8_t selected = 0;
    uint8_t submenus = *(uint8_t *)menu;
    uint8_t *submenuData[5];

    uint8_t *data = menu + 1 + submenus;

    for (uint8_t i = 0; i < submenus; i++) {
        data += strlen(data) + 1;
    }

    for (uint8_t i = 0; i < submenus; i++) {
        submenuData[i] = data;
        data = util_SeekTok(data, ((uint8_t *)menu + 1)[i]);
    }

    asm_spi_BeginFrame();
    ui_DrawUIMain(0);
    menu_TokensRedraw(menu, submenuData[submenu], submenu, start, selected);
    asm_spi_EndFrame();
    while (kb_AnyKey());

    while (!kb_IsDown(kb_KeyClear)) {
        kb_Scan();

        if (!kb_AnyKey()) {
            keyPressed = false;
            clockOffset = clock();
        }

        if (kb_Data[7] && (!keyPressed || clock() - clockOffset > CLOCKS_PER_SEC / 16)) {
            if (kb_IsDown(kb_KeyLeft) || kb_IsDown(kb_KeyRight)) {
                selected = 0;
                start = 0;

                if (kb_IsDown(kb_KeyLeft)) {
                    if (submenu == 0) {
                        submenu = submenus - 1;
                    } else {
                        submenu -= 1;
                    }
                } else {
                    if (submenu == submenus - 1) {
                        submenu = 0;
                    } else {
                        submenu += 1;
                    }
                }
            }

            if (kb_IsDown(kb_KeyUp)) {
                if (selected == 0) { // Loop the cursor
                    selected = ((uint8_t *)(menu + 1))[submenu] - 1;
                    start = (selected - 8 < 0) ? 0 : selected - 8;
                } else {
                    selected -= 1;

                    if (selected < start) {
                        start -= 1;
                    }
                }
            } else if (kb_IsDown(kb_KeyDown)) {
                if (selected == ((uint8_t *)(menu + 1))[submenu] - 1) { // Loop the cursor
                    selected = 0;
                    start = 0;
                } else {
                    selected += 1;

                    if (selected == start + 9) {
                        start += 1;
                    }
                }
            }

            asm_spi_BeginFrame();
            menu_TokensRedraw(menu, submenuData[submenu], submenu, start, selected);
            asm_spi_EndFrame();

            util_WaitBeforeKeypress(&clockOffset, &keyPressed);
        } else if (kb_IsDown(kb_Key2nd) || kb_IsDown(kb_KeyEnter)) {
            // Return selected token
            return NULL;
        }
    }

    while (kb_AnyKey());

    return NULL;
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
