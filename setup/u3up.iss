; Michael C. Maggio
; Dec 27 2026

#define MyAppName       "Ultima 3 Upgrade"
#define MyAppVersion    "3.4"
#define MyAppPublisher  "The Exodus Project"
#define MyAppURL        "https://exodus.voyd.net/"
#define MyAppGroupName  "Ultima Upgrade"
#define EscapeConstArgument(Value) StringChange(StringChange(StringChange(Value, "%", "%25"), ",", "%2c"), "}", "%7d")

; Set to "." if your files go directly into the Ultima 3 folder
#define SubfolderName   "."
#define FilesLocation   "..\build\u3pkg\*"
#define ReadmeLocation  "..\build\u3pkg\README.txt"
#define IconLocation    "..\build\resources\upgrade.ico"
#define UpgradeCmd      "u3up.exe"
#define ApplyArgs       "-sr -m apply"
#define UnapplyArgs     "-sy -sr -m unapply"
#define ConfigCmd       "u3cfg.exe"
#define GameName        "Ultima 3"
#define DosGameName     "ULTIMA3"
#define GameFiles       "EXODUS.BIN|EXODUS.COM"
#define SetupFileDir    "..\build"
#define SetupFileName   "u3upgrade-" + MyAppVersion + "-setup"
#define SubdirMatch1    "Ultima 3"
#define SubdirMatch2    "Ultima3"
#define DosboxConfFiles "dosboxULTIMA3.conf|dosbox.conf|DOSBOX\dosbox.conf"
#define OrigBackupSuffix ".upgrade.orig"

; Storefront Registry Identifiers
#define GOG_GameID      "1207662613"
#define Steam_AppID     "3067500"
#define Steam_Folder    "Ultima III"
#define EA_RegKey1      "SOFTWARE\Electronic Arts\Ultima 3 (EA)"
#define EA_RegKey2      "SOFTWARE\Electronic Arts\Ultima 3"
#define EA_RegKey3      "SOFTWARE\EA Games\Ultima III"
#define EA_KeyPatterns  "ultima 3|ultima iii"


[Setup]
; NOTE: The value of AppId uniquely identifies this application. Do not use the same AppId value in installers for other applications.
; (To generate a new GUID, click Tools | Generate GUID inside the IDE.)
AppId={{7D88220D-DC7F-42C0-B127-E3D1C87CB22A}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
;AppVerName={cm:NameAndVersion,{#EscapeConstArgument(MyAppName)},{#EscapeConstArgument(MyAppVersion)}}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
DefaultGroupName={#MyAppGroupName}
CreateAppDir=yes
InfoBeforeFile={#ReadmeLocation}
DefaultDirName={code:GetDefaultDir}
; Show the standard Welcome page at startup
DisableWelcomePage=no
; Hide the built-in directory page since our combined page handles both version & path
DisableDirPage=yes
UsePreviousAppDir=no
DisableProgramGroupPage=yes
AppendDefaultDirName=no
OutputDir={#SetupFileDir}
OutputBaseFilename={#SetupFileName}
Compression=lzma
SolidCompression=yes
WizardStyle=modern dynamic
UninstallFilesDir={app}\UPGRADE
UninstallDisplayIcon={app}\u3up.exe,0
SetupIconFile={#IconLocation}

[InstallDelete]
; clean up any binaries from old versions that are incompatible
Type: files; Name: "{app}\binpat*.*"
Type: files; Name: "{app}\binunpat*.*"
Type: files; Name: "{app}\u3reset*.*"
; and old versions of windows/linux binaries
Type: files; Name: "{app}\u3upw.exe"
Type: files; Name: "{app}\u3cfgw.exe"
Type: files; Name: "{app}\u3upl"
Type: files; Name: "{app}\u3cfgl"

[UninstallRun]
; run u3up to remove patch before uninstalling
Filename: "{app}\{#UpgradeCmd}"; Parameters: "{#UnapplyArgs}"; WorkingDir: "{app}"; RunOnceId: "UnapplyPatch"

[Files]
Source: {#FilesLocation}; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\Configure {#MyAppName}"; Filename: "{app}\{#ConfigCmd}"; WorkingDir: "{app}"
Name: "{group}\Uninstall {#MyAppName}"; Filename: "{uninstallexe}"

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Code]
#include "common.pas"

