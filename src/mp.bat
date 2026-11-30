@echo off

rem Compile the source (tested with Turbo Assembler 4.0 or 4.1 by Borland).
tasm /la /t /ml /m2 /zn /q pmodew
IF ERRORLEVEL 1 goto quit
tasm /la /t /ml /m2 /zn /q pmodewk
IF ERRORLEVEL 1 goto quit

rem Link the executable (tested with Turbo Link 6.10 or 7.10 by Borland).
tlink /3 /x /s pmodew pmodewk,pmodewl.exe
IF ERRORLEVEL 1 goto quit

rem Pack the executable using aPACK v1.00 by Jibz (NOT an older version).
rem Use -h argument to force zero relocations.
apack -h -x pmodewl.exe pmodewa.exe
IF ERRORLEVEL 1 goto quit

rem Compile patching utility using Watcom C.
wcl386 patchpmw.c -zq
IF ERRORLEVEL 1 goto quit

rem Patch the packed executable to add configuration header and banner.
patchpmw.exe pmodewa.exe pmodew.exe
IF ERRORLEVEL 1 goto quit

echo Successfully compiled pmodew.exe!
:quit
