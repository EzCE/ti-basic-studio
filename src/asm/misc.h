/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - misc.h
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#ifndef MISC_H
#define MISC_H

#include "defines.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Data for special characters menu.
 */
extern uint8_t menuChars;

/**
 * @brief Returns the size of a token.
 * 
 * @param data Pointer to read token from.
 * @return uint8_t Size of the token pointed to, in bytes.
 */
uint8_t asm_misc_GetTokSize(uint8_t *tok);

/**
 * @brief Returns the size of a prior token.
 * 
 * @param data Pointer to second token.
 * @return uint8_t Size of the token prior to the second, in bytes.
 */
uint8_t asm_misc_GetPrevTokSize(uint8_t *tok);

/**
 * @brief Gets a TI ASCII string from a token and stores it to os_OP3.
 * 
 * @param tok Pointer to token to convert.
 * @return uint8_t Length of token string result.
 */
uint8_t asm_misc_TokToString(uint8_t *tok);

/**
 * @brief Converts a string such as "123" to an integer value.
 * 
 * @param string String to convert.
 * @return int Result of conversion, or -1 if the string was invalid.
 */
int asm_misc_StringToInt(char *string);

/**
 * @brief Clears an 8bpp VRAM buffer.
 * 
 * @param buffer Pointer to start of buffer.
 */
void asm_misc_ClearBuffer(void *buffer);

/**
 * @brief Sorts the VAT alphabetically.
 * 
 */
void asm_misc_SortVAT(void);

/**
 * @brief Scans the keypad and returns a token or menu based on the key pressed.
 * 
 * @param inputMode Input mode, like 2nd mode, uppercase mode, or lowercase mode.
 * @return uint8_t * Pointer to token / menu data found from keypress.
 */
uint8_t *asm_misc_GetTokFromKey(uint8_t inputMode);

/**
 * @brief Copy backwards (lddr) from src -> dest, for a specified number of bytes.
 * 
 * @param dest Pointer to first byte of data destination.
 * @param src Pointer to first byte of data source.
 * @param bytes Bytes to copy.
 */
void asm_misc_ReverseCopy(void *dest, void *src, unsigned int bytes);

/**
 * @brief Retrieve a value for a specified symbol from the symbol table.
 * 
 * @param search Symbol to search for.
 * @param table Pointer to start of symbol table.
 */
void *asm_misc_FindSymbol(char *search, char *table);

/**
 * @brief Copy bytes from src to dst, incrementing each copy.
 * 
 * @param dst Pointer to destination buffer.
 * @param src Pointer to source buffer.
 * @param bytes Number of bytes to copy.
 */
void asm_misc_CopyForward(void *dst, void *src, unsigned int bytes);

/**
 * @brief Copy bytes from src to dst, decrementing each copy.
 * 
 * @param dst Pointer to destination buffer.
 * @param src Pointer to source buffer.
 * @param bytes Number of bytes to copy.
 */
void asm_misc_CopyBackward(void *dst, void *src, unsigned int bytes);

/**
 * @brief Recall the data from a variable as tokens to a temp string.
 * 
 * @param name Name of the variable to recall.
 * @param output Pointer to token output.
 * @return unsigned int Size of token output in bytes.
 */
unsigned int asm_misc_RclVar(const uint8_t *name, uint8_t **output);

/**
 * @brief Clean up after recalling data from a variable by deleting temp string.
 * 
 */
void asm_misc_RclVarCleanup(void);

/**
 * @brief Invert the selection highlight status for a rectangle of background.
 * 
 * @param x Top-left x coordinate of rectangle.
 * @param y Top-left y coordinate of rectangle.
 * @param width Width of rectangle.
 */
void asm_misc_ToggleBGHighlight(unsigned int x, uint8_t y, unsigned int width);

#ifdef __cplusplus
}
#endif

#endif
