/**
 * Shared config menu constants.
 */

#ifndef _CFG_H
#define _CFG_H

/* command line options */
#define OPT_GEN_DEFAULTS        "--gen-defaults"
#define OPT_VERBOSE             "-v"

/* upgrade strings */
#define U2UP_STR                "U2 Upgrade"
#define U3UP_STR                "U3 Upgrade"
#define U5UP_STR                "U5 Upgrade"

/* status strings */
#define DISABLED_STR            "Disabled"
#define ENABLED_STR             "Enabled"
#define SELECTED_STR            "[SELECTED]"
#define SELECTED_CHAR           ">"
#define UNSELECTED_CHAR         " "
#define MUSIC_NONE_STR          "None"
#define MUSIC_MIDI_STR          "MIDI Music"
#define SFX_ORIG_STR            "Unmodified"
#define SFX_TIMED_STR           "Constant Speed (Timed)"
#define DETECTED_STR            "Detected"
#define SUPPORTED_STR           "Supported"
#define SUPPORTED_STEAM_STR     "Supported (Except Mods)"
#define NOT_SUPPORTED_STR       "Not Supported"
#define SAVE_FOLDER_ROOT_STR    "Game folder "
#define SAVE_FOLDER_STEAM_STR   "(Recommended for Steam)"
#define SAVE_FOLDER_OTHER_STR   "(Original behavior)"
#define SAVE_SUBFOLDER_STR      "Subfolder: "
#define SAVE_MOD_SUBFOLDER_STR  "Mod Subfolder: "

/* shared menu options */
#define HIDE_OPT                (-1)
#define SAVE_QUIT_OPT           'S'
#define QUIT_OPT                'Q'
#define MAIN_MENU_OPT           'M'
#define YES_OPT                 'Y'
#define NO_OPT                  'N'

/* menu headers */
#define MENU_CONFIG_STR         "Configuration"
#define MENU_VIDEO_CONFIG_STR   "Video Mode"
#define MENU_THEMES_CONFIG_STR  "Themes"
#define MENU_MODS_CONFIG_STR    "Scenario Mods"
#define MENU_SAVE_FOLDER_CONFIG_STR "Save Folder"

/* menu options */
#define MENU_CLOUD_PROVIDER_STR "Detected Provider:"
#define MENU_CLOUD_SAVES_STR    "Cloud Saves:"
#define MENU_VIDEO_STR          "Video:"
#define MENU_MUSIC_STR          "Music:"
#define MENU_THEME_STR          "Theme:"
#define MENU_SFX_STR            "Sound Effects:"
#define MENU_AUTOSAVE_STR       "Autosave:"
#define MENU_FRAME_LIMITER_STR  "Frame Limiter:"
#define MENU_U2_GAMEPLAY_STR    "Stat Boost Fix:"
#define MENU_U3_GAMEPLAY_STR    "Gameplay Fixes:"
#define MENU_U3_MOON_PHASE_STR  "Moon Phases:"
#define MENU_MODS_STR           "Scenario Mods:"
#define MENU_SAVE_FOLDER_STR    "Main Save Folder:"
#define MENU_MOD_SAVE_FOLDER_STR "Mod Save Folder:"
#define MENU_SAVE_QUIT_STR      "Save & Quit"
#define MENU_QUIT_STR           "Quit without Saving"
#define MENU_MAIN_MENU_STR      "Return to Main Menu"
#define MENU_OPTION_STR         "Option:"
#define MENU_CONTINUE_STR       "Continue (Y/N)?"

#endif
