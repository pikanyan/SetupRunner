#pragma once
#include <windows.h>

namespace setup_runner::process {
    bool run_and_wait(const wchar_t* cmdline, bool hide_window);          // [ADD]
    bool run_and_wait_exitcode(const wchar_t* cmdline, DWORD& exit_code); // [ADD]
}
