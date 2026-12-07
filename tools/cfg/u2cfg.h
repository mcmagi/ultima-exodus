#ifndef _U2CFG_H
#define _U2CFG_H


#include "status.h"					/* status functions, indices and values */

#include "../common/gendefs.h"		/* BOOL */
#include "../common/File.h"			/* File */
#include "../common/IniCfg.h"		/* IniCfg */
#include "../common/List.h"			/* List */


/* menu options */
#define BAD_OPT			        0
#define VIDEO_OPT               1
#define THEME_OPT               2
#define AUTOSAVE_OPT            3
#define FRAMELIMITER_OPT        4
#define GAMEPLAY_FIXES_OPT      5
#define MOD_OPT                 6
#define	SAVE_FOLDER_OPT         7

/* u2 config */
#define CFG                     "U2.CFG"
#define DATA_PATH               "."
#define INI                     "U2UP.INI"
#define MOD_DEFAULT             "ultima2"

struct u2cfg {
	int video;
	char theme[THEME_SZ+1];
	int music;
	BOOL autosave;
	BOOL framelimiter;
	BOOL enhanced_ui;
	int gameplay_fixes;
	int sfx;
	BOOL save_folder;
	char mod[MOD_SZ+1];
};


/* function prototypes */

/**
 * Gets the options for the main config menu.
 * @param cfg Current config selections
 * @param iniCfg Ini config
 * @param themeList List of themes for current video mode
 * @param modList List of mods
 * @return Selected menu option
 */
List * get_main_menu_options(struct u2cfg cfg, const IniCfg *iniCfg, const List *themeList, const List *modList);

/**
 * Initializes config data with default values.
 * @param data Config data
 */
void set_defaults(unsigned char data[]);

/**
 * Loads config data from file.
 * @param file Config file
 * @param gen_defaults Whether to load defaults if not present
 * @return Config data
 */
struct u2cfg get_u2cfg(File *file, BOOL gen_defaults);

/**
 * Saves config data to file.
 * @param file Config file
 * @param cfg Config data
 */
void save_u2cfg(File *file, struct u2cfg cfg);

#endif
