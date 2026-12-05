/*
 * File:   themes.h
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#ifndef _MENU_OPTION_H
#define _MENU_OPTION_H

#include "List.h"				/* List */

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
} MenuOption;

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
 * Creates and returns a new MenuOption with the specified name/value.
 * @param value Option value
 * @param name Option name
 * @return New MenuOption (moved)
 */
MenuOption * create_menu_option(const OptionValue value, const char *name);

/**
 * Prints an option menu for the specified list.
 * @param list List of options
 * @param selectedValue Selected value (matching MenuOption->value)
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
 * Frees the memory reserved by the List of theme MenuOptions.
 * @param list List of MenuOptions
 */
void free_menu_options(List *list);


#endif //_MENU_OPTION_H
