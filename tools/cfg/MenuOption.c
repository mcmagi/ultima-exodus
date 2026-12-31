/*
 * File:   themes.c
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#include <stdio.h>					/* printf */
#include <stdlib.h>					/* NULL, malloc, free */
#include <string.h>					/* strcmp */

#include "cfg.h"					/* shared cfg constants */
#include "MenuOption.h"

#include "mods.h"
#include "../common/gendefs.h"
#include "../common/option.h"		/* option functions */
#include "../common/menuutil.h"		/* clear_screen */
#include "../common/IniCfg.h"		/* IniCfg */
#include "../common/List.h"			/* List */
#include "../common/stringutil.h"	/* strclone */
#include "../common/cloudsave.h"	/* get_cloud_provider */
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

MenuOption * create_menu_option(const OptionValue value, const char *name, const char *description)
{
	MenuOption *o;					/* option (owned, returned) */

	o = (MenuOption *) malloc(sizeof(MenuOption));
	o->name = strclone(name);
	o->value.numeric = value.numeric;
	if (value.numeric)
		o->value.data.num = value.data.num;
	else
		o->value.data.str = strclone(value.data.str);
	if (description != NULL)
		o->description = strclone(description);
	else
		o->description = NULL;
	return o;
}

int main_menu(const List *list, const char *menuName)
{
	int i;							/* loop counter */
	int option;						/* inputted option */
	BOOL option_valid;				/* option validation result */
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
				printf("%d - %-20s %s\n", o->option, o->name, o->value);
			else if (o->option < 0) /* negative, unselectable */
				printf("    %-20s %s\n", o->name, o->value);
			else /* character */
				printf("%c - %-20s %s\n", o->option, o->name, o->value);
		}

		printf("\n");

		if (get_cloud_provider() != CLOUD_TYPE_NONE)
		{
			printf("    %-20s %s\n", MENU_CLOUD_PROVIDER_STR, get_cloud_provider_str());
			printf("    %-20s %s\n", MENU_CLOUD_SAVES_STR,
				! has_cloud_saves() ? NOT_SUPPORTED_STR :
				get_cloud_provider() == CLOUD_TYPE_STEAM ? SUPPORTED_STEAM_STR :
				SUPPORTED_STR);
			printf("\n");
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
	int i, j;						/* loop counters */
	int option;						/* inputted option */
	BOOL option_valid;				/* option validation result */
	const MenuOption *o;			/* option entry (reference) */
	BOOL isSelected;				/* option selected */
	StrList *strlist;				/* split description (owned, freed) */

	do
	{
		if (! DEBUG)
			clear_screen();

		printf("%s %s - %s\n\n", menuName, MENU_CONFIG_STR, subMenuName);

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

			if (o->description != NULL)
			{
				strlist = split(o->description, '/', TRUE);
				for (j = 0; j < strlist->size; j++)
					printf("      * %s\n", strlist->entries[j]);
				free_strlist(strlist);
			}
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
		free(o->description);
	}

	list_free(list);
}

int show_save_folder_confirmation(const IniCfg *iniCfg, const char *menuName, BOOL enabled)
{
	int option;						/* inputted option */
	BOOL option_valid;				/* option validation result */
	const char *modKey;				/* default mod key (reference) */
	const char *modName;			/* default mod name (reference) */
	const char *saveFolder;			/* default mod save folder (reference) */
	StrList *saveFileList;			/* list of save files for mod (owned, freed) */
	char *saveFileStr;				/* joined string of save files (owned, freed) */

	/* get mod & save folder data */
	modKey = get_default_mod(iniCfg);
	modName = get_mod_name(iniCfg, modKey);
	saveFolder = get_save_folder(iniCfg, modKey);

	/* get save file data */
	saveFileList = get_save_files(iniCfg);
	saveFileStr = join(saveFileList, ", ");

	do
	{
		if (! DEBUG)
			clear_screen();

		printf("%s %s - %s\n\n", menuName, MENU_CONFIG_STR, MENU_SAVE_FOLDER_CONFIG_STR);
		printf("*** WARNING ***\n\n");
		/* temp: 80 column guidepost */
		/*printf("----------------------------------------"
			   "----------------------------------------\n\n");*/

		printf("This option moves the saved game location for '%s'\n", modName);
		if (enabled)
			printf("from the '%s' subfolder to the main game folder.\n", saveFolder);
		else
			printf("from the main game folder to the '%s' subfolder.\n", saveFolder);
		printf("\n");

		// TODO: can we check and do the copy?
		printf("* Existing saves: You must manually copy your save files %s\n",
			enabled ? "out of" : "into");
		printf("  '%s' to keep your progress. Skip this if starting a new game.\n", saveFolder);
		printf("  Files: %s\n", saveFileStr);

		printf("* Cloud saves: Subfolder saves do NOT sync to Steam Cloud (not recommended\n");
		printf("  for Steam users). GOG Cloud Saves remain supported.\n\n");
		if (get_cloud_provider() != CLOUD_TYPE_NONE)
		{
			printf("    %-20s %s\n", MENU_CLOUD_PROVIDER_STR, get_cloud_provider_str());
			printf("    %-20s %s\n", MENU_CLOUD_SAVES_STR,
				! has_cloud_saves() ? NOT_SUPPORTED_STR :
				get_cloud_provider() == CLOUD_TYPE_STEAM ? SUPPORTED_STEAM_STR :
				SUPPORTED_STR);
			printf("\n");
		}

		printf("NOTE: Custom scenarios always use subfolders to prevent save conflicts\n");
		printf("with the main game.\n");

		printf("\n  %s ", MENU_CONTINUE_STR);

		option = get_option();
		option_valid = option == YES_OPT || option == NO_OPT;
		if (! option_valid)
			printf("\nInvalid option!\n");
	}
	while (! option_valid);

	free(saveFileList);
	free(saveFileStr);

	return option;
}

