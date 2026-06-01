#pragma once
#include <windows.h>
#include <stdio.h>
#include <string>
#include <array>
#include <vector>
#include <time.h>
#include <chrono>
#include "obfuscate.h"

//#include "discord/include/discord_register.h"
//#include "discord/include/discord_rpc.h"

BOOL Hook(LPVOID lpAddress, LPVOID lpfn, INT nSize);
BOOL Write(LPVOID lpAddress, LPVOID lpfn, INT nSize);
BOOL Jump(LPVOID lpAddress, INT lpfn, INT nSize);
void Nop(LPVOID lpAddress, INT nSize);
void CloseProcess();


//void NETWORK();
//void WINDOW();
//void FIX();
//void LOADING();
//void MONSTER();
//void EP4_INTERFACE();
//void BUTTONS();
void SETTINGS();
//void CUSTOMIZE();
//void ELEMENT();
void LOAD();
void CHARACTER_RENDER();
//void RAID();
//void MOUNT();
void NAME();
//void SAH();
//void FONT();
//void COOLDOWN();
//void STAT();
//void DoudbleDamageFix();
//void DisguiseRangerSin();

extern DWORD render_text_with_stroke;
extern DWORD set_tga_position;
extern DWORD render_tga;
extern DWORD send_packet;
extern DWORD load_interface_elements;
extern DWORD get_player;
extern DWORD compare_string;
extern DWORD digit_scanner;
extern DWORD color_backgroud_render;
extern DWORD skill_icon_render;
extern DWORD item_icon_render;
extern DWORD render_tga_around_character;

extern const char* interface_data_path;
extern const char* ini_path;
extern const char* section;
extern const char* is_true;
extern const char* is_false;
extern const char* login_ip_addr;
extern const char* invalid_ip;
extern const char* security_validation_failed;
extern const char* error_message;
extern const char* pet_key;
extern const char* wing_key;
extern const char* costume_key;

extern bool costume_toggle;
extern bool pet_toggle;
extern bool wing_toggle;
extern bool cam_limit_toggle;
extern bool fps_boost_toggle;
extern bool effect_toggle;
extern bool hpbar_dark;
extern bool hpbar_light;

extern UINT8 tp_packet[4];
extern char returned_string[16];
extern char alloc_new_tga_1[16];

extern char alloc_new_tga_12[16];
extern char alloc_new_tga_13[16];


extern char alloc_new_dds_1[16];

extern const char* map_name(int map_id);
void write_client_chat_text();
void exit_with_message();

extern DWORD white_color;
extern DWORD light_blue_color;
extern DWORD dark_blue_color;
extern DWORD green_color;
extern DWORD yellow_color;
extern DWORD orange_color;
extern DWORD red_color;
extern DWORD pink_color;
extern DWORD grey_color;