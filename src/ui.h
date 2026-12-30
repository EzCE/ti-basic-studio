/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - ui.h
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#ifndef UI_H
#define UI_H

#include "defines.h"

#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Draw the icon showing the current keypad input mode.
 * 
 * @param inputMode Current input mode.
 */
void ui_DrawInputModeGlyph(uint8_t inputMode);

/**
 * @brief Draws a scrollbar.
 * 
 * @param x X coordinate to begin drawing the scrollbar at.
 * @param y Y coordinate to begin drawing the scrollbar at.
 * @param boxHeight Total height of the scrollbar box.
 * @param totalLines Number of total lines that the scrollbar represents.
 * @param startLine Line at which the scrollbar starts.
 * @param linesPerPage Number of lines per page.
 */
void ui_DrawScrollbar(unsigned int x, uint8_t y, uint8_t boxHeight, unsigned int totalLines, unsigned int startLine, uint8_t linesPerPage);

/**
 * @brief Draws the main UI elements.
 * 
 * @param button 1 - 5 for a button to be highlighted, or 0 if no buttons are highlighted.
 */
void ui_DrawUIMain(uint8_t button);

/**
 * @brief Draws a menu box.
 * 
 * @param x X coordinate to start drawing the menu box at.
 * @param y Y coordinate to begin drawing the menu box at.
 * @param width Width of the menu box.
 * @param menu Menu context struct.
 * @param ... Option names, in order from top to bottom.
 */
void ui_DrawMenuBox(int x, uint8_t y, uint8_t width, struct menu_t *menu);

/**
 * @brief Main screen when no file is currently opened.
 * 
 */
void ui_NoFile(void);

/**
 * @brief Draws the cursor and highlights the currently selected row.
 * 
 * @param cursorActive Whether or not the cursor is active (used for blinking animation).
 * @param erase If true, erase the footprint of the cursor and line highlight.
 */
void ui_DrawCursor(bool cursorActive, bool erase);

/**
 * @brief Draw a file name to the screen, accounting for hidden programs.
 * 
 * @param name File name string.
 */
void ui_DrawFileName(char *name);

/**
 * @brief Draw the status bar, including the byte offset, file name, and save status.
 * 
 */
void ui_DrawStatusBar(void);

/**
 * @brief Updates text currently on screen.
 * 
 */
void ui_UpdateText(void);

/**
 * @brief Update the selection highlight status of the background after moving the cursor.
 * 
 * @param pCursor Previous cursor pointer.
 * @param pRow Previous row.
 * @param pCol Previous column.
 * @param nCursor Current (new) cursor pointer.
 * @param nRow Current (new) row.
 * @param nCol Current (new) column.
 */
void ui_FixBGHighlight(uint8_t *pCursor, int8_t pRow, int8_t pCol, uint8_t *nCursor, int8_t nRow, int8_t nCol);

#ifdef __cplusplus
}
#endif

#endif
