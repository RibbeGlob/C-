@echo off
setlocal

echo ========================================
echo Grzegorz Globisz - build Release Win64x
echo ========================================
echo.

set ROOT_DIR=%~dp0
set ROOT_DIR=%ROOT_DIR:~0,-1%

set RAD_STUDIO_BIN=C:\Program Files (x86)\Embarcadero\Studio\37.0\bin
set PROJECT_FILE=%ROOT_DIR%\src\GrzegorzGlobiszLight.cbproj
set OUTPUT_DIR=%ROOT_DIR%\bin_from_bat

set DLL_SOURCE=%ROOT_DIR%\external\freeglut\bin\x64\freeglut.dll
set DLL_TARGET=%OUTPUT_DIR%\freeglut.dll
set EXE_TARGET=%OUTPUT_DIR%\GrzegorzGlobiszLight.exe

if not exist "%RAD_STUDIO_BIN%\rsvars.bat" (
    echo ERROR: Nie znaleziono rsvars.bat:
    echo "%RAD_STUDIO_BIN%\rsvars.bat"
    pause
    exit /b 1
)

if not exist "%PROJECT_FILE%" (
    echo ERROR: Nie znaleziono pliku projektu:
    echo "%PROJECT_FILE%"
    pause
    exit /b 1
)

if not exist "%DLL_SOURCE%" (
    echo ERROR: Nie znaleziono freeglut.dll:
    echo "%DLL_SOURCE%"
    pause
    exit /b 1
)

if not exist "%OUTPUT_DIR%" (
    mkdir "%OUTPUT_DIR%"
)

call "%RAD_STUDIO_BIN%\rsvars.bat"

echo.
echo Czyszczenie poprzedniego buildu projektu...
msbuild "%PROJECT_FILE%" /t:Clean /p:Config=Release /p:Platform=Win64x

echo.
echo Budowanie Release Win64x...
msbuild "%PROJECT_FILE%" /t:Build /p:Config=Release /p:Platform=Win64x

if errorlevel 1 (
    echo.
    echo ERROR: Build zakonczony niepowodzeniem.
    pause
    exit /b 1
)

set EXE_SOURCE=

if exist "%ROOT_DIR%\src\Win64x\Release\GrzegorzGlobiszLight.exe" (
    set EXE_SOURCE=%ROOT_DIR%\src\Win64x\Release\GrzegorzGlobiszLight.exe
)

if exist "%ROOT_DIR%\Win64x\Release\GrzegorzGlobiszLight.exe" (
    set EXE_SOURCE=%ROOT_DIR%\Win64x\Release\GrzegorzGlobiszLight.exe
)

if exist "%ROOT_DIR%\..\Win64x\Release\GrzegorzGlobiszLight.exe" (
    set EXE_SOURCE=%ROOT_DIR%\..\Win64x\Release\GrzegorzGlobiszLight.exe
)

if "%EXE_SOURCE%"=="" (
    echo ERROR: Nie znaleziono wygenerowanego pliku EXE.
    pause
    exit /b 1
)

copy /Y "%EXE_SOURCE%" "%EXE_TARGET%"
copy /Y "%DLL_SOURCE%" "%DLL_TARGET%"

powershell -NoProfile -ExecutionPolicy Bypass -Command "$p='%EXE_TARGET%'; $b=[System.IO.File]::ReadAllBytes($p); $pe=[BitConverter]::ToInt32($b,0x3C); $off=$pe+24+0x44; $b[$off]=2; $b[$off+1]=0; [System.IO.File]::WriteAllBytes($p,$b)"

if errorlevel 1 (
    echo.
    echo ERROR: Nie udalo sie ustawic subsystem Windows GUI.
    pause
    exit /b 1
)

echo.
echo ========================================
echo BUILD OK
echo.
echo Pliki zbudowane przez skrypt:
echo "%EXE_TARGET%"
echo "%DLL_TARGET%"
echo ========================================
echo.

pause
endlocal