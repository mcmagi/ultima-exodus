/* cloudsave.c */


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
#ifdef __DOS__
	/* if running in dosbox, the cloud save layer will be mounted
	 * so no special handling is needed */
	return FALSE;
#else
	static BOOL checked = FALSE;	/* remember result so we don't keep rechecking */
	static BOOL cloudSaves;			/* cloud save result */
	File *f;						/* cloud save dir reference (owned, freed) */

	if (! checked)
	{
		/* check if cloud saves dir exists */
		f = stat_file(CLOUD_SAVES_DIR);
		cloudSaves = f->exists && f->dir;
		if (DEBUG)
		{
			printf("cloud saves check: %s, exists: %s, dir: %s\n",
				CLOUD_SAVES_DIR,
				f->exists ? "yes" : "no",
				f->dir ? "yes" : "no");
		}
		close_file(f);
		checked = TRUE;
	}

	return cloudSaves;
#endif
}

File * find_src_cloud_file(const char *filename)
{
	const char *searchdirs[] = {CLOUD_SAVES_DIR, CURRENT_DIR};

	if (has_cloud_saves())
	{
		/* when cloud saves are prefer loading from cloud saves dir; fallback to current dir */
		return find_file(filename, searchdirs, 2);
	}
	return stat_file(filename);
}

File * find_dest_cloud_file(const char *filename)
{
	char fullpath[BUFSIZ];
	if (has_cloud_saves())
	{
		/* when cloud saves are detected always save config to cloud saves dir */
		concat_path(fullpath, CLOUD_SAVES_DIR, filename);
		stat_file(fullpath);
	}
	return stat_file(filename);
}
