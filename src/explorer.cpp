// src/explorer.cpp
#include "explorer.h"
#include "process.h"

#include <windows.h>



namespace setup_runner::explorer
{
    /*
    explorer.exe を「終了 → 起動」して
    レジストリ変更の設定を反映させる

    explorer.exe 終了時は完了を待つ
    explorer.exe 起動時は完了を待たない
    */
    bool restart()
    {
        /*
        taskkill:         プロセスを終了させるコマンド
        /f:               強制終了
        /im explorer.exe: イメージ名 (実行ファイル名) を指定
        */
        if (!setup_runner::process::run_and_wait(L"taskkill /f /im explorer.exe", true))
        {
            return false;
        }



        /*
        explorer.exe を起動する

        CreateProcessW() で起動し
        WaitForSingleObject() を呼ばないので
        起動後に待機せず、すぐ次へ進む
        */
        STARTUPINFOW si{};

        si.cb = sizeof(si);

        PROCESS_INFORMATION pi{};

        wchar_t cmd[] = L"explorer.exe";

        if (!::CreateProcessW(nullptr, cmd, nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi))
        {
            return false;
        }



        // OS 側のリソースを解放する
        ::CloseHandle(pi.hThread);
        ::CloseHandle(pi.hProcess);



        return true;
    }

} // namespace setup_runner::explorer
