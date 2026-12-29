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

#pragma once

/// Enumerates processes in a system.
class CEnumProcess
{
public:
	/// Stores process information.
	struct CProcessEntry
	{
		/// Process name (file name of main module).
		TCHAR m_szProcessName[MAX_PATH];
		/// Process ID.
		DWORD m_dwProcessID;
		/// Initialize the object.
		CProcessEntry(void);
	};

	/// Stores thread information.
	struct CThreadEntry
	{
		/// Thread ID.
		DWORD m_dwThreadID;
		/// Initialize the object.
		CThreadEntry(void);
	};

	/// Stores module information.
	struct CModuleEntry
	{
		/// Module file name.
		TCHAR m_szModuleName[MAX_PATH];
		/// Module base address.
		PVOID m_pLoadBase;
		/// Module size.
		DWORD m_dwModuleSize;
#ifdef READ_IMAGEHEADER
		/// Preferred base address.
		PVOID m_pPreferredBase;
		/// Preferred module size.
		DWORD m_dwPreferredSize;
#endif
		/// Initialize the object.
		CModuleEntry(void);
	};

	/// Initialize the object.
	CEnumProcess(void);
	/// Destroy the object.
	~CEnumProcess(void);
	/// Free used memory.
	void Close(void);

	/// Get first module for the process. Should obviously be called before GetModuleNext().
	BOOL GetModuleFirst(DWORD dwProcessID, CModuleEntry& rEntry);
	/// Get next module for the process.
	BOOL GetModuleNext(DWORD dwProcessID, CModuleEntry& rEntry);
	/// Get first thread for the process.
	BOOL GetThreadFirst(DWORD dwProcessID, CThreadEntry& rEntry);
	/// Get next thread for the process.
	BOOL GetThreadNext(DWORD dwProcessID, CThreadEntry& rEntry);
	/// Retrieves current process information.
	BOOL GetCurrentProcess(CProcessEntry& rEntry);
	/// Retrieves the first process in the enumeration. Should obviously be called before GetProcessNext().
	BOOL GetProcessFirst(CProcessEntry& rEntry);
	/// Returns the following process.
	BOOL GetProcessNext(CProcessEntry& rEntry);

private:
	/// Protects object from being accidentally copied.
	CEnumProcess(const CEnumProcess& rEnumProcess);
	/// Protects object from being accidentally copied.
	CEnumProcess& operator=(const CEnumProcess& rEnumProcess);

#ifdef READ_IMAGEHEADER
	/// Get preferred base address of the module.
	BOOL GetPreferredModuleLocation(DWORD dwProcessID, PVOID pModBase, PVOID& pPreferredBase, DWORD& dwPreferredSize);
#endif

	/// Process snapshot handles.
	HANDLE m_hProcessSnap;
	/// Module snapshot handles.
	HANDLE m_hModuleSnap;
	/// Thread snapshot handles.
	HANDLE m_hThreadSnap;
	/// Process information.
	PROCESSENTRY32 m_pe;
	/// Module information.
	MODULEENTRY32 m_me;
	/// Thread information.
	THREADENTRY32 m_te;
};

inline CEnumProcess::CThreadEntry::CThreadEntry(void)
{
	m_dwThreadID = 0;
}
