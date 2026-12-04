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
	char *value;
	char *name;
} MenuOption;

/* function prototypes */

/**
 * Creates and returns a new MenuOption with the specified name/value.
 * @param name MenuOption name
 * @param name MenuOption value
 * @return New MenuOption (moved)
 */
MenuOption * create_menu_option(const char *name, const char *value);

/**
 * Prints an option menu for the specified list.
 * @param list List of options
 * @param selectedValue Selected value (matching MenuOption->value)
 * @param menuName Name of the menu
 * @param subMenuName Name of the sub-menu
 */
const char * option_menu(const List *list, const char *selectedValue, const char *menuName, const char *subMenuName);

/**
 * Returns the selected MenuOption from the List of theme MenuOptions.
 * @param optionList List of MenuOptions
 * @param selected Value of selected MenuOption
 * @return Selected MenuOption entry (reference)
 */
const MenuOption * get_selected_menu_option(const List *optionList, const char *selected);

/**
 * Frees the memory reserved by the List of theme MenuOptions.
 * @param list List of MenuOptions
 */
void free_menu_options(List *list);


#endif //_MENU_OPTION_H
