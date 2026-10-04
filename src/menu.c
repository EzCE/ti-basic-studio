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
#include "asm/files.h"
#include "asm/misc.h"
#include "asm/spi.h"

#include <fontlibc.h>
#include <graphx.h>
#include <string.h>
#include <ti/tokens.h>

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

static void menu_TokensRedraw(void *menu, void *menudat, uint8_t submenu, uint16_t start, uint8_t selected) {
    unsigned int x = 38;
    uint8_t y = 24;
    unsigned int width = 244;
    uint8_t height = 176;
    uint8_t submenus = *(uint8_t *)menu;
    uint16_t total = ((uint16_t *)(menu + 1))[submenu];
    uint8_t titleWidth = (width - 4) / submenus;
    uint8_t menuType = *(uint8_t *)(menudat++);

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

    if (menuType == MENU_TYPE_TOK) {
        menudat = util_SeekTok(menudat, start);
    } else if (menuType == MENU_TYPE_SUBMENU) {
        menudat += sizeof(uint8_t *) * start;
    }

    char *title = (char *)(menu + 1 + (submenus * sizeof(uint16_t)));

    for (uint8_t i = 0; i < submenus; i++) {
        fontlib_SetCursorPosition(x + 2 + i * titleWidth + ((titleWidth - fontlib_GetStringWidth(title)) / 2), y + 4);
        fontlib_DrawString(title);
        title += 1 + strlen(title);
    }

    for (uint16_t i = start; i < start + 9 && i < total; i++) {
        fontlib_SetCursorPosition(x + 6, textY);

        if (total < 37) {
            if (i < 9) {
                fontlib_DrawGlyph('1' + i);
            } else if (i == 9) {
                fontlib_DrawGlyph('0');
            } else {
                fontlib_DrawGlyph('A' + (i - 10));
            }

            fontlib_DrawString(": ");
        }

        if (menuType == MENU_TYPE_TOK) {
            asm_misc_TokToString(menudat);
            fontlib_DrawString((char *)os_OP3);
            menudat += asm_misc_GetTokSize(menudat);
        } else if (menuType == MENU_TYPE_SUBMENU) {
            fontlib_DrawString(*(char **)menudat);
            fontlib_DrawGlyph('\xCE'); // ...
            menudat += 3;
        } else if (menuType == MENU_TYPE_PRGM) {
            char *name = (char *)(os_PixelShadow + (i * sizeof(char) * 9));
            fontlib_DrawString(name);
        } else if (menuType == MENU_TYPE_LIST) {
            char *name = (char *)(os_PixelShadow + (i * sizeof(char) * 9));

            if (*(name + 1) <= OS_TOK_LIST_L6) {
                asm_misc_TokToString((uint8_t *)name);
                fontlib_DrawString((char *)os_OP3);
            } else {
                fontlib_DrawString(name + 1);
            }
        }

        textY += 17;
    }
}

uint8_t *menu_TokensOpen(void *menu) {
    if (menu == NULL) {
        return NULL;
    }

    bool keyPressed = false;
    clock_t clockOffset = clock();

    uint8_t submenu = 0;
    uint16_t start = 0;
    uint16_t selected = 0;
    uint8_t submenus = *(uint8_t *)menu;
    uint8_t *submenuData[5];
    uint8_t *data = menu + 1 + (submenus * sizeof(uint16_t));

    static const uint16_t catalogOfs[27] = {
        0, 14, 21, 46, 69,
        83, 99, 119, 122, 139,
        139, 139, 158, 168, 181,
        184, 217, 219, 246, 291,
        314, 318, 323, 326, 328,
        328, 350,
    };

    for (uint8_t i = 0; i < submenus; i++) {
        data += strlen((char *)data) + 1;
    }

    for (uint8_t i = 0; i < submenus; i++) {
        submenuData[i] = data;

        if (*(uint8_t *)data >= MENU_TYPE_PRGM) {
            memset(os_PixelShadow, 0, sizeof(uint8_t) * 8400);
            asm_misc_SortVAT();

            if (*(data++) == MENU_TYPE_PRGM) {
                ((uint16_t *)(menu + 1))[i] = asm_files_FindFiles(FIND_TYPE_PRGMS);
            } else { // Lists
                ((uint16_t *)(menu + 1))[i] = asm_files_FindFiles(FIND_TYPE_LISTS);
            }

            continue;
        } else if (*(data++) == MENU_TYPE_TOK) {
            data = util_SeekTok(data, ((uint16_t *)(menu + 1))[i]);
        } else {
            data += sizeof(uint8_t *) * ((uint16_t *)(menu + 1))[i];
        }
    }

    uint16_t total = ((uint16_t *)(menu + 1))[submenu];
    uint8_t inputMode = (total < 37) ? INPUT_DEFAULT : (INPUT_ALOCK | INPUT_ALPHA); // TODO fix this for programs / lists

    asm_spi_BeginFrame();
    ui_DrawUIMain(0);
    menu_TokensRedraw(menu, submenuData[submenu], submenu, start, selected);
    ui_DrawInputModeGlyph(inputMode);
    asm_spi_EndFrame();
    while (kb_AnyKey());

    while (!kb_IsDown(kb_KeyClear)) {
        kb_Scan();

        if (!kb_AnyKey()) {
            keyPressed = false;
            clockOffset = clock();
        }

        if ((kb_Data[7] || kb_IsDown(kb_KeyAlpha)) && (!keyPressed || clock() - clockOffset > CLOCKS_PER_SEC / 16)) {
            if (kb_IsDown(kb_KeyLeft) || kb_IsDown(kb_KeyRight)) {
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

                total = ((uint16_t *)(menu + 1))[submenu];
                selected = 0;
                start = 0;
            }

            if (kb_IsDown(kb_KeyUp)) {
                if (selected == 0) { // Loop the cursor
                    selected = total - 1;
                    start = (selected - 8 < 0) ? 0 : selected - 8;
                } else {
                    selected -= 1;

                    if (selected < start) {
                        start -= 1;
                    }
                }
            } else if (kb_IsDown(kb_KeyDown)) {
                if (selected == total - 1) { // Loop the cursor
                    selected = 0;
                    start = 0;
                } else {
                    selected += 1;

                    if (selected == start + 9) {
                        start += 1;
                    }
                }
            }

            if (kb_IsDown(kb_Key2nd)) {
                studioContext.inputMode ^= INPUT_2ND;
            } else if (kb_IsDown(kb_KeyAlpha)) {
                if (inputMode & INPUT_2ND) {
                    inputMode |= INPUT_ALOCK;
                    inputMode |= INPUT_ALPHA;
                    inputMode &= ~INPUT_2ND;
                } else if (inputMode & INPUT_ALPHA) {
                    inputMode = INPUT_DEFAULT;
                } else {
                    inputMode |= INPUT_ALPHA;
                }
            }

            asm_spi_BeginFrame();
            menu_TokensRedraw(menu, submenuData[submenu], submenu, start, selected);
            ui_DrawInputModeGlyph(inputMode);
            asm_spi_EndFrame();

            util_WaitBeforeKeypress(&clockOffset, &keyPressed);
        } else if (kb_IsDown(kb_KeyEnter)) {
            uint8_t *tok;

            if (*(uint8_t *)submenuData[submenu] == MENU_TYPE_TOK) {
                tok = util_SeekTok(submenuData[submenu] + 1, selected);
                memcpy(os_PixelShadow, tok, asm_misc_GetTokSize(tok));
                *(os_PixelShadow + asm_misc_GetTokSize(tok)) = '\0'; // REMEMBER to always count the first token in case it's 00
            } else if (*(uint8_t *)submenuData[submenu] == MENU_TYPE_SUBMENU) {
                tok = menu_TokensOpen(*(void **)(submenuData[submenu] + 1 + sizeof(uint8_t *) * selected) +
                                       strlen(*(char **)(submenuData[submenu] + 1 + sizeof(uint8_t *) * selected)) + 1);
                memcpy(os_PixelShadow, tok, asm_misc_GetTokSize(tok));
                *(os_PixelShadow + asm_misc_GetTokSize(tok)) = '\0';
            } else if (*(uint8_t *)submenuData[submenu] == MENU_TYPE_PRGM) {
                asm_misc_ReverseCopy(os_PixelShadow + 1, os_PixelShadow + sizeof(uint8_t) * selected * 9, sizeof(uint8_t) * 9);
                *(uint8_t *)os_PixelShadow = OS_TOK_PRGM;
            } else if (*(uint8_t *)submenuData[submenu] == MENU_TYPE_LIST) {
                if (*(uint8_t *)(os_PixelShadow + sizeof(uint8_t) * selected * 9 + 1) <= OS_TOK_LIST_L6) {
                    asm_misc_ReverseCopy(os_PixelShadow, os_PixelShadow + sizeof(uint8_t) * selected * 9, sizeof(uint8_t) * 9);
                } else {
                    *(uint8_t *)os_PixelShadow = OS_TOK_LIST_L;
                    asm_misc_ReverseCopy(os_PixelShadow + 1, os_PixelShadow + sizeof(uint8_t) * selected * 9 + 1, sizeof(uint8_t) * 8);
                }
            }

            return os_PixelShadow;
        } else if (kb_AnyKey()) {
            uint8_t *t = util_GetTokFromKey(&inputMode);

            if (!((*t >= OS_TOK_0 && *t <= OS_TOK_9) || (*t >= OS_TOK_A && *t <= OS_TOK_THETA))) {
                continue;
            }

            if (total < 37) {
                uint8_t index = *t - OS_TOK_0;

                if (index > 9) {
                    index -= OS_TOK_A - OS_TOK_9 - 1;
                } else if (index) {
                    index--; // 1 = 0th index, .. 9 = 8th index
                } else {
                    index = 9; // 0 = 9th index
                }

                if (index < total) {
                    uint8_t *tok;

                    if (*(uint8_t *)submenuData[submenu] == MENU_TYPE_TOK) {
                        tok = util_SeekTok(submenuData[submenu] + 1, index);
                        memcpy(os_PixelShadow, tok, asm_misc_GetTokSize(tok));
                        *(os_PixelShadow + asm_misc_GetTokSize(tok)) = '\0';
                    } else if (*(uint8_t *)submenuData[submenu] == MENU_TYPE_SUBMENU) {
                        tok = menu_TokensOpen(*(void **)(submenuData[submenu] + 1 + sizeof(uint8_t *) * index) +
                                               strlen(*(char **)(submenuData[submenu] + 1 + sizeof(uint8_t *) * index)) + 1);
                        memcpy(os_PixelShadow, tok, asm_misc_GetTokSize(tok));
                        *(os_PixelShadow + asm_misc_GetTokSize(tok)) = '\0';
                    } else if (*(uint8_t *)submenuData[submenu] == MENU_TYPE_PRGM) {
                        asm_misc_ReverseCopy(os_PixelShadow + 1, os_PixelShadow + sizeof(uint8_t) * index * 9, sizeof(uint8_t) * 9);
                        *(uint8_t *)os_PixelShadow = OS_TOK_PRGM;
                    } else if (*(uint8_t *)submenuData[submenu] == MENU_TYPE_LIST) {
                        if (*(uint8_t *)(os_PixelShadow + sizeof(uint8_t) * index * 9 + 1) <= OS_TOK_LIST_L6) {
                            asm_misc_ReverseCopy(os_PixelShadow, os_PixelShadow + sizeof(uint8_t) * index * 9, sizeof(uint8_t) * 9);
                        } else {
                            *(uint8_t *)os_PixelShadow = OS_TOK_LIST_L;
                            asm_misc_ReverseCopy(os_PixelShadow + 1, os_PixelShadow + sizeof(uint8_t) * index * 9 + 1, sizeof(uint8_t) * 8);
                        }
                    }

                    return os_PixelShadow;
                }
            } else { // Catalog jumps alphabetically instead
                if (*t <= OS_TOK_9) {
                    continue;
                }

                uint8_t index = *t - OS_TOK_A;
                selected = catalogOfs[index];
                start = catalogOfs[index];
            }

            asm_spi_BeginFrame();
            menu_TokensRedraw(menu, submenuData[submenu], submenu, start, selected);
            ui_DrawInputModeGlyph(inputMode);
            asm_spi_EndFrame();

            while (kb_AnyKey());
        }
    }

    while (kb_AnyKey());

    return NULL;
}
