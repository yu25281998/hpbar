#include "pch.h"

DWORD set_tga_position = 0x631BE0;
DWORD render_tga = 0x57B990;
DWORD send_packet = 0x5EA9A0;
DWORD render_text_with_stroke = 0x573AC0;
DWORD load_interface_elements = 0x57B560;
DWORD render_chat_message = 0x4231A0;
DWORD get_player = 0x452B10;
DWORD compare_string = 0x632D07;
DWORD digit_scanner = 0x6312AD;
DWORD color_backgroud_render = 0x4B6180;
DWORD skill_icon_render = 0x4B57B0;
DWORD item_icon_render = 0x4B7240;
DWORD render_tga_around_character = 0x57B680;

const char* error_message = "Shaiyajobz!";
const char* invalid_ip = "You cannot use this dll!";
const char* security_validation_failed = "Security validation failed.";

DWORD white_color = 0xFFFFFFFF;
DWORD light_blue_color = 0xFF00FFFF;
DWORD dark_blue_color = 0xFF0000FF;
DWORD green_color = 0xFF00FF00;
DWORD yellow_color = 0xFFFFFF00;
DWORD orange_color = 0xFFFF8000;
DWORD red_color = 0xFFFF0000;
DWORD pink_color = 0xFFFF00FF;
DWORD grey_color = 0xFF808080;


 _declspec(naked) void write_client_chat_text()
{
	_asm
	{
		push ebp
		mov ebp, esp

		mov esi, [ebp + 0x8]
		mov edx, [ebp + 0xC]

		push 0x0
		push edx
		push esi
		call render_chat_message
		add esp,12

		mov esp, ebp
		pop ebp
		retn 8
	}
}

  _declspec(naked) void exit_with_message()
{
	_asm
	{
		push ebp
		mov ebp, esp

		mov ecx, [ebp + 0x8]

		push 16
		push error_message
		push ecx
		push 0
		call dword ptr ds : [0x7463FC]

		mov edx, dword ptr ds : [0x7C139C]
		push 0
		push 0
		push 16
		push edx
		call dword ptr ds : [0x746400] 

		mov esp, ebp
		pop ebp
		retn 4
	}
}