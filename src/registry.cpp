#include "registry.h"
#include <windows.h>

namespace setup_runner::registry {

    static bool set_dword_value(HKEY root, const wchar_t* subkey, const wchar_t* name, DWORD value) { // [ADD]
        HKEY hKey = nullptr;
        LONG ret = ::RegCreateKeyExW(
            root,
            subkey,
            0,
            nullptr,
            REG_OPTION_NON_VOLATILE,
            KEY_SET_VALUE,
            nullptr,
            &hKey,
            nullptr
        );
        if (ret != ERROR_SUCCESS) return false;

        ret = ::RegSetValueExW(
            hKey,
            name,
            0,
            REG_DWORD,
            reinterpret_cast<const BYTE*>(&value),
            sizeof(value)
        );
        ::RegCloseKey(hKey);
        return (ret == ERROR_SUCCESS);
    }

    bool set_proxy_settings_per_user_to_1() {
        const wchar_t* subkey =
            L"SOFTWARE\\Policies\\Microsoft\\Windows\\CurrentVersion\\Internet Settings";
        return set_dword_value(HKEY_LOCAL_MACHINE, subkey, L"ProxySettingsPerUser", 1);
    }

    // 追加: 拡張子表示 (HideFileExt=0) [ADD]
    bool set_hide_file_ext_to_0() { // [ADD]
        const wchar_t* subkey =
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";
        return set_dword_value(HKEY_CURRENT_USER, subkey, L"HideFileExt", 0);
    }

    // 追加: 隠しファイル表示 (Hidden=1) [ADD]
    bool set_hidden_files_visible_to_1() { // [ADD]
        const wchar_t* subkey =
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";
        return set_dword_value(HKEY_CURRENT_USER, subkey, L"Hidden", 1);
    }

} // namespace setup_runner::registry
