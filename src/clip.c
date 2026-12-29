/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - clip.c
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

#include <string.h>

static void clip_Copy(uint8_t *start, uint8_t *end) {
    if (start == NULL || end == NULL) {
        return;
    }

    if (end < start) {
        uint8_t *tmp = start;
        start = end;
        end = tmp;
    }

    uint8_t *copyDst = CLIPBOARD_BUFFER + 2;
    uint16_t copiedSize = 0;

    while (start < end) {
        uint8_t tokSize = asm_misc_GetTokSize(start);

        if (copiedSize + tokSize > MAX_CLIPBOARD_SIZE) {
            break;
        }

        memcpy(copyDst, start, tokSize);

        start += tokSize;
        copyDst += tokSize;
        copiedSize += tokSize;
    }

    *(uint16_t *)CLIPBOARD_BUFFER = copiedSize;
}

static void clip_Paste(void) {
    uint16_t clipboardSize = *(uint16_t *)CLIPBOARD_BUFFER;

    if (clipboardSize == 0 || clipboardSize > MAX_CLIPBOARD_SIZE) {
        return;
    }

    edit_InsertTokString(CLIPBOARD_BUFFER + 2, clipboardSize);
}

static bool clip_Callback(struct menu_t *menu) {
    if (kb_IsDown(kb_KeyLeft) || kb_IsDown(kb_KeyRight) || !studioContext.fileIsOpen) {
        return false;
    }

    uint8_t *start = studioContext.selectionStart < studioContext.selectionEnd ? studioContext.selectionStart : studioContext.selectionEnd;
    uint8_t *end = studioContext.selectionEnd > studioContext.selectionStart ? studioContext.selectionEnd : studioContext.selectionStart;

    switch (menu->option) {
        case 0: // Select
            studioContext.selectionActive = !studioContext.selectionActive;
            studioContext.selectionStart = studioContext.cursorPtr;
            studioContext.selectionEnd = studioContext.cursorPtr;
            while (kb_AnyKey());
            return true;
        case 1: // Cut
            if (studioContext.selectionActive) {
                studioContext.fileIsSaved = false;
                clip_Copy(start, end);
                edit_DeleteTokString(start, end - start);
                studioContext.selectionActive = false;
                return true;
            } else {
                return false;
            }
        case 2: // Copy
            if (studioContext.selectionActive) {
                clip_Copy(start, end);
                studioContext.selectionActive = false;
                return true;
            } else {
                return false;
            }
        case 3: // Paste
            studioContext.fileIsSaved = false;
            clip_Paste();
            return true;
        default:
            break;
    }

    edit_RedrawEditor();
    return false;
}

void clip_Open(void) {
    const char *options[4] = {"Select", "Cut", "Copy", "Paste"};

    struct menu_t menu = {
        .option = 0,
        .totalOptions = 4,
        .options = options,
        .callback = clip_Callback,
    };

    asm_spi_BeginFrame();
    ui_DrawUIMain(4);
    asm_spi_EndFrame();
    menu_Open(191, 151, 66, &menu, kb_KeyTrace);

    if (kb_IsDown(kb_KeyTrace)) { // Ensure the menu doesn't get opened again immediately
        asm_spi_BeginFrame();
        ui_DrawUIMain(4);
        asm_spi_EndFrame();
    }
}
