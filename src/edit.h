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