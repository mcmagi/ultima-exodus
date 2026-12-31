/*
 * File:   video.c
 * Author: Michael C. Maggio
 *
 * Created on December 4, 2026, 10:18 PM
 */

#include <stdlib.h>				/* NULL */
#include <string.h>				/* strcmp */

#include "video.h"
#include "MenuOption.h"         /* MenuOption */

#include "../common/gendefs.h"			/* MATCH */
#include "../common/IniCfg.h"           /* IniCfg */
#include "../common/List.h"             /* List */
#include "../common/stringutil.h"       /* StrList */

#define INI_SECTION_VIDEO	"video"
#define INI_KEY_DRVLIST 	"list"

List * get_video_options(const IniCfg *iniCfg)
{
	List *list = NULL;		/* video option list (owned, returned) */
	StrList *drvList;		/* ini value list (owned, freed) */
	int i;					/* loop counter */
	int video;				/* video mode value */

	drvList = ini_get_value_list(iniCfg, INI_SECTION_VIDEO, INI_KEY_DRVLIST);

	/* build menu for video options */
	list = list_create();

	for (i = 0; i < drvList->size; i++)
	{
		video = get_video_mode(drvList->entries[i]);
		if (video != VIDEO_INVALID_OPTION)
			list_add(list, create_menu_option(as_int_option(video), get_video_str(video), NULL));
	}

	free_strlist(drvList);
	return list;
}

int get_video_mode(const char *videoKey)
{
	if (strcmp(videoKey, VIDEO_CGA_KEY) == MATCH)
		return VIDEO_CGA;
	if (strcmp(videoKey, VIDEO_CGA_COMP_KEY) == MATCH)
		return VIDEO_CGA_COMP;
	if (strcmp(videoKey, VIDEO_EGA_KEY) == MATCH)
		return VIDEO_EGA;
	if (strcmp(videoKey, VIDEO_VGA_KEY) == MATCH)
		return VIDEO_VGA;
	return VIDEO_INVALID_OPTION;
}

const char * get_video_str(int video)
{
	return video == VIDEO_CGA ? VIDEO_CGA_STR :
		video == VIDEO_CGA_COMP ? VIDEO_CGA_COMP_STR :
		video == VIDEO_EGA ? VIDEO_EGA_STR :
		video == VIDEO_VGA ? VIDEO_VGA_STR :
		EMPTY_STR;
}
