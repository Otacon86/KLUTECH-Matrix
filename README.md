# KLUTECH-Matrix

Ein flackerfreier **Matrix-Rain-Konsoleneffekt** mit schwarzem Hintergrund
und abwechslungsreichen fallenden ASCII-Zeichen (33–126) – mit hellgrünem
Kopf, dunkelgrünem Schweif und dauerhafter Anzeige `ESC = Beenden`.

## Programme im Ordner `bin\`

| Datei | Zielsystem | Compiler-Aufruf (`D:\watcom`) |
| :--- | :--- | :--- |
| `bin\matrix.exe` | 16-Bit MS-DOS, Windows 3.11, Windows 95/98 | `wcl -bcl=dos -fo=bin\matrix.obj -fe=bin\matrix.exe matrix.c` |
| `bin\Matrix9x.exe` | 32-Bit Win32 für Windows 95, 98 und ME | `wcl386 -bcl=nt -fo=bin\Matrix9x.obj -fe=bin\Matrix9x.exe Matrix9x.c` |
| `bin\MatrixXp.exe` | 32-Bit Win32 ab Windows XP (32- und 64-Bit) | `wcl386 -bcl=nt -fo=bin\MatrixXp.obj -fe=bin\MatrixXp.exe MatrixXp.c` |
| `bin\Matrix_11.exe` | 32-Bit Win32 für Windows 10/11 (passt sich der Fenstergröße an) | `wcl386 -bcl=nt -fo=bin\Matrix_11.obj -fe=bin\Matrix_11.exe Matrix_11.c` |

Die Win32-Programme maximieren die Konsole und wechseln, falls die
Windows-Version es unterstützt, in den Vollbildmodus. Danach wird die
aktuelle Konsolenfläche dynamisch ausgelesen; die unterste Zeile bleibt für
den Beenden-Hinweis reserviert. Die 32-Bit-Programme laufen auf
64-Bit-Windows über WoW64.

Das DOS-Programm füllt den VGA-Textpuffer mit 80×25 Zeichen. Unter Windows
3.11, Windows 95 und Windows 98 schaltet **Alt+Enter** das DOS-Fenster in
den Vollbildmodus.

## Steuerung

- **`ESC`** – Beendet das Programm sauber und setzt die Konsole zurück.
- Andere Tasten beenden das Programm nicht.

## Kompilieren in VS Code

- Projektordner: `D:\DEV\KLUTECH-MATRIX` (Open Watcom unter `D:\watcom`)
- Build starten: **`Strg + Shift + B`** über
  `.vscode\tasks.json`. Die Task legt `bin\` bei Bedarf an und baut alle
  Programme.

## Autor & Lizenz

- **Autor:** Otacon86
- **Projekt:** KLUTECH-Matrix
- **Lizenz:** Open Source unter der **MIT-Lizenz** (siehe [LICENSE](LICENSE)).
