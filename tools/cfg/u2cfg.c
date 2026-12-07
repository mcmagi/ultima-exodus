/* u2cfg.c */


#include <stdio.h>				/* printf, sprintf, BUFSIZ */
#include <stdlib.h>				/* NULL, exit */
#include <string.h>				/* strcmp, strcpy */

#include "u2cfg.h"				/* defs for u2cfg program */
#include "cfg.h"				/* shared cfg menu constants */
#include "status.h"				/* status functions, indices and values */
#include "gendefs.h"			/* general use defs */
#include "MenuOption.h"			/* MenuOption, option_menu */
#include "option.h"				/* option functions */
#include "video.h"				/* video menu functions */
#include "mods.h"				/* mod menu functions */
#include "themes.h"				/* theme menu functions */
#include "File.h"				/* file handling */
#include "List.h"				/* List */
#include "IniCfg.h"				/* IniCfg */
#include "menuutil.h"			/* clear_screen */
#include "cloudsave.h"			/* has_cloud_save */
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
			/* get user selection */
			option = menu(themeList, modList, cfg);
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
				file = stat_file(CFG);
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


int menu(const List *themeList, const List *modList, struct u2cfg cfg)
{
	const MenuOption *o = NULL;			/* selected theme option (reference) */

	if (! DEBUG)
		clear_screen();

	/* print the menu */
	printf("%s %s\n\n", U2UP_STR, MENU_CONFIG_STR);

	printf("%d - %-15s %s\n", VIDEO_OPT, MENU_VIDEO_STR, get_video_str(cfg.video));

	o = get_selected_menu_option(themeList, as_str_option(cfg.theme));
	if (themeList->size >= 2)
	{
		printf("%d - %-15s %s\n", THEME_OPT, MENU_THEME_STR,
			o == NULL ? cfg.theme : o->name);
	}
	else
	{
		printf("    %-15s %s\n", MENU_THEME_STR,
			o == NULL ? cfg.theme : o->name);
	}

	printf("%d - Autosave:       %s\n", AUTOSAVE_OPT, cfg.autosave ? ENABLED_STR : DISABLED_STR);
	printf("%d - Frame Limiter:  %s\n", FRAMELIMITER_OPT, cfg.framelimiter ? ENABLED_STR : DISABLED_STR);
	printf("%d - Stat Boost Fix: %s\n", GAMEPLAY_FIXES_OPT, cfg.gameplay_fixes ? ENABLED_STR : DISABLED_STR);

	o = get_selected_menu_option(modList, as_str_option(cfg.mod));
	if (modList->size >= 2)
	{
		printf("%d - %-15s %s\n", MOD_OPT, MENU_MODS_STR,
			o == NULL ? cfg.mod : o->name);
	}
	else if (modList->size == 1)
	{
		printf("    %-15s %s\n", MENU_MODS_STR,
			o == NULL ? cfg.mod : o->name);
	}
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

	return get_option();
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
