#include <windows.h>
#include <string>

#include "registry.h"
#include "explorer.h"
#include "installer.h"

int main()
{
    if (!setup_runner::registry::set_proxy_settings_per_user_to_1()) {
        ::MessageBoxW(nullptr,
            L"ProxySettingsPerUser の設定に失敗しました。\n管理者として実行が必要かもしれません。",
            L"SetupRunner",
            MB_ICONERROR);
        return 1;
    }

    if (!setup_runner::registry::set_hide_file_ext_to_0()) {
        ::MessageBoxW(nullptr, L"拡張子表示の設定に失敗しました。", L"SetupRunner", MB_ICONERROR);
        return 1;
    }
    if (!setup_runner::registry::set_hidden_files_visible_to_1()) {
        ::MessageBoxW(nullptr, L"隠しファイル表示の設定に失敗しました。", L"SetupRunner", MB_ICONERROR);
        return 1;
    }

    if (!setup_runner::explorer::restart()) {
        ::MessageBoxW(nullptr, L"Explorer の再起動に失敗しました。", L"SetupRunner", MB_ICONERROR);
        return 1;
    }

    // Chrome インストール
    DWORD chrome_ec = 0;
    if (!setup_runner::installer::install_chrome(chrome_ec)) {
        ::MessageBoxW(nullptr, L"winget の起動に失敗しました。", L"SetupRunner", MB_ICONERROR);
        return 1;
    }

    // 追加: winget が「適用なし」を返すケースは成功扱い [ADD]
    const DWORD WINGET_UPDATE_NOT_APPLICABLE = 0x8A15002B; // [ADD]

    if (chrome_ec != 0 && chrome_ec != WINGET_UPDATE_NOT_APPLICABLE) { // [CHG]
        std::wstring msg = L"Chrome のインストールに失敗しました。終了コード: " + std::to_wstring(chrome_ec);
        ::MessageBoxW(nullptr, msg.c_str(), L"SetupRunner", MB_ICONERROR);
        return 1;
    }


    // Tablacus Explorer インストール（固定URL→展開）[KEEP]
    DWORD te_ec = 0; // [KEEP]
    if (!setup_runner::installer::install_tablacus_explorer(te_ec)) { // [KEEP]
        ::MessageBoxW(nullptr, L"Tablacus Explorer のインストール処理起動に失敗しました。", L"SetupRunner", MB_ICONERROR);
        return 1;
    }
    if (te_ec != 0) { // [KEEP]
        std::wstring msg = L"Tablacus Explorer のインストールに失敗しました。終了コード: " + std::to_wstring(te_ec);
        ::MessageBoxW(nullptr, msg.c_str(), L"SetupRunner", MB_ICONERROR);
        return 1;
    }

    ::MessageBoxW(nullptr, L"完了しました。(Chrome / Tablacus Explorer を導入済み)", L"SetupRunner", MB_OK);
    return 0;
}
