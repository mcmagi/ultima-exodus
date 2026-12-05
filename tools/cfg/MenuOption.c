/*
 * File:   themes.c
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#include <stdio.h>				/* printf */
#include <stdlib.h>				/* NULL, malloc, free */
#include <string.h>				/* strcmp */

#include "gendefs.h"
#include "cfg.h"				/* shared cfg constants */
#include "MenuOption.h"
#include "menuutil.h"			/* clear_screen */
#include "option.h"				/* get_option */
#include "List.h"               /* List */
#include "stringutil.h"			/* strclone */
#include "debug.h"


const OptionValue as_int_option(int value)
{
	OptionValue ov;
	ov.numeric = TRUE;
	ov.data.num = value;
	return ov;
}

const OptionValue as_str_option(const char *value)
{
	OptionValue ov;
	ov.numeric = FALSE;
	ov.data.str = (char *) value; /* temp cast to return as const */
	return ov;
}

MenuOption * create_menu_option(const OptionValue value, const char *name)
{
	MenuOption *o;					/* option (owned, returned) */

	o = (MenuOption *) malloc(sizeof(MenuOption));
	o->name = strclone(name);
	o->value.numeric = value.numeric;
	if (value.numeric)
		o->value.data.num = value.data.num;
	else
		o->value.data.str = strclone(value.data.str);
	return o;
}

const OptionValue option_menu(const List *list, const OptionValue selected, const char *menuName, const char *subMenuName)
{
	int i;							/* loop counter */
	int option;						/* inputted option */
	BOOL option_valid = FALSE;		/* option validation result */
	const MenuOption *o = NULL;			/* option entry (reference) */
	BOOL isSelected;					/* option selected */

	do
	{
		if (! DEBUG)
			clear_screen();

		printf("\n%s %s - %s\n\n", menuName, MENU_CONFIG_STR, subMenuName);

		/* print all entries */
		for (i = 0; i < list->size && i < 10; i++)
		{
			o = (const MenuOption *) list->entries[i];
			isSelected = selected.numeric ?
				o->value.data.num == selected.data.num :
				strcmp(o->value.data.str, selected.data.str) == MATCH;

			printf("%s %d - %s\n",
				isSelected ? SELECTED_CHAR : UNSELECTED_CHAR,
				i+1, o->name);
		}
		printf("\n  %c - %s\n", MAIN_MENU_OPT, MENU_MAIN_MENU_STR);
		printf("\n  %s: ", MENU_OPTION_STR);

		option = get_option();
		option_valid = (option > 0 && option <= list->size && option < 10) || option == MAIN_MENU_OPT;
		if (! option_valid)
			printf("\nInvalid option!\n");
	}
	while (! option_valid);


	/* resolve selection to theme id */
	if (option != MAIN_MENU_OPT)
		return ((const MenuOption *) list->entries[option-1])->value;

	return selected;
}

const MenuOption * get_selected_menu_option(const List *optionList, OptionValue selected)
{
	int i;				/* loop counter */
	MenuOption *o;		/* option (owned & returned) */
	BOOL isSelected;	/* option selected */

	for (i = 0; i < optionList->size; i++)
	{
		o = (MenuOption *) optionList->entries[i];

		isSelected = selected.numeric ?
			o->value.data.num == selected.data.num :
			strcmp(o->value.data.str, selected.data.str) == MATCH;

		if (isSelected)
			return o;
	}

	return NULL;
}

void free_menu_options(List *list)
{
	int i;				/* loop counter */
	MenuOption *o;		/* option (owned & returned) */

	/* free data within in each option entry */
	for (i = 0; i < list->size; i++)
	{
		o = (MenuOption *) list->entries[i];
		free(o->name);
		if (! o->value.numeric)
			free(o->value.data.str);
	}

	list_free(list);
}
