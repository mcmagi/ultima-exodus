/*
 * File:   themes.h
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 3:05 AM
 */

#ifndef _MODS_H
#define _MODS_H

#include "IniCfg.h"             /* IniCfg */
#include "List.h"				/* List */


/* function prototypes */

/**
 * Gets a List of mod Options.
 * @param iniCfg Ini config
 * @param dataPath Location of mods
 * @return List of options (move)
 */
List * get_mod_options(const IniCfg *iniCfg, const char *dataPath);


#endif //_MODS_H
