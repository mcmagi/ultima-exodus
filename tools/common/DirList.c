/* DirList.c */

#include	<stdio.h>		/* sprintf, NULL, BUFSIZ */
#include	<sys/types.h>	/* DIR */
#if defined(__LINUX__)
#include	<errno.h>		/* errno */
#include	<fcntl.h>		/* open, O_RDONLY, O_DIRECTORY */
#include	<unistd.h>		/* lseek, close, SEEK_SET */
#elif defined(__GNUC__)
#include	<dirent.h>		/* struct dirent, opendir, readdir, rewinddir, closedir */
#else
#include	<direct.h>		/* struct dirent, opendir, readdir, rewinddir, closedir */
#endif
#include	<ctype.h>		/* toupper */
#include	<malloc.h>		/* malloc, free */
#include	<string.h>		/* strlen, strcpy */

#include	"gendefs.h"		/* general use defs */
#include	"File.h"		/* file handling */
#include	"DirList.h"		/* dir list handling */


/*
 * Directory Listing Functions
 */

#ifdef __LINUX__
/* OpenWatcom's 32-bit readdir() uses legacy SYS_getdents (141), which fails
 * with EOVERFLOW and returns NULL on modern filesystems (e.g. WSL/drvfs, XFS,
 * ext4) with 64-bit inode numbers or directory offsets. Call SYS_getdents64
 * (220) directly via int 0x80 so callers can read directories reliably. */
#pragma pack(__push, 1)
struct linux_dirent64 {
	uint64_t       d_ino;
	int64_t        d_off;
	unsigned short d_reclen;
	unsigned char  d_type;
	char           d_name[1];
};
#pragma pack(__pop)

static int sys_getdents64(unsigned int fd, void *dirp, unsigned int count);
#pragma aux sys_getdents64 = \
	"mov eax, 220" \
	"int 0x80" \
	parm [ebx] [ecx] [edx] \
	value [eax];

/* reads the contents of a directory */
DirList *list_dir(const File *file, const char *suffix)
{
	int fd;
	char buf[4096];
	int nread;
	int pos;
	struct linux_dirent64 *d;
	DirList *list;
	int i = 0;
	char filepath[BUFSIZ];

	/* open the directory */
	fd = open(file->filename, O_RDONLY | O_DIRECTORY);
	if (fd < 0)
		file_error(file, "Could not open directory");

	list = (DirList *) malloc(sizeof(DirList));
	list->size = 0;

	/* count number of files in directory */
	while ((nread = sys_getdents64(fd, buf, sizeof(buf))) > 0)
	{
		for (pos = 0; pos < nread; pos += d->d_reclen)
		{
			d = (struct linux_dirent64 *) (buf + pos);
			if (suffix == NULL || has_suffix(d->d_name, suffix))
				list->size++;
		}
	}
	if (nread < 0)
	{
		errno = -nread;
		close(fd);
		file_error(file, "Could not read directory");
	}

	if (lseek(fd, 0, SEEK_SET) == (off_t) FAILURE)
	{
		close(fd);
		file_error(file, "Could not rewind directory");
	}

	list->entries = (File **) malloc(sizeof(File *) * list->size);

	/* now get all filenames */
	while ((nread = sys_getdents64(fd, buf, sizeof(buf))) > 0)
	{
		for (pos = 0; pos < nread; pos += d->d_reclen)
		{
			d = (struct linux_dirent64 *) (buf + pos);
			if (suffix == NULL || has_suffix(d->d_name, suffix))
			{
				if (i < list->size)
				{
					sprintf(filepath, "%s%c%s", file->filename, PATH_SEP, d->d_name);
					list->entries[i++] = stat_file(filepath);
				}
			}
		}
	}
	if (nread < 0)
	{
		errno = -nread;
		close(fd);
		file_error(file, "Could not read directory");
	}

	/* update filtered dir list size */
	list->size = i;

	close(fd);

	return list;
}
#else
/* reads the contents of a directory */
DirList *list_dir(const File *file, const char *suffix)
{
	DIR *dp;
	struct dirent *dir;
	DirList *list;
	int i = 0;
	char filepath[BUFSIZ];

	/* open the directory */
	if ((dp = opendir(file->filename)) == NULL)
		file_error(file, "Could not open directory");

	list = (DirList *) malloc(sizeof(DirList));
	list->size = 0;

	/* count number of files in directory */
	while ((dir = readdir(dp)) != NULL)
	{
		if (suffix == NULL || has_suffix(dir->d_name, suffix))
			list->size++;
	}

#ifdef __GNUC__
	rewinddir(dp);
#else
	/* watcom supports rewinddir in dos, winnt, but it won't link in linux */
	closedir(dp);
	if ((dp = opendir(file->filename)) == NULL)
		file_error(file, "Could not open directory");
#endif

	list->entries = (File **) malloc(sizeof(File *) * list->size);

	/* now get all filenames */
	while ((dir = readdir(dp)) != NULL)
	{
		if (suffix == NULL || has_suffix(dir->d_name, suffix))
		{
			sprintf(filepath, "%s%c%s", file->filename, PATH_SEP, dir->d_name);
			list->entries[i++] = stat_file(filepath);
		}
	}

	/* update filtered dir list size */
	list->size = i;

	closedir(dp);

	return list;
}
#endif

BOOL has_suffix(const char *filename, const char *suffix)
{
	char filename_upper[256];
	char suffix_upper[256];
	int suffix_idx;

	str_to_upper(filename_upper, filename);
	str_to_upper(suffix_upper, suffix);

	suffix_idx = strlen(filename_upper) - strlen(suffix);

	/* compare file extension */
	return suffix_idx >= 0
		? strcmp(&filename_upper[suffix_idx], suffix_upper) == MATCH
		: FALSE;
}

void str_to_upper(char *dest, const char *src)
{
	int i = 0;
	for (i = 0; src[i] != '\0'; i++)
		dest[i] = toupper(src[i]);
	dest[i] = '\0';
}

/* frees all memory associated with a DirList */
void free_dirlist(DirList *list)
{
	int i = 0;

	/* close all file entries */
	for (i = 0; i < list->size; i++)
		close_file(list->entries[i]);

	/* free array */
	free(list->entries);

	/* free struct */
	free(list);
}
