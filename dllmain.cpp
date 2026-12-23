#include "pch.h"

// forwarding
#include "winmm_forwards.h"

//stl
#include <print>
#include <filesystem>

namespace fs = std::filesystem;

DWORD WINAPI load_plugins(LPVOID lpParam) {
    auto handle = GetModuleHandleW(nullptr);
    wchar_t buffer[MAX_PATH];
    GetModuleFileNameW(handle, buffer, MAX_PATH);

    fs::path root = buffer;
    auto plugin_folder = root.parent_path() / "plugins";

    // ugly
    if (_wcsicmp(root.filename().c_str(), L"PlayRDR2.exe") == 0) return 0;

#ifndef NDEBUG
    MessageBoxW(nullptr, buffer, L"loaded into", MB_OK | MB_TOPMOST);
#endif

    //TODO: write to a log file in temp dir

    if (fs::exists(plugin_folder)) {
        for (const auto& item : fs::directory_iterator(plugin_folder, fs::directory_options::skip_permission_denied)) {
            if (!fs::is_regular_file(item)) continue;
            
            auto ext = item.path().extension();
            if (ext != ".asi") continue;

            auto load_res = LoadLibraryW(item.path().c_str());
            if (load_res == nullptr) {
                auto load_err = std::format(L"error {}", GetLastError());
                MessageBoxW(nullptr, load_err.c_str(), L"plugin failed to load!", MB_OK);
                //std::println(stderr, "{}", ); //yuck
            }
        }
    }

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
        CreateThread(nullptr, 0, load_plugins, hModule, 0, nullptr);
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}