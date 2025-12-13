// src/registry.cpp
#include "registry.h"
#include <windows.h>



namespace setup_runner::registry
{
    /*
    DWORD をレジストリへ記述する共通関数

    root:   レジストリエディタの root (HKEY_CURRENT_USER)
    subkey: root 以下のパス
    name:   値の名前
    value:  値の中身
    */
    static bool set_dword_value(HKEY root, const wchar_t* subkey, const wchar_t* name, DWORD value)
    {
        HKEY hKey = nullptr;



        /*
        root + subkey のキーを開く (無ければ作る)
        成功したら handle を取得し、hKey に代入
        */
        LONG ret = ::RegCreateKeyExW
        (
            root,
            subkey,
            0,
            nullptr,
            REG_OPTION_NON_VOLATILE,    // 再起動しても残る設定
            KEY_SET_VALUE,              // 「値を書ける権限」だけを取得
            nullptr,
            &hKey,
            nullptr
        );



        // RegCreateKeyExW() 自体が失敗したら中断
        if (ret != ERROR_SUCCESS)
            return false;



        /*
        取得した hKey の中に
        name と value を
        REG_DWORD (32 bit 整数) 型として書く
        */
        ret = ::RegSetValueExW
        (
            hKey,
            name,
            0,
            REG_DWORD,
            reinterpret_cast<const BYTE*>(&value),
            sizeof(value)
        );


        // handle を閉じる
        ::RegCloseKey(hKey);



        return (ret == ERROR_SUCCESS);
    }



    // 拡張子表示 (HideFileExt=0)
    bool set_hide_file_ext_to_0()
    {
        const wchar_t* subkey =
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";



        return set_dword_value(HKEY_CURRENT_USER, subkey, L"HideFileExt", 0);
    }



    // 隠しファイル表示 (Hidden=1)
    bool set_hidden_files_visible_to_1()
    {
        const wchar_t* subkey =
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";



        return set_dword_value(HKEY_CURRENT_USER, subkey, L"Hidden", 1);
    }



} // namespace setup_runner::registry
