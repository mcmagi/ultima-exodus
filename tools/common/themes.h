/*
 * File:   themes.h
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#ifndef _THEMES_H
#define _THEMES_H

#include "IniCfg.h"             /* IniCfg */
#include "List.h"				/* List */


typedef struct {
	char *value;
	char *name;
} Option;

/* function prototypes */

/**
 * Gets a List of theme Options from the current directory.
 * @param iniCfg Ini config
 * @param themePrefix Theme prefix for video mode
 * @param dataPath Location of themes
 * @return List of options (move)
 */
List * get_theme_options(IniCfg *iniCfg, const char *themePrefix, const char *dataPath);

/**
 * Returns the selected Option from the List of theme Options.
 * @param themeList List of Options
 * @param selected Value of selected Option
 * @return Selected Option entry (reference)
 */
Option * get_selected_option(List *themeList, const char *selected);

/**
 * Frees the memory reserved by the List of theme Options.
 * @param list List of Options
 */
void free_options(List *list);

/**
 * Gets the theme name from the ini for the given file.
 * @param iniCfg Ini config
 * @param filename Theme directory filename
 * @return Theme name (reference)
 */
const char * get_theme_name(IniCfg *iniCfg, const char *filename);

/**
 * Returns a file list matching the specified prefix.
 * @param dirname Directory to search
 * @param prefix Matching filename prefix
 * @return List of filenames (move)
 */
List * filter_dirlist(const char *dirname, const char *prefix);


#endif //_THEMES_H
