#include "pch.h"

char data_key[4] = "fff";

DWORD sah_protect_retn = 0x40E0C4;
_declspec(naked) void sah_protect()
{
	_asm
	{
		pushad
		mov esi, [esp + 0x24]
		mov ebx, [esi]
		sub ebx, 1071
		xor ebx, 116
		xor ebx, 19
		xor ebx, 27
		xor ebx, 46
		xor ebx, 64
		xor ebx, 97
		xor ebx, 103
		xor ebx, 21
		mov[esi], ebx
		popad
		add esp, 0xC
		cmp dword ptr[esp + 0x14], ebx
		jmp sah_protect_retn
	}
}

void SAH() {
	Write((LPVOID)0x748010, data_key, 3);
	Hook((LPVOID)0x40E0BD, sah_protect, 7);
}