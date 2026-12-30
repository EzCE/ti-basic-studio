/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - menu.h
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#ifndef MENU_H
#define MENU_H

#include "defines.h"

#include <keypadc.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Displays an error message based on the specified error code.
 * 
 * @param err Error code to display.
 */
void menu_Error(uint8_t err);

/**
 * @brief Displays a warning message based on the specified warning code.
 * 
 * @param warning Warning message code.
 * @return true Warning was acknowledged.
 * @return false Warning was ignored.
 */
bool menu_Warning(uint8_t warning);

/**
 * @brief Displays an option box for yes or no.
 * 
 * @param x X coordinate to begin drawing the box.
 * @param y Y coordinate to begin drawing the box.
 * @param buttonWidth Width of the yes and no buttons.
 * @return true The user selected yes.
 * @return false The user selected no.
 */
bool menu_YesNo(unsigned int x, uint8_t y, uint8_t buttonWidth);

/**
 * @brief Open a menu given a menu context struct.
 * 
 * @param x X coordinate to begin drawing the menu.
 * @param y Y coordinate to begin drawing the menu.
 * @param width Width of menu box.
 * @param menu Menu context struct.
 * @param exitKey Alternate exit key.
 */
void menu_Open(int x, uint8_t y, unsigned int width, struct menu_t *menu, kb_lkey_t exitKey);

/**
 * @brief Opens the file options menu.
 * 
 */
void file_Open(void);

/**
 * @brief Opens the tools menu.
 * 
 */
void tools_Open(void);

/**
 * @brief Opens the line goto menu.
 * 
 */
void goto_Open(void);

/**
 * @brief Opens the clipboard menu.
 * 
 */
void clip_Open(void);

/**
 * @brief Opens the settings menu.
 * 
 */
void settings_Open(void);

/**
 * @brief Opens a token menu.
 * 
 * @param menu Pointer to data for menu being opened.
 * @return Pointer to token selected, or NULL if no token was chosen.
 */
uint8_t *menu_TokensOpen(void *menu);

/**
 * @brief Recall variable input prompt.
 * 
 * @return uint8_t* String of tokens from user input.
 */
uint8_t *menu_Recall(void);

/**
 * @brief Wait to open a menu till key is released.
 * 
 * @param button Button to highlight.
 */
void menu_OpenWait(uint8_t button);

/**
 * @brief Wait to close a menu till key is released.
 * 
 * @param button Button to highlight.
 * @param exitKey Menu exit key.
 */
void menu_CloseWait(uint8_t button, kb_lkey_t exitKey);

#ifdef __cplusplus
}
#endif

#endif