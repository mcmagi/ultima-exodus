/*
 * File:   themes.c
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#include <stdlib.h>				/* NULL */
#include <string.h>				/* strncasecmp, strlen */

#include "themes.h"
#include "MenuOption.h"         /* Option */
#include "video.h"				/* video mode values */

#include "../common/gendefs.h"
#include "../common/IniCfg.h"           /* IniCfg */
#include "../common/DirList.h"			/* directory handling */
#include "../common/File.h"			    /* file handling */
#include "../common/List.h"             /* List */
#include "../common/stringutil.h"		/* strclone, strconcat */
#include "../common/filepath.h"			/* FileParts */

#define INI_SECTION_THEMES			"themes"
#define INI_KEY_SUFFIX_DESC			".description"
#define INI_KEY_DESC_SZ				30

List * get_theme_options(const IniCfg *iniCfg, const char *dataPath, int video)
{
	List *fileList;							/* theme list (owned & free) */
	List *optionList;						/* option list (owned & returned) */
	MenuOption *o = NULL;					/* option (owned & returned) */
	char *themeFilename;					/* theme filename (reference) */
	FileParts *fileparts;					/* theme filename parts (owned & free) */
	int i;									/* loop counter */
	const char *themePrefix;				/* theme prefix (reference) */

	/* get list of matching filenames */
	themePrefix = get_theme_prefix(video);
	fileList = filter_dirlist(dataPath, themePrefix);
	optionList = list_create();

	/* create default option entry */
	o = create_menu_option(as_str_option(""), get_theme_name(iniCfg, themePrefix), get_theme_description(iniCfg, themePrefix));
	list_add(optionList, o);

	for (i = 0; i < fileList->size; i++)
	{
		themeFilename = (char *) fileList->entries[i];
		fileparts = split_filename(themeFilename);

		if (fileparts->ext != NULL)
		{
			/* create option entry */
			o = create_menu_option(as_str_option(fileparts->ext), get_theme_name(iniCfg, themeFilename), get_theme_description(iniCfg, themeFilename));
			list_add(optionList, o);
		}

		free_fileparts(fileparts);
	}

	list_free(fileList);

	return optionList;
}

const char * get_theme_prefix(int video)
{
	return video == VIDEO_VGA ? "VGATHEME" :
		video == VIDEO_EGA ? "EGATHEME" :
		"CGATHEME";
}

const char * get_theme_name(const IniCfg *iniCfg, const char *filename)
{
	const char *name = NULL;			/* theme name (reference) */

	name = ini_get_value(iniCfg, INI_SECTION_THEMES, filename);

	return name != NULL ? name : filename;
}

const char * get_theme_description(const IniCfg *iniCfg, const char *filename)
{
	const char *desc = NULL;			/* theme description (reference) */
	char descKey[INI_KEY_DESC_SZ];		/* theme description ini key */

	strcpy(descKey, filename);
	strcat(descKey, INI_KEY_SUFFIX_DESC);

	return ini_get_value(iniCfg, INI_SECTION_THEMES, descKey);
}

List * filter_dirlist(const char *dirname, const char *prefix)
{
	File *dir;				/* dir file (owned & free) */
	DirList *dirlist;		/* dir listing (owned & free) */
	List *list;				/* filtered filename list (owned & returned) */
	const char *filename;	/* filename (reference) */
	int i;					/* loop counter */
	int len;				/* prefix length */

	dir = stat_file(dirname);
	dirlist = list_dir(dir, NULL);
	list = list_create();
	len = strlen(prefix);

	/* add matching filename entries */
	for (i = 0; i < dirlist->size; i++)
	{
		filename = dirlist->entries[i]->basename;
		if (strncasecmp(filename, prefix, len) == MATCH)
			list_add(list, strclone(filename));
	}

	free_dirlist(dirlist);
	close_file(dir);

	return list;
}
