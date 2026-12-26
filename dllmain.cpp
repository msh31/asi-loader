#include "pch.h"

// forwarding
#include "winmm_forwards.h"

//stl
#include <print>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

//TODO LIST
//
// - Add date and time in front of every log
// - Improved blacklist, instead of the shitty workaround with wcsicmp like PlayRDR2.exe

DWORD WINAPI load_plugins(LPVOID lpParam) {
    auto handle = GetModuleHandleW(nullptr);
    wchar_t buffer[MAX_PATH];
    GetModuleFileNameW(handle, buffer, MAX_PATH);

    fs::path root = buffer;
    auto plugin_folder = root.parent_path() / "plugins";
    auto log_path = root.parent_path() / "asi_loader.log";

    // ugly
    if (_wcsicmp(root.filename().c_str(), L"PlayRDR2.exe") == 0) return 0;

    std::wofstream log_file(log_path);
    if (!log_file.is_open()) {
        MessageBoxW(nullptr, L"Failed to open log file for writing!", L"ASI loader", MB_OK | MB_TOPMOST);
        //allow continue for now
    }

    log_file << L"=============\nASI LOADER 0.1.0\n=============\n\n";
    log_file << L"[?] Loaded into " << buffer << "\n";

    if (fs::exists(plugin_folder)) {
        if (fs::is_empty(plugin_folder)) {
            log_file << L"[?] No plugins were found!\n";
            return 0;
        }

        for (const auto& item : fs::directory_iterator(plugin_folder, fs::directory_options::skip_permission_denied)) {
            if (!fs::is_regular_file(item)) continue;
            
            auto ext = item.path().extension();
            if (ext != ".asi") continue;

            auto asi_mod_name = item.path().c_str();
            log_file << L"[?] Attempting to load '" << asi_mod_name << L"'.." << std::endl; //flush le toilette
            auto load_res = LoadLibraryW(asi_mod_name);
            if (load_res == nullptr) {
                auto load_err = std::format(L"error {}", GetLastError());
                auto err = std::format(L"[-] Failed to load '{}' with {}!\n", asi_mod_name, load_err.c_str());
                log_file << err;
            }
            log_file << L"[+] " << asi_mod_name << L"was successfully loaded!\n";
        }
    }
    else {
        log_file << L"[?] plugins folder is missing!\n";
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