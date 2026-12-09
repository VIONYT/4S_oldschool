// IniReg.h: the launcher keeps its install data and game settings in 4Story.ini
// next to its exe instead of the registry. TClient.exe reads the same file.
//
// The IniReg* functions take the arguments of the Reg* calls they replace. A key is
// the ini section: the last part of the old registry path ("...\PB" -> [PB],
// "...\Settings" -> [Settings]).
//////////////////////////////////////////////////////////////////////

#pragma once

#define INIREG_FILE			_T("4Story.ini")
#define INIREG_MAX_VALUE	1024

inline CString IniRegFile()
{
	TCHAR szPath[MAX_PATH];

	GetModuleFileName(NULL, szPath, MAX_PATH);
	LPTSTR pSlash = _tcsrchr(szPath, _T('\\'));
	if(pSlash)
		*(pSlash + 1) = 0;

	return CString(szPath) + INIREG_FILE;
}

inline LONG IniRegOpenKey(HKEY /*hRoot*/, LPCTSTR szSubKey, PHKEY phKey)
{
	static CStringList vSections;	// keeps the section names alive, so a key needs no close

	LPCTSTR pSlash = _tcsrchr(szSubKey, _T('\\'));
	CString strSection(pSlash ? pSlash + 1 : szSubKey);

	POSITION pos = vSections.Find(strSection);
	if(!pos)
		pos = vSections.AddTail(strSection);

	*phKey = (HKEY) (LPCTSTR) vSections.GetAt(pos);
	return ERROR_SUCCESS;
}

inline LONG IniRegCreateKey(HKEY hRoot, LPCTSTR szSubKey, PHKEY phKey)
{
	return IniRegOpenKey(hRoot, szSubKey, phKey);
}

inline LONG IniRegCloseKey(HKEY /*hKey*/)
{
	return ERROR_SUCCESS;
}

inline LONG IniRegQueryValueEx(HKEY hKey, LPCTSTR szName, LPDWORD /*pReserved*/, LPDWORD pType, LPBYTE pData, LPDWORD pcbData)
{
	TCHAR szValue[INIREG_MAX_VALUE];
	DWORD dwLen = GetPrivateProfileString((LPCTSTR) hKey, szName, _T("\x01"), szValue, INIREG_MAX_VALUE, IniRegFile());
	if(dwLen == 1 && szValue[0] == _T('\x01'))
		return ERROR_FILE_NOT_FOUND;

	// shortcut: an ini value has no type, so a plain number reads back as REG_DWORD and anything else as REG_SZ
	LPTSTR pEnd = NULL;
	DWORD dwValue = _tcstoul(szValue, &pEnd, 10);
	BOOL bNumber = dwLen > 0 && *pEnd == 0;

	if(pType)
		*pType = bNumber ? REG_DWORD : REG_SZ;
	if(!pData)
		return ERROR_SUCCESS;

	DWORD cbNeeded = bNumber ? sizeof(DWORD) : (dwLen + 1) * sizeof(TCHAR);
	if(*pcbData < cbNeeded)
		return ERROR_MORE_DATA;

	memcpy(pData, bNumber ? (const void *) &dwValue : (const void *) szValue, cbNeeded);
	*pcbData = cbNeeded;

	return ERROR_SUCCESS;
}

inline LONG IniRegSetValueEx(HKEY hKey, LPCTSTR szName, DWORD /*dwReserved*/, DWORD dwType, const BYTE *pData, DWORD cbData)
{
	CString strValue;

	if( dwType == REG_DWORD )
		strValue.Format(_T("%u"), *(const DWORD *) pData);
	else if( dwType == REG_SZ )
	{
		TCHAR szValue[INIREG_MAX_VALUE] = {0};	// cbData may or may not count the NUL
		DWORD cbCopy = cbData < sizeof(szValue) - sizeof(TCHAR) ? cbData : sizeof(szValue) - sizeof(TCHAR);
		memcpy(szValue, pData, cbCopy);
		strValue = szValue;
	}
	else
		strValue = _T("1");	// REG_NONE: only the presence of the value counts

	return WritePrivateProfileString((LPCTSTR) hKey, szName, strValue, IniRegFile()) ? ERROR_SUCCESS : GetLastError();
}
