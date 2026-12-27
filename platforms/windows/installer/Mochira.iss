#ifndef AppVer
#define AppVer "0.0.0-dev"
#endif
#define Root "..\..\..\"
#include "..\..\..\build\roles.iss"
[Setup]
AppId={{A9E86012-4EAA-48DD-8175-A119FA2B19D4}
AppName=Mochira
AppVersion={#AppVer}
AppPublisher=worte (fork of Mochira by Malsa (dm192) and contributors)
AppPublisherURL=https://github.com/wuaht/Mochira
DefaultDirName={localappdata}\Programs\Mochira
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
SetupIconFile={#Root}build\mochira.ico
UninstallDisplayIcon={app}\Mochira.exe
AppMutex=Local\OsuOutlinePulse
OutputDir={#Root}dist\releases
OutputBaseFilename=Mochira-{#AppVer}-Windows-x64-Setup
Compression=lzma2
SolidCompression=yes
UsePreviousTasks=no
WizardStyle=modern
DisableWelcomePage=no
VersionInfoProductTextVersion={#AppVer}
#if AppVer != "0.0.0-dev"
VersionInfoVersion={#AppVer}.0
#endif

[Languages]
Name: "en"; MessagesFile: "compiler:Default.isl"
Name: "zhCN"; MessagesFile: "compiler:Languages\ChineseSimplified.isl"
Name: "zhTW"; MessagesFile: "compiler:Languages\ChineseTraditional.isl"
Name: "ja"; MessagesFile: "compiler:Languages\Japanese.isl"
Name: "ko"; MessagesFile: "compiler:Languages\Korean.isl"
#include "..\..\..\build\messages.iss"

[Tasks]
Name: "apply"; Description: "{cm:apply}"; Flags: unchecked
Name: "startup"; Description: "{cm:start}"; Flags: unchecked
[Files]
Source: "{#Root}dist\Windows\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs
[Icons]
Name: "{userprograms}\Mochira"; Filename: "{app}\Mochira.exe"
[Registry]
Root: HKCU; Subkey: "Software\Microsoft\Windows\CurrentVersion\Run"; ValueType: string; ValueName: "Mochira"; ValueData: """{app}\Mochira.exe"""; Tasks: startup
[Run]
Filename: "{app}\Mochira.exe"; Description: "{cm:launch}"; Flags: postinstall nowait skipifsilent

[Code]
const
  Cursors = 'Control Panel\Cursors';
  Saved = 'Software\Mochira\Original';
  RunKey = 'Software\Microsoft\Windows\CurrentVersion\Run';
  Keys = 'Arrow,Help,AppStarting,Wait,Crosshair,IBeam,NWPen,No,SizeNS,SizeWE,SizeNWSE,SizeNESW,SizeAll,UpArrow,Hand,Pin,Person';

function Refresh(action, param: Cardinal; pv: LongWord; flags: Cardinal): Boolean;
  external 'SystemParametersInfoW@user32.dll stdcall';

procedure InitializeWizard;
begin
  WizardForm.WelcomeLabel2.Caption := CustomMessage('notice');
  WizardForm.FinishedLabel.Caption := CustomMessage('notice');
end;


procedure Configure(Removing: Boolean);
var
  Names, Files: TArrayOfString;
  I: Integer;
  Current, Previous, Scheme, Path, Old: String;
  Active, Backup: Boolean;
begin
  Names := StringSplit(Keys, [','], stAll);
  Files := StringSplit('{#Roles}', [','], stAll);
  Scheme := '';
  Active := True;
  for I := 0 to GetArrayLength(Names)-1 do begin
    Path := ExpandConstant('{app}\') + Files[I];
    if I > 0 then Scheme := Scheme + ',';
    Scheme := Scheme + Path;
    if not RegQueryStringValue(HKCU, Cursors, Names[I], Current) or
       (CompareText(Current, Path) <> 0) then Active := False;
  end;
  RegQueryStringValue(HKCU, Cursors, '', Previous);
  Active := Active and (Previous = 'Mochira');
  Backup := RegValueExists(HKCU, Saved, 'Scheme');
  if Removing then begin
    if RegQueryStringValue(HKCU, RunKey, 'Mochira', Current) and
       (CompareText(Current, ExpandConstant('"{app}\Mochira.exe"')) = 0) then
      RegDeleteValue(HKCU, RunKey, 'Mochira');
    if RegQueryStringValue(HKCU, Cursors+'\Schemes', 'Mochira', Current) and
       (CompareText(Current, Scheme) = 0) then
      RegDeleteValue(HKCU, Cursors+'\Schemes', 'Mochira');
    if Active and Backup then begin
      for I := 0 to GetArrayLength(Names)-1 do begin
        if RegQueryStringValue(HKCU, Saved, Names[I], Old) then
          RegWriteExpandStringValue(HKCU, Cursors, Names[I], Old)
        else RegDeleteValue(HKCU, Cursors, Names[I]);
      end;
      RegQueryStringValue(HKCU, Saved, 'Scheme', Old);
      RegWriteStringValue(HKCU, Cursors, '', Old);
      Refresh(87, 0, 0, 2);
    end;
    RegDeleteKeyIncludingSubkeys(HKCU, Saved);
  end else begin
    if not Backup then begin
      RegWriteStringValue(HKCU, Saved, 'Scheme', Previous);
      for I := 0 to GetArrayLength(Names)-1 do
        if RegQueryStringValue(HKCU, Cursors, Names[I], Old) then
          RegWriteStringValue(HKCU, Saved, Names[I], Old);
    end;
    RegWriteStringValue(HKCU, Cursors+'\Schemes', 'Mochira', Scheme);
    if WizardIsTaskSelected('apply') then begin
      for I := 0 to GetArrayLength(Names)-1 do
        RegWriteStringValue(HKCU, Cursors, Names[I], ExpandConstant('{app}\') + Files[I]);
      RegWriteStringValue(HKCU, Cursors, '', 'Mochira');
      Refresh(87, 0, 0, 2);
    end;
  end;
end;

procedure CurStepChanged(Step: TSetupStep);
begin
  if Step = ssPostInstall then Configure(False);
end;

procedure CurUninstallStepChanged(Step: TUninstallStep);
begin
  if Step = usUninstall then Configure(True);
end;
