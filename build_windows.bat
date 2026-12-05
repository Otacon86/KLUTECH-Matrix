@echo off
set "WATCOM=D:\watcom"
set "INCLUDE=D:\watcom\H;D:\watcom\H\NT"
set "PATH=D:\watcom\BINNT;%PATH%"
if not exist bin mkdir bin
"D:\watcom\BINNT\wcl386.exe" -bcl=nt -i=D:\watcom\H\NT -fo=bin\MatrixXp.obj -fe=bin\MatrixXp.exe MatrixXp.c
if errorlevel 1 exit /b 1
"D:\watcom\BINNT\wcl386.exe" -bcl=nt -i=D:\watcom\H\NT -fo=bin\Matrix_11.obj -fe=bin\Matrix_11.exe Matrix_11.c
if errorlevel 1 exit /b 1
"D:\watcom\BINNT\wcl386.exe" -bcl=nt -i=D:\watcom\H\NT -fo=bin\Matrix9x.obj -fe=bin\Matrix9x.exe Matrix9x.c
if errorlevel 1 exit /b 1
