#include "pch.h"

const char* ini_path = ".\\CONFIG.ini";
const char* section = "VIDEO";
const char* is_true = "TRUE";
const char* is_false = "FALSE";
char returned_string[16];


const char* hpbar_light_key = "HPBAR_LIGHT";
const char* hpbar_dark_key = "HPBAR_DARK";



DWORD read_ini_retn = 0x406148;
_declspec(naked) void read_ini() {
	_asm {


		pushad
		push ini_path
		push 0x104
		push offset returned_string
		push 0x746CF4
		push hpbar_light_key
		push section
		call edi
		mov eax, offset returned_string
		mov ecx, is_true
		mov eax, [eax]
		mov ecx, [ecx]
		cmp eax, ecx
		sete cl
		mov byte ptr ds : [hpbar_light] , cl
		popad

		pushad
		push ini_path
		push 0x104
		push offset returned_string
		push 0x746CF4
		push hpbar_dark_key
		push section
		call edi
		mov eax, offset returned_string
		mov ecx, is_true
		mov eax, [eax]
		mov ecx, [ecx]
		cmp eax, ecx
		sete cl
		mov byte ptr ds : [hpbar_dark] , cl
		popad


		read_ini_exit :
		push 0x7C0720
			jmp read_ini_retn
	}
}

DWORD open_settings_retn = 0x51AFA1;
_declspec(naked) void open_settings()
{
	_asm
	{
		cmp byte ptr ds : [0x7C0E1C] , 0x0
		setne dl
		mov[esi + 0xD92B], dl

		cmp byte ptr[hpbar_light], 0x0
		setne dl
		mov[esi + 0xD92B + 1496 * 1], dl

		cmp byte ptr[hpbar_dark], 0x0
		setne dl
		mov[esi + 0xD92B + 1496 * 2], dl


		pop esi
		mov ecx, [esp]
		xor ecx, esp
		jmp open_settings_retn
	}
}

DWORD render_settings_retn = 0x51EAB2;
DWORD render_settings_call = 0x551B40;
_declspec(naked) void render_settings()
{
	_asm
	{
		mov ecx, [esi + 0xBF4]
		mov edx, [esi + 0xBF0]
		push ecx
		push edx
		lea ecx, [esi + 0xD888]
		call render_settings_call

		mov ecx, [esi + 0xBF4]
		mov edx, [esi + 0xBF0]
		push ecx
		push edx
		lea ecx, [esi + 0xD888 + 1496 * 1]
		call render_settings_call

		mov ecx, [esi + 0xBF4]
		mov edx, [esi + 0xBF0]
		push ecx
		push edx
		lea ecx, [esi + 0xD888 + 1496 * 2]
		call render_settings_call

		mov ecx, [esi + 0xBF4]
		mov edx, [esi + 0xBF0]
		push ecx
		push edx
		lea ecx, [esi + 0xD888 + 1496 * 3]
		call render_settings_call

		mov ecx, [esi + 0xBF4]
		mov edx, [esi + 0xBF0]
		push ecx
		push edx
		lea ecx, [esi + 0xD888 + 1496 * 4]
		call render_settings_call

		mov ecx, [esi + 0xBF4]
		mov edx, [esi + 0xBF0]
		push ecx
		push edx
		lea ecx, [esi + 0xD888 + 1496 * 5]
		call render_settings_call

		/*
		mov ecx, [esi + 0xBF4]
		mov edx, [esi + 0xBF0]
		push ecx
		push edx
		lea ecx, [esi + 0xD888 + 1496*1]
		call render_settings_call
		*/

		jmp render_settings_retn
	}
}

DWORD click_settings_retn = 0x52114B;
DWORD click_settings_call = 0x550120;
_declspec(naked) void click_settings()
{
	_asm
	{
		mov eax, [esi + 0xBF4]
		mov ecx, [esi + 0xBF0]
		push eax
		push ecx
		lea ecx, [esi + 0xD888]
		call click_settings_call

		mov eax, [esi + 0xBF4]
		mov ecx, [esi + 0xBF0]
		push eax
		push ecx
		lea ecx, [esi + 0xD888 + 1496 * 1]
		call click_settings_call

		mov eax, [esi + 0xBF4]
		mov ecx, [esi + 0xBF0]
		push eax
		push ecx
		lea ecx, [esi + 0xD888 + 1496 * 2]
		call click_settings_call

		mov eax, [esi + 0xBF4]
		mov ecx, [esi + 0xBF0]
		push eax
		push ecx
		lea ecx, [esi + 0xD888 + 1496 * 3]
		call click_settings_call

		mov eax, [esi + 0xBF4]
		mov ecx, [esi + 0xBF0]
		push eax
		push ecx
		lea ecx, [esi + 0xD888 + 1496 * 4]
		call click_settings_call

		mov eax, [esi + 0xBF4]
		mov ecx, [esi + 0xBF0]
		push eax
		push ecx
		lea ecx, [esi + 0xD888 + 1496 * 5]
		call click_settings_call

		/*
		mov eax, [esi + 0xBF4]
		mov ecx, [esi + 0xBF0]
		push eax
		push ecx
		lea ecx, [esi + 0xD888 + 1496*1]
		call click_settings_call
		*/

		mov eax, [esi + 0xBF4]
		jmp click_settings_retn
	}
}

DWORD click_position_settings_retn = 0x51E29E;
DWORD click_position_settings_call = 0x54FF70;
_declspec(naked) void click_position_settings()
{
	_asm
	{
	
		// Light HP Bar
		push 428 // Position Y
		push 35  // Position X
		lea ecx, [esi + 0xD888 + 1496 * 1]
		call click_position_settings_call

		// Dark HP Bar
		push 428 // Position Y
		push 156  // Position X
		lea ecx, [esi + 0xD888 + 1496 * 2]
		call click_position_settings_call



		jmp click_position_settings_retn
	}
}

DWORD save_settings_retn = 0x51B2F6;
_declspec(naked) void save_settings()
{
	_asm
	{
		mov edx, [0x7C0E14]
		mov[edx], ecx

		cmp[esi + 0xD92B], bl
		sete cl
		mov byte ptr ds : [0x7C0E1C] , cl

		cmp[esi + 0xD92B + 1496 * 1], bl
		sete cl
		mov[hpbar_light], cl

		cmp[esi + 0xD92B + 1496 * 2], bl
		sete cl
		mov[hpbar_dark], cl


			pushad
			cmp byte ptr[hpbar_light], 0x0
			push ini_path
			mov esi, [0x7462EC]
			mov esi, [esi]
			je hpbar_light_disabled
			push is_true
			push hpbar_light_key
			push section
			jmp hpbar_light_exit
			hpbar_light_disabled :
		push is_false
			push hpbar_light_key
			push section
			hpbar_light_exit :
		call esi
			popad

			pushad
			cmp byte ptr[hpbar_dark], 0x0
			push ini_path
			mov esi, [0x7462EC]
			mov esi, [esi]
			je hpbar_dark_disabled
			push is_true
			push hpbar_dark_key
			push section
			jmp hpbar_dark_exit
			hpbar_dark_disabled :
		push is_false
			push hpbar_dark_key
			push section
			hpbar_dark_exit :
		call esi
			popad


			xor edx, edx
			jmp save_settings_retn
	}
}

void SETTINGS() {
	Hook((LPVOID)0x406143, read_ini, 5);
	Hook((LPVOID)0x51AF9B, open_settings, 6);
	Hook((LPVOID)0x51EA80, render_settings, 5);
	Hook((LPVOID)0x521145, click_settings, 6);
	Hook((LPVOID)0x51E277, click_position_settings, 5);
	Hook((LPVOID)0x51B2F0, save_settings, 6);
	Nop((LPVOID*)0x52230E, 6); // Background movable

}
