# SetupRunner

Windows 11 をクリーンインストールした直後に毎回行う
**初期設定・ツール導入・設定反映**を、C++ (WinAPI) で自動化するセットアップツールです。

## できること

-   レジストリ設定の変更 (HKEY_CURRENT_USER)

    -   拡張子表示 ON (HideFileExt = 0)
    -   隠しファイル表示 ON (Hidden = 1)

-   explorer.exe を再起動して設定を反映

-   WinAPI から外部コマンドを制御してツール導入

    -   winget で Google Chrome を導入
    -   Tablacus Explorer (ZIP) をダウンロード・展開

-   Tablacus Explorer の config (XML) をテンプレから上書き適用

## なぜ bat ではなく WinAPI なのか

-   bat でも可能ですが、起動・待機・終了コード取得を共通化しやすく、失敗時の中断も一貫して書けるため WinAPI を採用しています。
-   また、explorer.exe のような常駐プロセスの再起動で「待つ/待たない」を明確に制御できます。
-   非管理者で実行された場合は UAC を表示して昇格し、同じ手順で処理を継続できます。

## 実行方法

1.  `SetupRunner.exe` と `assets/` フォルダが同じ場所にあることを確認
    -   例: `SetupRunner.exe` の隣に `assets\tablacus\config\*.xml` がある
2.  `SetupRunner.exe` を実行
3.  管理者権限が必要な場合は自動で昇格 (UAC 表示)
4.  完了ダイアログが表示されれば成功
5.  途中で失敗した場合は、その時点で処理を中断します (成功済みの処理は取り消しません)

## 注意事項

-   本ツールはレジストリ変更、explorer.exe の再起動、設定ファイル上書きを行います。
-   `winget` が利用できない環境では Chrome 導入に失敗します。
-   変更を行うため、自己責任で実行してください。
-   設定を元に戻す場合は、以下の値に戻してください。

    -   拡張子表示 OFF: HideFileExt = 1 (HKEY_CURRENT_USER)
    -   隠しファイル表示 OFF: Hidden = 2 (HKEY_CURRENT_USER)

-   TablacusExplorer を削除する場合
    -   `%LOCALAPPDATA%\SetupRunner\TablacusExplorer` を丸ごと削除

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

面接で「再現性」「順序制御」「失敗時の扱い」を短時間で説明できるよう、必要最小限の項目に絞っています。
