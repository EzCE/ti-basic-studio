/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - tools.c
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#include "menu.h"
#include "edit.h"
#include "ui.h"
#include "asm/misc.h"
#include "asm/spi.h"

static void menu_SpecialChars(void) {
    uint8_t *input = menu_TokensOpen(&menuChars);

    if (studioContext.fileIsOpen && studioContext.fileSize < MAX_FILE_SIZE && input != NULL) {
        edit_InsertTok(input, asm_misc_GetTokSize(input));
    }
}

static bool tools_Callback(struct menu_t *menu) {
    if (kb_IsDown(kb_KeyLeft)) {
        return false;
    }

    switch (menu->option) {
        case 0: // Special chars
            if (!kb_IsDown(kb_KeyRight)) { // Don't open with the right arrow like the other menus
                menu_SpecialChars();
                return true;
            } else {
                return false;
            }

            break;
    }

    edit_RedrawEditor();
    return false;
}

void tools_Open(void) {
    const char *options[1] = {"Special chars"};

    struct menu_t menu = {
        .option = 0,
        .totalOptions = 1,
        .options = options,
        .callback = tools_Callback,
    };

    asm_spi_BeginFrame();
    ui_DrawUIMain(2);
    asm_spi_EndFrame();
    menu_Open(63, 202, 103, &menu, kb_KeyWindow);

    if (kb_IsDown(kb_KeyWindow)) { // Ensure the menu doesn't get opened again immediately
        asm_spi_BeginFrame();
        ui_DrawUIMain(2);
        asm_spi_EndFrame();
    }
}
