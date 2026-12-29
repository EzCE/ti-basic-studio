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
enum {
    BACKGROUND,         /* Background color. */
    OUTLINE,            /* Outlines of dialog boxes, buttons, etc. */
    CURSOR,             /* Cursor color, also used for pressed buttons. */
    SELECTED,           /* Selection highlight color. */
    TEXT_DEFAULT,       /* Default text color. */
    TEXT_LABEL,         /* Text color for labels, prgmNAME, catalog functions. */
    TEXT_CONTROL,       /* Text color for control, some operators. */
    TEXT_CONSTANT,      /* Text color for constants. */
    TEXT_NUMBER,        /* Text color for numbers. */
    TEXT_PARENTHESIS,   /* Text color for parenthesis. */
    TEXT_STRING,        /* Text color for strings. */
    TEXT_VARIABLE,      /* Text color for variables. */
    TEXT_BRACE_1,       /* First text color for braces. */
    TEXT_BRACE_2,       /* Second text color for braces. */
    TEXT_BRACE_3,       /* Third text color for braces. */
    TEXT_ERROR,         /* Text color for errors. */
};

/**
 * Types of braces for highlighting.
 */
enum {
    BRACE_PAREN,        /* Parentheses. */
    BRACE_CURLY,        /* Curly braces. */
    BRACE_SQUARE,       /* Square bracket. */
};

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
enum {
    KEYPAD_DEFAULT,     /* Default keypad map. */
    KEYPAD_2ND,         /* 2nd keypad map. */
    KEYPAD_UPPER,       /* Uppercase alpha keypad map. */
    KEYPAD_LOWER,       /* Lowercase alpha keypad map. */
};

/**
 * Maximum file size. 65500 bytes to be safe.
 */
#define MAX_FILE_SIZE       65500

/**
 * Maximum copied/cut data size.
 */
#define MAX_CLIPBOARD_SIZE  10000

/**
 * Error codes used in the editor and assembler.
 */
enum {
    ERROR_SUCCESS,      /* The action was completed succesfully. */
    ERROR_UNKNOWN,      /* The action failed for an unknown reason. (Not sure if this will be used?) */
    ERROR_NO_MEM,       /* There is not enough memory to perform the requested action. */
    ERROR_INVAL_NAME,   /* The file name provided was invalid. */
};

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
 * Pointer to the start of the clipboard buffer.
 */
#define CLIPBOARD_BUFFER    (EDIT_BUFFER + MAX_FILE_SIZE)

#define MAX_ROW             13

/**
 * Maximum length of input string for the util_StringInputBox function.
 */
#define MAX_INPUT_LENGTH    9

/**
 * Submenu types.
 */
enum {
    MENU_TYPE_TOK = 1,  /* Submenu of tokens. */
    MENU_TYPE_SUBMENU,  /* Submenu of additional submenus. */
    MENU_TYPE_PRGM,     /* Submenu of programs. */
    MENU_TYPE_LIST,     /* Submenu of lists. */
};

/**
 * FindFiles types.
 */
enum {
    FIND_TYPE_LISTS,    /* Find all lists. */
    FIND_TYPE_BASIC,    /* Find all TI-BASIC programs. */
    FIND_TYPE_PRGMS,    /* Find all programs. */
};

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
    int8_t row;                     /* Current row of the editor selected by the cursor (0 - 12). */
    uint8_t column;                 /* Current column of the editor selected by the cursor. */

    bool selectionActive;           /* Whether or not text selection mode is enabled. */
    uint8_t *selectionStart;        /* Pointer to start of selected text. */
    uint8_t *selectionEnd;          /* Pointer to end of selected text. */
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
