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
} Option;

/* function prototypes */

/**
 * Creates and returns a new Option with the specified name/value.
 * @param name Option name
 * @param name Option value
 * @return New Option (moved)
 */
Option * create_option(const char *name, const char *value);

/**
 * Returns the selected Option from the List of theme Options.
 * @param optionList List of Options
 * @param selected Value of selected Option
 * @return Selected Option entry (reference)
 */
const Option * get_selected_option(const List *optionList, const char *selected);

/**
 * Frees the memory reserved by the List of theme Options.
 * @param list List of Options
 */
void free_options(List *list);


#endif //_MENU_OPTION_H
