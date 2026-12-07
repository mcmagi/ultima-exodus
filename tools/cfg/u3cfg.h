#ifndef _U3CFG_H
#define _U3CFG_H


#include "status.h"					/* status functions, indices and values */

#include "../common/gendefs.h"		/* BOOL */
#include "../common/File.h"			/* File */
#include "../common/IniCfg.h"		/* IniCfg */
#include "../common/List.h"			/* List */


/* menu options */
#define	BAD_OPT                 0
#define	VIDEO_OPT               1
#define	THEME_OPT               2
#define	MUSIC_OPT               3
#define	SFX_OPT                 4
#define	AUTOSAVE_OPT            5
#define	FRAMELIMITER_OPT        6
#define	MOON_PHASE_OPT          7
#define	GAMEPLAY_FIXES_OPT      8
#define	MOD_OPT                 9
#define	SAVE_FOLDER_OPT         'A'

/* u3 config */
#define	CFG                     "U3.CFG"
#define	DATA_PATH               "UPGRADE"
#define	INI                     "UPGRADE/U3UP.INI"
#define MOD_DEFAULT             "ultima3"

struct u3cfg {
	int video;
	char theme[THEME_SZ+1];
	int music;
	BOOL autosave;
	BOOL framelimiter;
	BOOL moon_phases;
	BOOL gameplay_fixes;
	int sfx;
	BOOL save_folder;
	char mod[MOD_SZ+1];;
};

/* function prototypes */

/**
 * Gets the options for the main config menu.
 * @param cfg Current config selections
 * @param iniCfg Ini config
 * @param themeList List of themes for current video mode
 * @param modList List of mods
 * @return List of main menu options
 */
List * get_main_menu_options(struct u3cfg cfg, const IniCfg *iniCfg, const List *themeList, const List *modList);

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
struct u3cfg get_u3cfg(File *file, BOOL gen_defaults);

/**
 * Saves config data to file.
 * @param file Config file
 * @param cfg Config data
 */
void save_u3cfg(File *file, struct u3cfg cfg);

#endif
