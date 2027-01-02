/* File.c */

#include	<stdio.h>		/* FILE, fprintf, perror, fopen, fread, fwrite,
							 * fseek, rewind, ftell, fclose, feof, fileno,
							 * freopen, rename, sprintf */
#include	<unistd.h>		/* ftruncate, getcwd */
#include	<stdlib.h>		/* exit */
#include	<sys/stat.h>	/* stat, mkdir(gnu) */
#include	<string.h>		/* strlen, strcpy */
#include	<malloc.h>		/* malloc, free */
#include	<limits.h>		/* PATH_MAX */
#include	<errno.h>		/* errno, ENOENT */
#if !defined(__GNUC__) && !defined(__LINUX__)
#include	<direct.h>		/* mkdir, _getcwd */
#define		getcwd		_getcwd
#else
#include <strings.h>
#include <dirent.h>
#endif

#include	"gendefs.h"		/* general use defs */
#include	"File.h"		/* file handling */
#include	"debug.h"

#include <stdio.h>
#include <unistd.h>

/*
 * file handling functions
 */

#ifdef __LINUX__
/* OpenWatcom's 32-bit stat() uses legacy SYS_stat (106), which fails with
 * EOVERFLOW on modern filesystems (e.g. WSL/drvfs, XFS, ext4) with 64-bit
 * inode numbers. Call stat64() and copy into struct stat so callers keep the
 * same struct layout and printf format specifiers. */
static int stat_compat(const char *path, struct stat *buf)
{
	struct stat64 buf64;
	int rc;

	rc = stat64(path, &buf64);
	if (rc == SUCCESS)
	{
		memset(buf, 0, sizeof(*buf));
		buf->st_dev = (unsigned long) buf64.st_dev;
		buf->st_ino = (unsigned long) buf64.st_ino;
		buf->st_mode = (unsigned short) buf64.st_mode;
		buf->st_nlink = (unsigned short) buf64.st_nlink;
		buf->st_uid = (unsigned short) buf64.st_uid;
		buf->st_gid = (unsigned short) buf64.st_gid;
		buf->st_rdev = (unsigned long) buf64.st_rdev;
		buf->st_size = (unsigned long) buf64.st_size;
		buf->st_blksize = (unsigned long) buf64.st_blksize;
		buf->st_blocks = (unsigned long) buf64.st_blocks;
		buf->st_atime = buf64.st_atime;
		buf->st_atime_nsec = buf64.st_atime_nsec;
		buf->st_mtime = buf64.st_mtime;
		buf->st_mtime_nsec = buf64.st_mtime_nsec;
		buf->st_ctime = buf64.st_ctime;
		buf->st_ctime_nsec = buf64.st_ctime_nsec;
	}
	return rc;
}

/* DOS patch filenames may differ in case from files shipped by GOG. */
static void resolve_filename(File *file)
{
	char *path, *slash, *base;
	DIR *dir;

	if (access(file->filename, F_OK) == 0)
	{
		return;
	}

	path = malloc(strlen(file->filename) + 1);
	strcpy(path, file->filename);
	slash = strrchr(path, PATH_SEP_LINUX);
	base = slash == NULL ? file->filename : file->filename + (slash - path) + 1;

	if (slash != NULL)
	{
		*slash = '\0';
	}

	dir = opendir(slash == NULL ? "." : (path[0] == '\0' ? "/" : path));
	if (dir != NULL)
	{
		struct dirent *entry;
		while ((entry = readdir(dir)) != NULL)
			if (strcasecmp(base, entry->d_name) == 0)
			{
				strcpy(base, entry->d_name);
				break;
			}
		closedir(dir);
	}
	free(path);
}
#else
#define stat_compat stat
#endif

/* stat the File */
File * stat_file(const char *filename)
{
	File *file;					/* ptr to File structure */
	const char *last_sep;


	/* create a new File structure */
	file = (File *) malloc(sizeof(File));

	/* allocate space & copy filename */
	file->filename = (char *) malloc(sizeof(char) * (strlen(filename) + 1));
	strcpy(file->filename, filename);

#ifdef __LINUX__
	resolve_filename(file);
#endif

	/* handle both windows and unix path seps */
	last_sep = strrchr(file->filename, PATH_SEP_WINDOWS);
	if (last_sep == NULL)
		last_sep = strrchr(file->filename, PATH_SEP_LINUX);

	if (last_sep == NULL) {
		file->basename = file->filename;
	} else {
		file->basename = last_sep + 1;
	}

	/* initialize fp to null */
	file->fp = NULL;

	/* stat the file */
	if (stat_compat(file->filename, &(file->buf)) == FAILURE)
	{
		if (errno != ENOENT)
			perror(file->filename);
		/* file does not yet exist; it will be new */
		file->exists = FALSE;
		file->newfile = TRUE;
	}
	else
	{
		file->exists = TRUE;
		file->dir = S_ISDIR(file->buf.st_mode);
		/* check file size */
		if (file->buf.st_size == 0 && ! file->dir)
			/* file is 0 bytes; good enough to be new */
			file->newfile = TRUE;
		else
			/* filesize is not 0, therefore it is not new */
			file->newfile = FALSE;
	}

	return file;
}

/* finds (and stats) a File in the specified directory list */
File * find_file(const char *filename, const char *searchdirs[], int count)
{
	char filepath[BUFSIZ];		/* filepath buffer */
	File *file = NULL;			/* file (owned, moved) */
	int i;

	for (i = 0; i < count; i++)
	{
		sprintf(filepath, "%s%c%s", searchdirs[i], PATH_SEP, filename);
		file = stat_file(filepath);
		if (file->exists)
		{
			return file;
		}
		close_file(file);
	}
	return NULL;
}

/* opens a File */
void open_file(File *file, const char open_mode[])
{
	/* open the file */
	if ((file->fp = fopen(file->filename, open_mode)) == NULL)
		file_error(file, "Could not open file");

	/* restat file */
	stat_compat(file->filename, &(file->buf));

	return;
}

void reopen_file(File *file, const char open_mode[])
{
	if ((file->fp = freopen(file->filename, open_mode, file->fp)) == NULL)
		file_error(file, "Could not reopen file");

	return;
}

/* closes a File */
void close_file(File *file)
{
	if (file == NULL)
		return;

	/* make sure we have actually opened it */
	if (file->fp != NULL)
	{
		/* close the file */
		if (fclose(file->fp) != SUCCESS)
			file_error(file, "Cannot close file");
	}

	/* free space used by filename */
	free(file->filename);

	/* free space used by file */
	free(file);

	return;
}

size_t read_from_file(File *file, void *data, size_t size)
{
	size_t bytes;

	if ((bytes = fread(data, 1, size, file->fp)) != size && ! end_of_file(file))
		file_error(file, "Could not read from file");

	return bytes;
}

char * read_line_from_file(File *file)
{
	char linebuf[BUFSIZ];
	int c;
	int i = 0;
	char *line;

	/* if already at end of file, return null */
	if (end_of_file(file))
		return NULL;

	do
	{
		/* read next character */
		c = getc(file->fp);

		/* skip CR */
		if (c == '\r')
			c = getc(file->fp);

		/* break on LF or EOF */
		if (c == '\n' || c == EOF)
			break;

		linebuf[i++] = c;
	}
	while (i < BUFSIZ-1);

	/* check for read error */
	if (c == EOF && ferror(file->fp) > 0)
		file_error(file, "Could not read from file");

	/* null terminate line */
	linebuf[i++] = '\0';

	/* return copy of string */
	line = (char *) malloc(i * sizeof(char));
	strcpy(line, linebuf);
	return line;
}

void write_to_file(File *file, const void *data, size_t size)
{
	if (fwrite(data, size, 1, file->fp) != 1)
		file_error(file, "Could not write to file");

	return;
}

void seek_through_file(File *file, long offset, int seek_type)
{
	if (fseek(file->fp, offset, seek_type) != SUCCESS)
		file_error(file, "Could not seek through file");

	return;
}

long get_position_in_file(const File *file)
{
	long pos;

	if ((pos = ftell(file->fp)) == FAILURE)
		file_error(file, "Could not get current position in file");

	return pos;
}

BOOL end_of_file(File *file)
{
	return (BOOL) feof(file->fp);
}

void copy_file(File *infile, File *outfile)
{
	long size;


	/* get input file size */
	size = file_size(infile);
    copy_file_n(infile, outfile, 0, size);
}

void copy_file_n(File *infile, File *outfile, off_t start, size_t size)
{
	unsigned char data[BUFSIZ];		/* data */
	int datasize = 0;				/* amount of data to transfer */
	int total = 0;					/* number of bytes transfered */


	/* seek to starting offset of infile, beginning of both outfile */
    seek_through_file(infile, start, SEEK_SET);
    seek_through_file(outfile, 0, SEEK_SET);

	while (total < size)
	{
		/* determine data size increment to transfer */
		datasize = BUFSIZ;
		if (total + datasize > size)
			datasize = size - total;

		/* read data from infile into memory and write to outfile */
		read_from_file(infile, data, datasize);
		write_to_file(outfile, data, datasize);

		/* add to total */
		total += datasize;
	}
}

void rename_file(File *infile, File *outfile)
{
	if (rename(infile->filename, outfile->filename) != SUCCESS)
		file_error(infile, "Could not rename file");
}

void delete_file(File *file)
{
	if (remove(file->filename) != SUCCESS)
		file_error(file, "Could not delete file");
}

long file_size(File *file)
{
	long offset;
	long size;
	

	/* save current position in file */
	offset = ftell(file->fp);

	/* advance to end of file */
	seek_through_file(file, 0, SEEK_END);
	size = ftell(file->fp);

	/* reset stream offset */
	seek_through_file(file, offset, SEEK_SET);

    return size;
}

void truncate_file(File *file, long offset)
{
#if defined(__GNUC__) || defined(__LINUX__)
	if (ftruncate(fileno(file->fp), offset) != SUCCESS)
		file_error(file, "Could not truncate file");
#else
    /* ftruncate is not defined in OpenWatcom,
     * so the strategy is to read the data into temp file, overwrite back, and cleanup */

    unsigned char *data;
	long current_offset;
	File *temp;


    /* ftruncate() preserves the seek cursor */
    current_offset = ftell(file->fp);

	/* open temp file */
	temp = stat_file(TEMP_FILE);
	open_file(temp, OVERWRITE_MODE);

	/* copy data to tempfile up to offset */
	copy_file_n(file, temp, 0, offset);

	/* reopen the file */
    reopen_file(file, OVERWRITE_MODE);

	/* copy truncated data back to file */
	copy_file_n(temp, file, 0, offset);

	/* close and delete temp file */
	close_file(temp);
	temp = stat_file(TEMP_FILE);
	delete_file(temp);
	close_file(temp);

    /* restore seek cursor; constrain by new file size */
    seek_through_file(file, current_offset > offset ? offset : current_offset, SEEK_SET);
#endif
}

void make_directory(const char *path)
{
#if defined(__GNUC__) || defined(__LINUX__)
	mkdir(path, 0775);
#else
	mkdir(path);
#endif
}

const char * get_cwd()
{
	static char cwd[BUFSIZ];		/* stores cwd, owned */

	if (getcwd(cwd, sizeof(cwd)) == NULL)
		filename_error(".", "cannot get cwd");
	return cwd;
}

/* error handling function */
void file_error(const File *file, const char *text)
{
	filename_error(file->filename, text);
}

void filename_error(const char *filename, const char *text)
{
	/* write to stderr */
	fprintf(stderr, "%s: %s\n", filename, text);

	/* do a perror */
	perror(filename);

	/* exit */
	exit(FAILURE);
}
