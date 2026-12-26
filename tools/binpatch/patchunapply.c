/* patchunapply.c */


#include	<stdio.h>				/* printf, BUFSIZ */
#include	<stdlib.h> 				/* malloc, free, exit */
#include	<string.h>				/* strncmp, memcmp */

#include	"crc32.h"
#include	"patch.h"
#include	"patchunapply.h"

#include	"../common/File.h"
#include	"../common/filepath.h"
#include	"../common/gendefs.h"
#include	"../common/debug.h"
#include	"../common/List.h"


BOOL is_patch_applied(File *patch, const char *dir, BOOL showmsg)
{
	char hdrtype[HDR_SZ];				/* holds header type */
	struct file_header fz;				/* header for patched file */
	struct data_header dz;				/* header for patch data */
	File *file = NULL;					/* file handle */
	BOOL mismatch = FALSE;				/* indicates new data mismatch */
	char filename[BUFSIZ] = { 0 };		/* tmp area for filename */
	int datasize = 0;					/* size of data to skip */
	uint32_t checksum;					/* checksum of new file */


	/* read first header */
	read_from_file(patch, &hdrtype, HDR_SZ);

	while (! end_of_file(patch))
	{
		/* reset position */
		seek_through_file(patch, -HDR_SZ, SEEK_CUR);

		if (strncmp(hdrtype, FILE_HEADER_ID, HDR_SZ) == MATCH)
		{
			/* close last file's file references (if any) */
			if (file != NULL)
				close_file(file);
			file = NULL;

			/* read next file header */
			read_file_header(patch, &fz);

			/* locate file: check old file on change, otherwise check newfile */
			concat_path(filename, dir, fz.action == FA_NONE ? fz.name : fz.newname);
			file = stat_file(filename);

			if (file->newfile)
			{
				if (showmsg || DEBUG)
					printf("is_patch_applied: patch '%s': missing file '%s'\n", patch->basename, file->basename);
				mismatch = TRUE;
				break;
			}
			else
			{
				if (fz.newsize > 0 && fz.newsize != file->buf.st_size)
				{
					if (showmsg)
						printf("is_patch_applied: patch '%s': file '%s' size %lu expected %u\n", patch->basename, file->basename, file->buf.st_size, fz.newsize);
					mismatch = TRUE;
					break;
				}

				/* open file */
				open_file(file, READONLY_MODE);

				checksum = crc32_file(file);
				if (fz.newchecksum > 0 && checksum != fz.newchecksum)
				{
					if (showmsg)
						printf("is_patch_applied: patch '%s': file '%s' checksum %#x expected %#x\n", patch->basename, file->basename, checksum, fz.newchecksum);
					mismatch = TRUE;
					break;
				}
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
					case DT_REPLACE:
						mismatch = ! compare_new_data(patch, file, dz);
						break;
					case DT_TRUNCATE:
						seek_through_file(patch, dz.size, SEEK_CUR); /* skip */
						break;
				}

				if (mismatch)
				{
					if (showmsg || DEBUG)
						printf("is_patch_applied: patch '%s': file '%s' unexpected data at offset %lu\n", patch->basename, file->basename, dz.offset);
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
	if (file != NULL)
		close_file(file);

	return ! mismatch;
}

void unapply_patch(File *patch, const char *dir)
{
	char hdrtype[HDR_SZ];				/* holds header type */
	struct file_header fz;				/* header for patched file */
	struct data_header dz;				/* header for patch data */
	File *file = NULL;					/* file handle */
	File *origfile = NULL;				/* file handle for original file */
	BOOL file_error = FALSE;			/* indicates error during patching */
	BOOL data_error = FALSE;			/* indicates error during patching */
	long datasize;						/* size of data to skip if error or deleted file */
	char filename[BUFSIZ] = { 0 };		/* tmp area for filename */
	List *index;						/* patch index to file headers */
	int i;								/* index loop counter */
	BOOL skip_data;						/* whether to skip the data sections */


	/* use a patch index to unapply so we can step in reverse */
	index = build_patch_index(patch);

	for (i = index->size-1; i >= 0; i--)
	{
		skip_data = FALSE;

		/* move to next file header */
		seek_through_file(patch, patch_index_get(index, i), SEEK_SET);

		/* read next file header */
		read_file_header(patch, &fz);
		unpatch_file_message(fz);

		/* verification makes no changes */
		if (fz.action == FA_VERIFY)
			continue;

		/* locate file */
		concat_path(filename, dir, fz.action > FA_NONE ? fz.newname : fz.name);
		file = stat_file(filename);

		if (file->newfile)
		{
			printf("File not found '%s'\n", file->filename);
			file_error = TRUE;
		}
		else if (fz.action == FA_RENAME)
		{
			/* rename file back to original */
			concat_path(filename, dir, fz.name);
			origfile = stat_file(filename);
			rename_file(file, origfile);
			close_file(origfile);
			origfile = NULL;

			/* open file */
			file = stat_file(filename);
			open_file(file, READWRITE_MODE);
		}
		else if (fz.action == FA_COPY || fz.action == FA_ADD)
		{
			/* remove patch-created or copied file */
			delete_file(file);
			skip_data = TRUE;
		}
		else if (fz.action == FA_REPLACE)
		{
			/* there's no going back for file replacements - leave as-is */
			skip_data = TRUE;
		}
		else
		{
			/* open file */
			open_file(file, READWRITE_MODE);
		}

		/* read first header */
		read_from_file(patch, &hdrtype, HDR_SZ);

		while (! end_of_file(patch))
		{
			/* reset position */
			seek_through_file(patch, -HDR_SZ, SEEK_CUR);

			if (strncmp(hdrtype, FILE_HEADER_ID, HDR_SZ) == MATCH)
			{
				break;
			}
			else if (strncmp(hdrtype, DATA_HEADER_ID, HDR_SZ) == MATCH)
			{
				/* read next data header */
				read_from_file(patch, &dz, sizeof(struct data_header));

				if (! file_error && ! skip_data)
				{
					if (DEBUG)
						unpatch_data_message(dz);

					/* perform operation based on patch type */
					switch (dz.type)
					{
						case DT_APPEND:
							data_error = patch_unappend(patch, file, dz);
							break;
						case DT_TRUNCATE:
							data_error = patch_untruncate(patch, file, dz);
							break;
						case DT_REPLACE:
							data_error = patch_unreplace(patch, file, dz);
							break;
					}

					if (data_error)
					{
						printf("patched data did not match in file %s at offset %u\n",
								file->filename, dz.offset);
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
				printf("Unrecognized header information reading patchfile %s\n", patch->filename);
				exit(FATAL_ERROR);
			}

			/* read next header */
			read_from_file(patch, &hdrtype, HDR_SZ);
		}

		/* post-file actions */
		file_error = FALSE;

		/* close last file's file references (if any) */
		if (file != NULL)
			close_file(file);
		file = NULL;
	}

	list_free(index);
}

BOOL patch_unreplace(File *patch, File *file, struct data_header dz)
{
	/* compares if data matches */
	if (! compare_new_data(patch, file, dz))
		return TRUE;

	/* return to start of old data in patch */
	seek_through_file(patch, -(2*dz.size), SEEK_CUR);

	/* if match, replaces data in file */
	add_old_data(patch, file, dz);

	/* advance to end of new data / next header */
	seek_through_file(patch, dz.size, SEEK_CUR);

	return FALSE;
}

BOOL patch_untruncate(File *patch, File *file, struct data_header dz)
{
	/* just appends data to file */
	add_old_data(patch, file, dz);

	return FALSE;
}

BOOL patch_unappend(File *patch, File *file, struct data_header dz)
{
	/* compares if data matches */
	if (! compare_new_data(patch, file, dz))
		return TRUE;

	/* truncate file */
	truncate_file(file, dz.offset);

	return FALSE;
}

BOOL compare_new_data(File *patch, File *file, struct data_header dz)
{
	unsigned char *newdata = NULL;		/* data to replace */
	unsigned char *cmpdata = NULL;		/* data to compare */
	BOOL match = FALSE;					/* set if they don't match */


	/* skip over old data in patch (if present) */
	if (dz.type == DT_REPLACE)
		seek_through_file(patch, dz.size, SEEK_CUR);

	/* read new data that was replaced from patch file */
	newdata = malloc(dz.size);
	read_from_file(patch, newdata, dz.size);

	/* read data to replace from old file to compare */
	cmpdata = malloc(dz.size);
	seek_through_file(file, dz.offset, SEEK_SET);
	read_from_file(file, cmpdata, dz.size);

	/* compare data */
	if (memcmp(newdata, cmpdata, dz.size) == MATCH)
		match = TRUE;

	/* free up new / cmp data areas */
	free(cmpdata);
	free(newdata);

	return match;
}

void add_old_data(File *patch, File *file, struct data_header dz)
{
	unsigned char *olddata = NULL;		/* data to apply */


	/* read original data from patch file */
	olddata = malloc(dz.size);
	read_from_file(patch, olddata, dz.size);

	/* write replacement data to new file */
	seek_through_file(file, dz.offset, SEEK_SET);
	write_to_file(file, olddata, dz.size);

	/* free up old data area */
	free(olddata);
}

void unpatch_file_message(struct file_header fz)
{
	switch (fz.action)
	{
		case FA_NONE:
			printf("  unpatching file %s\n", fz.name);
			break;
		case FA_COPY:
			printf("  deleting copied file %s (from %s)\n", fz.newname, fz.name);
			break;
		case FA_RENAME:
			printf("  moving file %s -> %s\n", fz.newname, fz.name);
			break;
		case FA_ADD:
			printf("  deleting added file %s\n", fz.newname);
			break;
		case FA_REPLACE:
			printf("  no change to replaced file %s\n", fz.name);
			break;
		case FA_VERIFY:
			printf("  no change to file %s\n", fz.name);
			break;
	}
}

void unpatch_data_message(struct data_header dz)
{
	const char *typetext = NULL;

	if (dz.type == DT_REPLACE)
		typetext = UNREPLACE_TEXT;
	else if (dz.type == DT_TRUNCATE)
		typetext = UNTRUNCATE_TEXT;
	else if (dz.type == DT_APPEND)
		typetext = UNAPPEND_TEXT;

	if (typetext != NULL)
	{
		printf("   -> %s %u bytes", typetext, dz.size);
		printf(" at offset %u\n", dz.offset); /* bug in openwatcom? second long param shows as 0; need second printf */
	}

	return;
}
