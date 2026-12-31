/*
 * File:   themes.h
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#ifndef _THEMES_H
#define _THEMES_H

#include "../common/IniCfg.h"             /* IniCfg */
#include "../common/List.h"				/* List */


/* function prototypes */

/**
 * Gets a List of theme Options from the current directory.
 * @param iniCfg Ini config
 * @param video Video mode config value
 * @param dataPath Location of themes
 * @return List of options (move)
 */
List * get_theme_options(const IniCfg *iniCfg, const char *dataPath, int video);

/**
 * Returns the expected theme prefix for the given video mode.
 * @param video Video mode config value
 * @return Theme prefix (reference)
 */
const char * get_theme_prefix(int video);

/**
 * Gets the theme name from the ini for the given file.
 * @param iniCfg Ini config
 * @param filename Theme directory filename
 * @return Theme name or NULL (reference)
 */
const char * get_theme_name(const IniCfg *iniCfg, const char *filename);

/**
 * Gets the theme description from the ini for the given file.
 * @param iniCfg Ini config
 * @param filename Theme directory filename
 * @return Theme description (reference)
 */
const char * get_theme_description(const IniCfg *iniCfg, const char *filename);

/**
 * Returns a file list matching the specified prefix.
 * @param dirname Directory to search
 * @param prefix Matching filename prefix
 * @return List of filenames (move)
 */
List * filter_dirlist(const char *dirname, const char *prefix);


#endif //_THEMES_H
