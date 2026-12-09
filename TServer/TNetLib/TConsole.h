// TConsole.h: run a server as a console program instead of a Windows service.
//
// Ctrl+C, Ctrl+Break or closing the window posts WM_QUIT to the thread that runs
// the message loop, so the server shuts down the same way a service stop did.
//////////////////////////////////////////////////////////////////////

#pragma once

#include <windows.h>

inline DWORD& TConsoleMainThread()
{
	static DWORD dwThreadID = 0;
	return dwThreadID;
}

inline HANDLE& TConsoleDoneEvent()
{
	static HANDLE hDone = NULL;
	return hDone;
}

inline BOOL WINAPI TConsoleCtrlHandler(DWORD dwCtrlType)
{
	PostThreadMessage(TConsoleMainThread(), WM_QUIT, 0, 0);

	// Windows ends the process as soon as this returns for these events: wait for the shutdown.
	// shortcut: Windows still kills the process after about 5 s (close) / 20 s (shutdown), Ctrl+C has no limit
	if( dwCtrlType == CTRL_CLOSE_EVENT || dwCtrlType == CTRL_LOGOFF_EVENT || dwCtrlType == CTRL_SHUTDOWN_EVENT )
		WaitForSingleObject(TConsoleDoneEvent(), INFINITE);

	return TRUE;
}

// Call on the thread that runs the message loop, before the loop starts.
inline void TConsoleInit(LPCTSTR szTitle)
{
	TConsoleMainThread() = GetCurrentThreadId();
	TConsoleDoneEvent() = CreateEvent(NULL, TRUE, FALSE, NULL);

	SetConsoleTitle(szTitle);
	SetConsoleCtrlHandler(TConsoleCtrlHandler, TRUE);
}

// Call once the shutdown is complete.
inline void TConsoleDone()
{
	SetEvent(TConsoleDoneEvent());
}
