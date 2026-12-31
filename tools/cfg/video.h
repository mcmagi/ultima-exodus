/*
 * File:   video.h
 * Author: Michael C. Maggio
 *
 * Created on December 4, 2026, 10:18 PM
 */

#ifndef _VIDEO_H
#define _VIDEO_H

#include "../common/IniCfg.h"             /* IniCfg */
#include "../common/List.h"				/* List */

/* video mode status values */
#define VIDEO_INVALID_OPTION    (-1)
#define VIDEO_CGA               0
#define VIDEO_CGA_COMP          1
#define VIDEO_EGA               2
#define VIDEO_VGA               3

/* video mode status strings */
#define VIDEO_CGA_STR           "CGA (4-color)"
#define VIDEO_CGA_COMP_STR      "CGA Composite (16-color artifacting)"
#define VIDEO_EGA_STR           "EGA (16-color)"
#define VIDEO_VGA_STR           "VGA (256-color)"

/* video mode status keys: as referenced in ini */
#define VIDEO_CGA_KEY           "cga"
#define VIDEO_CGA_COMP_KEY      "cgacomp"
#define VIDEO_EGA_KEY           "ega"
#define VIDEO_VGA_KEY           "vga"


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
