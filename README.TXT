KLUTECH-Matrix
==============

Matrix-Rain mit fallenden druckbaren ASCII-Zeichen (33 bis 126).
Schwarzer Hintergrund, hellgruener Kopf, dunkelgruener Schweif.
Die Ausgabe erfolgt ohne flackernde printf()-Bildschirmaktualisierung.

Autor: Otacon86
Lizenz: MIT

Unterstuetzte Systeme
---------------------
MS-DOS
Windows 3.11
Windows 95/98
Windows ME (32-Bit)
Windows XP bis Windows 11
(32-Bit und 64-Bit; 32-Bit-Programme auf 64-Bit via WoW64)

Steuerung
---------
ESC = Beenden
Andere Tasten beenden das Programm nicht.
ESC = Beenden bleibt am unteren Bildschirmrand sichtbar.

Win32-Vollbild
--------------
Win32-Programme maximieren die Konsole und nutzen
Vollbild, falls die Windows-Version es unterstuetzt.
Die sichtbare Breite und Hoehe werden dynamisch erkannt.

Build mit Open Watcom C/C++
---------------------------
    if not exist bin mkdir bin
    wcl -bcl=dos -fo=bin\matrix.obj -fe=bin\matrix.exe matrix.c

Build in VS Code
----------------
Strg + Shift + B startet die Tasks aus
.vscode\tasks.json. Sie erstellen bin bei Bedarf
und bauen alle Programme.

Ausgaben
--------
bin\matrix.exe       - 16-Bit DOS
bin\Matrix9x.exe     - Win32, Windows 95/98/ME
bin\MatrixXp.exe     - Win32, Windows XP und neuer
bin\Matrix_11.exe    - Win32, Windows 10/11

Vollbild im DOS-Fenster
-----------------------
Unter Windows 3.11, Windows 95 und Windows 98
schaltet Alt+Enter den Vollbildmodus um.
Das DOS-Programm fuellt 80x25 VGA-Textzellen.

Lizenz
------
Dieses Projekt steht unter der MIT-Lizenz.
Den vollstaendigen Lizenztext finden Sie in LICENSE.
