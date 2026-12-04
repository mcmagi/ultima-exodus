/* 
 * File:   stringutil.h
 * Author: Michael C. Maggio
 */

#ifndef _INICFG_H
#define _INICFG_H

#include "gendefs.h"
#include "stringutil.h"
#include "File.h"
#include "List.h"

typedef struct
{
	char *key;
	char *value;
} IniCfgEntry;

typedef struct
{
	char *name;
	List *entries;
} IniCfgSection;

typedef struct
{
	List *sections;
} IniCfg;

const IniCfgSection * ini_get_section(const IniCfg *cfg, const char *name);
const char * ini_get_value(const IniCfg *cfg, const char *sectionName, const char *key);
StrList * ini_get_value_list(const IniCfg *cfg, const char *sectionName, const char *key);
IniCfg * ini_load_file(const char *filename);
IniCfg * ini_load(File *f);
void ini_free(IniCfg *cfg);

#endif /* _INICFG_H */
