/* IniCfg.c */

#include <stdio.h>		/* printf */
#include <stdlib.h>		/* NULL, malloc, free */
#include <string.h>		/* strlen, strcmp */

#include "gendefs.h"
#include "stringutil.h"
#include "IniCfg.h"
#include "File.h"
#include "debug.h"

#define INI_ROOT_SECTION	""

const IniCfgSection * ini_get_section(const IniCfg *cfg, const char *name)
{
	int i;
	char *uppername;
	IniCfgSection *section = NULL;

	if (cfg == NULL || cfg->sections == NULL)
		return NULL;

	uppername = strtoupper(strclone(name == NULL ? INI_ROOT_SECTION : name));

	for (i = 0; i < cfg->sections->size; i++)
	{
		section = (IniCfgSection *) cfg->sections->entries[i];
		//if (DEBUG)
			//printf("comparing '%s'='%s'->%d (# entries)\n", uppername, section->name, section->entries->size);
		if (strcmp(uppername, section->name) == MATCH)
			break;
		else
			section = NULL;
	}

	free(uppername);

	return section;
}

const char * ini_get_value(const IniCfg *cfg, const char *sectionName, const char *key)
{
	int i;
	char *upperkey;
	const IniCfgSection *section;
	IniCfgEntry *entry = NULL;

	if (cfg == NULL || key == NULL)
		return NULL;

	/* lookup section */
	section = ini_get_section(cfg, sectionName);
	if (section == NULL) return NULL;

	upperkey = strtoupper(strclone(key));

	for (i = 0; i < section->entries->size; i++)
	{
		entry = (IniCfgEntry *) section->entries->entries[i];
		if (DEBUG)
			printf("ini_get_value: comparing '%s'='%s'->'%s'\n", upperkey, entry->key, entry->value);
		if (strcmp(upperkey, entry->key) == MATCH)
			break;
		else
			entry = NULL;
	}

	free(upperkey);

	return entry != NULL ? entry->value : NULL;
}

StrList * ini_get_value_list(const IniCfg *cfg, const char *sectionName, const char *key)
{
	const char *value;

	/* get string value */
	value = ini_get_value(cfg, sectionName, key);

	/* return string as StrList */
	return value == NULL ? NULL : split(value, ',', TRUE);
}

IniCfg * ini_load_file(const char *filename)
{
	File *iniFile = NULL;			/* Ini file pointer (owned) */
	IniCfg *iniCfg = NULL;			/* Ini option data (owned, moved) */

	/* get ini data */
	iniFile = stat_file(filename);
	if (! iniFile->newfile)
	{
		if (DEBUG) printf("loading inifile: %s\n", filename);
		open_file(iniFile, READONLY_MODE);
		iniCfg = ini_load(iniFile);
	}
	close_file(iniFile);

	return iniCfg;
}

IniCfg * ini_load(File *f)
{
	IniCfg *cfg;
	IniCfgSection *section;
	IniCfgEntry *entry;
	char *line = NULL;
	char *sectionName;
	int i, j, linelen;

	/* create config object */
	cfg = (IniCfg *) malloc(sizeof(IniCfg));
	cfg->sections = list_create();

	/* create root section */
	section = (IniCfgSection *) malloc(sizeof(IniCfgSection));
	section->name = strclone(INI_ROOT_SECTION);
	section->entries = list_create();
	list_add(cfg->sections, section);

	while ((line = read_line_from_file(f)) != NULL)
	{
		linelen = strlen(line);

		/* parse line for ini characters */
		for (i = 0; i < linelen; i++)
		{
			/* end at comments or EOL */
			if (line[i] == '#' || line[i] == ';')
			{
				break;
			}
			else if (line[i] == '[' && i == 0)
			{
				/* look ahead for end of section */
				for (j = i+1; j < linelen; j++)
				{
					if (line[j] == ']')
					{
						/* found section header - find or create section */
						sectionName = strtoupper(substring_chomp(line, i+1, j));
						section = (IniCfgSection *) ini_get_section(cfg, sectionName);
						if (section == NULL)
						{
							section = (IniCfgSection *) malloc(sizeof(IniCfgSection));
							section->name = sectionName;
							section->entries = list_create();
							if (DEBUG)
								printf("ini_load: adding section: %s\n", section->name);
							list_add(cfg->sections, section);
						}
					}
				}
				i = linelen; /* continue, but frees resources */
			}
			else if (line[i] == '=')
			{
				/* end of key found, look ahead for rest of value */
				/*for (j = i+1; j < linelen; j++)
				{
					if (line[j] == '#' || line[j] == ';')
					{
						break;
					}
				}*/
				/* we've decided NOT to comment-terminate ini values */
				j = linelen;

				/* create entry */
				entry = (IniCfgEntry *) malloc(sizeof(IniCfgEntry));
				entry->key = strtoupper(substring_chomp(line, 0, i));
				entry->value = substring_chomp(line, i+1, j);
				if (DEBUG)
					printf("ini_load: adding entry: %s=%s\n", entry->key, entry->value);
				list_add(section->entries, entry);

				i = linelen; /* continue, but frees resources */
			}
		}

		free(line);
	}

	return cfg;
}

void ini_free(IniCfg *cfg)
{
	IniCfgSection *section;
	IniCfgEntry *entry;
	int i, j;

	if (cfg == NULL)
		return;

	/* free all entries and sections */
	for (i = 0; i < cfg->sections->size; i++)
	{
		section = (IniCfgSection *) cfg->sections->entries[i];
		for (j = 0; j < section->entries->size; j++)
		{
			entry = (IniCfgEntry *) section->entries->entries[j];
			free(entry->key);
			free(entry->value);
		}
		free(section->name);
		list_free(section->entries);
	}

	list_free(cfg->sections);
	free(cfg);
}
