/*
 * File:   themes.c
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#include <stdio.h>				/* printf */
#include <stdlib.h>				/* NULL, malloc, free */
#include <string.h>				/* strcmp */

#include "cfg.h"				/* shared cfg constants */
#include "MenuOption.h"
#include "../common/gendefs.h"
#include "../common/option.h"				/* option functions */
#include "../common/menuutil.h"			/* clear_screen */
#include "../common/List.h"               /* List */
#include "../common/stringutil.h"			/* strclone */
#include "../common/cloudsave.h"			/* get_cloud_provider */
#include "../common/debug.h"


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

MainMenuOption * create_main_menu_option(int option, const char *name, const char *value)
{
	MainMenuOption *o;					/* option (owned, returned) */

	o = (MainMenuOption *) malloc(sizeof(MainMenuOption));
	o->option = option;
	o->name = strclone(name);
	o->value = strclone(value);
	return o;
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

int main_menu(const List *list, const char *menuName)
{
	int i;							/* loop counter */
	int option;						/* inputted option */
	BOOL option_valid = FALSE;		/* option validation result */
	const MainMenuOption *o;		/* (reference) */

	do
	{
		if (! DEBUG)
			clear_screen();

		printf("%s %s\n\n", menuName, MENU_CONFIG_STR);

		/* print all entries */
		for (i = 0; i < list->size; i++)
		{
			o = (MainMenuOption *) list->entries[i];

			if (o->option >= 0 && o->option < 10) /* 1-9 numeric */
				printf("%d - %-15s %s\n", o->option, o->name, o->value);
			else if (o->option < 0) /* negative, unselectable */
				printf("    %-15s %s\n", o->name, o->value);
			else /* character */
				printf("%c - %-15s %s\n", o->option, o->name, o->value);
		}

		printf("\n");

		if (get_cloud_provider() != CLOUD_TYPE_NONE)
		{
			printf("    %-15s %s\n", MENU_CLOUD_PROVIDER_STR, get_cloud_provider_str());
			printf("    %-15s %s\n", MENU_CLOUD_SAVES_STR,
				has_cloud_saves() ? SUPPORTED_STR : NOT_SUPPORTED_STR);
		}
		printf("%c - %s\n", SAVE_QUIT_OPT, MENU_SAVE_QUIT_STR);
		printf("%c - %s\n", QUIT_OPT, MENU_QUIT_STR);

		printf("\n%s ", MENU_OPTION_STR);

		option = get_option();

		for (i = 0; i < list->size && ! option_valid; i++)
		{
			o = (MainMenuOption *) list->entries[i];
			if (option == o->option)
				option_valid = TRUE;
		}
		option_valid = option_valid || option == SAVE_QUIT_OPT || option == QUIT_OPT;
		if (! option_valid)
			printf("\nInvalid option!\n");

	}
	while (! option_valid);

	return option;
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
		printf("\n  %s ", MENU_OPTION_STR);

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

void free_main_menu_options(List *list)
{
	int i;				/* loop counter */
	MainMenuOption *o;	/* option (owned & returned) */

	/* free data within in each option entry */
	for (i = 0; i < list->size; i++)
	{
		o = (MainMenuOption *) list->entries[i];
		free(o->name);
		free(o->value);
	}

	list_free(list);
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
