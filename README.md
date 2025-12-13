# SetupRunner

Windows 11 をクリーンインストールした直後に毎回行う
**初期設定・ツール導入・設定反映**を、C++ (WinAPI) で自動化するセットアップツールです。

## できること

-   レジストリ設定の変更

    -   拡張子表示 ON (HideFileExt = 0 / HKEY_CURRENT_USER)
    -   隠しファイル表示 ON (Hidden = 1 / HKEY_CURRENT_USER)

-   explorer.exe を再起動して設定を反映

-   WinAPI から外部コマンドを制御してツール導入

    -   winget で Google Chrome を導入
    -   Tablacus Explorer (ZIP) をダウンロード・展開

-   Tablacus Explorer の config (XML) をテンプレから上書き適用

## なぜ bat ではなく WinAPI なのか

bat (`reg add` / `taskkill`) でも似た操作は可能ですが、本ツールは WinAPI を採用しています。

-   bat よりも処理の統一がしやすい

    -   外部コマンドの起動・待機・終了コード取得を共通関数にまとめられるため、処理フローを統一できます。

-   bat よりも失敗時の扱いを単純に記述できる

    -   終了コード判定や例外処理 (失敗したら中断、など) を丁寧に書いても複雑になりにくいです。

-   bat よりも待つ / 待たないの制御を明確にできる

    -   例えば explorer.exe (常駐プロセス) の再起動では、待つ処理と待たない処理を分けて制御し、安定した再起動を行っています。

-   権限まわりを統一できる
    -   非管理者で実行された場合は UAC を表示して昇格し、同じ手順で処理を継続できます。

## 実行方法

1. `SetupRunner.exe` と `assets/` フォルダが同じ場所にあることを確認
    - 例: `SetupRunner.exe` の隣に `assets\tablacus\config\*.xml` がある
2. `SetupRunner.exe` を実行
3. 管理者権限が必要な場合は自動で昇格 (UAC 表示)
4. 完了ダイアログが表示されれば成功

## 注意事項

-   管理者権限が必要です (UAC により昇格します)。
-   `winget` が利用できない環境では Chrome 導入に失敗します。
-   レジストリ変更を行うため、自己責任で実行してください。

## フォルダ構成（抜粋）

```
SetupRunner/
├─ src/                      # C++ ソース
├─ assets/
│  └─ tablacus/
│     └─ config/            # Tablacus Explorer の設定テンプレ (XML)
├─ x64/
│  └─ Debug/
│     ├─ SetupRunner.exe
│     └─ assets/
│        └─ tablacus/
│           └─ config/
├─ README.md
└─ SetupRunner.sln
```

## 面接用に最小構成にしています

本ツールは本来、さらに多くの初期設定や導入処理を自動化できます。

面接では「再現性」「順序制御」「失敗時の扱い」を短時間で説明できるよう、
あえて必要最小限の項目に絞っています。
