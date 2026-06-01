#include "pch.h"

double title_render_value = 1;
DWORD hp_percentage = 0;
bool hpbar_dark;
bool hpbar_light;

DWORD hp_bar_retn = 0x453BAA;
DWORD hp_bar_display = 0x57C000;
 _declspec(naked) void hp_bar() {
	_asm {
		cmp dword ptr [esp + 0x124], 0x900000
		jb render_anything
		cmp byte ptr[hpbar_light], 0x1
		je light_render
		cmp byte ptr[hpbar_dark], 0x1
		je dark_render

		hp_bar_exit :
		render_anything :
		cmp dword ptr ds:[0x913464], 0x2
		jmp hp_bar_retn

		light_render :
		cmp byte ptr[esi + 0x2B7], 0x0
		je render_hpbar_tga
		dark_render :
		cmp byte ptr[hpbar_dark], 0x1
		jne hp_bar_exit
		cmp byte ptr[esi + 0x2B7], 0x1
		je render_hpbar_tga
		jmp hp_bar_exit

		render_hpbar_tga :
		cmp dword ptr ds : [esi + 0x15C], 0x00 // Current HP
		je hp_bar_exit

		sub dword ptr ds : [esp + 0x10] , 0x6
		fld dword ptr ds : [esp + 0x1C]
		push eax
		push ecx
		fstp dword ptr ds : [esp]
		fld dword ptr ds : [esp + 0x20]
		mov eax, 0x748498
		fld qword ptr ss : [eax]
		fsub st(1), st(0)
		fxch st(1)
		call set_tga_position
		fild dword ptr ds : [esi + 0x318]
		fisub dword ptr ds : [esi + 0x318]
		push eax
		fadd dword ptr ds : [esp + 0x20]
		fiadd [esp + 0x1C]
		faddp st(1),st
		mov eax, 0x748428
		fsub qword ptr ss : [eax]
		call set_tga_position
		sub eax, 0x1C
		mov ecx, [esp + 0x2C]
		push eax
		call render_hpbar_bg

		fld dword ptr ds : [esp + 0x1C]
		push eax
		push ecx
		fstp dword ptr ds : [esp]
		fld dword ptr ds : [esp + 0x20]
		mov eax, 0x748498
		fld qword ptr ss : [eax]
		fsub st(1), st(0)
		fxch st(1)
		call set_tga_position
		fild dword ptr ds : [esi + 0x318]
		fisub[esi + 0x318]
		push eax
		fadd dword ptr ds : [esp + 0x20]
		fiadd [esp + 0x1C]
		faddp st(1), st
		mov eax, 0x748428
		fsub qword ptr ss : [eax]
		call set_tga_position
		sub eax, 0x1C
		mov ecx, [esp + 0x2C]
		push eax
		call render_hpbar
		add dword ptr ds : [esp + 0x10] , 0x6
		jmp hp_bar_exit

		render_hpbar_bg :
		sub esp, 0x8
		fldz
		push ebx
		push esi
		fstp dword ptr ds : [esp + 0x8]
		mov esi, ecx
		mov ecx, [esp + 0x20]
		xor bl, bl
		mov eax, 0x1E
		lea ebx, [ebx]
		cmp ecx, [eax * 4 + 0x7AEE08]
		sub eax, 0x01
		cmp eax, 0x0F
		mov bl, al
		mov eax, dword ptr ds : [0x022B69A8]
		mov ecx, [eax]
		mov edx, [ecx + 0x114]
		push 0x2
		push 0x5
		push 0x0
		push eax
		call edx
		mov eax, dword ptr ds : [0x022B69A8]
		mov ecx, [eax]
		mov edx, [ecx + 0x114]
		push 0x2
		push 0x6
		push 0x0
		push eax
		call edx
		movzx eax, bl
		mov[esp + 0x0C], eax
		inc eax
		mov[esp + 0x20], eax
		sub esp, 0x10
		mov eax, [esp + 0x28]
		fild dword ptr ds : [esp + 0x30]
		fld qword ptr ss : [title_render_value]
		fmul st(1), st(0)
		fxch st(1)
		fstp dword ptr ds : [esp + 0x30]
		fld dword ptr ds : [esp + 0x30]
		fstp dword ptr ds : [esp + 0x0C]
		fimul[esp + 0x1C]
		fstp dword ptr ds : [esp + 0x30]
		fld dword ptr ds : [esp + 0x30]
		fstp dword ptr ds : [esp + 0x08]
		fld dword ptr ds : [esp + 0x18]
		fld qword ptr ss : [title_render_value]
		fadd st(0), st(1)
		fstp dword ptr ds : [esp + 0x30]
		fld dword ptr ds : [esp + 0x30]
		fstp dword ptr ds : [esp + 0x04]
		fadd qword ptr ss : [0x746D10]
		fstp dword ptr ds : [esp + 0x30]
		fld dword ptr ds : [esp + 0x30]
		fstp dword ptr ds : [esp]
		push 0x08
		fld dword ptr ds : [esp + 0x30]
		push 0x64
		push ecx
		mov ecx, [esp + 0x30]
		fstp dword ptr ds : [esp]
		add ecx, 0x2
		add eax, 0x12
		push eax
		push ecx
		push -0x1
		mov ecx, offset alloc_new_tga_13
		call hp_bar_display
		pop esi
		pop ebx
		add esp, 0x8
		ret 0x10


		render_hpbar :
		pushad
		pushfd
		mov eax, [esi + 0x15C]
		mov ebx, [esi + 0x158]
		sub eax, ebx
		imul eax, eax, 0x64
		cdq
		mov ebx, [esi + 0x15C]
		idiv ebx
		mov ebx, 0x64
		sub ebx, eax
		mov eax, ebx
		mov[hp_percentage], eax
		popfd
		popad

		sub esp, 0x8
		fldz
		push ebx
		push esi
		fstp dword ptr ds : [esp + 0x8]
		mov esi, ecx
		mov ecx, [esp + 0x20]
		xor bl, bl
		mov eax, 0x1E
		lea ebx, [ebx]
		cmp ecx, [eax * 0x4 + 0x7AEE08]
		sub eax, 0x1
		cmp eax, 0xF
		mov bl, al
		mov eax, dword ptr ds : [0x022B69A8]
		mov ecx, [eax]
		mov edx, [ecx + 0x114]
		push 0x2
		push 0x5
		push 0x0
		push eax
		call edx
		mov eax, dword ptr ds : [0x022B69A8]
		mov ecx, [eax]
		mov edx, [ecx + 0x114]
		push 0x2
		push 0x6
		push 0x0
		push eax
		call edx
		movzx eax, bl
		mov eax, 0x1
		mov[esp + 0x0C], eax
		add eax, 0x01
		mov[esp + 0x20], eax
		sub esp, 0x10
		mov eax, [esp + 0x28]
		fild dword ptr ds : [esp + 0x30]
		fld qword ptr ss : [title_render_value]
		fmul st(1), st(0)
		fxch st(1)
		fstp dword ptr ds : [esp + 0x30]
		fld dword ptr ds : [esp + 0x30]
		fstp dword ptr ds : [esp + 0x0C]
		fimul[esp + 0x1C]
		fstp dword ptr ds : [esp + 0x30]
		fld dword ptr ds : [esp + 0x30]
		fstp dword ptr ds : [esp + 0x08]
		fld dword ptr ds : [esp + 0x18]
		fld qword ptr ss : [title_render_value]
		fadd st(0), st(1)
		fstp dword ptr ds : [esp + 0x30]
		fld dword ptr ds : [esp + 0x30]
		fstp dword ptr ds : [esp + 0x04]
		fadd qword ptr ss : [0x746D10]
		fstp dword ptr ds : [esp + 0x30]
		fld dword ptr ds : [esp + 0x30]
		fstp dword ptr ds : [esp]
		push ebx
		mov ebx, [hp_percentage]
		mov[esp + 0x04], ebx
		pop ebx
		mov byte ptr[esp + 0x4], 0x0
		push 0x8
		fld dword ptr ds : [esp + 0x30]
		push [hp_percentage]
		push ecx
		mov ecx, [esp + 0x30]
		fstp dword ptr ds : [esp]
		add ecx, 0x3
		add eax, 0x13
		push eax
		push ecx
		push -0x01
		mov ecx, offset alloc_new_tga_12
		call hp_bar_display
		pop esi
		pop ebx
		add esp, 0x08
		ret 0x10

	}
}


double title_1_pos[2] = { 10,50 };
DWORD title_retn = 0x453CD4;
_declspec(naked) void title()
{
	_asm {
		cmp byte ptr ds : [esi + 0x1B9 + 0x0] , 1
		je title_1		

		title_exit :
		cmp dword ptr ds : [esi + 0x334] , 01
		jmp title_retn


		title_1 :
		fld dword ptr[esp + 0x1C]
		push ecx
		fstp dword ptr[esp]
		fld dword ptr[esp + 0x1C]
		fsub qword ptr[title_1_pos+8]
		call set_tga_position
		fld dword ptr[esp + 0x18]
		fisub[esi + 0x318]
		push eax
		fiadd[esp + 0x18]
		fsub qword ptr[title_render_value]
		fsub qword ptr[title_1_pos]
		call set_tga_position
		mov ecx, offset alloc_new_tga_1
		push eax
		call render_tga_around_character
		jmp title_exit
	}
}

void CHARACTER_RENDER() {
	Hook((LPVOID)0x453BA3, hp_bar, 7);
	//Hook((LPVOID)0x453CCD, title, 7);
}