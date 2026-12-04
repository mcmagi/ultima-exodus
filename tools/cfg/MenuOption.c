/*
 * File:   themes.c
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#include <stdlib.h>				/* NULL, malloc, free */
#include <string.h>				/* strcmp */

#include "gendefs.h"
#include "cfg.h"				/* shared cfg constants */
#include "MenuOption.h"
#include "menuutil.h"			/* clear_screen */
#include "option.h"				/* get_option */
#include "List.h"               /* List */
#include "stringutil.h"			/* strclone */

MenuOption * create_menu_option(const char *value, const char *name)
{
	MenuOption *o;					/* option (owned, returned) */

	o = (MenuOption *) malloc(sizeof(MenuOption));
	o->name = strclone(name);
	o->value = strclone(value);
	return o;
}

const char * option_menu(const List *list, const char *selectedValue, const char *menuName, const char *subMenuName)
{
	int i;							/* loop counter */
	int option;						/* inputted option */
	BOOL option_valid = FALSE;		/* option validation result */
	const MenuOption *o = NULL;			/* option entry (reference) */
	BOOL selected;					/* option selected */

	do
	{
		clear_screen();
		printf("\n%s Configuration - %s\n\n", menuName, subMenuName);

		/* print all entries */
		for (i = 0; i < list->size && i < 10; i++)
		{
			o = (const MenuOption *) list->entries[i];
			selected = strcmp(o->value, selectedValue) == MATCH;

			printf("%s %d - %s\n",
				selected ? SELECTED_CHAR : UNSELECTED_CHAR,
				i+1, o->name);
		}
		printf("\n  %c - Return to Main Menu\n", MAIN_MENU_OPT);
		printf("\n  option: ");

		option = get_option();
		option_valid = (option > 0 && option <= list->size && option < 10) || option == MAIN_MENU_OPT;
		if (! option_valid)
			printf("\nInvalid option!\n");
	}
	while (! option_valid);

	/* resolve selection to theme id */
	if (option != MAIN_MENU_OPT)
		selectedValue = ((const MenuOption *) list->entries[option-1])->value;

	return selectedValue;
}

const MenuOption * get_selected_menu_option(const List *optionList, const char *selected)
{
	int i;			/* loop counter */
	MenuOption *o;		/* option (owned & returned) */

	for (i = 0; i < optionList->size; i++)
	{
		o = (MenuOption *) optionList->entries[i];

		if (strcmp(o->value, selected) == MATCH)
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
		free(o->value);
	}

	list_free(list);
}
