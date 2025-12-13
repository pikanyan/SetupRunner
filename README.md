## SetupRunner（Windows 11 初期セットアップ自動化）

Windows のクリーンインストール後に毎回行う初期設定を、C++（WinAPI）で自動化するツールです。

### なぜ bat ではなく WinAPI（C++）なのか

bat（`reg add` や `taskkill`）でも同様の操作は可能ですが、本ツールは **WinAPI を採用**しています。理由は次の通りです。

-   **権限と失敗理由を正確に扱える**
    HKLM（Machine / Policies 配下）のような管理者権限が必要な設定は、WinAPI（`RegCreateKeyExW` / `RegSetValueExW`）で実行し、失敗時に「管理者権限が必要」など原因に応じたエラー処理を行えるようにしています。
    bat だと失敗時の分岐や原因特定が雑になりやすく、運用品質が落ちます。

-   **処理フローを安全に制御できる（冪等化しやすい）**
    “書けたら次へ / 失敗なら中断” のように、ツール側で一貫した制御ができます（将来的に「読む → 必要なら書く」も拡張しやすい）。

-   **Explorer の再起動を安全・高速に行える**
    Explorer の再起動は `ShellExecuteW` だと非同期で競合しやすく、タスクバーが消えたままになる等の不具合が起きることがありました。
    そのため、`CreateProcessW + WaitForSingleObject` で `taskkill` の完了を待ってから `explorer.exe` を起動する方式にし、安定化しました。

### 実施する設定（例）

-   ProxySettingsPerUser を 1 に設定（HKLM / Policies）
-   拡張子表示を ON（HideFileExt = 0、HKCU）
-   隠しファイル表示を ON（Hidden = 1、HKCU）
-   Explorer 再起動で反映
