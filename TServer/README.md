# TServer – Setup unter Windows 11

## Build
- Öffne `TServer.sln` in Visual Studio 2022 oder neuer. Installiere dafür die Workload *Desktopentwicklung mit C++* sowie die Komponenten *C++ ATL* und *C++ MFC* für das neueste Build-Toolset.
- Die Projekte verwenden immer das Standard-Toolset der installierten VS-Version (`$(DefaultPlatformToolset)`) und das neueste installierte Windows SDK (`10.0`). Ein „Retarget“ ist deshalb nicht nötig.
- Plattform: Win32 (x86), wie bisher.
- `TServer.sln` enthält jetzt auch den Log-Server (`TLogSvr/4SLogServer.vcxproj`, erzeugt `4SLogSvr.exe`).
- `TInstallSvr/TInstallSvr.sln` hat eine eigene Solution. **Der Code dort ist unvollständig:** `ISession.h` und die Klasse `CISession` fehlen, und `TInstallSession.cpp` implementiert Methoden, die in `TInstallSession.h` nicht deklariert sind. Das Projekt baut erst, wenn diese Teile wiederhergestellt sind.

## Konfiguration ohne Registry
1. Kopiere `TServer.ini.example` als `TServer.ini` in den Ordner der Server-exe-Dateien. Beim Release-Build ist das `TServer\Services\`, dort landen alle Server inklusive Log-Server.
2. Trage Passwörter, IPs und Ports ein. Jede Section heißt wie der Name, der beim Start mit `-Name` übergeben wird, z. B. `[TWORLD_GSP]`. Ohne `-Name` heißt sie wie das Programm, z. B. `[TWorldSvr]`.
3. `DSN` bzw. `GameDSN` kann ein vollständiger ODBC-Connection-String sein. Dann musst du keinen ODBC-DSN im ODBC-Administrator anlegen:
   `Driver={ODBC Driver 18 for SQL Server};Server=127.0.0.1,1433;Database=TGLOBAL_GSP;TrustServerCertificate=yes`
4. Schütze die Datei so, dass nur Admins und das Konto, unter dem die Server laufen, sie lesen können. Sie steht in `.gitignore`.

Der Log-Server sucht seine Section unter dem Namen seiner exe ohne `.exe`, z. B. `[4SLogSvr]` für `4SLogSvr.exe`. Die Kommandozeilen-Schalter `-IP`, `-PORT`, `-LOGDB` usw. schreiben weiterhin in die Registry. Liegt eine Section in `TServer.ini` vor, gilt aber die ini.

Hat `TServer.ini` keine Section für einen Server, liest dieser Server wie bisher aus der Registry (`Server(All).reg`).

## Starten
Die Server sind keine Windows-Dienste mehr. Jeder Server läuft als normales Programm in einem eigenen Konsolenfenster, ohne Installation und ohne Admin-Rechte. Seine Meldungen erscheinen in diesem Fenster.

- `StartServers.bat` startet alle Server nacheinander, jeden in einem eigenen Fenster. Die Reihenfolge und die Wartezeiten darin sind ein Vorschlag; passe sie bei Bedarf an.
- Einzeln: `cd TServer\Services` und dann z. B. `TWorldSvr.exe -Name TWORLD_GSP`.
- **Beenden mit Strg+C** im jeweiligen Fenster. Der Server fährt dann so herunter wie früher beim Stoppen des Dienstes. Schließt du das Fenster über das X, gibt Windows dem Server nur etwa 5 Sekunden; das reicht dem Map-Server womöglich nicht zum Speichern.
- Früher installierte Dienste entfernst du einmalig mit `sc delete <Name>`, z. B. `sc delete TWORLD_GSP`. Die alten Schalter `-Service`/`-Install`/`/RegServer` sind nicht mehr nötig.
- Der Control-Server kann die anderen Server nicht mehr starten oder stoppen, auch nicht automatisch über `AutoStart`, denn das lief über den Windows-Dienstmanager. Starte und stoppe sie direkt in ihren Fenstern.

## Datenbank
SQL Server 2019 oder 2022 (Express genügt). Spiele `Databases/3.4GL.bak` und `Databases/3.4GAM.bak` per Restore ein. Den ODBC-Treiber 18 gibt es als Download von Microsoft.
