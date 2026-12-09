// TConfig.h: server configuration without the registry.
//
// Every server reads <folder of the exe>\TServer.ini first. The section is the
// service name (e.g. [TWORLD_GSP]), the keys are the old registry value names.
// Only when the ini has no section for the service is the old registry key
// (HKLM\SYSTEM\CurrentControlSet\Services\<name>\Config) used.
//////////////////////////////////////////////////////////////////////

#pragma once

#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>

#define TCONFIG_MAX_VALUE		1024

inline LPCTSTR TConfigIniPath()
{
	static TCHAR szPath[MAX_PATH] = {0};

	if(!szPath[0])
	{
		GetModuleFileName(NULL, szPath, MAX_PATH);
		LPTSTR pSlash = _tcsrchr(szPath, _T('\\'));
		if(pSlash)
			*(pSlash + 1) = 0;
		_tcscat_s(szPath, MAX_PATH, _T("TServer.ini"));
	}

	return szPath;
}

// Opens the config of a service. *phKey stays NULL when TServer.ini has a section for it.
inline LONG TConfigOpenKey(LPCTSTR szSection, HKEY hRoot, LPCTSTR szRegKey, PHKEY phKey)
{
	TCHAR szBuf[4];

	*phKey = NULL;
	if(GetPrivateProfileSection(szSection, szBuf, 4, TConfigIniPath()) > 0)
		return ERROR_SUCCESS;

	return RegOpenKeyEx(hRoot, szRegKey, 0, KEY_READ, phKey);
}

// Same contract as RegQueryValueEx (pType is not filled from the ini). With pData NULL it only tells whether the value exists.
inline LONG TConfigQueryValue(LPCTSTR szSection, HKEY hKey, LPCTSTR szName, LPDWORD pReserved, LPDWORD pType, LPBYTE pData, LPDWORD pcbData)
{
	if(hKey)
		return RegQueryValueEx(hKey, szName, pReserved, pType, pData, pcbData);

	TCHAR szValue[TCONFIG_MAX_VALUE];
	DWORD dwLen = GetPrivateProfileString(szSection, szName, _T("\x01"), szValue, TCONFIG_MAX_VALUE, TConfigIniPath());
	if(dwLen == 1 && szValue[0] == _T('\x01'))
		return ERROR_FILE_NOT_FOUND;

	if(!pData)
		return ERROR_SUCCESS;

	// shortcut: the servers ask for sizeof(DWORD) only for REG_DWORD values, so that size means "number"
	if(*pcbData == sizeof(DWORD))
	{
		*(DWORD *) pData = _tcstoul(szValue, NULL, 0);	// decimal or 0x hex
		return ERROR_SUCCESS;
	}

	DWORD cbNeeded = (dwLen + 1) * sizeof(TCHAR);
	if(cbNeeded > *pcbData)
		return ERROR_MORE_DATA;

	memcpy(pData, szValue, cbNeeded);
	*pcbData = cbNeeded;

	return ERROR_SUCCESS;
}
