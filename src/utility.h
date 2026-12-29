/**
 * --------------------------------------
 * 
 * TI-BASIC Studio Source Code - utility.h
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 * 
 * --------------------------------------
**/

#ifndef UTILITY_H
#define UTILITY_H

#include "defines.h"

#include <keypadc.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Read preferences from the AppVar, or set the default preferences if the AppVar doesn't exist.
 * 
 */
void util_ReadPrefs(void);

/**
 * @brief Write preferences to AppVar.
 * 
 */
void util_WritePrefs(void);

/**
 * @brief Gets a list of openable files into os_PixelShadow.
 * 
 * @param fileCount Pointer to an int holding the number of openable files.
 */
void util_GetFiles(unsigned int *fileCount);

/**
 * @brief Displays a box asking for an input.
 * 
 * @param x X coordinate to begin drawing input box at.
 * @param y Y coordinate to begin drawing input box at.
 * @param stringLength Maximum length of input string.
 * @param inputMode Current input mode.
 * @param exitKey Key to press to exit the input box.
 * @return char* String typed into input box.
 */
char *util_StringInputBox(unsigned int x, uint8_t y, uint8_t stringLength, uint8_t inputMode, kb_lkey_t exitKey);

/**
 * @brief Waits before repeating a keypress.
 * 
 * @param clockOffset Clock offset for timer.
 * @param keyPressed Whether a key is currently pressed.
 */
void util_WaitBeforeKeypress(clock_t *clockOffset, bool *keyPressed);

/**
 * @brief Opens a file and sets the context accordingly.
 * 
 * @param fileName Name of the file to open.
 * @return true File opened successfully.
 * @return false File was not opened.
 */
bool util_OpenFile(char *fileName);

/**
 * @brief Get a token from a pressed key given the current input mode.
 * 
 * @param inputMode Pointer to input mode.
 * @return uint8_t Keymap.
 */
uint8_t *util_GetTokFromKey(uint8_t *inputMode);

/**
 * @brief Get the next input mode after pressing a key.
 * 
 * @param inputMode Current input mode.
 * @return uint8_t New input mode.
 */
uint8_t util_GetNextInputMode(uint8_t inputMode);

/**
 * @brief Get the appropriate highlighting color for a token.
 * 
 * @param tok Pointer to first byte of token.
 * @return uint8_t Highlight color.
 */
uint8_t util_GetTokColor(uint8_t *tok);

/**
 * @brief Seek a specified number of tokens within a buffer.
 * 
 * @param t Pointer to start of buffer.
 * @param seek Number of tokens to seek.
 * @return uint8_t* Pointer to buffer + seek number of tokens.
 */
uint8_t *util_SeekTok(uint8_t *t, uint16_t seek);

/**
 * @brief Get the length of a token string in bytes.
 * 
 * @param str Pointer to start of string.
 * @return unsigned int Size.
 */
unsigned int util_GetTokStringLength(uint8_t *str);

/**
 * @brief Jump to a specific line in the currently opened file.
 * 
 * @param targetLine Line to jump to.
 */
void util_GotoLine(int targetLine);

#ifdef __cplusplus
}
#endif

#endif
