#ifndef _UPGRADE_H
#define _UPGRADE_H

#include "../common/gendefs.h"
#include "../common/File.h"
#include "../common/IniCfg.h"

#define EXIT_NO_PATCH_FILES		1
#define EXIT_UNEXPECTED_VERSION	1
#define EXIT_HELPMSG			1
#define CURRENT_DIR				"."
#define UPGRADE_DIR				"UPGRADE"
#define PATCH_DIR				"UPGRADE" PATH_SEP_STR "PATCHES"

#define OPTION_YES				'Y'
#define OPTION_NO				'N'
#define MODE_BOTH				0
#define MODE_APPLY_ONLY			1
#define MODE_UNAPPLY_ONLY		2
#define MODE_ERROR				(-1)

#define INI_SECTION_PATCHES	"patches"
#define INI_KEY_INITIAL		"initial"
#define INI_KEY_RELEASES	"releases"
#define INI_KEY_ROLLBACKS	"rollbacks"
#define INI_KEY_ROLLBACK	"rollback."
#define INI_KEY_BASE		"base"
#define INI_KEY_README		"readme"
#define INI_KEY_CONFIG		"config"

#define README_PAGE_BREAK	"---"
#define SPACE_BUFSIZ		80


typedef struct {
	BOOL yes;				/* auto-accepts yes at prompts */
	BOOL no_readme;			/* hide readme */
	BOOL no_pause;			/* no pauses / press enter requests */
	BOOL no_config;			/* hide config */
	BOOL debug;				/* shows debug messages */
	char *upgrade_type;		/* upgrade type (u2up, u3up, etc) */
	int mode;				/* both (default) / apply only / unapply only */
} UpgradeArgs;

typedef struct {
	const char *dir;
	BOOL has_upgrade;		/* true if applied patch is an upgrade */
	File *applied;			/* currently applied patch level */
	File *latest;			/* latest upgrade level */
	List *below;			/* release patches below base */
	List *above;			/* release patches above base */
} PatchData;


/* Function prototypes */
void examine_upgrade_patches(PatchData *r, const char *dirname, const char *upgrade_type);
void examine_release_patches(PatchData *r, const IniCfg *iniCfg);
void examine_rollback_patches(PatchData *r, const IniCfg *iniCfg);
BOOL can_patch_be_applied(PatchData *r);
PatchData * create_patchdata(const char *path);
void free_patchdata(PatchData *data);
void do_upgrade(IniCfg *iniCfg, PatchData *data);
void do_downgrade(IniCfg *iniCfg, PatchData *data);
void upgrade_patch(IniCfg *iniCfg, File *patch, const char *dir);
void downgrade_patch(IniCfg *iniCfg, File *patch, const char *dir);
BOOL get_yesno(const char *message, BOOL yes);
IniCfg * load_upgrade_ini(const char *upgrade_type);
File * find_ini_file(const char *filename);
File * find_patch_file(const char *filename);
const char * get_patch_version(const IniCfg *iniCfg, const File *patch);
void print_patch_version(const char *label, const char *version);
void print_readme(const char *filename);
void press_enter();
void invoke_config(IniCfg *iniCfg);
UpgradeArgs parse_args(int argc, const char **argv);
void print_help_message(const char *name);

#ifndef TARGET_ID
#define TARGET_ID 0
#endif

#if TARGET_ID == 0
#define TARGET "local"
#elif TARGET_ID == 1
#define TARGET "dos"
#elif TARGET_ID == 2
#define TARGET "win"
#elif TARGET_ID == 3
#define TARGET "linux"
#elif TARGET_ID == 4
#define TARGET "linux-arm"
#elif TARGET_ID == 5
#define TARGET "linux-arm64"
#elif TARGET_ID == 6
#define TARGET "macos"
#elif TARGET_ID == 7
#define TARGET "macos-arm"
#else
#define TARGET "unknown"
#endif


#endif
