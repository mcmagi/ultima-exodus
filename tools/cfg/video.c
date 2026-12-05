/*
 * File:   video.c
 * Author: Michael C. Maggio
 *
 * Created on December 4, 2026, 10:18 PM
 */

#include <stdlib.h>				/* NULL */
#include <string.h>				/* strcmp */

#include "video.h"
#include "cfg.h"
#include "status.h"
#include "gendefs.h"			/* BOOL, MATCH */
#include "MenuOption.h"         /* MenuOption */
#include "IniCfg.h"             /* IniCfg */
#include "List.h"               /* List */
#include "stringutil.h"         /* StrList */

#define INI_SECTION_VIDEO	"video"
#define INI_KEY_DRVLIST 	"list"
#define VIDEO_CGA_KEY     	"cga"
#define VIDEO_CGA_COMP_KEY 	"cgacomp"
#define VIDEO_EGA_KEY     	"ega"
#define VIDEO_VGA_KEY     	"vga"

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
		int video = get_video_mode(drvList->entries[i]);
		if (video != -1)
			list_add(list, create_menu_option(as_int_option(video), get_video_str(video)));
	}

	free_strlist(drvList);
	return list;
}

int get_video_mode(const char *videoKey)
{
	if (strcmp(videoKey, VIDEO_CGA_KEY) == MATCH)
		return VIDEO_CGA;
	else if (strcmp(videoKey, VIDEO_CGA_COMP_KEY) == MATCH)
		return VIDEO_CGA_COMP;
	else if (strcmp(videoKey, VIDEO_EGA_KEY) == MATCH)
		return VIDEO_EGA;
	else if (strcmp(videoKey, VIDEO_VGA_KEY) == MATCH)
		return VIDEO_VGA;
	return -1;
}

const char * get_video_str(int video)
{
	return video == VIDEO_CGA ? VIDEO_CGA_STR :
		video == VIDEO_CGA_COMP ? VIDEO_CGA_COMP_STR :
		video == VIDEO_EGA ? VIDEO_EGA_STR :
		video == VIDEO_VGA ? VIDEO_VGA_STR :
		EMPTY_STR;
}
