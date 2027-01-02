#ifndef _FILE_H
#define _FILE_H


#include	<stdio.h>			/* FILE */
#include	<sys/stat.h>		/* struct stat */
#include	<sys/types.h>		/* struct stat */
#include	<unistd.h>			/* struct stat */

#include	"gendefs.h"

#define PATH_SEP_LINUX			'/'
#define PATH_SEP_LINUX_STR		"/"
#define PATH_SEP_WINDOWS		'\\'
#define PATH_SEP_WINDOWS_STR	"\\"

#if defined(__GNUC__) || defined(__LINUX__)
#define PATH_SEP				PATH_SEP_LINUX
#define PATH_SEP_STR			PATH_SEP_LINUX_STR
#else
#define PATH_SEP				PATH_SEP_WINDOWS
#define PATH_SEP_STR			PATH_SEP_WINDOWS_STR
#endif

/* file data structure */
typedef struct
{
	char *filename;						/* filename */
	const char *basename;				/* base filename */
	FILE *fp;							/* file pointer */
	BOOL exists;						/* exists flag */
	BOOL newfile;						/* newfile flag (does not exist or 0 byte) */
	BOOL dir;							/* directory flag */
	struct stat buf;					/* status buffer */
} File;


/* function prototypes */
File * stat_file(const char *filename);
File * find_file(const char *filename, const char *searchdirs[], int count);
void open_file(File *file, const char open_mode[]);
void reopen_file(File *file, const char open_mode[]);
void close_file(File *file);
size_t read_from_file(File *file, void *data, size_t size);
char * read_line_from_file(File *file);
void write_to_file(File *file, const void *data, size_t size);
void seek_through_file(File *file, long offset, int seek_type);
long get_position_in_file(const File *file);
BOOL end_of_file(File *file);
void copy_file(File *infile, File *outfile);
void copy_file_n(File *infile, File *outfile, off_t start, size_t size);
void rename_file(File *infile, File *outfile);
void delete_file(File *file);
void truncate_file(File *file, long offset);
long file_size(File *file);
void make_directory(const char *path);
const char * get_cwd();
void file_error(const File *file, const char *text);
void filename_error(const char *filename, const char *text);


/* read mode defines */
#define READ_MODE_SZ		4
#define READONLY_MODE		"rb"
#define READWRITE_MODE		"r+b"
#define OVERWRITE_MODE		"w+b"
#define APPEND_MODE			"a+b"


/* temporary filename */
#define TEMP_FILE			"upgrade.tmp"


#endif
