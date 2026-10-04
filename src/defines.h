/**
 * --------------------------------------
 *
 * TI-BASIC Studio Source Code - defines.h
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 *
 * --------------------------------------
**/

#ifndef DEFINES_H
#define DEFINES_H

#include <stdbool.h>
#include <stdint.h>
#include <ti/real.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief PixelShadow RAM location.
 *
 */
#define os_PixelShadow      ((uint8_t *)0xD031F6)

/**
 * @brief userMem RAM location.
 *
 */
#define os_userMem          ((uint8_t *)0xD1A881)

/**
 * @brief String for current token returned by Get_Tok_Strng.
 * 
 */
#define TOKEN_STRING        ((char *)os_OP3)

/**
 * Palette entries (Also used for token types when highlighting because why not, they're already here).
*/
#define BACKGROUND          0       /* Background color. */
#define OUTLINE             1       /* Outlines of dialog boxes, buttons, etc. */
#define CURSOR              2       /* Cursor color, also used for pressed buttons. */
#define TEXT_DEFAULT        3       /* Default text color. */
#define TEXT_LABEL          4       /* Text color for labels, prgmNAME, catalog functions. */
#define TEXT_CONTROL        5       /* Text color for control, some operators. */
#define TEXT_CONSTANT       6       /* Text color for constants. */
#define TEXT_NUMBER         7       /* Text color for numbers. */
#define TEXT_PARENTHESIS    8       /* Text color for parenthesis. */
#define TEXT_STRING         9       /* Text color for strings. */
#define TEXT_VARIABLE       10      /* Text color for variables. */

/**
 * Number types, used by the highlighting code.
*/
#define NUMBER_HEX      16          /* Hexadecimal number. */
#define NUMBER_DEC      10          /* Decimal number. */
#define NUMBER_OCT      8           /* Octal number. */
#define NUMBER_BIN      2           /* Binary number. */

/**
 * Suffix types.
*/
#define NO_SUFFIX       0           /* No suffix for the instruction. */
#define SUFFIX_SIS      1           /* Instruction has the SIS suffix. */
#define SUFFIX_SIL      2           /* Instruction has the SIL suffix. */
#define SUFFIX_LIS      3           /* Instruction has the LIS suffix. */
#define SUFFIX_LIL      4           /* Instruction has the LIL suffix. */

/**
 * GUI color themes.
*/
#define LIGHT_THEME         true    /* Light GUI color theme. */
#define DARK_THEME          false   /* Dark GUI color theme. */

/**
 * Text input modes.
*/
#define INPUT_DEFAULT   0           /* No keypad modifiers. */
#define INPUT_2ND       (1 << 0)    /* Keypad 2nd mode enabled. */
#define INPUT_ALPHA     (1 << 1)    /* Keypad alpha mode enabled. */
#define INPUT_LOWER     (1 << 2)    /* Keypad lowercase mode enabled. */
#define INPUT_ALOCK     (1 << 3)    /* Keypad alpha-lock mode enabled. */

/**
 * Keypad maps.
*/
#define KEYPAD_DEFAULT  0           /* Default keypad map. */
#define KEYPAD_2ND      1           /* 2nd keypad map. */
#define KEYPAD_UPPER    2           /* Uppercase alpha keypad map. */
#define KEYPAD_LOWER    3           /* Lowercase alpha keypad map. */

/**
 * Maximum file size. 65500 bytes to be safe.
*/
#define MAX_FILE_SIZE       65500

/**
 * Maximum symbol table size.
*/
#define MAX_SYMBOL_TABLE    11000

/**
 * Error codes used in the editor and assembler.
*/
#define ERROR_SUCCESS       0       /* The action was completed succesfully. */
#define ERROR_UNKNOWN       1       /* The action failed for an unknown reason. (Not sure if this will be used?) */
#define ERROR_NO_MEM        2       /* There is not enough memory to perform the requested action. */
#define ERROR_INVAL_NAME    3       /* The file name provided was invalid. */

/**
 * Warning codes used in the editor and assembler.
*/
#define WARNING_UNSAVED     0       /* The file contains unsaved changes. */
#define WARNING_EXISTS      1       /* A file with the same name already exists. */

/**
 * Pointer to the start of editable data in the edit buffer.
*/
#define EDIT_BUFFER         (uint8_t *)0xD52C00

/**
 * Pointer to the start of the symbol table.
*/
#define SYMBOL_TABLE        EDIT_BUFFER + MAX_FILE_SIZE + 128

/**
 * Pointer to the start of where the assembler puts its output. (Start of VRAM)
*/
#define OUTPUT              (uint8_t *)0xD40000

/**
 * Maximum number of bytes for a token. (Highlighting)
*/
#define MAX_TOK_LENGTH_HL   6

/**
 * Maximum number of bytes for a line. (Assembling)
*/
#define MAX_LINE_LENGTH_ASM 255

/**
 * Maximum length of input string for the util_StringInputBox function.
*/
#define MAX_INPUT_LENGTH    9

/**
 * Different modes for the ui_UpdateText function.
*/
#define UPDATE_ALL          0       /* Update all text currently on screen. */
#define UPDATE_TOP          1       /* Update only the top row of text on screen. */
#define UPDATE_BOTTOM       2       /* Update only the bottom row of text on screen. */

/**
 * Submenu types.
*/
#define MENU_TYPE_TOK       1       /* Submenu of tokens. */
#define MENU_TYPE_SUBMENU   2       /* Submenu of additional submenus. */
#define MENU_TYPE_PRGM      3       /* Submenu of programs. */
#define MENU_TYPE_LIST      4       /* Submenu of lists. */

/**
 * FindFiles types.
*/
#define FIND_TYPE_LISTS     0       /* Find all lists. */
#define FIND_TYPE_BASIC     1       /* Find all TI-BASIC programs. */
#define FIND_TYPE_PRGMS     2       /* Find all programs. */

/**
 * Editor preferences struct, saved in the AppVar.
*/
struct preferences_t {
    bool theme;                     /* Color theme used by the editor. */
    bool highlighting;              /* Whether syntax highlighting is enabled. */
};

/**
 * Editor context struct.
*/
struct context_t {
    bool fileIsSaved;               /* Whether the currently open file has been modified since it was last saved. */
    uint8_t inputMode;              /* Current text input mode (A, a, 1). */

    bool fileIsOpen;                /* Whether a file is currently open in the editor. */
    char fileName[9];               /* Name of currently opened file. */
    uint16_t fileSize;              /* Size of currently opened file. */
    unsigned int newlineCount;      /* Total number of newline characters in the currently opened file's data. */
    unsigned int totalLines;        /* Total number of lines, after calculating word-wrap. */

    uint8_t *pagePtr;               /* Start of data for the current page of the open file being displayed. */
    uint8_t *cursorPtr;             /* Pointer to the first byte of the token after the cursor. */
    uint8_t *eofPtr;                /* Pointer to the end of the currently opened file's data in the edit buffer. It points to the first byte after the data. */

    uint8_t charOfs;                /* Number of characters to skip when drawing the first token. */
    unsigned int newlineStart;      /* First line of the page, before word-wrap (using newline characters). */
    unsigned int lineStart;         /* First line of the page, after calculating word-wrap. */
    int8_t row;                     /* Current row of the editor selected by the cursor (0 - 13). */
    uint8_t column;                 /* Current column of the editor selected by the cursor. */
};

/** 
 * Menu context information.
 */
struct menu_t {
    uint8_t totalOptions;                                   /* Total number of options for the menu. */
    uint8_t option;                                         /* Option currently selected in the menu. */
    const char **options;                                   /* Array of option names. */
    bool (*callback)(struct menu_t *menu);                  /* Menu callback function. */
};

/**
 * Opcode struct which holds the size and bytes associated with an opcode.
*/
struct opcode_t {
    uint8_t size;
    void *data;
};

extern struct preferences_t studioPreferences;
extern struct context_t studioContext;

#ifdef __cplusplus
}
#endif

#endif
