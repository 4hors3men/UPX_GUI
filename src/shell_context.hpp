#pragma once
#include <windows.h>
#include <shellapi.h>
#include <string>
#include <vector>
#include <filesystem>
#include "i18n.hpp"

namespace shellctx {
namespace fs = std::filesystem;

enum class Mode { None = 0, Add = 1, Compress = 2, Decompress = 3 };

struct LaunchRequest {
    Mode mode = Mode::None;
    std::vector<fs::path> files;
};

constexpr const wchar_t* kExtensions[] = {
    L".exe", L".dll", L".sys", L".ocx", L".cpl", L".scr", L".com", L".acm", L".ax"
};

inline LaunchRequest parseCommandLine() {
    LaunchRequest req;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return req;
    for (int i = 1; i < argc; ++i) {
        std::wstring arg = argv[i];
        if (arg == L"--ctx-add") req.mode = Mode::Add;
        else if (arg == L"--ctx-compress") req.mode = Mode::Compress;
        else if (arg == L"--ctx-decompress") req.mode = Mode::Decompress;
        else if (!arg.empty() && arg[0] != L'-') req.files.emplace_back(arg);
    }
    LocalFree(argv);
    return req;
}

inline bool setRegString(HKEY root, const std::wstring& subkey, const wchar_t* valueName, const std::wstring& data) {
    HKEY key = nullptr;
    if (RegCreateKeyExW(root, subkey.c_str(), 0, nullptr, 0, KEY_WRITE, nullptr, &key, nullptr) != ERROR_SUCCESS)
        return false;
    DWORD bytes = static_cast<DWORD>((data.size() + 1) * sizeof(wchar_t));
    bool ok = RegSetValueExW(key, valueName, 0, REG_SZ, reinterpret_cast<const BYTE*>(data.c_str()), bytes) == ERROR_SUCCESS;
    RegCloseKey(key);
    return ok;
}

inline bool install(const fs::path& exePath) {
    std::wstring exe = L"\"" + exePath.wstring() + L"\"";
    bool allOk = true;

    for (const wchar_t* ext : kExtensions) {
        std::wstring base = std::wstring(L"Software\\Classes\\SystemFileAssociations\\") + ext + L"\\shell\\UPXGUI";
        RegDeleteTreeW(HKEY_CURRENT_USER, base.c_str());

        allOk &= setRegString(HKEY_CURRENT_USER, base, L"MUIVerb", L"UPX GUI");
        allOk &= setRegString(HKEY_CURRENT_USER, base, L"Icon", exe + L",0");
        allOk &= setRegString(HKEY_CURRENT_USER, base, L"SubCommands", L"");

        // 1. Adicionar à lista
        std::wstring cmdAdd = base + L"\\shell\\01_add";
        allOk &= setRegString(HKEY_CURRENT_USER, cmdAdd, L"MUIVerb", i18n::tr(L"Adicionar à lista"));
        allOk &= setRegString(HKEY_CURRENT_USER, cmdAdd, L"Icon", exe + L",0");
        allOk &= setRegString(HKEY_CURRENT_USER, cmdAdd + L"\\command", nullptr, exe + L" --ctx-add \"%1\"");

        // 2. Comprimir
        std::wstring cmdComp = base + L"\\shell\\02_compress";
        allOk &= setRegString(HKEY_CURRENT_USER, cmdComp, L"MUIVerb", i18n::tr(L"Comprimir"));
        allOk &= setRegString(HKEY_CURRENT_USER, cmdComp, L"Icon", exe + L",0");
        allOk &= setRegString(HKEY_CURRENT_USER, cmdComp + L"\\command", nullptr, exe + L" --ctx-compress \"%1\"");

        // 3. Descomprimir
        std::wstring cmdDecomp = base + L"\\shell\\03_decompress";
        allOk &= setRegString(HKEY_CURRENT_USER, cmdDecomp, L"MUIVerb", i18n::tr(L"Descomprimir"));
        allOk &= setRegString(HKEY_CURRENT_USER, cmdDecomp, L"Icon", exe + L",0");
        allOk &= setRegString(HKEY_CURRENT_USER, cmdDecomp + L"\\command", nullptr, exe + L" --ctx-decompress \"%1\"");
    }
    return allOk;
}

inline bool isInstalled() {
    for (const wchar_t* ext : kExtensions) {
        std::wstring base = std::wstring(L"Software\\Classes\\SystemFileAssociations\\") + ext + L"\\shell\\UPXGUI";
        HKEY key = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, base.c_str(), 0, KEY_READ, &key) == ERROR_SUCCESS) {
            RegCloseKey(key);
            return true;
        }
    }
    return false;
}

inline void uninstall() {
    for (const wchar_t* ext : kExtensions) {
        std::wstring base = std::wstring(L"Software\\Classes\\SystemFileAssociations\\") + ext + L"\\shell\\UPXGUI";
        RegDeleteTreeW(HKEY_CURRENT_USER, base.c_str());
    }
}
} // namespace shellctx
