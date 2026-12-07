/* u5cfg.c */


#include <stdio.h>			/* printf, BUFSIZ */
#include <string.h>			/* strcpy */

#include "u5cfg.h"				/* defs for u5cfg program */
#include "cfg.h"				/* shared cfg menu constants */
#include "status.h"				/* status functions, indices and values */
#include "gendefs.h"			/* general use defs */
#include "video.h"				/* video mode status values */
#include "option.h"				/* option functions */
#include "File.h"				/* file handling */
#include "menuutil.h"			/* clear_screen */
#include "cloudsave.h"			/* has_cloud_save */
#include "debug.h"


int main(int argc, const char *argv[])
{
    struct u5cfg cfg;
	int option;						/* option */
	File *file;						/* File pointer */
	BOOL gen_defaults = FALSE;		/* flag to generate defaults only */

	if (argc >= 2 && strcmp(argv[1], OPT_GEN_DEFAULTS) == MATCH)
		gen_defaults = TRUE;

	if (argc >= 2 && strcmp(argv[1], OPT_VERBOSE) == MATCH)
		DEBUG = TRUE;

	/* get file structure, then get data from it */
	file = stat_file(CFG);
	cfg = get_u5cfg(file, gen_defaults);
	close_file(file);

	do
	{
		if (! gen_defaults)
			/* get user selection */
			option = menu(cfg);
		else
			option = SAVE_QUIT_OPT;

		switch (option)
		{
		    case MUSIC_OPT:
                if (cfg.music == MUSIC_MIDI)
                    cfg.music = MUSIC_NONE;
                else
                    cfg.music = MUSIC_MIDI;
			    break;

			case SAVE_QUIT_OPT:
				file = stat_file(CFG);
			    save_u5cfg(file, cfg);
				close_file(file);
			    option = QUIT_OPT;
			    break;
		}
	}
	while (option != QUIT_OPT);

	return SUCCESS;
}


int menu(struct u5cfg cfg)
{
	if (! DEBUG)
		clear_screen();

	/* print the menu */
	printf("%s %s\n\n", U5UP_STR, MENU_CONFIG_STR);

	printf("%d - %-15s %s\n", MUSIC_OPT, MENU_MUSIC_STR,
         cfg.music == MUSIC_NONE ? MUSIC_NONE_STR :
         cfg.music == MUSIC_MIDI ? MUSIC_MIDI_STR :
             EMPTY_STR);
	printf("\n");

	if (get_cloud_provider() != CLOUD_TYPE_NONE)
	{
		printf("    %-15s %s\n", MENU_CLOUD_PROVIDER_STR, get_cloud_provider_str());
		printf("    %-15s %s\n", MENU_CLOUD_SAVES_STR,
			has_cloud_saves() ? SUPPORTED_STR : NOT_SUPPORTED_STR);
	}
	printf("%c - %s\n", SAVE_QUIT_OPT, MENU_SAVE_QUIT_STR);
	printf("%c - %s\n", QUIT_OPT, MENU_QUIT_STR);
	printf("\n%s ", MENU_OPTION_STR);

	/* get input */
	return get_option();
}

void set_defaults(unsigned char data[])
{
	int i;

	for (i = 0; i < CFG_SZ; i++)
		data[i] = 0;

	data[MUSIC_INDEX] = ON;
	data[VIDEO_INDEX] = VIDEO_EGA;
}

struct u5cfg get_u5cfg(File *file, BOOL gen_defaults)
{
	unsigned char data[CFG_SZ];			/* data string */
    struct u5cfg cfg;

    /* initialize data array to defaults */
    set_defaults(data);

    /* read config file */
	if (! gen_defaults)
    	get_cfg_data(file, data);

    /* populate struct */
	cfg.video = get_status(data, VIDEO_INDEX);
	cfg.music = get_status(data, MUSIC_INDEX);

    return cfg;
}

void save_u5cfg(File *file, struct u5cfg cfg)
{
	unsigned char data[CFG_SZ];			/* data string */

    /* populate data array */
	set_status(data, VIDEO_INDEX, cfg.video);
	set_status(data, MUSIC_INDEX, cfg.music);
	set_status_bool(data, AUTOSAVE_INDEX, FALSE);
	set_status_bool(data, FRAMELIMITER_INDEX, FALSE);
	set_status_bool(data, U5_NONE_INDEX, FALSE);
	set_status(data, GAMEPLAY_FIXES_INDEX, OFF);

    /* overwrite file data */
    save_cfg_data(file, data);
}
