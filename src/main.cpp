// src/main.cpp
#include <windows.h>
#include <filesystem>
#include <shellapi.h> 
#include <string>

#include "registry.h"
#include "explorer.h"
#include "installer.h"
#include "fs.h"



// 管理者かどうか判定する
static bool is_admin()
{
    BOOL is_member = FALSE;
    PSID admin_group = nullptr;

    // Windows NT の権限体系を使用
    SID_IDENTIFIER_AUTHORITY nt_auth = SECURITY_NT_AUTHORITY;



    /*
    管理者グループ (Administrators) の
    SID (Security Identifier) を作成し、
    admin_group へ代入
    */
    if
    (
        !::AllocateAndInitializeSid
        (
            &nt_auth,
            2,
            SECURITY_BUILTIN_DOMAIN_RID,
            DOMAIN_ALIAS_RID_ADMINS,
            0, 0, 0, 0, 0, 0,
            &admin_group
        )
    )
    {
        return false;
    }



    /*
    現在のユーザーが
    管理者グループ (SID) に属しているかを判定し

    結果を is_member に入れる
    */
    bool ok = ::CheckTokenMembership(nullptr, admin_group, &is_member) == TRUE;

    // メモリ解放
    ::FreeSid(admin_group);



    // 判定そのものに失敗したとき
    if (!ok)
        return false;



    return is_member == TRUE;
}



int main()
{
    /*
    管理者じゃないなら、UAC を表示し
    別プロセスを管理者として起動
    */
    if (!is_admin())
    {
        wchar_t exe_path[MAX_PATH]{};

        /*
        起動し直す対象は自分自身なので

        自分自身 (SetupRunner.exe) のフルパスを取得し
        exe_path に入れる
        */
        ::GetModuleFileNameW(nullptr, exe_path, MAX_PATH);



        /*
        "runas": UAC を表示する

        ユーザーが OK を選択した場合
        別のプロセスとして SetupRunner.exe を管理者権限で起動
        */
        HINSTANCE r = ::ShellExecuteW
        (
            nullptr,
            L"runas",
            exe_path,
            nullptr,
            nullptr,
            SW_SHOWNORMAL
        );



        // ShellExecuteW() が失敗すると 32 以下の値を返す
        if ((INT_PTR)r <= 32)
        {
            ::MessageBoxW
            (
                nullptr,
                L"管理者としての再起動に失敗しました。",
                L"SetupRunner",
                MB_ICONERROR
            );



            return 1;
        }



        // 管理者でないプロセスは return 0 で正常終了
        return 0;
    }



    if (!setup_runner::registry::set_hide_file_ext_to_0())
    {
        ::MessageBoxW
        (
            nullptr,
            L"拡張子表示の設定に失敗しました。",
            L"SetupRunner",
            MB_ICONERROR
        );

        return 1;
    }



    if (!setup_runner::registry::set_hidden_files_visible_to_1())
    {
        ::MessageBoxW
        (
            nullptr,
            L"隠しファイル表示の設定に失敗しました。",
            L"SetupRunner",
            MB_ICONERROR
        );

        return 1;
    }



    if (!setup_runner::explorer::restart())
    {
        ::MessageBoxW
        (
            nullptr,
            L"Explorer の再起動に失敗しました",
            L"SetupRunner",
            MB_ICONERROR
        );

        return 1;
    }



    DWORD chrome_ec = 0;

    if (!setup_runner::installer::install_chrome(chrome_ec))
    {
        ::MessageBoxW
        (
            nullptr,
            L"winget の起動に失敗しました。",
            L"SetupRunner",
            MB_ICONERROR
        );



        return 1;
    }



    const DWORD WINGET_UPDATE_NOT_APPLICABLE = 0x8A15002B;

    /*
    winget の終了コード (chrome_ec)

    0: 　　　　　　　　　　　　　 正常終了 (インストール / 更新できた)
    WINGET_UPDATE_NOT_APPLICABLE: 対象が既に最新で、適用するものがない
    */
    if (chrome_ec != 0 && chrome_ec != WINGET_UPDATE_NOT_APPLICABLE)
    {
        std::wstring msg =
            L"Chrome のインストールに失敗しました。終了コード: " + std::to_wstring(chrome_ec);

        ::MessageBoxW
        (
            nullptr,
            msg.c_str(),
            L"SetupRunner",
            MB_ICONERROR
        );



        return 1;
    }



    

    DWORD te_ec = 0;

    if (!setup_runner::installer::install_tablacus_explorer(te_ec))
    {
        ::MessageBoxW
        (
            nullptr,
            L"Tablacus Explorer のインストール処理起動に失敗しました。",
            L"SetupRunner",
            MB_ICONERROR
        );



        return 1;
    }



    if (te_ec != 0)
    {
        std::wstring msg =
            L"Tablacus Explorer のインストールに失敗しました。終了コード: " + std::to_wstring(te_ec);

        ::MessageBoxW
        (
            nullptr,
            msg.c_str(),
            L"SetupRunner",
            MB_ICONERROR
        );

        return 1;
    }



    /*
    exe の場所を基準に src_dir を作り
    Tablacus Explorer の config ファイルをコピーする
    */
    {
        wchar_t module_path[MAX_PATH]{};

        /*
        自分自身 (SetupRunner.exe) のフルパスを module_path に入れる

        例:
        C:\Users\Junji\Desktop\SetupRunner\SetupRunner.exe
        */
        ::GetModuleFileNameW(nullptr, module_path, MAX_PATH);



        /*
        フルパスを <std::filesystem::path> に変換し
        親フォルダ (SetupRunner.exe があるフォルダ)だけ取り出す

        例:
        C:\Users\Junji\Desktop\SetupRunner
        */
        const std::filesystem::path base = std::filesystem::path(module_path).parent_path();



        /*
        base に assets/tablacus/config を安全に追加し
        std::wstring 型に戻す
        
        例:
        C:\Users\Junji\Desktop\SetupRunner\assets\tablacus\config
        */
        const std::wstring src_dir = (base / L"assets" / L"tablacus" / L"config").wstring();



        wchar_t expanded[MAX_PATH]{};

        /*
        %LOCALAPPDATA% を実パスに置き換える
        expanded に代入

        例:
        C:\Users\Junji\AppData\Local\SetupRunner\TablacusExplorer\config
        */
        ::ExpandEnvironmentStringsW
        (
            L"%LOCALAPPDATA%\\SetupRunner\\TablacusExplorer\\config",
            expanded,
            MAX_PATH
        );



        const std::wstring dst_dir = expanded;



        /*
        例:
        src_dir: C:\Users\Junji\Desktop\SetupRunner\assets\tablacus\config
        dst_dir: C:\Users\Junji\AppData\Local\SetupRunner\TablacusExplorer\config
        */
        if (!setup_runner::fs::copy_tree(src_dir, dst_dir))
        {
            ::MessageBoxW
            (
                nullptr,
                L"Tablacus Explorer の config 適用に失敗しました。",
                L"SetupRunner",
                MB_ICONERROR
            );



            return 1;
        }
    }



    ::MessageBoxW
    (
        nullptr,
        L"完了しました。",
        L"SetupRunner",
        MB_OK
    );



    return 0;
}
