/*
 * File:   themes.c
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#include <stdlib.h>				/* NULL */
#include <string.h>				/* strcmp */

#include "gendefs.h"
#include "themes.h"
#include "IniCfg.h"             /* IniCfg */
#include "DirList.h"			/* directory handling */
#include "File.h"			    /* file handling */
#include "List.h"               /* List */
#include "stringutil.h"			/* strclone */
#include "filepath.h"			/* FileParts */

#define INI_SECTION_THEMES	"themes"

List * get_theme_options(IniCfg *iniCfg, char *themePrefix)
{
	List *fileList;							/* theme list (owned & free) */
	List *optionList;						/* option list (owned & returned) */
	Option *o = NULL;						/* option (owned & returned) */
	char *dataPath;							/* location of data files (reference) */
	char *themeFilename;					/* theme filename (reference) */
	FileParts *fileparts;					/* theme filename parts (owned & free) */
	int i;									/* loop counter */

	dataPath = ini_get_value(iniCfg, NULL, "datapath");
	if (dataPath == NULL)
		dataPath = ".";

	/* get list of matching filenames */
	fileList = filter_dirlist(dataPath, themePrefix);
	optionList = list_create();

	/* create default option entry */
	o = (Option *) malloc(sizeof(Option));
	o->value = strclone("");
	o->name = strclone(get_theme_name(iniCfg, themePrefix));
	list_add(optionList, o);

	for (i = 0; i < fileList->size; i++)
	{
		themeFilename = (char *) fileList->entries[i];
		fileparts = split_filename(themeFilename);

		if (fileparts->ext[0] != 0)
		{
			/* create option entry */
			o = (Option *) malloc(sizeof(Option));
			o->value = strclone(fileparts->ext);
			o->name = strclone(get_theme_name(iniCfg, themeFilename));
			list_add(optionList, o);
		}

		free_fileparts(fileparts);
	}

	list_free(fileList);

	return optionList;
}

Option * get_selected_option(List *themeList, char *selected)
{
	int i;			/* loop counter */
	Option *o;		/* option (owned & returned) */

	for (i = 0; i < themeList->size; i++)
	{
		o = (Option *) themeList->entries[i];

		if (strcmp(o->value, selected) == MATCH)
			return o;
	}

	return NULL;
}

void free_options(List *list)
{
	int i;			/* loop counter */
	Option *o;		/* option (owned & returned) */

	/* free data within in each option entry */
	for (i = 0; i < list->size; i++)
	{
		o = (Option *) list->entries[i];
		free(o->name);
		free(o->value);
	}

	list_free(list);
}

char * get_theme_name(IniCfg *iniCfg, char *filename)
{
	char *name = NULL;			/* theme name (reference) */

	if (iniCfg != NULL)
		name = ini_get_value(iniCfg, INI_SECTION_THEMES, filename);

	return name != NULL ? name : filename;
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
