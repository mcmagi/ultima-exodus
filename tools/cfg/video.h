/*
 * File:   video.h
 * Author: Michael C. Maggio
 *
 * Created on December 4, 2026, 10:18 PM
 */

#ifndef _VIDEO_H
#define _VIDEO_H

#include "IniCfg.h"             /* IniCfg */
#include "List.h"				/* List */

/* video menu options */
#define VIDEO_CGA_OPT           1
#define VIDEO_CGA_COMP_OPT      2
#define VIDEO_EGA_OPT           3
#define VIDEO_VGA_OPT           4


/* function prototypes */

/**
 * Gets a List of video menu Options.
 * @param iniCfg Ini config
 * @return List of options (move)
 */
List * get_video_options(const IniCfg *iniCfg);

/**
 * Returns the config value of the video mode for the specified video key.
 * @param videoKey The key for the video mode (e.g. cga, ega )
 * @return Video mode config value
 */
int get_video_mode(const char *videoKey);

/**
 * Returns a descriptive string for the specified video mode.
 * @param video Video mode config value
 * @return Video mode description
 */
const char * get_video_str(int video);


#endif //_VIDEO_H
