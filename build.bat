@echo off
set "WATCOM=D:\watcom"
set "INCLUDE=D:\watcom\H"
set "PATH=D:\watcom\BINNT;%PATH%"
if not exist bin mkdir bin
"D:\watcom\BINNT\wcl.exe" -bcl=dos -fo=bin\matrix.obj -fe=bin\matrix.exe matrix.c
