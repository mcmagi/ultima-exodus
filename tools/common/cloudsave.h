#ifndef _CLOUDSAVE_H
#define _CLOUDSAVE_H


#include	"gendefs.h"			/* BOOL */
#include	"File.h"			/* File */

/* Directories */
#define GOG_CLOUD_SAVES_DIR 		"cloud_saves"
#define GOG_INFO_PREFIX				"goggame-"
#define GOG_INFO_SUFFIX				".info"
#define EA_DOSBOX_PAR				"dosbox/dosbox.par"
#define STEAM_DIR					"steamapps"
#define CURRENT_DIR					"."

/* cloud provider strings */
#define CLOUD_PROVIDER_GOG_STR		"GOG"
#define CLOUD_PROVIDER_STEAM_STR	"Steam"
#define CLOUD_PROVIDER_EA_STR   	"EA"


typedef enum {
	CLOUD_TYPE_NONE,
	CLOUD_TYPE_GOG,
	CLOUD_TYPE_STEAM,
	CLOUD_TYPE_EA,
} CloudType;

/* function prototypes */

/**
 * Detects if this game (via the cloud provider) supports cloud saves.
 * @return True if cloud saves are detected
 */
BOOL has_cloud_saves();

/**
 * Detects the cloud provider from examining the installation folder.
 * @return Cloud type
 */
CloudType get_cloud_provider();

/**
 * Detects the cloud provider from examining the installation folder.
 * @return Cloud provider string (reference)
 */
const char * get_cloud_provider_str();

/**
 * Locates the file in the cloud saves directory. If not found falls back to
 * current directory. If cloud saves aren't supported it always uses the current directory.
 * @param filename Source filename
 * @return Pointer to source file
 */
File * find_cloud_file(const char *filename);


#endif
