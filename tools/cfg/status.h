#ifndef _STATUS_H
#define _STATUS_H


#include	"gendefs.h"			/* BOOL */
#include	"File.h"			/* File */


/* data indexes */
#define MUSIC_INDEX             0
#define AUTOSAVE_INDEX          1
#define FRAMELIMITER_INDEX      2
#define VIDEO_INDEX             3
#define U2_ENHANCED_INDEX       4
#define U3_MOONS_INDEX          4
#define U5_NONE_INDEX           4
#define GAMEPLAY_FIXES_INDEX    5
#define SFX_INDEX               6
#define EXTRA_INDEX             7
#define THEME_INDEX             8
#define MOD_INDEX               11

/* data sizes */
#define THEME_SZ                3
#define MOD_SZ                  8

/* file size */
#define CFG_SZ                  19

/* music status values */
#define MUSIC_NONE              0
#define MUSIC_MIDI              1

/* sfx status values */
#define SFX_ORIG                0
#define SFX_TIMED               1

/* status on/off values */
#define OFF                     0x00
#define ON                      0x01

/* cloud saves support */
#define CLOUD_SAVES_DIR 		"cloud_saves"
#define CURRENT_DIR				"."

/* function prototypes */
BOOL has_cloud_saves();
File * find_src_cfg_file(const char *filename);
File * find_dest_cfg_file(const char *filename);
int get_status(const unsigned char data[], int index);
BOOL get_status_bool(const unsigned char data[], int index);
void get_status_str(const unsigned char data[], int index, char *str, int len);
void set_status(unsigned char data[], int index, int status);
void set_status_bool(unsigned char data[], int index, BOOL status);
void set_status_str(unsigned char data[], int index, char *status, int len);
void get_cfg_data(File *file, unsigned char *data);
void save_cfg_data(File *file, const unsigned char *data);


#endif
