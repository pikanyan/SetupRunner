#include "explorer.h"
#include "process.h"

namespace setup_runner::explorer {

    bool restart() { // [ADD]
        // まず落とす（確実に待つ）
        if (!setup_runner::process::run_and_wait(L"taskkill /f /im explorer.exe", true)) {
            return false;
        }
        // 起動
        return setup_runner::process::run_and_wait(L"explorer.exe", false);
    }

} // namespace setup_runner::explorer
