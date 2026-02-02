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

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Displays an error message based on the specified error code.
 * 
 * @param error Error message info to display.
 */
void menu_Error(struct error_t error);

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
 * @brief Opens the file options menu.
 * 
 */
void menu_File(void);

/**
 * @brief Opens the line goto menu.
 * 
 * @return The character selected, or '\0' if none were selected.
 */
void menu_Goto(void);

/**
 * @brief Opens the special characters menu.
 * 
 */
// char menu_Chars(void);

/**
 * @brief Opens the settings menu.
 * 
 */
void menu_Settings(void);

#ifdef __cplusplus
}
#endif

#endif