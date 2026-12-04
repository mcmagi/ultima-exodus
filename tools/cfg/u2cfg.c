/* u2cfg.c */


#include <stdio.h>				/* printf, sprintf, BUFSIZ */
#include <stdlib.h>				/* NULL, exit */
#include <string.h>				/* strcmp, strcpy */

#include "u2cfg.h"				/* defs for u2cfg program */
#include "gendefs.h"			/* general use defs */
#include "MenuOption.h"			/* MenuOption, option_menu */
#include "option.h"				/* option functions */
#include "mods.h"				/* mod functions */
#include "themes.h"				/* theme functions */
#include "File.h"				/* file handling */
#include "List.h"				/* List */
#include "IniCfg.h"				/* IniCfg */
#include "menuutil.h"			/* clear_screen */
#include "debug.h"


int main(int argc, const char *argv[])
{
	struct u2cfg cfg;
	BOOL gen_defaults = FALSE;		/* flag to generate defaults only */
	int option;						/* option */
	int sub_option;					/* sub menu option */
	File *file = NULL;				/* Config file pointer (owned) */
	IniCfg *iniCfg = NULL;			/* Ini option data (owned) */
	List *themeList = NULL;			/* theme list (owned) */
	const char *themeId = NULL;		/* selected theme (reference) */
	List *modList = NULL;			/* mod list (owned) */
	const char *modId = NULL;		/* selected mod (reference) */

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
				do
				{
					sub_option = video_menu(cfg.video);
				}
				while ((sub_option < VIDEO_CGA_OPT || sub_option > VIDEO_EGA_OPT) && sub_option != MAIN_MENU_OPT);

				if (sub_option != MAIN_MENU_OPT)
				{
					cfg.video = sub_option - 1;
					cfg.theme[0] = 0;
					free_menu_options(themeList);
					themeList = get_theme_options(iniCfg, DATA_PATH, cfg.video);
				}
				break;

			case THEME_OPT:
				if (themeList->size >= 2)
				{
					themeId = option_menu(themeList, cfg.theme, U2UP_STR, "Themes");
					sprintf(cfg.theme, "%.3s", themeId); // THEME_SZ = 3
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
					modId = option_menu(modList, cfg.mod, U3UP_STR, "Scenario Mods");
					sprintf(cfg.mod, "%.8s", modId); // MOD_SZ = 8
				}
				break;

			case SAVE_QUIT_OPT:
				save_u2cfg(file, cfg);
				option = QUIT_OPT;
				break;
		}
	}
	while (option != QUIT_OPT);

	/* close the file */
	close_file(file);

	free_menu_options(modList);
	free_menu_options(themeList);
	ini_free(iniCfg);

	return SUCCESS;
}


int menu(const List *themeList, const List *modList, struct u2cfg cfg)
{
	const MenuOption *o = NULL;			/* selected theme option (reference) */

	/* print the menu */
	clear_screen();
	printf("\n%s Configuration\n\n", U2UP_STR);

	printf("%d - Video:          %s\n", VIDEO_OPT,
		 cfg.video == VIDEO_CGA ? VIDEO_CGA_STR :
		 cfg.video == VIDEO_CGA_COMP ? VIDEO_CGA_COMP_STR :
		 cfg.video == VIDEO_EGA ? VIDEO_EGA_STR :
		 cfg.video == VIDEO_VGA ? VIDEO_VGA_STR :
			 EMPTY_STR);

	o = get_selected_menu_option(themeList, cfg.theme);
	if (themeList->size >= 2)
		printf("%d - Theme:          %s\n", THEME_OPT, o == NULL ? cfg.theme : o->name);
	else
		printf("    Theme:          %s\n", o == NULL ? cfg.theme : o->name);

	printf("%d - Autosave:       %s\n", AUTOSAVE_OPT, cfg.autosave ? ENABLED_STR : DISABLED_STR);
	printf("%d - Frame Limiter:  %s\n", FRAMELIMITER_OPT, cfg.framelimiter ? ENABLED_STR : DISABLED_STR);
	printf("%d - Stat Boost Fix: %s\n", GAMEPLAY_FIXES_OPT, cfg.gameplay_fixes ? ENABLED_STR : DISABLED_STR);

	o = get_selected_menu_option(modList, cfg.mod);
	if (modList->size >= 2)
		printf("%d - Scenario Mods:  %s\n", MOD_OPT, o == NULL ? cfg.mod : o->name);
	else if (modList->size == 1)
		printf("    Scenario Mods:  %s\n", o == NULL ? cfg.mod : o->name);

	printf("\n%c - Save & Quit\n", SAVE_QUIT_OPT);
	printf("%c - Quit without Saving\n", QUIT_OPT);
	printf("\noption: ");

	return get_option();
}

int video_menu(int video)
{
	clear_screen();
	printf("\n%s Configuration - Video Mode\n\n", U2UP_STR);
	printf("%s %d - %s\n",
		video == VIDEO_CGA ? SELECTED_CHAR : UNSELECTED_CHAR,
		VIDEO_CGA_OPT, VIDEO_CGA_STR);
	printf("%s %d - %s\n",
		video == VIDEO_CGA_COMP ? SELECTED_CHAR : UNSELECTED_CHAR,
		VIDEO_CGA_COMP_OPT, VIDEO_CGA_COMP_STR);
	printf("%s %d - %s\n",
		video == VIDEO_EGA ? SELECTED_CHAR : UNSELECTED_CHAR,
		VIDEO_EGA_OPT, VIDEO_EGA_STR);
	printf("\n  %c - Return to Main Menu\n", MAIN_MENU_OPT);
	printf("\n  option: ");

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
