#pragma once
#include <windows.h>

namespace setup_runner::installer {
    // 既存: winget で Chrome を導入 [KEEP]
    bool install_chrome(DWORD& exit_code); // [KEEP]

    // 追加: 固定URLから Tablacus Explorer をダウンロードして展開 [ADD]
    bool install_tablacus_explorer(DWORD& exit_code); // [ADD]
}
