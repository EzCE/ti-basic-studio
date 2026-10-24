/**
 * --------------------------------------
 *
 * TI-BASIC Studio Source Code - files.h
 * By RoccoLox Programs and TIny_Hacker
 * Copyright 2022 - 2026
 * License: GPL-3.0
 *
 * --------------------------------------
**/

#ifndef FILES_H
#define FILES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Reads the data of a specified file into EDIT_BUFFER.
 *
 * @param fileName File to read.
 * @return true Reading the file was successful.
 * @return false Reading the file was unsuccessful (the file didn't exist).
 */
bool asm_files_ReadFile(char *fileName);

/**
 * @brief Writes the current data of the edit buffer into a specified file.
 *
 * @param fileName Name of the file to save to.
 * @param fileSize Total size of the data.
 * @return true Writing to the file was successful.
 * @return false Writing to the file was unsuccessful.
 */
bool asm_files_WriteFile(char *fileName, unsigned int fileSize);

/**
 * @brief Check if a file with the specified name exists.
 *
 * @param name Name to check.
 * @param type File type.
 * @return true The file exists.
 * @return false The file doesn't exist.
 */
bool asm_files_CheckFileExists(char *name, uint8_t type);

/**
 * @brief Counts the number of newlines and word-wrapped lines in the currently opened file.
 *
 * @param newlineCount Pointer to store newline count to.
 * @param lineCount Pointer to store word-wrapped line count to.
 * @param eofPtr Pointer to the last byte of data in the edit buffer.
 */
void asm_files_CountLines(unsigned int *newlineCount, unsigned int *lineCount, uint8_t *eofPtr);

/**
 * @brief Creates a protected program containing the data at ti.vRam.
 *
 * @param size Size of the program / data.
 * @param name Name of the program to create.
 * @return uint8_t Error code.
 */
uint8_t asm_files_CreateProg(uint16_t size, char *name);

/**
 *  @brief Finds files and stores them into os_PixelShadow.
 *
 *  @param type 0 for lists, 1 for TI-BASIC, 2 for all programs.
 *  @return unsigned int File count.
 */
unsigned int asm_files_FindFiles(uint8_t type);

#ifdef __cplusplus
}
#endif

#endif
