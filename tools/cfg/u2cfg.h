#ifndef _U2CFG_H
#define _U2CFG_H


#include	"gendefs.h"
#include	"File.h"
#include	"List.h"
#include	"IniCfg.h"
#include	"cfg.h"


/* menu options */
#define	BAD_OPT			        0
#define	VIDEO_OPT               1
#define	THEME_OPT               2
#define	AUTOSAVE_OPT            3
#define	FRAMELIMITER_OPT        4
#define	GAMEPLAY_FIXES_OPT      5
#define	SAVE_QUIT_OPT           'S'
#define	QUIT_OPT                'Q'
#define MAIN_MENU_OPT           'M'

/* video menu options */
#define VIDEO_CGA_OPT           1
#define VIDEO_CGA_COMP_OPT      2
#define VIDEO_EGA_OPT           3
#define VIDEO_VGA_OPT           4

/* filename */
#define	CFG                     "U2.CFG"
#define	DATA_PATH               "."
#define	INI                     "U2UP.INI"

#define THEME_SZ                3

struct u2cfg {
    int video;
	char theme[THEME_SZ+1];
    int music;
    BOOL autosave;
    BOOL framelimiter;
    BOOL enhanced_ui;
    int gameplay_fixes;
    int sfx;
    int mod;
};


/* function prototypes */

/**
 * Displays the main config menu.
 * @param themeList List of themes for current video mode
 * @param cfg Current config selections
 * @return Selected menu option
 */
int menu(List *themeList, struct u2cfg cfg);

/**
 * Displays the video menu.
 * @param video Current video mode
 * @return Selected video option
 */
int video_menu(int video);

/**
 * Displays the theme menu.
 * @param list Theme list
 * @param themeId Current theme id
 * @return Selected theme id
 */
char * theme_menu(List *list, char *themeId);

/**
 * Returns the expected theme prefix for the given video mode.
 * @param video Video mode
 * @return Theme prefix (reference)
 */
char * get_theme_prefix(int video);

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
