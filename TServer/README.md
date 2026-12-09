# TServer – Setup unter Windows 11

## Build
- Öffne `TServer.sln` in Visual Studio 2022 oder neuer. Installiere dafür die Workload *Desktopentwicklung mit C++* sowie die Komponenten *C++ ATL* und *C++ MFC* für das neueste Build-Toolset.
- Die Projekte verwenden immer das Standard-Toolset der installierten VS-Version (`$(DefaultPlatformToolset)`) und das neueste installierte Windows SDK (`10.0`). Ein „Retarget“ ist deshalb nicht nötig.
- Plattform: Win32 (x86), wie bisher.
- `TServer.sln` enthält jetzt auch den Log-Server (`TLogSvr/4SLogServer.vcxproj`, erzeugt `4SLogSvr.exe`).
- `TInstallSvr/TInstallSvr.sln` hat eine eigene Solution. **Der Code dort ist unvollständig:** `ISession.h` und die Klasse `CISession` fehlen, und `TInstallSession.cpp` implementiert Methoden, die in `TInstallSession.h` nicht deklariert sind. Das Projekt baut erst, wenn diese Teile wiederhergestellt sind.

## Konfiguration ohne Registry
1. Kopiere `TServer.ini.example` als `TServer.ini` in den Ordner der Server-exe-Dateien (`Release\` bzw. `Debug\`).
2. Trage Passwörter, IPs und Ports ein. Jede Section heißt wie der Dienstname, der bei der Installation mit `-Name` angegeben wird, z. B. `[TWORLD_GSP]`.
3. `DSN` bzw. `GameDSN` kann ein vollständiger ODBC-Connection-String sein. Dann musst du keinen ODBC-DSN im ODBC-Administrator anlegen:
   `Driver={ODBC Driver 18 for SQL Server};Server=127.0.0.1,1433;Database=TGLOBAL_GSP;TrustServerCertificate=yes`
4. Schütze die Datei so, dass nur Admins und das Dienstkonto sie lesen können. Sie steht in `.gitignore`.

Der Log-Server sucht seine Section unter dem Namen seiner exe ohne `.exe`, z. B. `[TLOG0]` für `TLOG0.exe`. Die Kommandozeilen-Schalter `-IP`, `-PORT`, `-LOGDB` usw. schreiben weiterhin in die Registry. Liegt eine Section in `TServer.ini` vor, gilt aber die ini.

Hat `TServer.ini` keine Section für einen Dienst, liest dieser Dienst wie bisher aus der Registry (`Server(All).reg`).

## Datenbank
SQL Server 2019 oder 2022 (Express genügt). Spiele `Databases/3.4GL.bak` und `Databases/3.4GAM.bak` per Restore ein. Den ODBC-Treiber 18 gibt es als Download von Microsoft.
