/* cloudsave.c */

#include <string.h>			/* strstr */

#include "cloudsave.h"
#include "gendefs.h"		/* general use defs */
#include "File.h"			/* file handling */
#include "filepath.h"		/* concat_path */
#include "debug.h"


/*
 * data handling functions
 */

BOOL has_cloud_saves()
{
	const CloudType cloudType = get_cloud_provider();
	return cloudType == CLOUD_TYPE_GOG || cloudType == CLOUD_TYPE_STEAM;
}

CloudType get_cloud_provider()
{
#ifdef __DOS__
	/* if running in dosbox, we cannot (nor should we) detect cloud presence */
	return CLOUD_TYPE_NONE;
#else
	static BOOL checked = FALSE;					/* remember result so we don't keep rechecking */
	static CloudType cloudType = CLOUD_TYPE_NONE;	/* cloud type result */
	File *f;										/* cloud save dir reference (owned, freed) */
	const char *cwd;								/* current working dir (reference) */

	if (! checked)
	{
		cwd = get_cwd();

		if (DEBUG)
			printf("steam/ea cloud saves check: cwd: %s\n", cwd);

		if (strstr(cwd, STEAM_DIR) != NULL)
			cloudType = CLOUD_TYPE_STEAM;
		else if (strstr(cwd, EA_DIR) != NULL)
			cloudType = CLOUD_TYPE_EA;
		else
		{
			/* check if cloud saves dir exists */
			f = stat_file(GOG_CLOUD_SAVES_DIR);
			if (f->exists && f->dir)
				cloudType = CLOUD_TYPE_GOG;
			if (DEBUG)
			{
				printf("gog cloud saves check: %s, exists: %s, dir: %s\n",
					GOG_CLOUD_SAVES_DIR,
					f->exists ? "yes" : "no",
					f->dir ? "yes" : "no");
			}
			close_file(f);
		}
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

File * find_src_cloud_file(const char *filename)
{
	const char *searchdirs[] = {GOG_CLOUD_SAVES_DIR, CURRENT_DIR};
	File *f;				/* file (owned, moved) */

	if (has_cloud_saves())
	{
		/* when cloud saves are detected, prefer loading from cloud saves dir;
		 * fallback to current dir */
		f = find_file(filename, searchdirs, 2);
	}
	else
	{
		f = stat_file(filename);
	}

	if (DEBUG)
		printf("find_src_cloud_file: %s\n", f->filename);
	return f;
}

File * find_dest_cloud_file(const char *filename)
{
	char fullpath[BUFSIZ];
	File *f;				/* file (owned, moved) */

	if (has_cloud_saves())
	{
		/* when cloud saves are detected always save config to cloud saves dir */
		concat_path(fullpath, GOG_CLOUD_SAVES_DIR, filename);
		f = stat_file(fullpath);
	}
	else
	{
		f = stat_file(filename);
	}

	if (DEBUG)
		printf("find_dest_cloud_file: %s\n", f->filename);
	return f;
}
