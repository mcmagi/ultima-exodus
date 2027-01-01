/* 
 * File:   upgrade.c
 * Author: mcmaggio
 *
 * Created on May 6, 2017, 11:31 AM
 */

#include <stdio.h>			/* printf, sprintf, NULL, BUFSIZ */
#include <stdlib.h>			/* exit, malloc, free, system */
#include <string.h>			/* strcmp, strncmp, strlen, strcpy */

#include "patch.h"
#include "patchapply.h"
#include "patchunapply.h"
#include "upgrade.h"

#include "../common/File.h"
#include "../common/DirList.h"
#include "../common/IniCfg.h"
#include "../common/option.h"
#include "../common/gendefs.h"
#include "../common/filepath.h"
#include "../common/stringutil.h"
#include "../common/debug.h"

static BOOL no_pause;

/*
 * 
 */
int main(int argc, const char ** argv)
{
	PatchData *data;			/* upgrade patch data */
	BOOL applyable = TRUE;		/* flag to indicate first patch is applyable */
	BOOL unapply = FALSE;		/* unapply mode flag */
	File *patchDir = NULL;		/* patch directory */
	IniCfg *iniCfg = NULL;		/* upgrade ini cfg data */
	const char *readme;			/* readme filename */

	UpgradeArgs args = parse_args(argc, argv);
	DEBUG = args.debug;
	/* save in global so we avoid passing it everywhere */
	no_pause = args.no_pause;

	/* load ini file */
	iniCfg = load_upgrade_ini(args.upgrade_type);

	printf("\n> Ultima Upgrade Patcher <\n");

	if (! args.no_readme)
	{
		readme = ini_get_value(iniCfg, NULL, INI_KEY_README);
		if (! args.yes && readme != NULL)
		{
			printf("\nThe readme contains important information.\n");
			if (get_yesno("Read it now?", FALSE))
			{
				print_readme(readme);
			}
		}
	}

	data = create_patchdata(CURRENT_DIR);

	/* get latest & applied upgrade patches */
	examine_upgrade_patches(data, PATCH_DIR, args.upgrade_type);
	examine_upgrade_patches(data, CURRENT_DIR, args.upgrade_type);

	if (data->latest == NULL)
	{
		printf("No patch %s files were found. Aborting.\n", args.upgrade_type);
		exit(EXIT_NO_PATCH_FILES);
	}

	/* if no upgrade patches applied, check release patches */
	if (! data->has_upgrade && iniCfg != NULL)
		examine_release_patches(data, iniCfg);

	/* check if we have a rollback patch */
	examine_rollback_patches(data, iniCfg);

	/* if no release or rollback patches applied, check if we can apply the first one */
	if (data->applied == NULL)
		applyable = can_patch_be_applied(data);

	/* Print game versions */
	printf("\n");
	print_patch_version("  Current Game Version: ", applyable ? get_patch_version(iniCfg, data->applied) : "(unknown version)");
	print_patch_version("Latest Upgrade Version: ", get_patch_version(iniCfg, data->latest));
	printf("\n");

	/* check if latest/applied filenames match, switch to unapply mode */
	unapply = data->applied != NULL && strcmp(data->applied->filename, data->latest->filename) == MATCH;

	/* get confirmation & do the work */
	if (! applyable)
	{
		printf("Upgrade aborted! -- Game version could not be identified.\n");
		printf("Please contact The Exodus Project for support.\n");
		if (! args.no_pause)
			press_enter();
		exit(FAILURE);
	}
	else if (unapply && args.mode == MODE_APPLY_ONLY)
	{
		/* don't unapply if in apply-only mode */
		printf("Latest patch is already applied.\n");
		if (! args.no_pause)
			press_enter();
	}
	else if (unapply)
	{
		/* prompt to unapply latest patch */
		printf("Latest patch is applied.\n");
		if (get_yesno("Unapply?", args.yes))
		{
			do_downgrade(iniCfg, data);
			if (! args.no_pause)
				press_enter();
		}
	}
	else if (args.mode == MODE_UNAPPLY_ONLY)
	{
		/* don't apply if in unapply-only mode */
		printf("Upgrade patch has not been applied.\n");
		if (! args.no_pause)
			press_enter();
	}
	else
	{
		/* prompt to apply latest patch */
		printf("Upgrading to latest version.\n");
		if (get_yesno("Continue?", args.yes))
		{
			do_upgrade(iniCfg, data);
			if (! args.no_pause)
				press_enter();
			if (! args.no_config)
				invoke_config(iniCfg);
		}
	}

	free_patchdata(data);
	ini_free(iniCfg);
	free(args.upgrade_type);

	return EXIT_SUCCESS;
}

void examine_upgrade_patches(PatchData *r, const char *dirname, const char *upgrade_type)
{
	File *dir;					/* directory file */
	DirList *dirList;			/* directory listing */
	File *patch = NULL;			/* patch file */
	int i;						/* counter */

	/* check target dir exists */
	dir = stat_file(dirname);
	if (! dir->exists || ! dir->dir)
	{
		close_file(dir);
		return;
	}

	/* get list of patch files */
	dirList = list_dir(dir, "pat");
	close_file(dir);

	if (DEBUG)
		printf("examine_upgrade_patches: searching %s -> %d files\n", dirname, dirList->size);

	/* examine patch files in reverse listing order (usually alpha sorted) */
	for (i = dirList->size - 1; i >= 0; i--)
	{
		patch = dirList->entries[i];

		/* only look at files that begin with specified upgrade type */
		if (strncmp(patch->basename, upgrade_type, strlen(upgrade_type)) != MATCH)
			continue;

		open_file(patch, READONLY_MODE);

		if (DEBUG)
			printf("examine_upgrade_patches: Found upgrade patch %s\n", patch->filename);
		verify_patch_header(patch);

		/* find latest patch version (depends on version in filename) */
		if (r->latest == NULL || strcmp(patch->filename, r->latest->filename) > MATCH)
			r->latest = patch;

		/* find latest applied patch version */
		if ((r->applied == NULL || strcmp(patch->filename, r->applied->filename) > MATCH) && is_patch_applied(patch, r->dir, DEBUG))
			r->applied = patch;
	}

	/* get new file instances before freeing dirlist */
	if (r->latest != NULL)
	{
		if (DEBUG)
			printf("examine_upgrade_patches: Found latest upgrade patch %s\n", r->latest->filename);
		r->latest = stat_file(r->latest->filename);
	}
	if (r->applied != NULL)
	{
		if (DEBUG)
			printf("examine_upgrade_patches: Found applied upgrade patch %s\n", r->applied->filename);
		r->applied = stat_file(r->applied->filename);
	}

	/* indicate that applied patch is an upgrade (as opposed to a release) */
	if (r->applied != NULL)
		r->has_upgrade = TRUE;

	free_dirlist(dirList);
}

void examine_release_patches(PatchData *r, const IniCfg *iniCfg)
{
	StrList *releases;		/* release patch filenames */
	const char *base;			/* minimum base patch filename needed for upgrades */
	File *patch = NULL;			/* patch file */
	int i, j;					/* counter */
	int appliedLevel = -1;
	int baseLevel = -1;

	releases = ini_get_value_list(iniCfg, INI_SECTION_PATCHES, INI_KEY_RELEASES);
	base = ini_get_value(iniCfg, INI_SECTION_PATCHES, INI_KEY_BASE);

	/* examine patch files in reverse order */
	for (i = releases->size - 1; i >= 0; i--)
	{
		patch = find_patch_file(releases->entries[i]);
		if (patch == NULL)
		{
			fprintf(stderr, "Aborting: patch file %s not found\n", releases->entries[i]);
			exit(EXIT_FAILURE);
		}
		open_file(patch, READONLY_MODE);

		if (DEBUG)
			printf("examine_release_patches: Found release patch %s\n", patch->filename);
		verify_patch_header(patch);

		/* find latest applied release patch version */
		if (r->applied == NULL && is_patch_applied(patch, r->dir, DEBUG))
		{
			r->applied = stat_file(patch->filename);
			appliedLevel = i;
		}

		if (strcmp(patch->basename, base) == MATCH)
			baseLevel = i;

		close_file(patch);
	}

	if (r->below != NULL)
		list_free(r->below);
	r->below = list_create();
	if (r->above != NULL)
		list_free(r->above);
	r->above = list_create();

	if (appliedLevel < baseLevel)
	{
		/* we are under base level needed for upgrade patch */
		for (i = appliedLevel+1, j = 0; i <= baseLevel; i++)
		{
			if (DEBUG)
				printf("examine_release_patches: Under-applied release patch: %s\n", releases->entries[i]);
			list_add(r->below, find_patch_file(releases->entries[i]));
		}
	}
	else if (appliedLevel > baseLevel)
	{
		/* we are over base level needed for upgrade patch and need to rollback */
		for (i = baseLevel+1, j = 0; i <= appliedLevel; i++)
		{
			if (DEBUG)
				printf("examine_release_patches: Over-applied release patch: %s\n", releases->entries[i]);
			list_add(r->above, find_patch_file(releases->entries[i]));
		}
	}

	free_strlist(releases);
}

void examine_rollback_patches(PatchData *r, const IniCfg *iniCfg)
{
	File *patch;				/* patch file (owned) */
	StrList *rollbacks;			/* list of rollback patches */
	int i;						/* loop counter */

	/* search through list of rollback patches to find first applied */
	rollbacks = ini_get_value_list(iniCfg, INI_SECTION_PATCHES, INI_KEY_ROLLBACKS);
	for (i = 0; i < rollbacks->size; i++)
	{
		patch = find_patch_file(rollbacks->entries[i]);
		if (patch == NULL)
		{
			fprintf(stderr, "Aborting: patch file %s not found\n", rollbacks->entries[i]);
			exit(EXIT_FAILURE);
		}
		open_file(patch, READONLY_MODE);

		if (DEBUG)
			printf("examine_rollback_patches: Found rollback patch %s\n", patch->filename);
		verify_patch_header(patch);

		/* if rollback patch is applied, set it as latest applied */
		if (is_patch_applied(patch, r->dir, DEBUG))
		{
			if (r->applied != NULL)
				close_file(r->applied);
			r->applied = patch;		/* keep reference to it & don't close it yet */
			r->has_upgrade = TRUE;	/* flag for downgrade first */
			if (DEBUG)
				printf("examine_rollback_patches: Patch to rollback: %s\n", patch->filename);
			break;
		}

		close_file(patch);
	}
	free_strlist(rollbacks);
}

BOOL can_patch_be_applied(PatchData *r)
{
	File *firstPatch = NULL;
	BOOL applyable = TRUE;

	/* determine first patch to apply */
	if (r->below->size > 0)
	{
		/* if has unapplied release patches, check first one */
		firstPatch = (File *) r->below->entries[0];
	}
	else if (r->above->size == 0)
	{
		/* if we're not rolling back a release patch (which is already validated to work),
		 * check the upgrade patch */
		firstPatch = r->latest;
	}

	if (firstPatch != NULL)
	{
		if (DEBUG)
			printf("can_patch_be_applied: checking if patch is unapplied: %s\n", firstPatch->filename);

		firstPatch = stat_file(firstPatch->filename);
		open_file(firstPatch, READONLY_MODE);
		verify_patch_header(firstPatch);

		applyable = is_patch_unapplied(firstPatch, r->dir, DEBUG);

		close_file(firstPatch);
	}

	return applyable;
}

PatchData * create_patchdata(const char *path)
{
	PatchData *r = NULL;			/* result structure */

	/* construct result structure */
	r = (PatchData*) malloc(sizeof(PatchData));
	r->has_upgrade = FALSE;
	r->applied = NULL;
	r->latest = NULL;
	r->below = list_create();
	r->above = list_create();
	r->dir = path;

	return r;
}

void free_patchdata(PatchData *data)
{
	int i = 0;				/* loop counter */

	/* close files */
	if (data->applied != NULL)
		close_file(data->applied);

	if (data->latest != NULL && data->latest != data->applied)
		close_file(data->latest);

	list_free(data->below);
	list_free(data->above);

	free(data);
}

void do_upgrade(IniCfg *iniCfg, PatchData *data)
{
	int i;			/* loop counter */

	if (data->has_upgrade)
	{
		/* unapply currently applied patch */
		downgrade_patch(iniCfg, data->applied, data->dir);

		/* determine release version after rolling back upgrade patch */
		close_file(data->applied);
		data->applied = NULL;
		examine_release_patches(data, iniCfg);
	}

	if (data->below->size > 0)
	{
		/* apply any release patches below base */
		for (i = 0; i < data->below->size; i++)
			upgrade_patch(iniCfg, (File *) data->below->entries[i], data->dir);
	}
	else if (data->above->size > 0)
	{
		/* unapply any release patches above base */
		for (i = 0; i < data->above->size; i++)
			downgrade_patch(iniCfg, (File *) data->above->entries[i], data->dir);
	}

	/* apply latest patch */
	upgrade_patch(iniCfg, data->latest, data->dir);
	printf("Upgrade complete!\n");
}

void do_downgrade(IniCfg *iniCfg, PatchData *data)
{
	/* unapply currently applied patch */
	downgrade_patch(iniCfg, data->applied, data->dir);
	printf("Removal complete!\n");
}

void upgrade_patch(IniCfg *iniCfg, File *patch, const char *dir)
{
	printf("\n");
	print_patch_version("Applying patch: ", get_patch_version(iniCfg, patch));
	open_file(patch, READONLY_MODE);
	verify_patch_header(patch);
	if (is_patch_unapplied(patch, dir, TRUE))
	{
		seek_through_file(patch, sizeof(struct patch_header), SEEK_SET);
		apply_patch(patch, dir);
	}
	else
	{
		printf("Cannot apply patch! Missing or unexpected version of binaries found.\n");
		printf("You will need to reinstall the game before re-applying the patch.\n");
		if (! no_pause)
			press_enter();
		exit(EXIT_UNEXPECTED_VERSION);
	}
}

void downgrade_patch(IniCfg *iniCfg, File *patch, const char *dir)
{
	printf("\n");
	print_patch_version("Unapplying patch: ", get_patch_version(iniCfg, patch));
	open_file(patch, READONLY_MODE);
	verify_patch_header(patch);
	unapply_patch(patch, dir);
}

BOOL get_yesno(const char *message, const BOOL yes)
{
	int option;
	BOOL valid_option;

	do
	{
		printf("%s (Y/N): %s", message, yes ? "Y\n" : "");
		if (! yes)
			option = get_option();
		else
			option = OPTION_YES;

		valid_option = option == OPTION_YES || option == OPTION_NO;
		if (! valid_option)
			printf("Invalid option. Please choose Y/N\n");
	}
	while (! valid_option);

	return option == OPTION_YES;
}

IniCfg * load_upgrade_ini(const char *upgrade_type)
{
	File *iniFile = NULL;		/* upgrade ini file */
	IniCfg *iniCfg = NULL;		/* upgrade ini cfg data */
	char filename[BUFSIZ];		/* filename buffer */

	/* look first in upgrade directory */
	sprintf(filename, "%s.ini", upgrade_type);
	iniFile = find_ini_file(filename);
	if (iniFile == NULL)
	{
		printf("Cannot locate required file %s\n", filename);
		exit(EXIT_FAILURE);
	}

	open_file(iniFile, READONLY_MODE);
	iniCfg = ini_load(iniFile);
	close_file(iniFile);

	return iniCfg;
}

File * find_ini_file(const char *filename)
{
	const char *searchdirs[] = {UPGRADE_DIR, CURRENT_DIR};
	File *iniFile = NULL;		/* upgrade ini file */

	iniFile = find_file(filename, searchdirs, 2);
	return iniFile;
}

File * find_patch_file(const char *filename)
{
	const char *searchdirs[] = {PATCH_DIR, CURRENT_DIR};
	File *patchFile = NULL;		/* patch file */

	patchFile = find_file(filename, searchdirs, 2);
	return patchFile;
}

const char * get_patch_version(const IniCfg *iniCfg, const File *patch)
{
	const char *iniKey = INI_KEY_INITIAL;	/* key to ini cfg option */
	const char *versionStr = NULL;			/* derived patch version string */
	
	if (patch != NULL)
		iniKey = patch->basename;

	if (iniCfg != NULL)
		versionStr = ini_get_value(iniCfg, INI_SECTION_PATCHES, iniKey);

	/* if can't find version string, default to iniKey value */
	return versionStr == NULL ? iniKey : versionStr;
}

void print_patch_version(const char *label, const char *version)
{
	int i, len;
	char spaces[SPACE_BUFSIZ+1];
	StrList *strlist;				/* description list */
	strlist = split(version, '/', TRUE);

	printf("%s %s\n", label, strlist->entries[0]);

	/* build array of spaces to match label size */
	len = strlen(label);
	for (i = 0; i < len && i < SPACE_BUFSIZ; i++)
		spaces[i] = ' ';
	spaces[i] = '\0';

	/* print additional / descriptive text */
	for (i = 1; i < strlist->size; i++)
		printf("%s %s\n", spaces, strlist->entries[i]);

	free(strlist);
}

void print_readme(const char *filename)
{
	File *file = NULL;		/* readme file */
	char *line = NULL;		/* line buffer area */
	int i = 0;				/* loop counter */

	if (DEBUG)
		printf("print_readme: searching for readme file: %s\n", filename);
	file = stat_file(filename);
	if (! file->newfile)
	{
		open_file(file, READONLY_MODE);
		for (i = 0; ! end_of_file(file); i++)
		{
			line = read_line_from_file(file);

			/* pause on page break */
			if (! no_pause && strcmp(line, README_PAGE_BREAK) == MATCH)
				press_enter();

			printf("%s\n", line);
			free(line);
		}
	}
	close_file(file);
}

void press_enter()
{
	printf("(Press ENTER to continue)");
	get_option();
}

void invoke_config(IniCfg *iniCfg)
{
	char config_key[20];
	const char *config;

	sprintf(config_key, "%s.%s", INI_KEY_CONFIG, TARGET);
	config = ini_get_value(iniCfg, NULL, config_key);
	if (config != NULL)
		system(config);
}

UpgradeArgs parse_args(int argc, const char **argv)
{
	UpgradeArgs args;		/* arguments strcture */
	FileParts *fp;			/* parts of current filename */
	int i;					/* loop counter */

	/* initialize struct */
	args.debug = FALSE;
	args.yes = FALSE;
	args.no_readme = FALSE;
	args.no_pause = FALSE;
	args.no_config = FALSE;

	/* This is a bit hacky, but we determine the upgrade type from the first four
	 * characters of the upgrade tool called.  So if we're invoked as './u2upw' then we
	 * expect to find upgrades of type 'u2up'.
	 */
	fp = split_filename(argv[0]);
	args.upgrade_type = substring(fp->name, 0, 4);
	args.mode = MODE_BOTH;

	for (i = 1; i < argc; i++)
	{
		if (strcmp(argv[i], "-h") == MATCH)
			print_help_message(fp->name);
		if (strcmp(argv[i], "-v") == MATCH)
			args.debug = TRUE;
		if (strcmp(argv[i], "-s") == MATCH)
		{
			args.yes = TRUE;
			args.no_readme = TRUE;
			args.no_pause = TRUE;
			args.no_config = TRUE;
		}
		if (strcmp(argv[i], "-sy") == MATCH)
			args.yes = TRUE;
		if (strcmp(argv[i], "-sr") == MATCH)
			args.no_readme = TRUE;
		if (strcmp(argv[i], "-sp") == MATCH)
			args.no_pause = TRUE;
		if (strcmp(argv[i], "-sc") == MATCH)
			args.no_config = TRUE;
		if (strcmp(argv[i], "-m") == MATCH)
		{
			/* get next argument and make sure we're not out of bounds */
			if (++i >= argc)
				args.mode = MODE_ERROR;
			else if (strcmp(argv[i], "both") == MATCH)
				args.mode = MODE_BOTH;
			else if (strcmp(argv[i], "apply") == MATCH)
				args.mode = MODE_APPLY_ONLY;
			else if (strcmp(argv[i], "unapply") == MATCH)
				args.mode = MODE_UNAPPLY_ONLY;
			else
				args.mode = MODE_ERROR;

			if (args.mode == MODE_ERROR)
			{
				fprintf(stderr, "Please specify a valid mode.\n\n");
				print_help_message(fp->name);
			}
		}
	}

	free(fp);

	return args;
}

void print_help_message(const char *name)
{
	fprintf(stderr, "%s [-v] [-s] [-sy] [-sr] [-sp] [-sc] [-m <mode>]\n", name);
	fprintf(stderr, "Determines an upgrade plan and applies patches to the current directory.\n");
	fprintf(stderr, "\t-v\tVerbose (debug)\n");
	fprintf(stderr, "\t-s\tEnable all scripted install flags\n");
	fprintf(stderr, "\t-sy\tAutomatically say 'yes' (scripted install)\n");
	fprintf(stderr, "\t-sr\tHide readme (scripted install)\n");
	fprintf(stderr, "\t-sp\tBypass pauses / enter presses (scripted install)\n");
	fprintf(stderr, "\t-sc\tBypass configuration (scripted install)\n");
	fprintf(stderr, "\t-m\tMode, one of:\n");
	fprintf(stderr, "\t\t\tboth - apply or unapply patch\n");
	fprintf(stderr, "\t\t\tapply - restrict actions to apply only\n");
	fprintf(stderr, "\t\t\tunapply - restrict actions to unapply only\n");
	exit(EXIT_HELPMSG);
}
