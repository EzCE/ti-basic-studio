/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - file.c
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#include "menu.h"
#include "edit.h"
#include "utility.h"
#include "ui.h"
#include "asm/files.h"
#include "asm/spi.h"
#include "gfx/gfx.h"

#include <graphx.h>
#include <fileioc.h>
#include <fontlibc.h>
#include <time.h>

static void menu_FileNew(void) {
    while (kb_AnyKey());
    asm_spi_BeginFrame();
    gfx_SetColor(OUTLINE);
    gfx_FillRectangle_NoClip(123, 95, 64, 32);
    gfx_SetColor(BACKGROUND);
    gfx_FillRectangle_NoClip(125, 111, 60, 14);

    fontlib_SetForegroundColor(TEXT_DEFAULT);
    fontlib_SetCursorPosition(127, 97);
    fontlib_DrawString("New file");
    asm_spi_EndFrame();

    char *newFile = util_StringInputBox(126, 112, 9, INPUT_UPPERCASE, kb_KeyClear);

    if (newFile != NULL) {
        if (asm_files_CheckFileExists(newFile, OS_TYPE_APPVAR)) {
            asm_spi_BeginFrame();
            gfx_SetColor(OUTLINE);
            gfx_FillRectangle_NoClip(82, 82, 146, 60);
            gfx_SetColor(BACKGROUND);
            gfx_FillRectangle_NoClip(84, 122, 142, 18);
            fontlib_SetForegroundColor(TEXT_DEFAULT);
            fontlib_SetCursorPosition(85, 84);
            fontlib_DrawString("A file aready exists");
            fontlib_SetCursorPosition(104, 96);
            fontlib_DrawString("with that name.");
            fontlib_SetCursorPosition(110, 108);
            fontlib_DrawString("Overwrite it?");
            asm_spi_EndFrame();

            if(!menu_YesNo(85, 123, 69)) {
                return; // Don't make the file
            }

            ti_DeleteVar(newFile, OS_TYPE_APPVAR);
        }

        uint8_t file = ti_Open(newFile, "w");
        uint16_t header = 0x7AEF;
        ti_Write(&header, 2, 1, file);
        ti_Close(file);

        if (!util_OpenFile(newFile)) {
            struct error_t error = {0, ERROR_NO_MEM};
            menu_Error(error);
        }
    }
}

static void menu_FileOpenRedraw(unsigned int totalLines, unsigned int fileCount, unsigned int fileStartLoc, uint8_t fileSelected, uint8_t rowsPerScreen, uint8_t boxY, uint8_t boxHeight) {
    char *fileNames = (char *)os_PixelShadow;

    if (!fileCount) {
        gfx_SetColor(BACKGROUND);
        gfx_FillRectangle_NoClip(86, 117, 138, 18);

        gfx_SetColor(OUTLINE);
        gfx_Rectangle_NoClip(84, 115, 142, 22);
        gfx_Rectangle_NoClip(85, 116, 140, 20);

        fontlib_SetForegroundColor(TEXT_DEFAULT);
        fontlib_SetCursorPosition(106, 120);
        fontlib_DrawString("No files found");
    } else {
        gfx_SetColor(BACKGROUND);
        gfx_FillRectangle_NoClip(86, boxY + 16, 128, boxHeight - 18);

        gfx_SetColor(OUTLINE);
        gfx_FillRectangle_NoClip(87 + fileSelected % 2 * 64, boxY + 17 + fileSelected / 2 * 17, 62, 16); // Cursor over selected item in menu

        unsigned int fileNameDrawing = fileStartLoc * 9; 

        for (uint8_t drawRow = 0; drawRow < rowsPerScreen; drawRow++) {
            fontlib_SetCursorPosition(90, boxY + 19 + drawRow * 17);
            fontlib_DrawString(&fileNames[fileNameDrawing]);
            fileNameDrawing += 9;

            if (fileNameDrawing == fileCount * 9) {
                break;
            }

            fontlib_SetCursorPosition(154, boxY + 19 + drawRow * 17);
            fontlib_DrawString(&fileNames[fileNameDrawing]);
            fileNameDrawing += 9;
        }

        ui_DrawScrollbar(216, boxY + 16, boxHeight - 18, totalLines, fileStartLoc / 2, rowsPerScreen);
    }
}

static void menu_FileOpen(unsigned int fileCount) {
    char *fileNames = (char *)os_PixelShadow;
    while (kb_AnyKey());

    unsigned int rowsPerScreen = (fileCount + 1) / 2;

    if (rowsPerScreen > 8) {
        rowsPerScreen = 8;
    }

    uint8_t boxY = 101 - rowsPerScreen * 17 / 2;
    uint8_t boxHeight =  19 + rowsPerScreen * 17;

    unsigned int fileStartLoc = 0;
    unsigned int fileSelected = 0;

    asm_spi_BeginFrame();
    gfx_SetColor(OUTLINE);
    gfx_Rectangle_NoClip(84, boxY, 142, boxHeight);
    gfx_Rectangle_NoClip(85, boxY + 1, 140, boxHeight - 2);
    gfx_Rectangle_NoClip(214, boxY + 16, 2, boxHeight - 18);
    gfx_FillRectangle_NoClip(86, boxY + 2, 138, 14);
    fontlib_SetCursorPosition(122, boxY + 2);
    fontlib_DrawString("Open file");

    menu_FileOpenRedraw((fileCount + 1) / 2, fileCount, 0, 0, rowsPerScreen, boxY, boxHeight);

    asm_spi_EndFrame();

    bool keyPressed = false;
    clock_t clockOffset = clock();

    unsigned int bottomItem = fileCount + fileCount % 2;

    while (!kb_IsDown(kb_KeyClear) && !kb_IsDown(kb_Key2nd) && !kb_IsDown(kb_KeyEnter)) {
        kb_Scan();

        if (!kb_AnyKey()) {
            keyPressed = false;
            clockOffset = clock();
        }

        if (kb_Data[7] && (!keyPressed || clock() - clockOffset > CLOCKS_PER_SEC / 16) && fileCount) {
            if (kb_IsDown(kb_KeyUp)) {
                if (fileSelected < 2) {
                    if (fileStartLoc) {
                        fileStartLoc -= 2;
                    } else {
                        fileStartLoc = (bottomItem - rowsPerScreen * 2);
                        fileSelected += rowsPerScreen * 2 - 2; 

                        if (fileStartLoc + fileSelected + 1 > fileCount) {
                            fileSelected -= 2;
                        }
                    }
                } else {
                    fileSelected -= 2;
                }
            } else if (kb_IsDown(kb_KeyDown)) {
                if (fileSelected + 3 > rowsPerScreen * 2) {
                    if (fileStartLoc < bottomItem - rowsPerScreen * 2) {
                        fileStartLoc += 2;
                    } else if (fileStartLoc + fileSelected + 2 >= fileCount) {
                        fileStartLoc = 0;
                        fileSelected -= rowsPerScreen * 2 - 2;
                    }
                } else if (fileStartLoc + fileSelected + 1 == fileCount - 1) {
                    fileSelected++;
                } else {
                    fileSelected += 2;
                }
            }

            if (kb_IsDown(kb_KeyLeft)  && fileCount > 1) {
                if (fileSelected) {
                    fileSelected--;
                } else {
                    if (fileStartLoc) {
                        fileSelected = 1;
                        fileStartLoc -= 2;
                    } else {
                        fileStartLoc = bottomItem - rowsPerScreen * 2;
                        fileSelected = fileCount - fileStartLoc - 1;
                    }
                }
            } else if (kb_IsDown(kb_KeyRight) && fileCount > 1) {
                if (fileStartLoc + fileSelected + 1 == fileCount && fileSelected == rowsPerScreen * 2 - 2) {
                    fileSelected--;
                } else if (fileSelected + 2 > rowsPerScreen * 2) {
                    if (fileStartLoc + fileSelected + 1 != fileCount) {
                        fileStartLoc += 2;
                        fileSelected = rowsPerScreen * 2 - 2;
                    } else {
                        fileStartLoc = 0;
                        fileSelected = 0;
                    }
                } else {
                    fileSelected++;
                }
            }

            asm_spi_BeginFrame();
            menu_FileOpenRedraw((fileCount + 1) / 2, fileCount, fileStartLoc, fileSelected, rowsPerScreen, boxY, boxHeight);
            asm_spi_EndFrame();

            util_WaitBeforeKeypress(&clockOffset, &keyPressed);
        }
    }

    if (kb_IsDown(kb_KeyClear) || !fileCount) {
        while (kb_AnyKey());
        return; // Return early
    }

    if (!util_OpenFile(&fileNames[(fileStartLoc + fileSelected) * 9])) {
        asm_spi_BeginFrame();
        gfx_ZeroScreen();
        ui_DrawUIMain(0);

        if (studioContext.fileIsOpen) {
            ui_UpdateText(UPDATE_ALL);
            ui_DrawCursor(true, false);
        } else {
            ui_NoFile();
        }

        struct error_t error = {0, ERROR_NO_MEM};
        menu_Error(error);
        asm_spi_EndFrame();
    }
}

static bool menu_FileCallback(struct menu_t *menu) {
    if (kb_IsDown(kb_KeyLeft) || kb_IsDown(kb_KeyRight)) {
        return false;
    }

    switch (menu->option) {
        case 0: // New file
            if (studioContext.fileIsSaved || menu_Warning(WARNING_UNSAVED)) {
                edit_RedrawEditor();
                menu_FileNew();
            }

            break;
        case 1: { // Open file
            if (studioContext.fileIsSaved || menu_Warning(WARNING_UNSAVED)) {
                edit_RedrawEditor();
                unsigned int fileCount = 0;
                util_GetFiles(&fileCount);
                menu_FileOpen(fileCount);
            }

            break;
        }
        case 2: // Save file
            if (!(studioContext.fileIsOpen)) {
                break;
            }

            if (!asm_files_WriteFile(studioContext.fileName, studioContext.fileSize)) {
                struct error_t error = {0, ERROR_NO_MEM};
                menu_Error(error);
            } else {
                studioContext.fileIsSaved = true;
            }

            break;
        default:
            break;
    }

    while (kb_AnyKey());
    return true;
}

void menu_File(void) {
    const char *options[3] = {"New file", "Open file", "Save file"};

    struct menu_t menu = {
        .option = 0,
        .totalOptions = 3,
        .options = options,
        .callback = menu_FileCallback,
    };

    asm_spi_BeginFrame();
    ui_DrawUIMain(1);
    asm_spi_EndFrame();

    while (kb_AnyKey()); // Wait for key to be released

    menu_Open(0, 168, 73, &menu, kb_KeyYequ);

    if (kb_IsDown(kb_KeyYequ)) {
        asm_spi_BeginFrame();
        ui_DrawUIMain(1);
        asm_spi_EndFrame();
    }

    while (kb_AnyKey());
}
