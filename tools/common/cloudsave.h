#ifndef _CLOUDSAVE_H
#define _CLOUDSAVE_H


#include	"gendefs.h"			/* BOOL */
#include	"File.h"			/* File */

/* cloud saves support */
#define CLOUD_SAVES_DIR 		"cloud_saves"
#define CURRENT_DIR				"."

/* function prototypes */

/**
 * Detects if this program needs to handle cloud saves.
 * @return True if cloud saves are detected
 */
BOOL has_cloud_saves();

/**
 * Locates the source file in the cloud saves directory. If not found falls back to
 * current directory. If cloud saves aren't supported it always uses the current directory.
 * @param filename Source filename
 * @return Pointer to source file
 */
File * find_src_cloud_file(const char *filename);

/**
 * Returns the destination file in the cloud saves directory. If cloud saves aren't supported
 * it always uses the current directory.
 * @param filename Destination filename
 * @return Pointer to destination file
 */
File * find_dest_cloud_file(const char *filename);


#endif
