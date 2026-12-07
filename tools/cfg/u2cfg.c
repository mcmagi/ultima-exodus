/* u2cfg.c */


#include <stdio.h>				/* printf, sprintf, BUFSIZ */
#include <stdlib.h>				/* NULL, exit */
#include <string.h>				/* strcmp, strcpy */

#include "u2cfg.h"				/* defs for u2cfg program */
#include "cfg.h"				/* shared cfg menu constants */
#include "status.h"				/* status functions, indices and values */
#include "gendefs.h"			/* general use defs */
#include "MenuOption.h"			/* MenuOption, option_menu */
#include "video.h"				/* video menu functions */
#include "mods.h"				/* mod menu functions */
#include "themes.h"				/* theme menu functions */
#include "File.h"				/* file handling */
#include "List.h"				/* List */
#include "IniCfg.h"				/* IniCfg */
#include "cloudsave.h"			/* find_cloud_file */
#include "debug.h"


int main(int argc, const char *argv[])
{
	struct u2cfg cfg;
	BOOL gen_defaults = FALSE;		/* flag to generate defaults only */
	int option;						/* option */
	OptionValue subOption;			/* sub menu option */
	File *file;						/* Config file pointer (owned) */
	IniCfg *iniCfg;					/* Ini option data (owned) */
	List *videoList;				/* video driver list (owned) */
	List *themeList;				/* theme list (owned) */
	List *modList;					/* mod list (owned) */
	List *mainMenuList;				/* main menu list (owned) */

	if (argc >= 2 && strcmp(argv[1], OPT_GEN_DEFAULTS) == MATCH)
		gen_defaults = TRUE;

	if (argc >= 2 && strcmp(argv[1], OPT_VERBOSE) == MATCH)
		DEBUG = TRUE;

	/* get ini data */
	iniCfg = ini_load_file(INI);
	if (iniCfg == NULL)
	{
		printf("Cannot locate required file %s\n", INI);
		exit(EXIT_FAILURE);
	}

	/* get file structure, then get data from it */
	file = stat_file(CFG);
	cfg = get_u2cfg(file, gen_defaults);
	close_file(file);

	videoList = get_video_options(iniCfg);
	themeList = get_theme_options(iniCfg, DATA_PATH, cfg.video);
	modList = get_mod_options(iniCfg, DATA_PATH);

	do
	{
		if (! gen_defaults)
		{
			/* get user selection */
			mainMenuList = get_main_menu_options(themeList, modList, cfg);
			option = main_menu(mainMenuList, U2UP_STR);
			free_main_menu_options(mainMenuList);
		}
		else
			option = SAVE_QUIT_OPT;

		switch (option)
		{
			case VIDEO_OPT:
				subOption = option_menu(videoList, as_int_option(cfg.video),
					U2UP_STR, MENU_VIDEO_CONFIG_STR);

				if (subOption.data.num != cfg.video)
				{
					cfg.video = subOption.data.num;
					cfg.theme[0] = 0;
					free_menu_options(themeList);
					themeList = get_theme_options(iniCfg, DATA_PATH, cfg.video);
				}
				break;

			case THEME_OPT:
				if (themeList->size >= 2)
				{
					subOption = option_menu(themeList, as_str_option(cfg.theme), U2UP_STR, MENU_THEMES_CONFIG_STR);
					sprintf(cfg.theme, "%.3s", subOption.data.str); // THEME_SZ = 3
				}
				break;

			case AUTOSAVE_OPT:
				cfg.autosave = ! cfg.autosave;
				break;

			case FRAMELIMITER_OPT:
				cfg.framelimiter = ! cfg.framelimiter;
				break;

			case GAMEPLAY_FIXES_OPT:
				/* temporary until we do the submenu thing with other fixes */
				cfg.gameplay_fixes = ! cfg.gameplay_fixes;
				break;

			case MOD_OPT:
				if (modList->size >= 2)
				{
					subOption = option_menu(modList, as_str_option(cfg.mod), U2UP_STR, MENU_MODS_CONFIG_STR);
					sprintf(cfg.mod, "%.8s", subOption.data.str); // MOD_SZ = 8
				}
				break;

			case SAVE_QUIT_OPT:
				file = find_cloud_file(CFG);
				save_u2cfg(file, cfg);
				close_file(file);
				option = QUIT_OPT;
				break;
		}
	}
	while (option != QUIT_OPT);

	/* free resources */
	free_menu_options(modList);
	free_menu_options(themeList);
	free_menu_options(videoList);
	ini_free(iniCfg);

	return SUCCESS;
}

List * get_main_menu_options(const List *themeList, const List *modList, struct u2cfg cfg)
{
	const MenuOption *o;	/* selected theme option (reference) */
	List *list;				/* owned, returned */
	list = list_create();

	/* video & themes */
	list_add(list, create_main_menu_option(VIDEO_OPT, MENU_VIDEO_STR,
		get_video_str(cfg.video)));
	o = get_selected_menu_option(themeList, as_str_option(cfg.theme));
	list_add(list, create_main_menu_option(
		themeList->size >= 2 ? THEME_OPT : NO_OPT,
		MENU_THEME_STR,
		o == NULL ? cfg.theme : o->name));

	/* gameplay options/enhancements */
	list_add(list, create_main_menu_option(AUTOSAVE_OPT, MENU_AUTOSAVE_STR,
		cfg.autosave ? ENABLED_STR : DISABLED_STR));
	list_add(list, create_main_menu_option(FRAMELIMITER_OPT, MENU_FRAME_LIMITER_STR,
		cfg.framelimiter ? ENABLED_STR : DISABLED_STR));
	list_add(list, create_main_menu_option(GAMEPLAY_FIXES_OPT, MENU_U2_GAMEPLAY_STR,
		cfg.gameplay_fixes ? ENABLED_STR : DISABLED_STR));

	/* mods */
	o = get_selected_menu_option(modList, as_str_option(cfg.mod));
	list_add(list, create_main_menu_option(
		modList->size >= 2 ? MOD_OPT : NO_OPT,
		MENU_MODS_STR,
		o == NULL ? cfg.mod : o->name));

	return list;
}

void set_defaults(unsigned char data[])
{
	data[MUSIC_INDEX] = MUSIC_NONE;
	data[AUTOSAVE_INDEX] = OFF;
	data[FRAMELIMITER_INDEX] = ON;
	data[VIDEO_INDEX] = VIDEO_EGA;
	data[U2_ENHANCED_INDEX] = OFF;
	data[GAMEPLAY_FIXES_INDEX] = ON;
	data[SFX_INDEX] = SFX_ORIG;
	data[EXTRA_INDEX] = OFF;
	data[THEME_INDEX] = '\0';
	strcpy(&data[MOD_INDEX], MOD_DEFAULT);
}

struct u2cfg get_u2cfg(File *file, BOOL gen_defaults)
{
	unsigned char data[CFG_SZ];			/* data string */
	struct u2cfg cfg;

	/* initialize data array to defaults */
	set_defaults(data);

	/* read config file */
	if (! gen_defaults)
		get_cfg_data(file, data);

	/* populate struct */
	cfg.video = get_status(data, VIDEO_INDEX);
	get_status_str(data, THEME_INDEX, cfg.theme, THEME_SZ);
	cfg.theme[THEME_SZ] = '\0';
	cfg.autosave = get_status_bool(data, AUTOSAVE_INDEX);
	cfg.framelimiter = get_status_bool(data, FRAMELIMITER_INDEX);
	cfg.gameplay_fixes = get_status(data, GAMEPLAY_FIXES_INDEX);
	get_status_str(data, MOD_INDEX, cfg.mod, MOD_SZ);
	cfg.mod[MOD_SZ] = '\0';

	return cfg;
}

void save_u2cfg(File *file, struct u2cfg cfg)
{
	unsigned char data[CFG_SZ];			/* data string */

	/* populate data array */
	set_status(data, VIDEO_INDEX, cfg.video);
	set_status(data, MUSIC_INDEX, MUSIC_NONE);
	set_status_bool(data, AUTOSAVE_INDEX, cfg.autosave);
	set_status_bool(data, FRAMELIMITER_INDEX, cfg.framelimiter);
	set_status_bool(data, U2_ENHANCED_INDEX, FALSE);
	set_status(data, GAMEPLAY_FIXES_INDEX, cfg.gameplay_fixes);
	set_status(data, SFX_INDEX, SFX_ORIG);
	set_status(data, EXTRA_INDEX, OFF);
	set_status_str(data, THEME_INDEX, cfg.theme, THEME_SZ);
	set_status_str(data, MOD_INDEX, cfg.mod, MOD_SZ);

	/* overwrite file data */
	save_cfg_data(file, data);
}
