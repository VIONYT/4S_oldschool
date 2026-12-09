# TClient & Launcher – Setup unter Windows 11

## Build
- `TClient/TClient/TClient.sln` (Client, Engine, Tools) und `Launcher/EU.sln` öffnest du in Visual Studio 2022 oder neuer. Benötigt werden die Workload *Desktopentwicklung mit C++* sowie *C++ ATL* und *C++ MFC*.
- Alle Projekte verwenden das Standard-Toolset der installierten VS-Version und das neueste Windows SDK. Plattform: Win32 (x86).
- Die Engine-Bibliotheken in `TEngine/lib` (`EngineLibd.lib` usw.) erzeugt die Solution selbst. Baue deshalb die ganze Solution und nicht nur `TClient`.

## Einstellungen ohne Registry
Client und Launcher speichern ihre Daten in **`4Story.ini` im Spielordner** statt in der Registry unter `Software\Zemi Interactive`.
1. Lege die Launcher-exe, `TClient.exe` und `4Story.ini` in denselben Ordner. Als Vorlage dient `4Story.ini.example`.
2. Im Abschnitt `[PB]` stehen Patch-Version, exe-Name sowie Adresse und Port des Patch-Servers. Ohne `directory` gilt der Ordner des Launchers als Spielordner.
3. `[Settings]` und alle weiteren Abschnitte (Chatfenster, UI-Positionen, Tastenbelegung) schreiben Launcher und Spiel selbst.

Der Spielordner muss für den Benutzer beschreibbar sein, nicht etwa unter `C:\Program Files`. Der Launcher spielt dort ohnehin auch die Patches ein.

Die Option „PrePatch beim Windows-Start“ trägt sich jetzt nur für den aktuellen Benutzer ein (`HKCU\...\Run`) und braucht keine Admin-Rechte. Ein Autostart läuft unter Windows immer über diesen Eintrag oder über den Autostart-Ordner.
