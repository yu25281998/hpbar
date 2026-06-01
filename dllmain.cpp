#include "pch.h"


extern  "C"  _declspec(dllexport) void _cdecl Main()
{
    //NETWORK();
    //WINDOW();
    //FIX();
    //LOADING();
   // MONSTER();
    //BUTTONS();
    //EP4_INTERFACE();
    SETTINGS();
    //CUSTOMIZE();
    //ELEMENT();
    LOAD();
    CHARACTER_RENDER();
    //RAID();
    //MOUNT();
    NAME();
    //SAH();
    //FONT();
    //COOLDOWN();
    //STAT();
    //DoudbleDamageFix();
    //DisguiseRangerSin();
}

BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        Main();
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

