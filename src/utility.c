/**
 * --------------------------------------
 *
 * TI-BASIC Studio Source Code - utility.c
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 *
 * --------------------------------------
**/

#include "defines.h"
#include "edit.h"
#include "ui.h"
#include "utility.h"
#include "asm/files.h"
#include "asm/misc.h"
#include "asm/spi.h"

#include <fileioc.h>
#include <fontlibc.h>
#include <graphx.h>
#include <lcddrvce.h>
#include <math.h>
#include <string.h>
#include <ti/tokens.h>

static void util_SetDefaults(void) {
    studioPreferences.theme = LIGHT_THEME;
    studioPreferences.highlighting = true;
}

void util_ReadPrefs(void) {
    uint8_t appvar = ti_Open("TIStudio", "r");

    if (appvar) {
        ti_Read(&studioPreferences, sizeof(struct preferences_t), 1, appvar);
    } else {
        util_SetDefaults();
    }

    ti_Close(appvar);
}

void util_WritePrefs(void) {
    uint8_t appvar = ti_Open("TIStudio", "w");

    ti_Write(&studioPreferences, sizeof(struct preferences_t), 1, appvar);
    ti_SetArchiveStatus(true, appvar);
}

void util_GetFiles(unsigned int *fileCount) {
    asm_misc_SortVAT();
    *fileCount = asm_files_FindFiles(FIND_TYPE_BASIC);
}

char *util_StringInputBox(unsigned int x, uint8_t y, uint8_t stringLength, uint8_t inputMode, kb_lkey_t exitKey) {
    if (stringLength > MAX_INPUT_LENGTH) {
        return NULL;
    }

    bool keyPressed = false;
    bool cursorActive = true;
    uint8_t currentOffset = 0;
    uint8_t charCount = 0;

    clock_t clockOffset = clock();

    static char input[MAX_INPUT_LENGTH + 1];
    memset(input, 0, MAX_INPUT_LENGTH + 1);

    ui_DrawInputModeGlyph(inputMode);

    while (kb_AnyKey());

    while (!kb_IsDown(kb_KeyClear) && !kb_IsDown(exitKey)) {
        kb_Scan();

        if (!kb_AnyKey() && keyPressed) {
            keyPressed = false;
            clockOffset = clock();
        }

        if (kb_AnyKey() && (!keyPressed || clock() - clockOffset > CLOCKS_PER_SEC / 16)) {
            clockOffset = clock();
            cursorActive = true;

            gfx_SetColor(BACKGROUND);
            gfx_FillRectangle_NoClip(x, y, charCount * 7 + 2, 12);

            if (kb_IsDown(kb_KeyClear) || kb_IsDown(exitKey)) {
                break;
            } else if ((kb_IsDown(kb_KeyEnter)) && charCount != 0) {
                break;
            } else if (kb_IsDown(kb_KeyLeft)) {
                if (currentOffset) {
                    currentOffset--;
                }
            } else if (kb_IsDown(kb_KeyRight)) {
                if (currentOffset < charCount) {
                    currentOffset++;
                }
            } else if (kb_IsDown(kb_KeyUp)) {
                currentOffset = 0;
            } else if (kb_IsDown(kb_KeyDown)) {
                currentOffset = charCount;
            } else if (kb_IsDown(kb_KeyMode)) { // Backspace
                if (currentOffset && charCount) {
                    for (uint8_t i = currentOffset; input[i - 1] != '\0'; i++) {
                        input[i - 1] = input[i];
                    }

                    charCount--;
                    currentOffset--;
                }
            } else if (kb_IsDown(kb_KeyDel)) {
                if (currentOffset < charCount && charCount) {
                    for (uint8_t i = currentOffset; input[i] != '\0'; i++) {
                        input[i] = input[i + 1];
                    }

                    charCount--;
                }
            } else if (kb_IsDown(kb_Key2nd)) {
                inputMode ^= INPUT_2ND;
                while (kb_AnyKey());
            } else if (kb_IsDown(kb_KeyAlpha)) {
                if (inputMode & INPUT_2ND) {
                    inputMode |= INPUT_ALOCK;
                    inputMode |= INPUT_ALPHA;
                    inputMode &= ~INPUT_2ND;
                } else if (inputMode & INPUT_ALPHA) {
                    if (inputMode & INPUT_LOWER) {
                        inputMode = INPUT_DEFAULT;
                    } else {
                        inputMode |= INPUT_LOWER;
                    }
                } else {
                    inputMode |= INPUT_ALPHA;
                }
                while (kb_AnyKey());
            } else if (charCount < stringLength - 1) {
                if (!keyPressed) {
                    asm_misc_TokToString(util_GetTokFromKey(&inputMode));
                }

                if ((TOKEN_STRING[1] == '\0') && ((TOKEN_STRING[0] >= 'A' && TOKEN_STRING[0] <= 'Z') || (TOKEN_STRING[0] >= '0' && TOKEN_STRING[0] <= '9') || TOKEN_STRING[0] == '\x5B')) {
                    for (uint8_t i = stringLength - 1; i != currentOffset; i--) {
                        input[i] = input[i - 1];
                    }

                    input[currentOffset] = TOKEN_STRING[0];
                    charCount++;
                    currentOffset++;
                }
            }

            asm_spi_BeginFrame();
            gfx_SetColor(CURSOR);
            gfx_FillRectangle_NoClip(x + (currentOffset * 7), y, 2, 12); // Draw new cursor
            fontlib_SetCursorPosition(x + 1, y);
            fontlib_DrawString(input);
            ui_DrawInputModeGlyph(inputMode);
            asm_spi_EndFrame();

            util_WaitBeforeKeypress(&clockOffset, &keyPressed);
        }

        if (!keyPressed && clock() - clockOffset > CLOCKS_PER_SEC / 3) {
            if (cursorActive) {
                gfx_SetColor(CURSOR);
            } else {
                gfx_SetColor(BACKGROUND);
            }

            gfx_FillRectangle_NoClip(x + (currentOffset * 7), y, 2, 12);

            cursorActive = !cursorActive;
            clockOffset = clock();

            asm_spi_EndFrame();
        }
    }

    if (kb_IsDown(kb_KeyEnter)) {
        return input;
    }

    if (kb_IsDown(kb_KeyClear)) {
        while (kb_AnyKey());
    }

    return NULL;
}

void util_WaitBeforeKeypress(clock_t *clockOffset, bool *keyPressed) {
    if (!(*keyPressed)) {
        while ((clock() - *clockOffset < CLOCKS_PER_SEC / 3) && kb_AnyKey()) {
            kb_Scan();
        }
    }

    *keyPressed = true;
    *clockOffset = clock();
}

bool util_OpenFile(char *fileName) {
    if (asm_files_ReadFile(fileName)) {
        strcpy(studioContext.fileName, fileName);
        studioContext.fileIsOpen = true;
        studioContext.fileIsSaved = true;

        uint8_t file = ti_OpenVar(studioContext.fileName, "r", OS_TYPE_PRGM);
        studioContext.fileSize = ti_GetSize(file);
        ti_Close(file);

        studioContext.pagePtr = EDIT_BUFFER;
        studioContext.cursorPtr = studioContext.pagePtr;
        studioContext.eofPtr = EDIT_BUFFER + studioContext.fileSize;

        studioContext.charOfs = 0;
        studioContext.lineStart = 0;
        studioContext.newlineStart = 0;
        studioContext.row = 0;
        studioContext.column = 0;

        asm_files_CountLines(&(studioContext.newlineCount), &(studioContext.totalLines), studioContext.eofPtr);

        return true;
    }

    return false;
}

uint8_t *util_GetTokFromKey(uint8_t *inputMode) {
    uint8_t keyMap = KEYPAD_DEFAULT;

    if (*inputMode & INPUT_2ND) {
        keyMap = KEYPAD_2ND;
    } else if (*inputMode & INPUT_ALPHA) {
        if (*inputMode & INPUT_LOWER) {
            keyMap = KEYPAD_LOWER;
        } else {
            keyMap = KEYPAD_UPPER;
        }
    }

    uint8_t *input = asm_misc_GetTokFromKey(keyMap);

    if (input != NULL && *(unsigned int *)input) {
        *inputMode = util_GetNextInputMode(*inputMode);
    }

    return input;
}

uint8_t util_GetNextInputMode(uint8_t inputMode) {
    if (inputMode & INPUT_2ND) {
        inputMode &= ~INPUT_2ND;
    } else if ((inputMode & INPUT_ALPHA) && !(inputMode & INPUT_ALOCK)) {
        inputMode &= ~(INPUT_ALPHA | INPUT_LOWER);
    }

    return inputMode;
}

uint8_t util_GetTokColor(uint8_t *tok) {
    if ((*tok >= OS_TOK_IF && *tok <= OS_TOK_DS_LESS_THAN) ||
        (*tok == OS_TOK_OR || *tok == OS_TOK_XOR || *tok == OS_TOK_AND || *tok == OS_TOK_NOT)) {

        return TEXT_CONTROL;
    }

    if (*tok >= OS_TOK_0 && *tok <= OS_TOK_EXP_10) {
        return TEXT_NUMBER;
    }

    if ((*tok >= OS_TOK_A && *tok <= OS_TOK_THETA) ||
        *tok == OS_TOK_ANS ||
        (*tok >= OS_TOK_MATRIX && *tok <= OS_TOK_EQU) ||
        (*tok >= OS_TOK_PIC && *tok <= OS_TOK_SYS) ||
        *tok == OS_TOK_STR) {

        return TEXT_VARIABLE;
    }

    if (*tok == OS_TOK_PI || *tok == OS_TOK_IMAGINARY || *tok == OS_TOK_BOXPLOT ||
        (*tok >= OS_TOK_HISTOGRAM && *tok <= OS_TOK_SCATTER)) {

        return TEXT_CONSTANT;
    }

    if ((*tok == OS_TOK_GRAPH) ||
        (*tok >= OS_TOK_TO_DMS && *tok <= OS_TOK_TO_FRAC) ||
        (*tok >= OS_TOK_ROUND && *tok <= OS_TOK_FMAX) ||
        (*tok == OS_TOK_CUBIC_REG) ||
        (*tok == OS_TOK_QUART_REG) ||
        (*tok >= OS_TOK_RADIAN && *tok <= OS_TOK_FLOAT) ||
        (*tok >= OS_TOK_FIX && *tok <= OS_TOK_DEPEND_ASK) ||
        (*tok >= OS_TOK_TRACE && *tok <= OS_TOK_GETKEY) ||
        (*tok >= OS_TOK_INT && *tok <= OS_TOK_INV_TANH && *tok != OS_TOK_2BYTE) ||
        (*tok >= OS_TOK_INPUT && *tok <= OS_TOK_PLOTS_OFF) ||
        (*tok >= OS_TOK_PLOT_1 && *tok <= OS_TOK_PLOT_3) ||
        (*tok >= OS_TOK_POWER && *tok <= OS_TOK_CLR_TABLE) ||
        (*tok == OS_TOK_LIN_REG_AX_B)) {

        return TEXT_LABEL;
    }

    if (*tok == OS_TOK_2BYTE) {
        tok++;

        if (*tok == OS_TOK_GRAPH_STYLE ||
            *tok == OS_TOK_DELVAR) {

            return TEXT_CONTROL;
        }

        if (*tok == OS_TOK_CONST_E || *tok == OS_TOK_MODBOXPLOT || *tok == OS_TOK_NORMPROBPLOT) {
            return TEXT_CONSTANT;
        }

        if (*tok >= OS_TOK_A_ACUTE && *tok != OS_TOK_GARBAGE_COLLECT) {
            return TEXT_DEFAULT;
        }

        return TEXT_LABEL;
    }

    if (*tok == OS_TOK_2BYTE_EXT) {
        tok++;

        if (*tok == OS_TOK_OPEN_LIB ||
            *tok == OS_TOK_EXEC_LIB ||
            *tok == OS_TOK_GRAPH_COLOR ||
            *tok == OS_TOK_WAIT) {

            return TEXT_CONTROL;
        }

        if (*tok >= OS_TOK_IMAGE_1 && *tok <= OS_TOK_IMAGE_0) {
            return TEXT_VARIABLE;
        }

        if ((*tok >= OS_TOK_BLUE && *tok <= OS_TOK_DARKGREY) ||
            (*tok >= OS_TOK_LEFT && *tok <= OS_TOK_RIGHT)) {

            return TEXT_CONSTANT;
        }

        if ((*tok >= OS_TOK_MATHPRINTBOX && *tok < OS_TOK_SWAP_IMPROPER) ||
            (*tok >= OS_TOK_QUARTILES_SETTING && *tok <= OS_TOK_W_N_ADD_1) ||
            (*tok >= OS_TOK_EXECUTE_PROGRAM && *tok <= OS_TOK_QUIT_EDITOR)) {
            return TEXT_DEFAULT;
        }

        return TEXT_LABEL;
    }

    return TEXT_DEFAULT;
}

uint8_t *util_SeekTok(uint8_t *t, uint16_t seek) {
    for (; seek; seek--) {
        t += asm_misc_GetTokSize(t);
    }

    return t;
}

unsigned int util_GetTokStringLength(uint8_t *str) {
    unsigned int size = 0;

    while (*str != '\0') {
        uint8_t tokSize = asm_misc_GetTokSize(str);
        str += tokSize;
        size += tokSize;
    }

    return size;
}

void util_GotoLine(int targetLine) {
    if (targetLine < 0) {
        targetLine = 0;
    } else if ((unsigned int)targetLine >= studioContext.newlineCount) {
        targetLine = studioContext.newlineCount - 1;
    }

    while ((int)studioContext.newlineStart > targetLine - 1) {
        int charCount = 0;

        do {
            if (*studioContext.pagePtr != OS_TOK_NEWLINE) {
                charCount += asm_misc_TokToString(studioContext.pagePtr);
            }

            if (studioContext.pagePtr != EDIT_BUFFER) {
                studioContext.pagePtr -= asm_misc_GetPrevTokSize(studioContext.pagePtr);
            } else {
                break;
            }
        } while (studioContext.pagePtr >= EDIT_BUFFER && *studioContext.pagePtr != OS_TOK_NEWLINE);

        if (charCount) {
            studioContext.lineStart -= ceil(charCount / 38.0);
        } else {
            studioContext.lineStart -= 1;
        }

        if (studioContext.pagePtr == EDIT_BUFFER) break;
        studioContext.newlineStart -= 1;
    }

    while (studioContext.newlineStart < (unsigned int)targetLine) {
        studioContext.charOfs = edit_NextLine(&(studioContext.pagePtr), studioContext.charOfs);
        studioContext.lineStart += 1;

        if (*(studioContext.pagePtr - 1) == OS_TOK_NEWLINE) {
            studioContext.newlineStart += 1;
        }
    }

    if (studioContext.newlineStart == 0) studioContext.lineStart = 0;

    studioContext.cursorPtr = studioContext.pagePtr;
    studioContext.column = 0;
    studioContext.row = 0;
    studioContext.charOfs = 0;
}
