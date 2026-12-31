/*
 * File:   mods.h
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#ifndef _MODS_H
#define _MODS_H

#include "../common/IniCfg.h"			/* IniCfg */
#include "../common/List.h"				/* List */


/* function prototypes */

/**
 * Gets a List of mod Options.
 * @param iniCfg Ini config
 * @return List of options (move)
 */
List * get_mod_options(const IniCfg *iniCfg);

/**
 * Returns the mod name for the specified mod key.
 * @param iniCfg Ini config
 * @param modKey Mod key
 * @return Mod name (reference)
 */
const char * get_mod_name(const IniCfg *iniCfg, const char *modKey);

/**
 * Returns the mod name for the specified mod key.
 * @param iniCfg Ini config
 * @param modKey Mod key
 * @return Mod description or NULL (reference)
 */
const char * get_mod_description(const IniCfg *iniCfg, const char *modKey);

/**
 * Returns the default mod name.
 * @param iniCfg Ini config
 * @return Default mod or NULL (reference)
 */
const char * get_default_mod(const IniCfg *iniCfg);

/**
 * Returns whether the specified modkey is the default mod.
 * @param iniCfg Ini config
 * @param modKey Mod key to check
 * @return True if default
 */
BOOL is_default_mod(const IniCfg *iniCfg, const char *modKey);

/**
 * Returns the save folder for the specified mod.
 * @param iniCfg Ini config
 * @param modKey Mod key
 * @return Save folder for mod (reference)
 */
const char * get_save_folder(const IniCfg *iniCfg, const char *modKey);

/**
 * Returns the option string for save folders used in menus based on configuration.
 * @param iniCfg Ini config
 * @param modKey Selected mod key
 * @param enabled Whether the subfolder option is enabled
 * @return Save folder string (move)
 */
char * get_save_folder_option_str(const IniCfg *iniCfg, const char *modKey, BOOL enabled);

/**
 * Returns the list of save files from configuration.
 * @param iniCfg Ini config
 * @return List of save files (move)
 */
StrList * get_save_files(const IniCfg *iniCfg);

#endif //_MODS_H
