var
  TargetPage: TWizardPage;
  OptionRadios: array of TNewRadioButton;
  OptionPaths: array of string;
  ManualOptionIndex: Integer;
  DirEdit: TNewEdit;
  BrowseBtn: TNewButton;
  ManualSavedPath: string;

  GOGPath, SteamPath, EAPath: string;
  GOGFound, SteamFound, EAFound, DetectionDone: Boolean;
  SelectedDir: string;

  PatchPage: TWizardPage;
  PatchIntroLabel, PatchCfgLabel: TNewStaticText;
  Step1IconImg, Step2IconImg: TBitmapImage;
  Step1TextLabel, Step2TextLabel: TNewStaticText;
  ApplyPatchBtn: TNewButton;
  Step1State, Step2State: Integer;
  BinaryPatchOK, DosboxConfigOK, PatchProcessRan: Boolean;


function CleanPath(Path: string): string;
begin
  Result := RemoveBackslashUnlessRoot(Trim(Path));
end;

function SafeRegQueryString(SubKeyName, ValueName: string; var ResultStr: string): Boolean;
begin
  Result := RegQueryStringValue(HKLM32, SubKeyName, ValueName, ResultStr);
  if (not Result) and IsWin64 then
    Result := RegQueryStringValue(HKLM64, SubKeyName, ValueName, ResultStr);
end;

function ResolveGameFolder(BasePath: string): string;
var
  CleanBase: string;
begin
  CleanBase := CleanPath(BasePath);
  if DirExists(AddBackslash(CleanBase) + '{#SubdirMatch1}') then
    Result := AddBackslash(CleanBase) + '{#SubdirMatch1}'
  else if DirExists(AddBackslash(CleanBase) + '{#SubdirMatch2}') then
    Result := AddBackslash(CleanBase) + '{#SubdirMatch2}'
  else if DirExists(AddBackslash(CleanBase) + 'Game\Game') then
    Result := AddBackslash(CleanBase) + 'Game\Game'
  else
    Result := CleanBase;
end;

function FindGOGGame(var FoundPath: string): Boolean;
var
  Candidate: string;
begin
  Result := False;
  if SafeRegQueryString('SOFTWARE\GOG.com\Games\{#GOG_GameID}', 'path', Candidate) then
  begin
    Candidate := ResolveGameFolder(Candidate);
    if DirExists(Candidate) then
    begin
      FoundPath := Candidate;
      Result := True;
    end;
  end;
end;

function FindSteamGame(var FoundPath: string): Boolean;
var
  Candidate, SteamRoot: string;
begin
  Result := False;
  if SafeRegQueryString('SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\Steam App {#Steam_AppID}', 'InstallLocation', Candidate) then
  begin
    Candidate := ResolveGameFolder(Candidate);
    if DirExists(Candidate) then
    begin
      FoundPath := Candidate;
      Result := True;
      Exit;
    end;
  end;

  if RegQueryStringValue(HKCU, 'Software\Valve\Steam', 'SteamPath', SteamRoot) then
  begin
    StringChangeEx(SteamRoot, '/', '\', True);
    Candidate := ResolveGameFolder(AddBackslash(CleanPath(SteamRoot)) + 'steamapps\common\{#Steam_Folder}');
    if DirExists(Candidate) then
    begin
      FoundPath := Candidate;
      Result := True;
    end;
  end;
end;

function MatchesAnyPattern(Text, PipePatterns: string): Boolean;
var
  LowerText, Token: string;
  Tokens: TArrayOfString;
  I: Integer;
begin
  Result := False;
  LowerText := Lowercase(Text);
  Tokens := StringSplit(Lowercase(PipePatterns), ['|'], stExcludeEmpty);

  for I := 0 to GetArrayLength(Tokens) - 1 do
  begin
    Token := Trim(Tokens[I]);
    if (Token <> '') and (Pos(Token, LowerText) > 0) then
    begin
      Result := True;
      Exit;
    end;
  end;
end;

function FindEAGame(var FoundPath: string): Boolean;
var
  SubKeys: TArrayOfString;
  I: Integer;
  Candidate, BaseKey: string;
begin
  Result := False;
  if SafeRegQueryString('{#EA_RegKey1}', 'Install Dir', Candidate) or
     SafeRegQueryString('{#EA_RegKey1}', 'InstallDir', Candidate) or
     SafeRegQueryString('{#EA_RegKey2}', 'Install Dir', Candidate) or
     SafeRegQueryString('{#EA_RegKey3}', 'Install Dir', Candidate) then
  begin
    Candidate := ResolveGameFolder(Candidate);
    if DirExists(Candidate) then
    begin
      FoundPath := Candidate;
      Result := True;
      Exit;
    end;
  end;

  BaseKey := 'SOFTWARE\Electronic Arts';
  if RegGetSubkeyNames(HKLM32, BaseKey, SubKeys) then
  begin
    for I := 0 to GetArrayLength(SubKeys) - 1 do
    begin
      if MatchesAnyPattern(SubKeys[I], '{#EA_KeyPatterns}') then
      begin
        if RegQueryStringValue(HKLM32, BaseKey + '\' + SubKeys[I], 'Install Dir', Candidate) or
           RegQueryStringValue(HKLM32, BaseKey + '\' + SubKeys[I], 'InstallDir', Candidate) then
        begin
          Candidate := ResolveGameFolder(Candidate);
          if DirExists(Candidate) then
          begin
            FoundPath := Candidate;
            Result := True;
            Exit;
          end;
        end;
      end;
    end;
  end;
end;

procedure DetectGames;
begin
  if DetectionDone then
    Exit;

  DetectionDone := True;
  GOGFound := FindGOGGame(GOGPath);
  SteamFound := FindSteamGame(SteamPath);
  EAFound := FindEAGame(EAPath);

  if GOGFound then
    SelectedDir := GOGPath
  else if SteamFound then
    SelectedDir := SteamPath
  else if EAFound then
    SelectedDir := EAPath
  else
    SelectedDir := '';
end;

function FormatTargetDir(BaseGameDir: string): string;
var
  CleanBase: string;
begin
  CleanBase := CleanPath(BaseGameDir);
  if CleanBase = '' then
    Result := ''
  else if '{#SubfolderName}' = '.' then
    Result := CleanBase
  else
    Result := AddBackslash(CleanBase) + '{#SubfolderName}';
end;

function GetDefaultDir(Param: string): string;
begin
  DetectGames;
  if SelectedDir <> '' then
    Result := FormatTargetDir(SelectedDir)
  else
    Result := ExpandConstant('{autopf}\{#GameName}');
end;

procedure UpdateTargetControls;
var
  I: Integer;
  IsManual: Boolean;
begin
  IsManual := False;
  for I := 0 to GetArrayLength(OptionRadios) - 1 do
  begin
    if OptionRadios[I].Checked then
    begin
      IsManual := (I = ManualOptionIndex);
      if IsManual then
        DirEdit.Text := ManualSavedPath
      else
        DirEdit.Text := OptionPaths[I];
      Break;
    end;
  end;

  DirEdit.Enabled := IsManual;
  BrowseBtn.Enabled := IsManual;
end;

procedure OnRadioClick(Sender: TObject);
begin
  UpdateTargetControls;
end;

procedure OnDirEditChange(Sender: TObject);
begin
  if (ManualOptionIndex >= 0) and OptionRadios[ManualOptionIndex].Checked then
    ManualSavedPath := DirEdit.Text;
end;

procedure OnBrowseClick(Sender: TObject);
var
  ChosenDir: string;
begin
  ChosenDir := DirEdit.Text;
  if BrowseForFolder('Select your existing {#GameName} installation folder:', ChosenDir, False) then
  begin
    ManualSavedPath := CleanPath(ChosenDir);
    DirEdit.Text := ManualSavedPath;
  end;
end;

procedure AddTargetOption(CaptionText, GamePath: string; var TopPos: Integer);
var
  Idx: Integer;
  Radio: TNewRadioButton;
begin
  Idx := GetArrayLength(OptionRadios);
  SetArrayLength(OptionRadios, Idx + 1);
  SetArrayLength(OptionPaths, Idx + 1);

  Radio := TNewRadioButton.Create(TargetPage);
  Radio.Parent := TargetPage.Surface;
  Radio.Left := 0;
  Radio.Top := TopPos;
  Radio.Width := TargetPage.SurfaceWidth;
  Radio.Height := ScaleY(20);
  Radio.Caption := CaptionText;
  Radio.OnClick := @OnRadioClick;

  OptionRadios[Idx] := Radio;
  OptionPaths[Idx] := GamePath;
  TopPos := TopPos + ScaleY(24);
end;

procedure DrawStepIcon(Img: TBitmapImage; State: Integer);
var
  W, H: Integer;
begin
  W := Img.Width;
  H := Img.Height;
  Img.Bitmap.Width := W;
  Img.Bitmap.Height := H;

  with Img.Bitmap.Canvas do
  begin
    Brush.Style := bsSolid;
    Brush.Color := $00FF00FF;
    Pen.Style := psSolid;
    Pen.Width := 1;
    Pen.Color := $00FF00FF;
    Rectangle(0, 0, W, H);

    Pen.Width := ScaleX(2);

    case State of
      0: { Gray empty box }
        begin
          Pen.Color := $008C8C8C;
          Brush.Style := bsClear;
          Rectangle(ScaleX(3), ScaleY(3), W - ScaleX(3), H - ScaleY(3));
        end;
      1: { Amber/Yellow arrow }
        begin
          Pen.Color := $0000B4F5;
          MoveTo(ScaleX(3), H div 2);
          LineTo(W - ScaleX(4), H div 2);
          MoveTo(W - ScaleX(8), (H div 2) - ScaleY(4));
          LineTo(W - ScaleX(3), H div 2);
          LineTo(W - ScaleX(8), (H div 2) + ScaleY(4));
        end;
      2: { Green checkmark }
        begin
          Pen.Color := $0050C83C;
          MoveTo(ScaleX(3), (H div 2) + ScaleY(1));
          LineTo(ScaleX(7), H - ScaleY(4));
          LineTo(W - ScaleX(3), ScaleY(4));
        end;
      3: { Red X }
        begin
          Pen.Color := $004B4BEB;
          MoveTo(ScaleX(4), ScaleY(4));
          LineTo(W - ScaleX(4), H - ScaleY(4));
          MoveTo(W - ScaleX(4), ScaleY(4));
          LineTo(ScaleX(4), H - ScaleY(4));
        end;
    end;
  end;
  Img.Repaint;
end;

procedure SetStepVisual(StepNum, State: Integer);
begin
  if StepNum = 1 then
  begin
    Step1State := State;
    DrawStepIcon(Step1IconImg, State);
    if (State = 1) or (State = 3) then
      Step1TextLabel.Font.Style := [fsBold]
    else
      Step1TextLabel.Font.Style := [];
  end
  else if StepNum = 2 then
  begin
    Step2State := State;
    DrawStepIcon(Step2IconImg, State);
    if (State = 1) or (State = 3) then
      Step2TextLabel.Font.Style := [fsBold]
    else
      Step2TextLabel.Font.Style := [];
  end;
  WizardForm.Update;
end;

function PatchSingleConfFile(ConfPath: string): Boolean;
var
  BackupPath, LineTrim, LineLower: string;
  Lines: TArrayOfString;
  I: Integer;
  InAutoexec, FoundMachine, FoundCpuType, FoundCycles: Boolean;
begin
  Result := False;
  if not FileExists(ConfPath) then
    Exit;

  BackupPath := ConfPath + '{#OrigBackupSuffix}';
  // Only create the backup if one doesn't already exist, preserving the true original on reinstalls
  if not FileExists(BackupPath) then
  begin
    if not FileCopy(ConfPath, BackupPath, False) then
      Exit;
  end;

  if not LoadStringsFromFile(ConfPath, Lines) then
    Exit;

  InAutoexec := False;
  FoundMachine := False;
  FoundCpuType := False;
  FoundCycles := False;

  for I := 0 to GetArrayLength(Lines) - 1 do
  begin
    LineTrim := Trim(Lines[I]);
    LineLower := Lowercase(LineTrim);

    if (Length(LineTrim) > 2) and (LineTrim[1] = '[') and (LineTrim[Length(LineTrim)] = ']') then
    begin
      InAutoexec := (LineLower = '[autoexec]');
      Continue;
    end;

    if not InAutoexec then
    begin
      if (Pos('machine=', LineLower) = 1) or (Pos('machine =', LineLower) = 1) then
      begin
        Lines[I] := 'machine=svga_s3';
        FoundMachine := True;
      end
      else if (Pos('cputype=', LineLower) = 1) or (Pos('cputype =', LineLower) = 1) then
      begin
        Lines[I] := 'cputype=auto';
        FoundCpuType := True;
      end
      else if (Pos('cycles=', LineLower) = 1) or (Pos('cycles =', LineLower) = 1) then
      begin
        Lines[I] := 'cycles=10000';
        FoundCycles := True;
      end;
    end
    else
    begin
      // no modifications to autoexec required at this time
    end;
  end;

  if (Pos('_single', Lowercase(ExtractFileName(ConfPath))) = 0) then
  begin
    if not FoundMachine then
    begin
      SetArrayLength(Lines, GetArrayLength(Lines) + 2);
      Lines[GetArrayLength(Lines) - 2] := '[dosbox]';
      Lines[GetArrayLength(Lines) - 1] := 'machine=svga_s3';
    end;
    if not FoundCpuType then
    begin
      SetArrayLength(Lines, GetArrayLength(Lines) + 2);
      Lines[GetArrayLength(Lines) - 2] := '[cpu]';
      Lines[GetArrayLength(Lines) - 1] := 'cputype=auto';
    end;
    if not FoundCycles then
    begin
      SetArrayLength(Lines, GetArrayLength(Lines) + 2);
      Lines[GetArrayLength(Lines) - 2] := '[cpu]';
      Lines[GetArrayLength(Lines) - 1] := 'cycles=10000';
    end;
  end;

  Result := SaveStringsToFile(ConfPath, Lines, False);
end;

function GetGameRootFromApp: string;
begin
  if '{#SubfolderName}' = '.' then
  Result := ExpandConstant('{app}')
  else
  Result := ExtractFileDir(ExpandConstant('{app}'));
end;

function ModifyDosboxConfigs: Boolean;
var
  GameRoot, RelConf: string;
  ConfList: TArrayOfString;
  I: Integer;
begin
  GameRoot := GetGameRootFromApp;
  Result := False;
  ConfList := StringSplit('{#DosboxConfFiles}', ['|'], stExcludeEmpty);

  for I := 0 to GetArrayLength(ConfList) - 1 do
  begin
    RelConf := Trim(ConfList[I]);
    if (RelConf <> '') and PatchSingleConfFile(AddBackslash(GameRoot) + RelConf) then
    Result := True;
  end;
end;

procedure RestoreOriginalDosboxConfigs;
var
  GameRoot, RelConf, ConfPath, OrigPath: string;
  ConfList: TArrayOfString;
  I: Integer;
  HasAnyBackup: Boolean;
begin
  GameRoot := GetGameRootFromApp;
  ConfList := StringSplit('{#DosboxConfFiles}', ['|'], stExcludeEmpty);
  HasAnyBackup := False;

  // First pass: check if any .upgrade.orig backups exist
  for I := 0 to GetArrayLength(ConfList) - 1 do
  begin
    RelConf := Trim(ConfList[I]);
    if (RelConf <> '') and FileExists(AddBackslash(GameRoot) + RelConf + '{#OrigBackupSuffix}') then
    begin
      HasAnyBackup := True;
      Break;
    end;
  end;

  if not HasAnyBackup then
  Exit;

  if MsgBox('Would you like to restore the original DOSBox configuration file(s) backed up before installing {#MyAppName}?',
      mbConfirmation, MB_YESNO) = IDNO then
  Exit;

  // Second pass: restore each .upgrade.orig over the active .conf and delete the backup
  for I := 0 to GetArrayLength(ConfList) - 1 do
  begin
    RelConf := Trim(ConfList[I]);
    if RelConf <> '' then
    begin
      ConfPath := AddBackslash(GameRoot) + RelConf;
      OrigPath := ConfPath + '{#OrigBackupSuffix}';
      if FileExists(OrigPath) then
      begin
        if FileCopy(OrigPath, ConfPath, False) then
        DeleteFile(OrigPath);
      end;
    end;
  end;
end;

function RunBinaryPatcher: Boolean;
var
  PatcherExe, WorkDir: string;
  ResultCode: Integer;
begin
  Result := False;
  WorkDir := ExpandConstant('{app}');
  PatcherExe := AddBackslash(WorkDir) + '{#UpgradeCmd}';

  if not FileExists(PatcherExe) then
    Exit;

  if Exec(PatcherExe, '{#ApplyArgs}', WorkDir, SW_SHOWNORMAL, ewWaitUntilTerminated, ResultCode) and (ResultCode = 0) then
    Result := True;
end;

procedure OnApplyPatchClick(Sender: TObject);
var
  WarnMsg: string;
begin
  ApplyPatchBtn.Enabled := False;
  WizardForm.CancelButton.Enabled := False;

  // Step 1: Apply binary upgrades
  SetStepVisual(1, 1);
  BinaryPatchOK := RunBinaryPatcher;
  if BinaryPatchOK then
    SetStepVisual(1, 2)
  else
    SetStepVisual(1, 3);

  // Step 2: Update DOSBox config
  SetStepVisual(2, 1);
  DosboxConfigOK := ModifyDosboxConfigs;
  if DosboxConfigOK then
    SetStepVisual(2, 2)
  else
    SetStepVisual(2, 3);

  PatchProcessRan := True;
  WizardForm.NextButton.Enabled := True;
  WizardForm.CancelButton.Enabled := True;

  if (not BinaryPatchOK) or (not DosboxConfigOK) then
  begin
    WarnMsg := 'One or more patch steps did not complete successfully:' + #13#10#13#10;
    if not BinaryPatchOK then
      WarnMsg := WarnMsg + '- Binary patching ({#UpgradeCmd}) failed or exited with an error.' + #13#10;
    if not DosboxConfigOK then
      WarnMsg := WarnMsg + '- DOSBox configuration file could not be found or updated.' + #13#10;
    MsgBox(WarnMsg, mbError, MB_OK);
  end;
end;

procedure InitializeWizard;
var
  IntroLabel, FolderLabel: TNewStaticText;
  TopPos: Integer;
begin
  DetectGames;

  // Customize the standard Welcome page text if desired
  WizardForm.WelcomeLabel2.Caption :=
    'This wizard will install {#MyAppName} {#MyAppVersion} onto your computer.' + #13#10#13#10 +
    'Setup will detect your existing {#GameName} installation, apply patches and configure DOSBox automatically.' + #13#10#13#10 +
    'Click Next to continue, or Cancel to exit Setup.';

  // Create combined Version + Destination Location page right after InfoBeforeFile
  TargetPage := CreateCustomPage(
    wpWelcome,
    'Select Destination Location',
    'Choose which {#GameName} installation to upgrade.'
  );

  TopPos := 0;
  IntroLabel := TNewStaticText.Create(TargetPage);
  IntroLabel.Parent := TargetPage.Surface;
  IntroLabel.Left := 0;
  IntroLabel.Top := TopPos;
  IntroLabel.Width := TargetPage.SurfaceWidth;
  IntroLabel.AutoSize := True;
  IntroLabel.WordWrap := True;
  if GOGFound or SteamFound or EAFound then
    IntroLabel.Caption := 'Select a detected {#GameName} installation below, or choose your game folder manually:'
  else
    IntroLabel.Caption := 'No {#GameName} installation was automatically detected. Browse to your existing {#GameName} game folder below:';

  TopPos := IntroLabel.Top + IntroLabel.Height + ScaleY(12);

  // Add only the storefronts actually found on this system
  if GOGFound then
    AddTargetOption('GOG Version (' + GOGPath + ')', GOGPath, TopPos);
  if SteamFound then
    AddTargetOption('Steam Version (' + SteamPath + ')', SteamPath, TopPos);
  if EAFound then
    AddTargetOption('EA Play Version (' + EAPath + ')', EAPath, TopPos);

  // Always add manual folder option last
  ManualOptionIndex := GetArrayLength(OptionRadios);
  AddTargetOption('Choose game folder manually', '', TopPos);

  TopPos := TopPos + ScaleY(10);

  FolderLabel := TNewStaticText.Create(TargetPage);
  FolderLabel.Parent := TargetPage.Surface;
  FolderLabel.Left := 0;
  FolderLabel.Top := TopPos;
  FolderLabel.Caption := '{#GameName} Destination Folder:';
  TopPos := TopPos + FolderLabel.Height + ScaleY(6);

  BrowseBtn := TNewButton.Create(TargetPage);
  BrowseBtn.Parent := TargetPage.Surface;
  BrowseBtn.Width := ScaleX(80);
  BrowseBtn.Height := ScaleY(24);
  BrowseBtn.Left := TargetPage.SurfaceWidth - BrowseBtn.Width;
  BrowseBtn.Top := TopPos;
  BrowseBtn.Caption := 'Browse...';
  BrowseBtn.OnClick := @OnBrowseClick;
  DirEdit := TNewEdit.Create(TargetPage);
  DirEdit.Parent := TargetPage.Surface;
  DirEdit.Left := 0;
  DirEdit.Top := TopPos + ScaleY(1);
  DirEdit.Width := BrowseBtn.Left - ScaleX(8);
  DirEdit.OnChange := @OnDirEditChange;
  // Select the first option by default (first detected store, or Manual if none found)
  OptionRadios[0].Checked := True;
  UpdateTargetControls;

  // Create combined "Patching the Game" page right after file copy (wpInstalling)
  PatchPage := CreateCustomPage(
    wpInstalling,
    'Patching the Game',
    'Apply binary upgrades and configure DOSBox for the upgrade.'
  );

  PatchIntroLabel := TNewStaticText.Create(PatchPage);
  PatchIntroLabel.Parent := PatchPage.Surface;
  PatchIntroLabel.Left := 0;
  PatchIntroLabel.Top := 0;
  PatchIntroLabel.Width := PatchPage.SurfaceWidth;
  PatchIntroLabel.AutoSize := True;
  PatchIntroLabel.WordWrap := True;
  PatchIntroLabel.Caption :=
    'Setup has copied the {#MyAppName} files to your game folder. ' +
    'The following steps are now needed to patch the game:';

  // Step 1: Apply binary upgrades
  Step1IconImg := TBitmapImage.Create(PatchPage);
  Step1IconImg.Parent := PatchPage.Surface;
  Step1IconImg.Left := ScaleX(12);
  Step1IconImg.Top := PatchIntroLabel.Top + PatchIntroLabel.Height + ScaleY(15);
  Step1IconImg.Width := ScaleX(18);
  Step1IconImg.Height := ScaleY(18);
  Step1IconImg.BackColor := clNone;
  Step1IconImg.ReplaceColor := $00FF00FF;
  if IsDarkInstallMode then
    Step1IconImg.ReplaceWithColor := $002B2B2B
  else
    Step1IconImg.ReplaceWithColor := clWindow;

  Step1TextLabel := TNewStaticText.Create(PatchPage);
  Step1TextLabel.Parent := PatchPage.Surface;
  Step1TextLabel.Left := Step1IconImg.Left + Step1IconImg.Width + ScaleX(8);
  Step1TextLabel.Top := Step1IconImg.Top + ScaleY(1);
  Step1TextLabel.Width := PatchPage.SurfaceWidth - Step1TextLabel.Left;
  Step1TextLabel.Caption := '  Apply binary patch ({#UpgradeCmd})';

  // Step 2: Update DOSBox config
  Step2IconImg := TBitmapImage.Create(PatchPage);
  Step2IconImg.Parent := PatchPage.Surface;
  Step2IconImg.Left := ScaleX(12);
  Step2IconImg.Top := Step1IconImg.Top + ScaleY(28);
  Step2IconImg.Width := ScaleX(18);
  Step2IconImg.Height := ScaleY(18);
  Step2IconImg.BackColor := clNone;
  Step2IconImg.ReplaceColor := $00FF00FF;
  if IsDarkInstallMode then
    Step2IconImg.ReplaceWithColor := $002B2B2B
  else
    Step2IconImg.ReplaceWithColor := clWindow;

  Step2TextLabel := TNewStaticText.Create(PatchPage);
  Step2TextLabel.Parent := PatchPage.Surface;
  Step2TextLabel.Left := Step2IconImg.Left + Step2IconImg.Width + ScaleX(8);
  Step2TextLabel.Top := Step2IconImg.Top + ScaleY(1);
  Step2TextLabel.Width := PatchPage.SurfaceWidth - Step2TextLabel.Left;
  Step2TextLabel.Caption := '  Update DOSBox configuration';

  PatchCfgLabel := TNewStaticText.Create(PatchPage);
  PatchCfgLabel.Parent := PatchPage.Surface;
  PatchCfgLabel.Left := 0;
  PatchCfgLabel.Top := Step2IconImg.Top + ScaleY(36);
  PatchCfgLabel.Width := PatchPage.SurfaceWidth;
  PatchCfgLabel.AutoSize := True;
  PatchCfgLabel.WordWrap := True;
  PatchCfgLabel.Caption :=
    'You will first be asked to confirm applying the patch, then configure your Upgrade options. ' +
    'Click "Apply Patch" to continue.';

  // Apply Patch button
  ApplyPatchBtn := TNewButton.Create(PatchPage);
  ApplyPatchBtn.Parent := PatchPage.Surface;
  ApplyPatchBtn.Left := 0;
  ApplyPatchBtn.Top := PatchCfgLabel.Top + ScaleY(52);
  ApplyPatchBtn.Width := ScaleX(115);
  ApplyPatchBtn.Height := ScaleY(26);
  ApplyPatchBtn.Caption := 'Apply Patch';
  ApplyPatchBtn.OnClick := @OnApplyPatchClick;

  // Initialize both icons to pending state (0)
  SetStepVisual(1, 0);
  SetStepVisual(2, 0);
end;

function IsUpgradeAlreadyInstalled(GameDir: string): Boolean;
var
  TargetDir: string;
begin
  TargetDir := FormatTargetDir(GameDir);
  // Check for a signature file created by your upgrade package
  Result := FileExists(AddBackslash(TargetDir) + '{#UpgradeCmd}');
end;

function IsValidGameDir(const Dir, ExpectedFiles: string): Boolean;
var
  BaseDir, FileName: string;
  Files: TArrayOfString;
  I: Integer;
begin
  Result := False;
  BaseDir := AddBackslash(Trim(Dir));
  if (BaseDir = '\') or (Trim(ExpectedFiles) = '') then
  Exit;

  Files := StringSplit(ExpectedFiles, ['|'], stExcludeEmpty);
  for I := 0 to GetArrayLength(Files) - 1 do
  begin
    FileName := Trim(Files[I]);
    if (FileName <> '') and FileExists(BaseDir + FileName) then
    begin
      Result := True;
      Exit;
    end;
  end;
end;

function FormatExpectedFiles(const ExpectedFiles: string): string;
var
  Files: TArrayOfString;
  I: Integer;
begin
  Result := '';
  Files := StringSplit(ExpectedFiles, ['|'], stExcludeEmpty);
  for I := 0 to GetArrayLength(Files) - 1 do
  begin
    if I > 0 then
    begin
      if I = GetArrayLength(Files) - 1 then
      Result := Result + ' or '
      else
      Result := Result + ', ';
    end;
    Result := Result + Trim(Files[I]);
  end;
end;

function NextButtonClick(CurPageID: Integer): Boolean;
var
  ChosenBase, Expected, FinalTarget: string;
begin
  Result := True;
  if CurPageID = TargetPage.ID then
  begin
    // confirm target directory exists
    ChosenBase := CleanPath(DirEdit.Text);
    if (ChosenBase = '') or (not DirExists(ChosenBase)) then
    begin
      MsgBox('Please select a valid, existing {#GameName} installation folder before continuing.', mbError, MB_OK);
      Result := False;
      Exit;
    end;

    // confirm game is installed there
    Expected := '{#GameFiles}';
    if not IsValidGameDir(ChosenBase, Expected) then
    begin
      MsgBox(
          'The selected folder does not appear to contain {#GameName} ' +
          '(' + FormatExpectedFiles(Expected) + ' not found).' + #13#10#13#10 +
          'Please select the folder where the game is installed.',
          mbError, MB_OK
      );
      Result := False;
      Exit;
    end;

    // check if upgrade was already installed
    if IsUpgradeAlreadyInstalled(ChosenBase) then
    begin
      if MsgBox('{#MyAppName} appears to already be installed in:' + #13#10 +
      FormatTargetDir(ChosenBase) + #13#10#13#10 +
      'Do you want to continue and overwrite/re-apply the upgrade?',
          mbConfirmation, MB_YESNO) = IDNO then
      begin
        Result := False;
        Exit;
      end;
    end;

    SelectedDir := ChosenBase;
    FinalTarget := FormatTargetDir(SelectedDir);
    WizardForm.DirEdit.Text := FinalTarget;
  end;
end;

function UpdateReadyMemo(Space, NewLine, MemoUserInfoInfo, MemoDirInfo, MemoTypeInfo,
  MemoComponentsInfo, MemoGroupInfo, MemoTasksInfo: string): string;
begin
  // Ensure the "Ready to Install" summary displays our chosen destination folder cleanly
  Result := 'Destination location:' + NewLine + Space + FormatTargetDir(SelectedDir);
end;

procedure CurPageChanged(CurPageID: Integer);
var
  SummaryText: string;
begin
  if CurPageID = PatchPage.ID then
  begin
    // Re-draw icons once PatchPage is shown so WizardForm.MainPanel.Color is active
    DrawStepIcon(Step1IconImg, Step1State);
    DrawStepIcon(Step2IconImg, Step2State);
    WizardForm.BackButton.Enabled := False;
    WizardForm.NextButton.Enabled := PatchProcessRan;
  end
  else if CurPageID = wpFinished then
  begin
    if BinaryPatchOK and DosboxConfigOK then
    begin
      WizardForm.FinishedHeadingLabel.Caption := '{#MyAppName} Installation Complete';
      WizardForm.FinishedLabel.Caption :=
        'All upgrade files were installed, game binaries were patched successfully, and your DOSBox configuration has been updated.' + #13#10#13#10 +
        'You may change upgrade options by running "Configure {#MyAppName}" in Windows or "{#ConfigCmd}" from the game folder.' + #13#10#13#10 +
        'Click Finish to exit Setup.';
    end
    else
    begin
      WizardForm.FinishedHeadingLabel.Caption := '{#MyAppName} Completed with Warnings';
      SummaryText := 'The upgrade files were copied to your game folder, but the following step(s) did not complete properly:' + #13#10#13#10;
      if not BinaryPatchOK then
        SummaryText := SummaryText + '• Binary upgrades ({#UpgradeCmd}) did not complete successfully.' + #13#10;
      if not DosboxConfigOK then
        SummaryText := SummaryText + '• DOSBox configuration could not be updated. Please see the README for recommended DOSBox settings.' + #13#10;
      if BinaryPatchOK then
        SummaryText := SummaryText +
          'You may change upgrade options by running "Configure {#MyAppName}" in Windows or "{#ConfigCmd}" from game folder.' + #13#10#13#10 +
          'Click Finish to exit Setup.';
      WizardForm.FinishedLabel.Caption := SummaryText;
    end;
  end;
end;

procedure ShowUnapplyMessage;
begin
  MsgBox('A popup window will appear and unpatch the game binaries now. Click OK to continue.', mbInformation, MB_OK);
end;

procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
begin
  if CurUninstallStep = usUninstall then
  begin
    RestoreOriginalDosboxConfigs;
    ShowUnapplyMessage;
  end;
end;
