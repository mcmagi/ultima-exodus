/*
 * File:   mods.c
 * Author: Michael C. Maggio
 *
 * Created on December 3, 2026, 9:05 AM
 */

#include <stdlib.h>				/* NULL */
#include <string.h>				/* strcmp, strcpy, strcat */

#include "gendefs.h"
#include "mods.h"
#include "MenuOption.h"         /* MenuOption */
#include "filepath.h"			/* concat_path */
#include "IniCfg.h"             /* IniCfg */
#include "File.h"			    /* file handling */
#include "List.h"               /* List */

#define INI_SECTION_MODS	"mods"
#define INI_KEY_MODLIST 	"modlist"
#define MOD_SUFFIX          ".mod"
#define MOD_BASENAME_SZ     13

List * get_mod_options(const IniCfg *iniCfg, const char *dataPath)
{
	StrList *modList;						/* list of mods (owned & free) */
	const char *modKey;						/* mod key (reference) */
	const char *description;				/* mod description (reference) */
	char modBasename[MOD_BASENAME_SZ];		/* mod base filename */
	char modFilename[BUFSIZ];				/* mod filename with path */
	File *modFile;							/* mod file (owned & free) */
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
		strcpy(modBasename, modKey);
		strcat(modBasename, MOD_SUFFIX);
		description = ini_get_value(iniCfg, INI_SECTION_MODS, modBasename);

		/* check if mod file exists */
		concat_path(modFilename, dataPath, modBasename);
		modFile = stat_file(modFilename);

		if (! modFile->newfile && description != NULL)
		{
			/* create option entry */
			o = create_menu_option(as_str_option(modKey), description);
			list_add(optionList, o);
		}

		close_file(modFile);
	}

	free_strlist(modList);

	return optionList;
}
