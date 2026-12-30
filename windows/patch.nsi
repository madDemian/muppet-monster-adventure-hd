Unicode true
!include "MUI2.nsh"
!include "LogicLib.nsh"
!include "${W}/sums.nsh"
; Adds the picture effects, the mouse and F6 to the port v0.1. Silent: Muppet-Patch.exe /S [/D=folder of the port]
Name "Muppet Monster Adventure HD"
OutFile "../dist/Muppet-Patch.exe"
RequestExecutionLevel user
SetCompressor lzma
InstallDir ""
!define MUI_ICON "icon.ico"
!define MUI_WELCOMEPAGE_TITLE "Muppet Monster Adventure HD"
!define MUI_WELCOMEPAGE_TEXT "$(T_WELCOME)"
!define MUI_DIRECTORYPAGE_TEXT_TOP "$(T_DIR)"
!define MUI_FINISHPAGE_TITLE "$(T_DONE)"
!define MUI_FINISHPAGE_TEXT "$(T_FINISH)"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "Russian"
!macro T NAME EN RU
  LangString ${NAME} ${LANG_ENGLISH} "${EN}"
  LangString ${NAME} ${LANG_RUSSIAN} "${RU}"
!macroend
!insertmacro T T_WELCOME "Adds picture effects, mouse control and saving with K or F6 to the PC port v0.1 by darkuni. Neither the port nor the game is inside.$\r$\n$\r$\nYour saves stay as they are. Close the game first." "Добавляет эффекты картинки, управление мышью и сохранение на K или F6 к порту v0.1 от darkuni. Ни порта, ни игры внутри нет.$\r$\n$\r$\nСохранения не меняются. Сначала закройте игру."
!insertmacro T T_DIR "The folder with muppetmonster.exe. Its path should have Latin letters only." "Папка, где лежит muppetmonster.exe. В пути к ней должны быть только латинские буквы."
!insertmacro T T_DONE "Done" "Готово"
!insertmacro T T_FINISH "Start muppetmonster.exe.$\r$\n$\r$\nW A S D: walk, mouse: camera and attacks, Shift: dash, K or F6: save (about 15 seconds), F1: settings." "Запускайте muppetmonster.exe.$\r$\n$\r$\nW A S D: ходить, мышь: камера и удары, Shift: рывок, K или F6: сохранить (около 15 секунд), F1: настройки."
!insertmacro T E_NOGAME "muppetmonster.exe and SDL2.dll of the port are not in this folder." "В этой папке нет muppetmonster.exe и SDL2.dll от порта."
!insertmacro T E_OTHER "This is not version 0.1 of the port. Nothing was changed." "Это не версия 0.1 порта. Ничего не изменено."
!insertmacro T E_WRITE "The files could not be written. Close the game and try again." "Файлы не записались. Закройте игру и попробуйте снова."
Var Bin
!macro FAIL CODE TEXT
  SetErrorLevel ${CODE}
  MessageBox MB_ICONSTOP "${TEXT}" /SD IDOK
  Abort "${TEXT}"
!macroend
; $3 = 0 when the SHA-256 of $1 is $2
Function CheckSum
  nsExec::ExecToStack '"$Bin\cmd.exe" /c ""$Bin\certutil.exe" -hashfile "$1" SHA256 | "$Bin\findstr.exe" /i $2"'
  Pop $3
  Pop $4
FunctionEnd
!macro SPAN AT FILE
  File "/oname=$PLUGINSDIR\${FILE}" "${W}/${FILE}"
  FileSeek $0 ${AT}
  FileOpen $5 "$PLUGINSDIR\${FILE}" r
  ${Do}
    ClearErrors
    FileReadByte $5 $6
    ${If} ${Errors}
      ${ExitDo}
    ${EndIf}
    FileWriteByte $0 $6
  ${Loop}
  FileClose $5
!macroend
Function .onInit
  StrCpy $Bin "$SYSDIR"
  ${If} $INSTDIR != ""
    Return
  ${EndIf}
  StrCpy $INSTDIR "$EXEDIR"
  ${IfNot} ${FileExists} "$INSTDIR\muppetmonster.exe"
    StrCpy $0 $WINDIR 3
    StrCpy $INSTDIR "$0Games\Muppet Monster Adventure"
  ${EndIf}
FunctionEnd
Section
  ${IfNot} ${FileExists} "$INSTDIR\muppetmonster.exe"
  ${OrIfNot} ${FileExists} "$INSTDIR\SDL2.dll"
    !insertmacro FAIL 2 "$(E_NOGAME)"
  ${EndIf}
  ; $7 = 1: the exe is patched already; $8 = 1: SDL2real.dll is there already
  StrCpy $1 "$INSTDIR\muppetmonster.exe"
  StrCpy $2 ${NEW}
  Call CheckSum
  StrCpy $7 0
  ${If} $3 == 0
    StrCpy $7 1
  ${Else}
    StrCpy $2 ${PORT}
    Call CheckSum
    ${If} $3 != 0
      !insertmacro FAIL 3 "$(E_OTHER)"
    ${EndIf}
  ${EndIf}
  StrCpy $8 0
  StrCpy $2 ${SDL}
  StrCpy $1 "$INSTDIR\SDL2real.dll"
  ${If} ${FileExists} "$1"
    Call CheckSum
    ${If} $3 == 0
      StrCpy $8 1
    ${EndIf}
  ${EndIf}
  ${If} $8 == 0
    StrCpy $1 "$INSTDIR\SDL2.dll"
    Call CheckSum
    ${If} $3 != 0
      !insertmacro FAIL 3 "$(E_OTHER)"
    ${EndIf}
  ${EndIf}
  ${If} $7 == 0
    ; a copy is changed and checked first, the port's own file is kept
    InitPluginsDir
    ClearErrors
    CopyFiles /SILENT "$INSTDIR\muppetmonster.exe" "$INSTDIR\muppetmonster.new"
    FileOpen $0 "$INSTDIR\muppetmonster.new" a
    ${If} ${Errors}
      Delete "$INSTDIR\muppetmonster.new"
      !insertmacro FAIL 4 "$(E_WRITE)"
    ${EndIf}
    !include "${W}/spans.nsh"
    FileClose $0
    StrCpy $1 "$INSTDIR\muppetmonster.new"
    StrCpy $2 ${NEW}
    Call CheckSum
    ${If} $3 != 0
      Delete "$INSTDIR\muppetmonster.new"
      !insertmacro FAIL 5 "$(E_WRITE)"
    ${EndIf}
  ${EndIf}
  ClearErrors
  ${If} $8 == 0
    CopyFiles /SILENT "$INSTDIR\SDL2.dll" "$INSTDIR\SDL2real.dll"
  ${EndIf}
  SetOverwrite try
  SetOutPath "$INSTDIR"
  File "../bin/SDL2.dll"
  ${If} ${Errors}
    Delete "$INSTDIR\muppetmonster.new"
    !insertmacro FAIL 4 "$(E_WRITE)"
  ${EndIf}
  ${If} $7 == 0
    Delete "$INSTDIR\muppetmonster-original.exe"
    ClearErrors
    Rename "$INSTDIR\muppetmonster.exe" "$INSTDIR\muppetmonster-original.exe"
    ${If} ${Errors}
      Delete "$INSTDIR\muppetmonster.new"
      !insertmacro FAIL 6 "$(E_WRITE)"
    ${EndIf}
    Rename "$INSTDIR\muppetmonster.new" "$INSTDIR\muppetmonster.exe"
  ${EndIf}
  ; no mouse.ini = the first time: the keys that go with the mouse
  ${IfNot} ${FileExists} "$INSTDIR\mouse.ini"
    ${If} ${FileExists} "$INSTDIR\muppetmonster.ini"
      CopyFiles /SILENT "$INSTDIR\muppetmonster.ini" "$INSTDIR\muppetmonster-before.ini"
    ${EndIf}
    SetOverwrite on
    File "../bin/muppetmonster.ini"
    File "../bin/mouse.ini"
  ${EndIf}
  File "icon.ico"
  CreateShortCut "$DESKTOP\Muppet Monster Adventure HD.lnk" "$INSTDIR\muppetmonster.exe" "" "$INSTDIR\icon.ico"
SectionEnd
