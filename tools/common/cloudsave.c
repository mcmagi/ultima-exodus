/* cloudsave.c */

#include <string.h>			/* strstr */

#include "cloudsave.h"
#include "gendefs.h"		/* general use defs */
#include "File.h"			/* file handling */
#include "debug.h"
#include "DirList.h"


/*
 * data handling functions
 */

BOOL has_cloud_saves()
{
	const CloudType cloudType = get_cloud_provider();
	return cloudType == CLOUD_TYPE_GOG || cloudType == CLOUD_TYPE_STEAM;
}

static BOOL is_steam_install()
{
	const char *cwd;								/* current working dir (reference) */

	/* check if we are under steamapps dir */
	cwd = get_cwd();
	if (DEBUG)
		printf("steam install check: cwd: %s\n", cwd);

	return strstr(cwd, STEAM_DIR) != NULL;
}

static BOOL is_gog_install()
{
	static BOOL result = FALSE;					/* remember result so we don't keep rechecking */
	File *f;									/* cloud save dir reference (owned, freed) */
	DirList *dirList;
	int i;

	/* check if goggame-*.info file exists */
	f = stat_file(CURRENT_DIR);
	dirList = list_dir(f, GOG_INFO_SUFFIX);

	for (i = 0; i < dirList->size; i++)
	{
		if (DEBUG)
			printf("gog install check: info file: %s\n", dirList->entries[i]->basename);

		if (strstr(dirList->entries[i]->basename, GOG_INFO_PREFIX) != NULL)
		{
			result = TRUE;
			break;
		}
	}

	free_dirlist(dirList);
	close_file(f);

	return result;
}

static BOOL is_ea_install()
{
	static BOOL result = FALSE;					/* remember result so we don't keep rechecking */
	File *f;									/* cloud save dir reference (owned, freed) */

	/* check if EA-specific dosbox.par exists */
	f = stat_file(EA_DOSBOX_PAR);
	if (f->exists)
		result = TRUE;
	if (DEBUG)
	{
		printf("EA install check: %s, exists: %s\n",
			EA_DOSBOX_PAR,
			f->exists ? "yes" : "no");
	}
	close_file(f);

	return result;
}

CloudType get_cloud_provider()
{
#ifdef __DOS__
	/* if running in dosbox, we cannot (nor should we) detect cloud presence */
	return CLOUD_TYPE_NONE;
#else
	static BOOL checked = FALSE;					/* remember result so we don't keep rechecking */
	static CloudType cloudType = CLOUD_TYPE_NONE;	/* cloud type result */

	if (! checked)
	{
		if (is_steam_install())
			cloudType = CLOUD_TYPE_STEAM;
		else if (is_ea_install())
			cloudType = CLOUD_TYPE_EA;
		else if (is_gog_install())
			cloudType = CLOUD_TYPE_GOG;

		checked = TRUE;
	}

	return cloudType;

#endif
}

const char * get_cloud_provider_str()
{
	const CloudType cloudType = get_cloud_provider();
	return cloudType == CLOUD_TYPE_GOG ? CLOUD_PROVIDER_GOG_STR :
		cloudType == CLOUD_TYPE_STEAM ? CLOUD_PROVIDER_STEAM_STR :
		cloudType == CLOUD_TYPE_EA ? CLOUD_PROVIDER_EA_STR :
		NULL;
}

File * find_cloud_file(const char *filename)
{
	const char *searchdirs[] = {GOG_CLOUD_SAVES_DIR, CURRENT_DIR};
	File *f = NULL;				/* file (owned, moved) */

	if (get_cloud_provider() == CLOUD_TYPE_GOG)
	{
		/* when gog cloud saves are detected, first check cloud saves dir;
		 * then fallback to current dir */
		f = find_file(filename, searchdirs, 2);
	}

	/* if no file was found, stat local file */
	if (f == NULL)
		f = stat_file(filename);

	if (DEBUG)
		printf("find_cloud_file: %s\n", f->filename);
	return f;
}
