/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - edit.h
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#ifndef EDIT_H
#define EDIT_H

#include "defines.h"

#include <keypadc.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Delete a string of tokens in the currently opened file.
 * 
 * @param start Pointer to start of token data.
 * @param end Pointer to end of token data to delete.
 * @return true Full editor redraw needed.
 * @return false Partial editor redraw needed.
 */
bool edit_DeleteTokString(uint8_t *start, uint8_t *end);

/**
 * @brief Insert a token into the currently opened file.
 * 
 * @param tok Pointer to token data.
 * @param size Size of the token to insert.
 * @return true Full editor redraw needed.
 * @return false Partial editor redraw needed.
 */
bool edit_InsertTok(const uint8_t *tok, uint8_t size);

/**
 * @brief Insert a string of tokens into the currently opened file.
 * 
 * @param str Pointer to start of token data.
 * @param size Size of the token string in bytes.
 * @return true Full editor redraw needed.
 * @return false Partial editor redraw needed.
 */
bool edit_InsertTokString(uint8_t *str, unsigned int size);

/**
 * @brief Move the cursor to the first token in the next line.
 * 
 * @param currentLine Pointer to the pointer to the first byte of data on the current line.
 * @param charOfs Character offset into first token.
 * @return uint8_t New character offset value.
 */
uint8_t edit_NextLine(uint8_t **currentLine, uint8_t charOfs);

/**
 * @brief Move the editor cursor one token to the right.
 * 
 */
void edit_CursorRight(void);

/**
 * @brief Move the editor cursor one token to the left.
 * 
 */
void edit_CursorLeft(void);

/**
 * @brief Move the editor cursor one row up.
 * 
 */
void edit_CursorUp(void);

/**
 * @brief Move the editor cursor one row down.
 * 
 */
void edit_CursorDown(void);

/**
 * @brief Correct page scroll.
 * 
 * @return bool True if a redraw is needed.
 */
bool edit_FixPageScroll(void);

/**
 * @brief Redraw the editor view.
 * 
 */
void edit_RedrawEditor(void);

/**
 * @brief Opens the editor view.
 * 
 */
void edit_OpenEditor(void);

#ifdef __cplusplus
}
#endif

#endif