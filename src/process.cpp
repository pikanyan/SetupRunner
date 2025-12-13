#include "process.h"

namespace setup_runner::process {

    static bool create_process_and_wait(const wchar_t* cmdline, DWORD flags, DWORD& exit_code, bool need_exit_code) { // [ADD]
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        PROCESS_INFORMATION pi{};

        wchar_t buf[1024]{};
        lstrcpynW(buf, cmdline, 1024);

        if (!::CreateProcessW(nullptr, buf, nullptr, nullptr, FALSE, flags, nullptr, nullptr, &si, &pi)) {
            return false;
        }

        ::WaitForSingleObject(pi.hProcess, INFINITE);

        if (need_exit_code) {
            if (!::GetExitCodeProcess(pi.hProcess, &exit_code)) {
                ::CloseHandle(pi.hThread);
                ::CloseHandle(pi.hProcess);
                return false;
            }
        }

        ::CloseHandle(pi.hThread);
        ::CloseHandle(pi.hProcess);
        return true;
    }

    bool run_and_wait(const wchar_t* cmdline, bool hide_window) { // [ADD]
        DWORD dummy = 0;
        const DWORD flags = hide_window ? CREATE_NO_WINDOW : 0;
        return create_process_and_wait(cmdline, flags, dummy, false);
    }

    bool run_and_wait_exitcode(const wchar_t* cmdline, DWORD& exit_code) { // [ADD]
        return create_process_and_wait(cmdline, 0, exit_code, true);
    }

} // namespace setup_runner::process
