/* status.c */


#include "cfg.h"			/* defs for cfg program */
#include "status.h"			/* status functions, indices and values */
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

File * find_src_cfg_file(const char *filename)
{
	const char *searchdirs[] = {CLOUD_SAVES_DIR, CURRENT_DIR};

	if (has_cloud_saves())
	{
		/* when cloud saves are prefer loading from cloud saves dir; fallback to current dir */
		return find_file(filename, searchdirs, 2);
	}
	return stat_file(filename);
}

File * find_dest_cfg_file(const char *filename)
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

int get_status(const unsigned char data[], int index)
{
	/* check if we are in our bounds */
	if (index < 0 || index > CFG_SZ - 1)
		printf("Index out of bounds\n");

	/* convert char into integer */
	return (int) data[index];
}

void get_status_str(const unsigned char data[], int index, char *str, int len)
{
	int i = 0;

	/* check if we are in our bounds */
	if (index < 0 || index+len > CFG_SZ)
		printf("Index out of bounds\n");

	for (i = 0; i < len; i++)
		str[i] = data[index+i];
}

BOOL get_status_bool(const unsigned char data[], int index)
{
	BOOL status;			/* status flag */


	/* check if we are in our bounds */
	if (index < 0 || index > CFG_SZ - 1)
		printf("Index out of bounds\n");

	/* convert char into boolean */
	if (get_status(data, index) == ON)
		status = TRUE;
	else
		status = FALSE;

	return status;
}

void set_status(unsigned char data[], int index, int status)
{
	/* check if we are in our bounds */
	if (index < 0 || index > CFG_SZ - 1)
		printf("Index out of bounds\n");

    data[index] = status;

	return;
}

void set_status_bool(unsigned char data[], int index, BOOL status)
{
    int int_status;

	/* check if we are in our bounds */
	if (index < 0 || index > CFG_SZ - 1)
		printf("Index out of bounds\n");

	/* convert char into boolean */
	if (status)
		int_status = ON;
	else
		int_status = OFF;

    set_status(data, index, int_status);

	return;
}

void set_status_str(unsigned char data[], int index, char *status, int len)
{
	int i = 0;

	/* check if we are in our bounds */
	if (index < 0 || index+len > CFG_SZ)
		printf("Index out of bounds\n");

	for (i = 0; i < len; i++)
    	data[index+i] = status[i];

	return;
}

void get_cfg_data(File *file, unsigned char *data)
{
    int size = CFG_SZ;


	/* postpone opening newfiles to avoid creating 0-byte files */

	if (! file->newfile)
	{
	    /* verify file size; we'll accept it if it's < CFG_SZ */
	    if (file->buf.st_size > CFG_SZ)
		    file_error(file, "Invalid file size");

		/* existing file -> first open it */
		open_file(file, READONLY_MODE);

        /* constrain size by file size */
        if (file->buf.st_size < CFG_SZ)
            size = file->buf.st_size;

		/* then read data */
		if (fread(data, size, 1, file->fp) != 1)
			file_error(file, "Could not read from file");
	}

	return;
}

void save_cfg_data(File *file, const unsigned char *data)
{
	if (file->newfile)
	{
		/* open the file */
		open_file(file, OVERWRITE_MODE);
		
		/* in future writes, it will no longer be a new file */
		file->newfile = FALSE;
	}
    else
    {
        reopen_file(file, OVERWRITE_MODE);
    }
	
	/* write data */
    write_to_file(file, data, CFG_SZ);

	return;
}
