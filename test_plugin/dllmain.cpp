// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"

DWORD WINAPI InitThread(LPVOID lpParam) {
    MessageBoxW(nullptr, L"hmmmm burger", L"hello", MB_OK | MB_TOPMOST);
    return 0;
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        CreateThread(nullptr, 0, InitThread, hModule, 0, nullptr);
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

