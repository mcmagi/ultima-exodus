/* u2cfg.c */


#include <stdio.h>				/* printf, BUFSIZ */
#include <stdlib.h>				/* NULL */
#include <string.h>				/* strcmp, strcpy */

#include "u2cfg.h"				/* defs for u2cfg program */
#include "gendefs.h"			/* general use defs */
#include "MenuOption.h"			/* Option */
#include "option.h"				/* option functions */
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
	File *iniFile = NULL;			/* Ini file pointer (owned) */
	IniCfg *iniCfg = NULL;			/* Ini option data (owned) */
	char *themePrefix;				/* theme filename prefix (reference) */
	List *themeList = NULL;			/* theme list (owned) */

	if (argc >= 2 && strcmp(argv[1], OPT_GEN_DEFAULTS) == MATCH)
		gen_defaults = TRUE;

	if (argc >= 2 && strcmp(argv[1], OPT_VERBOSE) == MATCH)
		DEBUG = TRUE;

	/* get ini data */
	iniFile = stat_file(INI);
	if (! iniFile->newfile)
	{
		open_file(iniFile, READONLY_MODE);
		iniCfg = ini_load(iniFile);
	}
	close_file(iniFile);

	/* get file structure, then get data from it */
	file = stat_file(CFG);
	cfg = get_u2cfg(file, gen_defaults);

	themePrefix = get_theme_prefix(cfg.video);
	themeList = get_theme_options(iniCfg, themePrefix, DATA_PATH);

	do
	{
		if (! gen_defaults)
			/* get user selection */
			option = menu(themeList, cfg);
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
					free_options(themeList);
					themePrefix = get_theme_prefix(cfg.video);
					themeList = get_theme_options(iniCfg, themePrefix, DATA_PATH);
				}
				break;

			case THEME_OPT:
				strcpy(cfg.theme, theme_menu(themeList, cfg.theme));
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

			case SAVE_QUIT_OPT:
				save_u2cfg(file, cfg);
				option = QUIT_OPT;
				break;
		}
	}
	while (option != QUIT_OPT);

	/* close the file */
	close_file(file);

	free_options(themeList);
	ini_free(iniCfg);

	return SUCCESS;
}


int menu(List *themeList, struct u2cfg cfg)
{
	const Option *o = NULL;			/* selected theme option (reference) */

	/* print the menu */
	clear_screen();
	printf("\n%s Configuration\n\n", U2UP_STR);

	printf("%d - Video:          %s\n", VIDEO_OPT,
		 cfg.video == VIDEO_CGA ? VIDEO_CGA_STR :
		 cfg.video == VIDEO_CGA_COMP ? VIDEO_CGA_COMP_STR :
		 cfg.video == VIDEO_EGA ? VIDEO_EGA_STR :
		 cfg.video == VIDEO_VGA ? VIDEO_VGA_STR :
			 EMPTY_STR);

	o = get_selected_option(themeList, cfg.theme);
	if (themeList->size >= 2)
		printf("%d - Theme:          %s\n", THEME_OPT, o == NULL ? cfg.theme : o->name);
	else
		printf("    Theme:          %s\n", o == NULL ? cfg.theme : o->name);

	printf("%d - Autosave:       %s\n", AUTOSAVE_OPT, cfg.autosave ? ENABLED_STR : DISABLED_STR);
	printf("%d - Frame Limiter:  %s\n", FRAMELIMITER_OPT, cfg.framelimiter ? ENABLED_STR : DISABLED_STR);
	printf("%d - Stat Boost Fix: %s\n", GAMEPLAY_FIXES_OPT, cfg.gameplay_fixes ? ENABLED_STR : DISABLED_STR);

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

char * theme_menu(List *list, char *themeId)
{
	int i;							/* loop counter */
	int option;						/* inputted option */
	BOOL option_valid = FALSE;		/* option validation result */
	Option *o = NULL;				/* option entry (reference) */
	BOOL selected;					/* option selected */

	do
	{
		clear_screen();
		printf("\n%s Configuration - Theme\n\n", U2UP_STR);

		/* print all entries */
		for (i = 0; i < list->size && i < 10; i++)
		{
			o = (Option *) list->entries[i];
			selected = strcmp(o->value, themeId) == MATCH;

			printf("%s %d - %s\n",
				selected ? SELECTED_CHAR : UNSELECTED_CHAR,
				i+1, o->name);
		}
		printf("\n  %c - Return to Main Menu\n", MAIN_MENU_OPT);
		printf("\n  option: ");

		option = get_option();
		option_valid = (option > 0 && option <= list->size && option < 10) || option == MAIN_MENU_OPT;
		if (! option_valid)
			printf("\nInvalid option!\n");
	}
	while (! option_valid);

	/* resolve selection to theme id */
	if (option != MAIN_MENU_OPT)
		themeId = ((Option *) list->entries[option-1])->value;

	return themeId;
}

char * get_theme_prefix(int video)
{
	return video == VIDEO_VGA ? "VGATHEME" :
		video == VIDEO_EGA ? "EGATHEME" :
		"CGATHEME";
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
	data[MOD_INDEX] = OFF;
	data[THEME_INDEX] = '\0';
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
	set_status(data, MOD_INDEX, OFF);
	set_status_str(data, THEME_INDEX, cfg.theme, THEME_SZ);

	/* overwrite file data */
	save_cfg_data(file, data);
}
