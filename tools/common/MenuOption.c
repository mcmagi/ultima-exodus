/*
 * File:   themes.c
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#include <stdlib.h>				/* NULL, malloc, free */
#include <string.h>				/* strcmp */

#include "gendefs.h"
#include "MenuOption.h"
#include "List.h"               /* List */
#include "stringutil.h"			/* strclone */

Option * create_option(const char *name, const char *value)
{
	Option *o;					/* option (owned, returned) */

	o = (Option *) malloc(sizeof(Option));
	o->name = strclone(name);
	o->value = strclone(value);
	return o;
}

const Option * get_selected_option(const List *optionList, const char *selected)
{
	int i;			/* loop counter */
	Option *o;		/* option (owned & returned) */

	for (i = 0; i < optionList->size; i++)
	{
		o = (Option *) optionList->entries[i];

		if (strcmp(o->value, selected) == MATCH)
			return o;
	}

	return NULL;
}

void free_options(List *list)
{
	int i;			/* loop counter */
	Option *o;		/* option (owned & returned) */

	/* free data within in each option entry */
	for (i = 0; i < list->size; i++)
	{
		o = (Option *) list->entries[i];
		free(o->name);
		free(o->value);
	}

	list_free(list);
}
