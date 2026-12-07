#ifndef _U5CFG_H
#define _U5CFG_H


#include "cfg.h"
#include "status.h"			/* status functions, indices and values */
#include "gendefs.h"		/* BOOL */
#include "File.h"			/* File */
#include "List.h"			/* List */


/* menu options */
#define	BAD_OPT             0
#define	VIDEO_OPT           0
#define	MUSIC_OPT           1

/* u5 config */
#define	CFG                     "U5.CFG"
#define DATA_PATH               "."
#define INI                     "U5UP.INI"

struct u5cfg {
    int video;
    int music;
};

/**
 * Gets the options for the main config menu.
 * @param cfg Current config selections
 * @return List of main menu options
 */
List * get_main_menu_options(struct u5cfg cfg);
int menu(struct u5cfg cfg);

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
struct u5cfg get_u5cfg(File *file, BOOL gen_defaults);

/**
 * Saves config data to file.
 * @param file Config file
 * @param cfg Config data
 */
void save_u5cfg(File *file, struct u5cfg cfg);

#endif
