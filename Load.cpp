#include "pch.h"

const char* interface_data_path = "data/interface";
const char* icon_data_path = "data/interface/icon";
const char* effect_data_path = "data/interface/icon";
auto new_tga_1 = "battleground_button.tga";

auto new_tga_12 = "hpbar.tga";
auto new_tga_13 = "hpbar_bg.tga";


auto icon_wing_dds = "icon_wing.dds";
auto new_dds_1 = "icon_slot_17.dds";
auto new_eft_1 = "new_effect_1.EFT";


char alloc_new_tga_1[16];

char alloc_new_tga_12[16];
char alloc_new_tga_13[16];


char alloc_new_dds_1[16];


DWORD load_tga_retn = 0x532078;
_declspec(naked) void load_tga()
{
	_asm
	{
		push 64
		push 256
		push new_tga_1
		push interface_data_path
		mov ecx, offset alloc_new_tga_1
		call load_interface_elements

		
		push 8
		push 128
		push new_tga_12
		push interface_data_path
		mov ecx, offset alloc_new_tga_12
		call load_interface_elements

		push 8
		push 128
		push new_tga_13
		push interface_data_path
		mov ecx, offset alloc_new_tga_13
		call load_interface_elements

		mov eax, [esi]
		mov edx, [eax + 0xC]
		jmp load_tga_retn
	}
}


DWORD load_dds_retn = 0x59F0D9;
DWORD load_dds_jump = 0x4B4F19;
 _declspec(naked) void load_dds()
{
	_asm
	{
		cmp dword ptr ds: [0x90CA1C], 0x0
		jne load_slot_17_dds
		push 512
		push 512
		push icon_wing_dds
		push icon_data_path
		mov ecx, 0x90CA1C
		call load_interface_elements

		load_slot_17_dds :
		cmp dword ptr [alloc_new_dds_1], 00
		jne load_dds_exit
		push 512
		push 512
		push new_dds_1
		push icon_data_path
		mov ecx, offset alloc_new_dds_1
		call load_interface_elements

		load_dds_exit:
		jmp load_dds_jump
	}
}

 DWORD load_eft_retn = 0x42BDAF;
 DWORD load_eft_jump = 0x42BC77;
 DWORD load_eft_call = 0x58C460;
 _declspec(naked) void load_eft()
{
	_asm
	{
		push new_eft_1
		push effect_data_path
		mov ecx, 0x22CB704
		call load_eft_call
		test eax, eax
		je load_eft_exit

		push 0x749E74
		jmp load_eft_retn

		load_eft_exit:
		jmp load_eft_jump
	}
}

void LOAD() {
	Hook((LPVOID)0x532073, load_tga, 5);
	Hook((LPVOID)0x4B4EF2, load_dds, 7);
	Hook((LPVOID)0x42BDAA, load_eft, 5);
}
