// src/process.cpp
#include "process.h"



namespace setup_runner::process
{
    /*
    cmd.exe を介さず
    外部コマンド taskkill を検索し、実行
    */
    static bool create_process_and_wait
    (
        const wchar_t* cmdline, // 例: L"taskkill /f /im explorer.exe"
        DWORD flags,            // 例: CREATE_NO_WINDOW
        DWORD& exit_code,       // 例: 0
        bool need_exit_code     // 例: false
    )
    {
        STARTUPINFOW si{};

        si.cb = sizeof(si);

        PROCESS_INFORMATION pi{};

        wchar_t buf[1024]{};

        lstrcpynW(buf, cmdline, 1024);



        if (!::CreateProcessW(nullptr, buf, nullptr, nullptr, FALSE, flags, nullptr, nullptr, &si, &pi))
        {
            return false;
        }



        // 終了まで待つ
        ::WaitForSingleObject(pi.hProcess, INFINITE);



        bool ok = true;

        /*
        need_exit_code == true のとき
        終了コードが必要な場合であり

        戻り値を exit_code に入れる
        */
        if (need_exit_code)
            ok = (::GetExitCodeProcess(pi.hProcess, &exit_code) != 0);



        // 成否問わず解放
        ::CloseHandle(pi.hThread);
        ::CloseHandle(pi.hProcess);



        return ok;
    }



    /*
    例: 
    cmdline:     L"taskkill /f /im explorer.exe"
    hide_window: true
    */
    bool run_and_wait(const wchar_t* cmdline, bool hide_window)
    {
        DWORD dummy = 0;

        const DWORD flags = hide_window ? CREATE_NO_WINDOW : 0;

        return create_process_and_wait(cmdline, flags, dummy, false);
    }



    /*
    例:
    cmdline:   L"taskkill /f /im explorer.exe"
    exit_code: true
    */
    bool run_and_wait_exitcode(const wchar_t* cmdline, DWORD& exit_code)
    {
        return create_process_and_wait(cmdline, 0, exit_code, true);
    }

} // namespace setup_runner::process
