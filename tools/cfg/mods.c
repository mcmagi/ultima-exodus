/*
 * File:   mods.c
 * Author: Michael C. Maggio
 *
 * Created on December 3, 2026, 9:05 AM
 */

#include <stdio.h>					/* BUFSIZ */
#include <stdlib.h>					/* NULL */
#include <string.h>					/* strcmp, strcpy, strcat */

#include "cfg.h"
#include "mods.h"
#include "MenuOption.h"				/* MenuOption */

#include "../common/gendefs.h"
#include "../common/cloudsave.h"	/* get_cloud_provider */
#include "../common/IniCfg.h"		/* IniCfg */
#include "../common/List.h"			/* List */
#include "../common/stringutil.h"	/* StrList */

#define INI_SECTION_MODS			"mods"
#define INI_SECTION_SAVE_FOLDER		"save_folder"
#define INI_KEY_MODLIST 			"modlist"
#define INI_KEY_DEFAULT 			"default"
#define INI_KEY_SAVE_FILES			"save_files"
#define MOD_SUFFIX					".mod"
#define MOD_BASENAME_SZ				13
#define INI_KEY_DESC_SZ				30
#define INI_KEY_SUFFIX_DESC			".description"

List * get_mod_options(const IniCfg *iniCfg)
{
	StrList *modList;						/* list of mods (owned & free) */
	const char *modKey;						/* mod key (reference) */
	const char *name;						/* mod name (reference) */
	const char *description;				/* mod description (reference) */
	List *optionList;						/* option list (owned & returned) */
	MenuOption *o = NULL;					/* option (owned & returned) */
	int i;									/* loop counter */

	/* get configured module list */
	modList = ini_get_value_list(iniCfg, INI_SECTION_MODS, INI_KEY_MODLIST);
	optionList = list_create();

	for (i = 0; i < modList->size; i++)
	{
		/* get mod basename & lookup in ini */
		modKey = modList->entries[i];
		name = get_mod_name(iniCfg, modKey);
		description = get_mod_description(iniCfg, modKey);

		if (name != NULL)
		{
			/* create option entry */
			o = create_menu_option(as_str_option(modKey), name, description);
			list_add(optionList, o);
		}
	}

	free_strlist(modList);

	return optionList;
}

const char * get_mod_name(const IniCfg *iniCfg, const char *modKey)
{
	char modBasename[MOD_BASENAME_SZ];		/* mod base filename */

	strcpy(modBasename, modKey);
	strcat(modBasename, MOD_SUFFIX);

	/* lookup basename -> description in ini */
	return ini_get_value(iniCfg, INI_SECTION_MODS, modBasename);
}

const char * get_mod_description(const IniCfg *iniCfg, const char *modKey)
{
	char descKey[INI_KEY_DESC_SZ];		/* mod description ini key */

	strcpy(descKey, modKey);
	strcat(descKey, MOD_SUFFIX);
	strcat(descKey, INI_KEY_SUFFIX_DESC);

	/* lookup basename -> description in ini */
	return ini_get_value(iniCfg, INI_SECTION_MODS, descKey);
}

const char * get_default_mod(const IniCfg *iniCfg)
{
	/* default mod from ini config */
	return ini_get_value(iniCfg, INI_SECTION_MODS, INI_KEY_DEFAULT);
}

BOOL is_default_mod(const IniCfg *iniCfg, const char *modKey)
{
	return strcmp(get_default_mod(iniCfg), modKey) == MATCH;
}

const char * get_save_folder(const IniCfg *iniCfg, const char *modKey)
{
	return ini_get_value(iniCfg, INI_SECTION_SAVE_FOLDER, modKey);
}

char * get_save_folder_option_str(const IniCfg *iniCfg, const char *modKey, BOOL enabled)
{
	const char *saveFolder;		/* save folder for selected mod (reference) */
	char *optionStr;			/* (owned, freed) */

	saveFolder = get_save_folder(iniCfg, modKey);
	if (! is_default_mod(iniCfg, modKey) || enabled)
		/* non-default mods always use subfolder */
		optionStr = strconcat(SAVE_SUBFOLDER_STR, saveFolder);
	else if (get_cloud_provider() == CLOUD_TYPE_STEAM)
		/* disabled & steam */
		optionStr = strconcat(SAVE_FOLDER_ROOT_STR, SAVE_FOLDER_STEAM_STR);
	else
		/* disabled */
		optionStr = strconcat(SAVE_FOLDER_ROOT_STR, SAVE_FOLDER_OTHER_STR);
	return optionStr;
}

StrList * get_save_files(const IniCfg *iniCfg)
{
	return ini_get_value_list(iniCfg, INI_SECTION_SAVE_FOLDER, INI_KEY_SAVE_FILES);
}
