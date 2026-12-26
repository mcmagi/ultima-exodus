/* patchapply.c */


#include	<stdio.h>				/* printf, BUFSIZ */
#include	<stdlib.h> 				/* malloc, free, exit */
#include	<string.h>				/* strcpy, strncmp, memcmp */

#include	"crc32.h"
#include	"patch.h"
#include	"patchapply.h"

#include	"../common/File.h"
#include	"../common/filepath.h"
#include	"../common/gendefs.h"
#include	"../common/debug.h"


BOOL is_patch_unapplied(File *patch, const char *dir, BOOL showmsg)
{
	char hdrtype[HDR_SZ];				/* holds header type */
	struct file_header fz;				/* header for patched file */
	struct data_header dz;				/* header for patch data */
	File *old = NULL, *new = NULL;		/* input/output file handles */
	BOOL mismatch = FALSE;				/* indicates old data mismatch */
	long datasize;						/* size of data to skip if no file */
	char filename[BUFSIZ] = { 0 };		/* tmp area for filename */
	uint32_t checksum;					/* checksum of old file */


	/* read first header */
	read_from_file(patch, &hdrtype, HDR_SZ);

	while (! end_of_file(patch))
	{
		/* reset position */
		seek_through_file(patch, -HDR_SZ, SEEK_CUR);

		if (strncmp(hdrtype, FILE_HEADER_ID, HDR_SZ) == MATCH)
		{
			/* close last file's file references (if any) */
			if (old != NULL)
				close_file(old);
			old = NULL;

			/* read next file header */
			read_file_header(patch, &fz);

			if (strlen(fz.name) > 0)
			{
				/* locate & validate old file */
				concat_path(filename, dir, fz.name);
				old = stat_file(filename);

				if (fz.action != FA_REPLACE)
				{
					if (fz.size != old->buf.st_size)
					{
						if (showmsg)
							printf("is_patch_unapplied: patch '%s': file '%s' size %lu expected %u\n", patch->basename, old->basename, old->buf.st_size, fz.size);
						mismatch = TRUE;
						break;
					}

					/* open only old file */
					open_file(old, READONLY_MODE);

					checksum = crc32_file(old);
					if (fz.checksum > 0 && checksum != fz.checksum)
					{
						if (showmsg)
							printf("is_patch_unapplied: patch '%s': file '%s' checksum %#x expected %#x\n", patch->basename, old->basename, checksum, fz.checksum);
						mismatch = TRUE;
						break;
					}
				}
			}

			if (fz.action > FA_NONE && fz.action != FA_VERIFY)
			{
				/* ensure new file doesn't exist for move/copy/add */
				concat_path(filename, dir, fz.newname);
				new = stat_file(filename);

				if (fz.action != FA_REPLACE && ! new->newfile)
				{
					if (showmsg)
						printf("is_patch_unapplied: patch '%s': unexpected file '%s'\n", patch->basename, new->basename);
					mismatch = TRUE;
					break;
				}

				close_file(new);
				new = NULL;
			}
		}
		else if (strncmp(hdrtype, DATA_HEADER_ID, HDR_SZ) == MATCH)
		{
			/* read next data header */
			read_from_file(patch, &dz, sizeof(struct data_header));

			if (fz.action != FA_ADD && fz.action != FA_REPLACE)
			{
				/* perform operation based on patch type */
				switch (dz.type)
				{
					case DT_APPEND:
						seek_through_file(patch, dz.size, SEEK_CUR); /* skip */
						break;
					case DT_TRUNCATE:
						mismatch = ! compare_old_data(patch, old, dz);
						break;
					case DT_REPLACE:
						mismatch = ! compare_old_data(patch, old, dz);
						seek_through_file(patch, dz.size, SEEK_CUR); /* skip new data */
						break;
				}

				if (mismatch)
				{
					if (showmsg || DEBUG)
						printf("is_patch_unapplied: patch '%s': file '%s' unexpected data at offset %lu\n", patch->basename, old->filename, dz.offset);
					break;
				}
			}
			else
			{
				/* skip over data */
				datasize = dz.size;
				if (dz.type == DT_REPLACE)
					datasize *= 2;

				seek_through_file(patch, datasize, SEEK_CUR);
			}
		}
		else
		{
			printf("Unrecognized header information reading patchfile %s\n", patch->basename);
			exit(FATAL_ERROR);
		}

		/* read next header */
		read_from_file(patch, &hdrtype, HDR_SZ);
	}

	/* close file references (if any) */
	if (old != NULL)
		close_file(old);

	return ! mismatch;
}

void apply_patch(File *patch, const char *dir)
{
	char hdrtype[HDR_SZ];				/* holds header type */
	struct file_header fz;				/* header for patched file */
	struct data_header dz;				/* header for patch data */
	File *old = NULL, *new = NULL;		/* input/output file handles */
	BOOL file_error;					/* indicates error during patching */
	BOOL data_error;					/* indicates error during patching */
	long datasize;						/* size of data to skip if error */
	char filename[BUFSIZ] = { 0 };		/* tmp area for filename */
	FileParts *fp = NULL;				/* parts of new filename */


	/* read first header */
	read_from_file(patch, &hdrtype, HDR_SZ);

	while (! end_of_file(patch))
	{
		/* reset position */
		seek_through_file(patch, -HDR_SZ, SEEK_CUR);

		if (strncmp(hdrtype, FILE_HEADER_ID, HDR_SZ) == MATCH)
		{
			file_error = FALSE;

			/* close last file's file references (if any) */
			if (old != NULL)
				close_file(old);
			if (new != NULL && old != new)
				close_file(new);
			old = NULL;
			new = NULL;

			/* read next file header */
			read_file_header(patch, &fz);
			patch_file_message(fz);

			/* verification makes no changes */
			if (fz.action == FA_VERIFY)
			{
				/* read next header */
				read_from_file(patch, &hdrtype, HDR_SZ);
				continue;
			}

			if (strlen(fz.name) > 0)
			{
				/* locate old file */
				concat_path(filename, dir, fz.name);
				old = stat_file(filename);

				if (fz.action == FA_REPLACE)
				{
					/* ensure target directory for backup (old) file exists */
					fp = split_filename(fz.name);
					if (fp->dir != NULL)
						make_directory(fp->dir);
					free(fp);
				}

				if (fz.action != FA_REPLACE && fz.size != old->buf.st_size)
				{
					printf("File not found or size mismatch on file '%s';"
							"found %u expected %u\n", old->filename,
							old->buf.st_size, fz.size);
					file_error = TRUE;
				}
			}

			if (fz.action > FA_NONE)
			{
				/* locate new file */
				concat_path(filename, dir, fz.newname);
				new = stat_file(filename);

				/* ensure target directory exists */
				fp = split_filename(fz.newname);
				if (fp->dir != NULL)
					make_directory(fp->dir);
				free(fp);

				if (fz.action != FA_REPLACE && ! new->newfile)
				{
					printf("File '%s' already exists\n", new->filename);
					file_error = TRUE;
				}
			}

			switch (fz.action)
			{
				case FA_RENAME:
					/* rename old file to new, reopen new file */
					rename_file(old, new);
					close_file(new);
					concat_path(filename, dir, fz.newname);
					new = stat_file(filename);
					open_file(new, READWRITE_MODE);

					/* the oldfile is the newfile */
					old = new;
					break;

				case FA_COPY:
					/* copy file (from old to new) */
					open_file(old, READONLY_MODE);
					open_file(new, OVERWRITE_MODE);
					copy_file(old, new);
					break;

				case FA_ADD:
					/* open only new file */
					open_file(new, OVERWRITE_MODE);
					break;

				case FA_REPLACE:
					if (old->newfile && ! new->newfile)
					{
						/* if newfile exists and oldfile (backup) doesn't, create backup */
						printf("   backing up %s -> %s\n", fz.newname, fz.name);
						rename_file(new, old);
					}
					/* replace new file */
					open_file(new, OVERWRITE_MODE);
					break;

				case FA_NONE:
					/* open only old file */
					open_file(old, READWRITE_MODE);

					/* the newfile is the oldfile */
					new = old;
					break;
			}
		}
		else if (strncmp(hdrtype, DATA_HEADER_ID, HDR_SZ) == MATCH)
		{
			/* read next data header */
			//printf("read data header\n");
			read_from_file(patch, &dz, sizeof(struct data_header));

			if (! file_error)
			{
				if (DEBUG)
					patch_data_message(dz);

				/* perform operation based on patch type */
				switch (dz.type)
				{
					case DT_APPEND:
						data_error = patch_append(patch, new, dz);
						break;
					case DT_TRUNCATE:
						data_error = patch_truncate(patch, old, dz);
						break;
					case DT_REPLACE:
						data_error = patch_replace(patch, old, new, dz);
						break;
				}

				if (data_error)
				{
					printf("original data did not match in file %s at offset %u\n",
							old->filename, dz.offset);
				}
			}
			else
			{
				//printf("file_error; skipping data\n");

				/* skip over data */
				datasize = dz.size;
				if (dz.type == DT_REPLACE)
					datasize *= 2;

				seek_through_file(patch, datasize, SEEK_CUR);
			}
		}
		else
		{
			printf("Unrecognized header information reading patchfile %s\n", patch->filename);
			exit(FATAL_ERROR);
		}

		/* read next header */
		read_from_file(patch, &hdrtype, HDR_SZ);
	}

	/* close file references (if any) */
	if (old != NULL)
		close_file(old);
	if (new != NULL && old != new)
		close_file(new);
}

BOOL patch_replace(File *patch, File *old, File *new, struct data_header dz)
{
	/* compares if data matches */
	if (! compare_old_data(patch, old, dz))
		return TRUE;

	/* if match, replaces data in file */
	add_new_data(patch, new, dz);

	return FALSE;
}

BOOL patch_truncate(File *patch, File *old, struct data_header dz)
{
	/* compares if data matches */
	if (! compare_old_data(patch, old, dz))
		return TRUE;

	/* truncate file */
	truncate_file(old, dz.offset);

	return FALSE;
}

BOOL patch_append(File *patch, File *new, struct data_header dz)
{
	/* just appends data to file */
	add_new_data(patch, new, dz);

	return FALSE;
}

BOOL compare_old_data(File *patch, File *old, struct data_header dz)
{
	unsigned char *olddata = NULL;		/* data to replace */
	unsigned char *cmpdata = NULL;		/* data to compare */
	BOOL match = FALSE;					/* set if they don't match */


	/* read data to replace from patch file */
	olddata = malloc(dz.size);
	read_from_file(patch, olddata, dz.size);

	/* read data to replace from old file to compare */
	cmpdata = malloc(dz.size);
	seek_through_file(old, dz.offset, SEEK_SET);
	read_from_file(old, cmpdata, dz.size);

	/* compare data */
	if (memcmp(olddata, cmpdata, dz.size) == MATCH)
		match = TRUE;

	/* free up old / cmp data areas */
	free(cmpdata);
	free(olddata);

	return match;
}

void add_new_data(File *patch, File *new, struct data_header dz)
{
	unsigned char *newdata = NULL;		/* data to apply */


	/* read replacement data from patch file */
	newdata = malloc(dz.size);
	read_from_file(patch, newdata, dz.size);

	/* write replacement data to new file */
	seek_through_file(new, dz.offset, SEEK_SET);
	write_to_file(new, newdata, dz.size);

	/* free up new data area */
	free(newdata);
}

void patch_file_message(struct file_header fz)
{
	switch (fz.action)
	{
		case FA_NONE:
			printf("  patching file %s\n", fz.name);
			break;
		case FA_COPY:
			printf("  copying file %s -> %s\n", fz.name, fz.newname);
			break;
		case FA_RENAME:
			printf("  moving file %s -> %s\n", fz.name, fz.newname);
			break;
		case FA_ADD:
			printf("  adding file %s\n", fz.newname);
			break;
		case FA_REPLACE:
			printf("  replacing file %s\n", fz.newname);
			break;
		case FA_VERIFY:
			printf("  no change to file %s\n", fz.name);
			break;
	}
}

void patch_data_message(struct data_header dz)
{
	const char *typetext = NULL;

	if (dz.type == DT_REPLACE)
		typetext = REPLACE_TEXT;
	else if (dz.type == DT_TRUNCATE)
		typetext = TRUNCATE_TEXT;
	else if (dz.type == DT_APPEND)
		typetext = APPEND_TEXT;

	if (typetext != NULL)
	{
		printf("   -> %s %ld bytes", typetext, dz.size);
		printf(" at offset %ld\n", dz.offset); /* bug in openwatcom? second long param shows as 0; need second printf */
	}

	return;
}
