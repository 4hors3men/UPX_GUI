@echo off
setlocal
cd /d "%~dp0"
set "UPXGUI_VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%UPXGUI_VSWHERE%" (
  for /f "usebackq tokens=*" %%i in (`"%UPXGUI_VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "UPXGUI_VS=%%i"
)
if defined UPXGUI_VS call "%UPXGUI_VS%\VC\Auxiliary\Build\vcvars64.bat"
where cl.exe >nul 2>nul
if errorlevel 1 (
  echo Instale a carga "Desenvolvimento para desktop com C++" do Visual Studio 2022.
  echo Ou execute este script no x64 Native Tools Command Prompt.
  pause
  exit /b 1
)
if not exist build mkdir build
if not exist dist mkdir dist
pushd src
rc.exe /nologo /fo "..\build\app.res" app.rc > "..\build\compilacao.log" 2>&1
set "UPXGUI_BUILD_RESULT=%ERRORLEVEL%"
type "..\build\compilacao.log"
if not "%UPXGUI_BUILD_RESULT%"=="0" (
  echo Falha nos recursos. Consulte build\compilacao.log.
  popd
  pause
  exit /b 1
)
popd
cl.exe /nologo /std:c++17 /EHsc /utf-8 /W4 /O1 /Gy /Gw /GL /MT /D_WIN32_WINNT=0x0601 /DWINVER=0x0601 /Fo"build\main.obj" /Fe"build\UPX_GUI.exe" src\main.cpp build\app.res /link /SUBSYSTEM:WINDOWS /MANIFEST:NO /INCREMENTAL:NO /LTCG /OPT:REF /OPT:ICF comctl32.lib comdlg32.lib shell32.lib ole32.lib uuid.lib gdi32.lib user32.lib advapi32.lib uxtheme.lib gdiplus.lib >> "build\compilacao.log" 2>&1
set "UPXGUI_BUILD_RESULT=%ERRORLEVEL%"
type "build\compilacao.log"
if not "%UPXGUI_BUILD_RESULT%"=="0" (
  echo Falha na compilacao. Consulte build\compilacao.log.
  echo O executavel anterior em dist foi preservado.
  pause
  exit /b 1
)
copy /y "build\UPX_GUI.exe" "dist\UPX_GUI.exe" >nul
if errorlevel 1 (
  echo Falha ao copiar o executavel. Feche o UPX GUI e tente novamente.
  pause
  exit /b 1
)
echo.
echo Compilacao concluida: dist\UPX_GUI.exe
if not exist dist\upx.exe echo Coloque o upx.exe oficial em dist ou selecione-o na interface.
echo Os arquivos de configuracao e os demais arquivos de dist foram preservados.
pause
