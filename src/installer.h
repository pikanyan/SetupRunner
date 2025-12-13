// src//installer.h
#pragma once

#include <windows.h>



namespace setup_runner::installer
{
    bool install_chrome(DWORD& exit_code);
    bool install_tablacus_explorer(DWORD& exit_code);
}
