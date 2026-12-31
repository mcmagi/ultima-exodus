/*
 * File:   themes.h
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#ifndef _MENU_OPTION_H
#define _MENU_OPTION_H

#include "../common/gendefs.h"			/* BOOL */
#include "../common/List.h"				/* List */
#include "../common/IniCfg.h"			/* IniCfg */

typedef struct {
	BOOL numeric;
	union {
		char *str;
		int num;
	} data;
} OptionValue;

typedef struct {
	OptionValue value;
	char *name;
	char *description;
} MenuOption;

typedef struct {
	int option;
	char *name;
	char *value;
} MainMenuOption;

/* function prototypes */

/**
 * Wraps the int value in a numeric OptionValue.
 */
const OptionValue as_int_option(int value);

/**
 * Wraps the string value in a non-numeric OptionValue.
 */
const OptionValue as_str_option(const char *value);

/**
 * Creates and returns a new MainMenuOption with the specified name/value.
 * @param option Option id (int or char)
 * @param value Option value
 * @param name Option name
 * @return New MainMenuOption (moved)
 */
MainMenuOption * create_main_menu_option(int option, const char *name, const char *value);

/**
 * Creates and returns a new MenuOption with the specified name/value.
 * @param value Option value
 * @param name Option name
 * @param description Option details / description (null for none)
 * @return New MenuOption (moved)
 */
MenuOption * create_menu_option(const OptionValue value, const char *name, const char *description);

/**
 * Prints a main menu for the specified list.
 * @param list List of main menu options
 * @param menuName Name of the menu
 * @return Selected option
 */
int main_menu(const List *list, const char *menuName);

/**
 * Prints an option menu for the specified list.
 * @param list List of options
 * @param selected Selected value (matching MenuOption->value)
 * @param menuName Name of the menu
 * @param subMenuName Name of the sub-menu
 * @return New selected value
 */
const OptionValue option_menu(const List *list, const OptionValue selected, const char *menuName, const char *subMenuName);

/**
 * Returns the selected MenuOption from the List of theme MenuOptions.
 * @param optionList List of MenuOptions
 * @param selected Value of selected MenuOption
 * @return Selected MenuOption entry (reference)
 */
const MenuOption * get_selected_menu_option(const List *optionList, OptionValue selected);

/**
 * Frees the memory reserved by the List of MainMenuOptions.
 * @param list List of MainMenuOptions
 */
void free_main_menu_options(List *list);

/**
 * Frees the memory reserved by the List of MenuOptions.
 * @param list List of MenuOptions
 */
void free_menu_options(List *list);

/**
 * Shows the confirmation prompt when moving the save folder.
 * @param iniCfg Ini config
 * @param menuName Menu name
 * @param enabled Whether subfolders are enabled
 * @return Selected option (Y/N)
 */
int show_save_folder_confirmation(const IniCfg *iniCfg, const char *menuName, BOOL enabled);


#endif //_MENU_OPTION_H
