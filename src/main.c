/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - main.c
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * Last Build: September 29, 2026
 * Version: 0.0.0
 * 
 * --------------------------------------
**/

#include "gfx/gfx.h"
#include "font/fontCherryTI.h"
#include "defines.h"
#include "edit.h"
#include "menu.h"
#include "ui.h"
#include "utility.h"
#include "asm/files.h"
#include "asm/spi.h"

#include <fileioc.h>
#include <graphx.h>
#include <keypadc.h>

struct preferences_t studioPreferences;
struct context_t studioContext = {
    .fileIsOpen = false,
    .fileIsSaved = true,
    .charOfs = 0,
    .lineStart = 0,
    .newlineStart = 0,
    .totalLines = 0,
    .newlineCount = 0,
    .inputMode = INPUT_DEFAULT,
};

int main(void) {
    util_ReadPrefs();

    fontlib_SetFont(fontCherryTI, 0);
    fontlib_SetForegroundColor(TEXT_DEFAULT);
    fontlib_SetNewlineOptions(1);
    fontlib_SetFirstPrintableCodePoint(1);
    fontlib_SetNewlineCode(0xD6);
    fontlib_SetTransparency(true);

    asm_spi_SetupSPI();
    gfx_Begin();

    if (studioPreferences.theme) {
        gfx_SetPalette(darkPalette, sizeof_darkPalette, 0);
    } else {
        gfx_SetPalette(lightPalette, sizeof_lightPalette, 0);
    }

    edit_RedrawEditor();

    while (kb_AnyKey());

    while (!kb_IsDown(kb_KeyClear)) {
        kb_Scan();

        if (kb_IsDown(kb_KeyYequ)) {
            file_Open();
            edit_RedrawEditor();
        } else if (kb_IsDown(kb_KeyWindow)) {
            while (kb_AnyKey());
        } else if (kb_IsDown(kb_KeyZoom)) {
            goto_Open();
            edit_RedrawEditor();
        } else if (kb_IsDown(kb_KeyTrace)) {
            // char insert = menu_Chars();

            if (studioContext.fileSize < MAX_FILE_SIZE && studioContext.fileIsOpen) {
                // util_InsertChar(insert);
            }

            edit_RedrawEditor();
            while (kb_AnyKey());
        } else if (kb_IsDown(kb_KeyGraph)) {
            settings_Open();
            edit_RedrawEditor();
            while (kb_AnyKey());
        }

        if (studioContext.fileIsOpen) {
            edit_OpenEditor();
            studioContext.fileIsOpen = false;
            studioContext.fileIsSaved = true;
            studioContext.lineStart = 0;
            studioContext.newlineStart = 0;
            studioContext.totalLines = 0;
            studioContext.newlineCount = 0;
            edit_RedrawEditor();
            while (kb_AnyKey());
        }
    }

    asm_spi_EndFrame();
    gfx_End();

    util_WritePrefs();

    return 0;
}
