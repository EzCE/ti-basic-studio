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
#include "edit.h"
#include "ui.h"
#include "utility.h"
#include "asm/spi.h"
#include "gfx/gfx.h"

#include <fontlibc.h>
#include <graphx.h>

static void menu_About(void) {
    asm_spi_BeginFrame();
    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(86, 72, 138, 92);

    gfx_SetColor(OUTLINE);
    gfx_Rectangle_NoClip(84, 56, 142, 110);
    gfx_Rectangle_NoClip(85, 57, 140, 108);
    gfx_FillRectangle_NoClip(86, 58, 138, 14);

    fontlib_SetForegroundColor(TEXT_DEFAULT);
    fontlib_SetCursorPosition(138, 58);
    fontlib_DrawString("About");

    fontlib_SetCursorPosition(87, 73);
    fontlib_DrawString("TI-BASIC Studio");
    fontlib_SetCursorPosition(87, 85);
    fontlib_DrawString("Version: "VERSION_NO);

    gfx_HorizLine_NoClip(87, 98, 136);

    fontlib_SetCursorPosition(87, 100);
    fontlib_DrawString("A TI-BASIC IDE for");
    fontlib_SetCursorPosition(87, 112);
    fontlib_DrawString("TI eZ80 calculators.");

    gfx_HorizLine_NoClip(87, 125, 136);

    fontlib_SetCursorPosition(87, 127);
    fontlib_DrawString("\xFF 2022 - 2026");
    fontlib_SetCursorPosition(87, 139);
    fontlib_DrawString("RoccoLox Programs,");
    fontlib_SetCursorPosition(87, 151);
    fontlib_DrawString("TIny_Hacker.");

    asm_spi_EndFrame();

    while (kb_AnyKey());

    while (!kb_AnyKey());
}

static bool settings_ThemeCallback(struct menu_t *menu) {
    if (kb_IsDown(kb_KeyEnter) || kb_IsDown(kb_Key2nd)) {
        studioPreferences.theme = !menu->option;
    }

    return !kb_IsDown(kb_KeyRight);
}

static bool settings_HighlightCallback(struct menu_t *menu) {
    if (kb_IsDown(kb_KeyEnter) || kb_IsDown(kb_Key2nd)) {
        studioPreferences.highlighting = !menu->option;
    }

    return !kb_IsDown(kb_KeyRight);
}

static bool settings_Callback(struct menu_t *menu) {
    if (kb_IsDown(kb_KeyLeft)) {
        return false;
    }

    switch (menu->option) {
        case 0: { // Themes
            const char *options[2] = {"Dark", "Light"};

            struct menu_t theme = {
                .option = !(studioPreferences.theme),
                .totalOptions = 2,
                .options = options,
                .callback = settings_ThemeCallback,
            };

            menu_Open(158, 151, 47, &theme, kb_KeyClear);

            if (studioPreferences.theme) {
                gfx_SetPalette(darkPalette, sizeof_darkPalette, 0);
            } else {
                gfx_SetPalette(lightPalette, sizeof_lightPalette, 0);
            }

            break;
        }
        case 1: { // Highlighting
            const char *options[2] = {"On", "Off"};

            struct menu_t theme = {
                .option = !(studioPreferences.theme),
                .totalOptions = 2,
                .options = options,
                .callback = settings_HighlightCallback,
            };

            menu_Open(172, 168, 33, &theme, kb_KeyClear);
            break;
        }
        case 2: // About
            if (!kb_IsDown(kb_KeyRight)) { // Don't open with the right arrow like the other menus
                menu_About();
                return true;
            } else {
                return false;
            }

            break;
    }

    edit_RedrawEditor();
    return false;
}

void settings_Open(void) {
    const char *options[3] = {"Themes       \xfe", "Highlighting \xfe", "About"}; // \xfe is a right arrow icon

    struct menu_t menu = {
        .option = 0,
        .totalOptions = 3,
        .options = options,
        .callback = settings_Callback,
    };

    asm_spi_BeginFrame();
    ui_DrawUIMain(5);
    asm_spi_EndFrame();
    menu_Open(203, 168, 107, &menu, kb_KeyGraph);

    if (kb_IsDown(kb_KeyGraph)) { // Ensure the menu doesn't get opened again immediately
        asm_spi_BeginFrame();
        ui_DrawUIMain(5);
        asm_spi_EndFrame();
    }
}
