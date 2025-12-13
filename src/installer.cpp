#include "installer.h"
#include "process.h"

namespace setup_runner::installer {

    bool install_chrome(DWORD& exit_code) { // [KEEP]
        return setup_runner::process::run_and_wait_exitcode(
            L"winget install -e --id Google.Chrome",
            exit_code
        );
    }

    // ’Ç‰Á: Tablacus Explorer ‚ðŒÅ’èURL‚ÅŽæ“¾‚µ‚Ä“WŠJ [CHG]
    bool install_tablacus_explorer(DWORD& exit_code) { // [CHG]
        const wchar_t* ps =
            LR"(powershell -NoProfile -ExecutionPolicy Bypass -Command "$ErrorActionPreference='Stop'; )"
            LR"($destRoot = Join-Path $env:LOCALAPPDATA 'SetupRunner\TablacusExplorer'; )"
            LR"(New-Item -Force -ItemType Directory $destRoot | Out-Null; )"
            LR"($zip = Join-Path $destRoot 'te251113.zip'; )"
            LR"($url = 'https://github.com/tablacus/TablacusExplorer/releases/download/25.11.13/te251113.zip'; )"
            LR"(Invoke-WebRequest -Uri $url -OutFile $zip; )"
            LR"(Expand-Archive -Force -Path $zip -DestinationPath $destRoot;")";

        return setup_runner::process::run_and_wait_exitcode(ps, exit_code); // [KEEP]
    }


} // namespace setup_runner::installer
