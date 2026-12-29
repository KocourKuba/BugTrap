/*
 * This is a part of the BugTrap package.
 * Copyright (c) 2005-2009 IntelleSoft.
 * All rights reserved.
 *
 * Description: Process enumerator.
 * Updated by: Maksim Pyatkovskiy.
 * Note: Based on code developed by Moliate.
 * Downloaded from: http://www.codeproject.com/threads/enumprocess.asp
 *
 * This source code is only intended as a supplement to the
 * BugTrap package reference and related electronic documentation
 * provided with the product. See these sources for detailed
 * information regarding the BugTrap package.
 */

#include "StdAfx.h"
#include "EnumProcess.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CEnumProcess::CModuleEntry::CModuleEntry(void)
{
	*m_szModuleName = _T('\0');
	m_pLoadBase = NULL;
	m_dwModuleSize = 0;
#ifdef READ_IMAGEHEADER
	m_pPreferredBase = NULL;
	m_dwPreferredSize = 0;
#endif
}

CEnumProcess::CProcessEntry::CProcessEntry(void)
{
	m_dwProcessID = 0;
	*m_szProcessName = _T('\0');
}

CEnumProcess::CEnumProcess(void)
{
	m_hProcessSnap = INVALID_HANDLE_VALUE;
	m_hModuleSnap = INVALID_HANDLE_VALUE;
	m_hThreadSnap = INVALID_HANDLE_VALUE;
}

CEnumProcess::~CEnumProcess(void)
{
	Close();
}

void CEnumProcess::Close(void)
{
	if (m_hThreadSnap != INVALID_HANDLE_VALUE)
	{
		CloseHandle(m_hThreadSnap);
		m_hThreadSnap = INVALID_HANDLE_VALUE;
	}
	if (m_hModuleSnap != INVALID_HANDLE_VALUE)
	{
		CloseHandle(m_hModuleSnap);
		m_hModuleSnap = INVALID_HANDLE_VALUE;
	}
	if (m_hProcessSnap != INVALID_HANDLE_VALUE)
	{
		CloseHandle(m_hProcessSnap);
		m_hProcessSnap = INVALID_HANDLE_VALUE;
	}
}

/**
 * @param rEntry - process description entry.
 * @return true if there is information about process.
 */
BOOL CEnumProcess::GetCurrentProcess(CProcessEntry& rEntry)
{
	rEntry.m_dwProcessID = GetCurrentProcessId();
	GetModuleFileName(NULL, rEntry.m_szProcessName, countof(rEntry.m_szProcessName));
	PCTSTR pszProcessName = PathFindFileName(rEntry.m_szProcessName);
	size_t nProcessName = _tcslen(pszProcessName);
	MoveMemory(rEntry.m_szProcessName, pszProcessName, (nProcessName + 1) * sizeof(TCHAR));
	return TRUE;
}

/**
 * @param rEntry - process description entry.
 * @return true if there is information about process.
 */
BOOL CEnumProcess::GetProcessFirst(CEnumProcess::CProcessEntry& rEntry)
{
	if (m_hProcessSnap != INVALID_HANDLE_VALUE)
		CloseHandle(m_hProcessSnap);
	m_hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (m_hProcessSnap == INVALID_HANDLE_VALUE)
		return FALSE;
	m_pe.dwSize = sizeof(m_pe);
	if (! Process32First(m_hProcessSnap, &m_pe))
		return FALSE;
	rEntry.m_dwProcessID = m_pe.th32ProcessID;
	_tcscpy_s(rEntry.m_szProcessName, countof(rEntry.m_szProcessName), m_pe.szExeFile);
	return TRUE;
}

/**
 * @param rEntry - process description entry.
 * @return true if there is information about process.
 */
BOOL CEnumProcess::GetProcessNext(CEnumProcess::CProcessEntry& rEntry)
{
	m_pe.dwSize = sizeof(m_pe);
	if (! Process32Next(m_hProcessSnap, &m_pe))
		return FALSE;
	rEntry.m_dwProcessID = m_pe.th32ProcessID;
	_tcscpy_s(rEntry.m_szProcessName, countof(rEntry.m_szProcessName), m_pe.szExeFile);
	return TRUE;
}

/**
 * @param dwProcessID - process ID.
 * @param rEntry - module description entry.
 * @return true if there is information about module.
 */
BOOL CEnumProcess::GetModuleFirst(DWORD dwProcessID, CEnumProcess::CModuleEntry& rEntry)
{
	if (m_hModuleSnap != INVALID_HANDLE_VALUE)
		CloseHandle(m_hModuleSnap);
	m_hModuleSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, dwProcessID);
	if (m_hModuleSnap == INVALID_HANDLE_VALUE)
		return FALSE;
	m_me.dwSize = sizeof(m_me);
	if (! Module32First(m_hModuleSnap, &m_me))
		return FALSE;
	_tcscpy_s(rEntry.m_szModuleName, countof(rEntry.m_szModuleName), m_me.szExePath);
	rEntry.m_pLoadBase = m_me.modBaseAddr;
	rEntry.m_dwModuleSize = m_me.modBaseSize;
#ifdef READ_IMAGEHEADER
	GetPreferredModuleLocation(dwProcessID, m_me.modBaseAddr, rEntry.m_pPreferredBase, rEntry.m_dwPreferredSize);
#endif
	return TRUE;
}

/**
 * @param dwProcessID - process ID.
 * @param rEntry - module description entry.
 * @return true if there is information about module.
 */
BOOL CEnumProcess::GetModuleNext(DWORD dwProcessID, CEnumProcess::CModuleEntry& rEntry)
{
	dwProcessID;
	m_me.dwSize = sizeof(m_me);
	if (! Module32Next(m_hModuleSnap, &m_me))
		return FALSE;
	_tcscpy_s(rEntry.m_szModuleName, countof(rEntry.m_szModuleName), m_me.szExePath);
	rEntry.m_pLoadBase = m_me.modBaseAddr;
	rEntry.m_dwModuleSize = m_me.modBaseSize;
#ifdef READ_IMAGEHEADER
	GetPreferredModuleLocation(dwProcessID, m_me.modBaseAddr, rEntry.m_pPreferredBase, rEntry.m_dwPreferredSize);
#endif
	return TRUE;
}

/**
 * @param dwProcessID - process ID.
 * @param rEntry - thread description entry.
 * @return true if there is information about thread.
 */
BOOL CEnumProcess::GetThreadFirst(DWORD dwProcessID, CEnumProcess::CThreadEntry& rEntry)
{
	if (m_hThreadSnap != INVALID_HANDLE_VALUE)
		CloseHandle(m_hThreadSnap);
	m_hThreadSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
	if (m_hThreadSnap == INVALID_HANDLE_VALUE)
		return FALSE;
	m_te.dwSize = sizeof(m_te);
	if (! Thread32First(m_hThreadSnap, &m_te))
		return FALSE;
	while (m_te.th32OwnerProcessID != dwProcessID)
	{
		m_te.dwSize = sizeof(m_te);
		if (! Thread32Next(m_hThreadSnap, &m_te))
			return FALSE;
	}
	rEntry.m_dwThreadID = m_te.th32ThreadID;
	return TRUE;
}

/**
 * @param dwProcessID - process ID.
 * @param rEntry - thread description entry.
 * @return true if there is information about thread.
 */
BOOL CEnumProcess::GetThreadNext(DWORD dwProcessID, CEnumProcess::CThreadEntry& rEntry)
{
	do
	{
		m_te.dwSize = sizeof(m_te);
		if (! Thread32Next(m_hThreadSnap, &m_te))
			return FALSE;
	}
	while (m_te.th32OwnerProcessID != dwProcessID);
	rEntry.m_dwThreadID = m_te.th32ThreadID;
	return TRUE;
}

#ifdef READ_IMAGEHEADER

/**
 * @param dwProcessID - process ID.
 * @param pModBase - base module address.
 * @param pPreferredBase - pointer to preferred module load address.
 * @param dwPreferredSize - preferred module size.
 * @return true if operation has been successful.
 */
BOOL CEnumProcess::GetPreferredModuleLocation(DWORD dwProcessID, PVOID pModBase, PVOID& pPreferredBase, DWORD& dwPreferredSize)
{
	pPreferredBase = NULL;
	dwPreferredSize = 0;
	HANDLE hProcess = OpenProcess(PROCESS_VM_READ, FALSE, dwProcessID);
	if (hProcess == NULL)
		return FALSE;
	IMAGE_DOS_HEADER idh;
	BOOL bResult = FALSE;
	// Read DOS header
	ReadProcessMemory(hProcess, pModBase, &idh, sizeof(idh), NULL);
	if (idh.e_magic == IMAGE_DOS_SIGNATURE) // DOS header OK?
	{
		IMAGE_NT_HEADERS inh;
		// Read NT headers at offset e_lfanew
		ReadProcessMemory(hProcess, (PBYTE)pModBase + idh.e_lfanew, &inh, sizeof(inh), NULL);
		// NT signature OK?
		if (inh.Signature == IMAGE_NT_SIGNATURE)
		{
			bResult = TRUE;
			// Get the preferred base & size
			pPreferredBase = (PVOID)inh.OptionalHeader.ImageBase;
			dwPreferredSize = inh.OptionalHeader.SizeOfImage;
		}
	}
	CloseHandle(hProcess);
	return bResult;
}

#endif
