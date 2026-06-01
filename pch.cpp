#include "pch.h"

BOOL Hook(LPVOID lpAddress, LPVOID lpfn, INT nSize) {
	if (nSize < 5) {
		return FALSE;
	}

	DWORD lpflOldProtect;
	if (!VirtualProtect(lpAddress, nSize, PAGE_EXECUTE_READWRITE, &lpflOldProtect)) {
		return FALSE;
	}

	memset(lpAddress, 0x90, nSize);
	DWORD dwAddress = ((DWORD)lpfn - (DWORD)lpAddress) - 5;
	*(PBYTE)lpAddress = 0xE9;
	*(PDWORD)((DWORD)lpAddress + 1) = dwAddress;

	DWORD flNewProtect = lpflOldProtect;
	VirtualProtect(lpAddress, nSize, flNewProtect, &lpflOldProtect);
	return TRUE;
}

BOOL Write(LPVOID lpAddress, LPVOID lpfn, INT nSize) {
	DWORD dwOldProtect;
	VirtualProtect(lpAddress, nSize, PAGE_READWRITE, &dwOldProtect);
	WriteProcessMemory(GetCurrentProcess(), lpAddress, lpfn, nSize, NULL);
	VirtualProtect(lpAddress, nSize, dwOldProtect, &dwOldProtect);
	return TRUE;
}

void Nop(LPVOID lpAddress, INT nSize) {
	DWORD d, ds;
	VirtualProtect(lpAddress, nSize, PAGE_EXECUTE_READWRITE, &d);
	memset(lpAddress, 0x90, nSize); VirtualProtect(lpAddress, nSize, d, &ds);
}

BOOL Jump(LPVOID lpAddress, INT lpfn, INT nSize) {
	if (nSize < 5) {
		return FALSE;
	}

	DWORD lpflOldProtect;
	if (!VirtualProtect(lpAddress, nSize, PAGE_EXECUTE_READWRITE, &lpflOldProtect)) {
		return FALSE;
	}

	memset(lpAddress, 0x90, nSize);
	DWORD dwAddress = ((DWORD)lpfn - (DWORD)lpAddress) - 5;
	*(PBYTE)lpAddress = 0xE9;
	*(PDWORD)((DWORD)lpAddress + 1) = dwAddress;

	DWORD flNewProtect = lpflOldProtect;
	VirtualProtect(lpAddress, nSize, flNewProtect, &lpflOldProtect);
	return TRUE;
}

void CloseProcess()
{
	TerminateProcess(GetCurrentProcess(), 0);
	exit(0);
}
