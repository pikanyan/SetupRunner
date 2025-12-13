// src/installer.cpp
#include "installer.h"
#include "process.h"



namespace setup_runner::installer
{
    bool install_chrome(DWORD& exit_code)
    {

        return setup_runner::process::run_and_wait_exitcode
        (
            L"winget install -e --id Google.Chrome",
            exit_code
        );
    }



    /*
    途中で失敗したら即エラーにして、終了コードで検知できるようにする
    */
    bool install_tablacus_explorer(DWORD& exit_code)
    {
        const wchar_t* ps =
            // PowerShell を余計な設定なしで起動
            LR"(powershell -NoProfile -ExecutionPolicy Bypass -Command "$ErrorActionPreference='Stop';)"



            // 保存先フォルダを %LOCALAPPDATA% 配下に指定
            LR"($destRoot = Join-Path $env:LOCALAPPDATA 'SetupRunner\TablacusExplorer';)"
            LR"(New-Item -Force -ItemType Directory $destRoot | Out-Null;)"



            // 決め打ち URL から ZIP をダウンロードして保存する
            LR"($zip = Join-Path $destRoot 'te251113.zip';)"
            LR"($url = 'https://github.com/tablacus/TablacusExplorer/releases/download/25.11.13/te251113.zip'; )"
            LR"(Invoke-WebRequest -Uri $url -OutFile $zip;)"



            // ZIP を展開してインストール先に置く
            LR"(Expand-Archive -Force -Path $zip -DestinationPath $destRoot;)"
            L"\"";



        return setup_runner::process::run_and_wait_exitcode(ps, exit_code);
    }


} // namespace setup_runner::installer
