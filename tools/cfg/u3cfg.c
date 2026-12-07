/* u3cfg.c */


#include <stdio.h>					/* printf, sprintf, BUFSIZ */
#include <stdlib.h>					/* NULL, exit */
#include <string.h>					/* strcmp, strcpy */

#include "u3cfg.h"					/* defs for u3cfg program */
#include "cfg.h"					/* shared cfg menu constants */
#include "status.h"					/* status functions, indices and values */
#include "MenuOption.h"				/* MenuOption, option_menu */
#include "video.h"					/* video menu functions */
#include "mods.h"					/* mod menu functions */
#include "themes.h"					/* theme menu functions */

#include "../common/gendefs.h"		/* BOOL, MATCH */
#include "../common/File.h"			/* file handling */
#include "../common/List.h"			/* List */
#include "../common/IniCfg.h"		/* IniCfg */
#include "../common/cloudsave.h"	/* find_cloud_file */
#include "../common/debug.h"


int main(int argc, const char *argv[])
{
	struct u3cfg cfg;
	BOOL gen_defaults = FALSE;		/* flag to generate defaults only */
	int option;						/* option */
	int confirmation;				/* confirmation option */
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
	cfg = get_u3cfg(file, gen_defaults);
	close_file(file);

	videoList = get_video_options(iniCfg);
	themeList = get_theme_options(iniCfg, DATA_PATH, cfg.video);
	modList = get_mod_options(iniCfg);

	do
	{
		if (! gen_defaults)
		{
			/* get user selection */
			mainMenuList = get_main_menu_options(cfg, iniCfg, themeList, modList);
			option = main_menu(mainMenuList, U3UP_STR);
			free_main_menu_options(mainMenuList);
		}
		else
			option = SAVE_QUIT_OPT;

		switch (option)
		{
			case VIDEO_OPT:
				subOption = option_menu(videoList, as_int_option(cfg.video),
					U3UP_STR, MENU_VIDEO_CONFIG_STR);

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
					subOption = option_menu(themeList, as_str_option(cfg.theme), U3UP_STR, MENU_THEMES_CONFIG_STR);
					sprintf(cfg.theme, "%.3s", subOption.data.str); // THEME_SZ = 3
				}
				break;

			case MUSIC_OPT:
				if (cfg.music == MUSIC_MIDI)
					cfg.music = MUSIC_NONE;
				else
					cfg.music = MUSIC_MIDI;
				break;

			case AUTOSAVE_OPT:
				cfg.autosave = ! cfg.autosave;
				break;

			case FRAMELIMITER_OPT:
				cfg.framelimiter = ! cfg.framelimiter;
				break;

			case GAMEPLAY_FIXES_OPT:
				cfg.gameplay_fixes = ! cfg.gameplay_fixes;
				break;

			case MOON_PHASE_OPT:
				cfg.moon_phases = ! cfg.moon_phases;
				break;

			case MOD_OPT:
				if (modList->size >= 2)
				{
					subOption = option_menu(modList, as_str_option(cfg.mod), U3UP_STR, MENU_MODS_CONFIG_STR);
					sprintf(cfg.mod, "%.8s", subOption.data.str); // MOD_SZ = 8
				}
				break;

			case SFX_OPT:
				if (cfg.sfx == SFX_ORIG)
					cfg.sfx = SFX_TIMED;
				else
					cfg.sfx = SFX_ORIG;
				break;

			case SAVE_FOLDER_OPT:
				confirmation = show_save_folder_confirmation(
					iniCfg, U3UP_STR, cfg.save_folder);
				if (confirmation == YES_OPT)
					cfg.save_folder = ! cfg.save_folder;
				break;

			case SAVE_QUIT_OPT:
				file = find_cloud_file(CFG);
				save_u3cfg(file, cfg);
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

List * get_main_menu_options(struct u3cfg cfg, const IniCfg *iniCfg, const List *themeList, const List *modList)
{
	const MenuOption *o;		/* selected theme option (reference) */
	List *list;					/* menu option list (owned, returned) */
	char *saveFolderStr;		/* (owned, freed) */

	list = list_create();

	/* video & themes */
	list_add(list, create_main_menu_option(VIDEO_OPT, MENU_VIDEO_STR,
		get_video_str(cfg.video)));
	o = get_selected_menu_option(themeList, as_str_option(cfg.theme));
	list_add(list, create_main_menu_option(
		/* only changeable if there's at least 2 themes */
		themeList->size >= 2 ? THEME_OPT : HIDE_OPT,
		MENU_THEME_STR,
		o == NULL ? cfg.theme : o->name));

	/* music & sfx */
	list_add(list, create_main_menu_option(MUSIC_OPT, MENU_MUSIC_STR,
		cfg.music == MUSIC_NONE ? MUSIC_NONE_STR :
		cfg.music == MUSIC_MIDI ? MUSIC_MIDI_STR :
		EMPTY_STR));
	list_add(list, create_main_menu_option(SFX_OPT, MENU_SFX_STR,
		cfg.sfx == SFX_ORIG ? SFX_ORIG_STR :
		cfg.sfx == SFX_TIMED ? SFX_TIMED_STR :
		EMPTY_STR));

	/* gameplay options/enhancements */
	list_add(list, create_main_menu_option(AUTOSAVE_OPT, MENU_AUTOSAVE_STR,
		cfg.autosave ? ENABLED_STR : DISABLED_STR));
	list_add(list, create_main_menu_option(FRAMELIMITER_OPT, MENU_FRAME_LIMITER_STR,
		cfg.framelimiter ? ENABLED_STR : DISABLED_STR));
	list_add(list, create_main_menu_option(MOON_PHASE_OPT, MENU_U3_MOON_PHASE_STR,
		cfg.moon_phases ? ENABLED_STR : DISABLED_STR));
	list_add(list, create_main_menu_option(GAMEPLAY_FIXES_OPT, MENU_U3_GAMEPLAY_STR,
		cfg.gameplay_fixes ? ENABLED_STR : DISABLED_STR));

	/* mods */
	o = get_selected_menu_option(modList, as_str_option(cfg.mod));
	list_add(list, create_main_menu_option(
		/* only changeable if there's at least 2 mods */
		modList->size >= 2 ? MOD_OPT : HIDE_OPT,
		MENU_MODS_STR,
		o == NULL ? cfg.mod : o->name));

	/* save folder */
	if (! is_default_mod(iniCfg, o->value.data.str))
	{
		/* show custom mod's save folder only if one is selected */
		saveFolderStr = get_save_folder_option_str(iniCfg, o->value.data.str, cfg.save_folder);
		list_add(list, create_main_menu_option(
			/* cannot change save folder of custom mods */
			HIDE_OPT, MENU_MOD_SAVE_FOLDER_STR, saveFolderStr));
	}
	/* always show save folder of main scenario */
	o = get_selected_menu_option(modList, as_str_option(get_default_mod(iniCfg)));
	saveFolderStr = get_save_folder_option_str(iniCfg, o->value.data.str, cfg.save_folder);
	list_add(list, create_main_menu_option(
		SAVE_FOLDER_OPT, MENU_SAVE_FOLDER_STR, saveFolderStr));
	free(saveFolderStr);

	return list;
}

void set_defaults(unsigned char data[])
{
	data[MUSIC_INDEX] = MUSIC_MIDI;
	data[AUTOSAVE_INDEX] = OFF;
	data[FRAMELIMITER_INDEX] = ON;
	data[VIDEO_INDEX] = VIDEO_VGA;
	data[U3_MOONS_INDEX] = ON;
	data[GAMEPLAY_FIXES_INDEX] = ON;
	data[SFX_INDEX] = SFX_TIMED;
	data[SAVE_FOLDER_INDEX] = OFF;
	data[THEME_INDEX] = '\0';
	strcpy(&data[MOD_INDEX], MOD_DEFAULT);
}

struct u3cfg get_u3cfg(File *file, BOOL gen_defaults)
{
	unsigned char data[CFG_SZ];			/* data string */
	struct u3cfg cfg;

	/* initialize data array to defaults */
	set_defaults(data);

	/* read config file */
	if (! gen_defaults)
		get_cfg_data(file, data);

	/* populate struct */
	cfg.video = get_status(data, VIDEO_INDEX);
	get_status_str(data, THEME_INDEX, cfg.theme, THEME_SZ);
	cfg.theme[THEME_SZ] = '\0';
	cfg.music = get_status(data, MUSIC_INDEX);
	cfg.autosave = get_status_bool(data, AUTOSAVE_INDEX);
	cfg.framelimiter = get_status_bool(data, FRAMELIMITER_INDEX);
	cfg.moon_phases = get_status_bool(data, U3_MOONS_INDEX);
	cfg.gameplay_fixes = get_status_bool(data, GAMEPLAY_FIXES_INDEX);
	cfg.sfx = get_status(data, SFX_INDEX);
	cfg.save_folder = get_status(data, SAVE_FOLDER_INDEX);
	get_status_str(data, MOD_INDEX, cfg.mod, MOD_SZ);
	cfg.mod[MOD_SZ] = '\0';

	return cfg;
}

void save_u3cfg(File *file, struct u3cfg cfg)
{
	unsigned char data[CFG_SZ];			/* data string */

	/* populate data array */
	set_status(data, VIDEO_INDEX, cfg.video);
	set_status(data, MUSIC_INDEX, cfg.music);
	set_status_bool(data, AUTOSAVE_INDEX, cfg.autosave);
	set_status_bool(data, FRAMELIMITER_INDEX, cfg.framelimiter);
	set_status_bool(data, U3_MOONS_INDEX, cfg.moon_phases);
	set_status(data, GAMEPLAY_FIXES_INDEX, cfg.gameplay_fixes);
	set_status(data, SFX_INDEX, cfg.sfx);
	set_status(data, SAVE_FOLDER_INDEX, cfg.save_folder);
	set_status_str(data, THEME_INDEX, cfg.theme, THEME_SZ);
	set_status_str(data, MOD_INDEX, cfg.mod, MOD_SZ);

	/* overwrite file data */
	save_cfg_data(file, data);
}
