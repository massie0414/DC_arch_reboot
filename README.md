# DC_arch_reboot

KallistiOS (KOS) の `arch_reboot()` を使って Dreamcast を再起動するサンプルプログラムです。

画面にメッセージを表示し、10 秒のカウントダウン後、またはコントローラの START ボタンが押されたタイミングで `arch_reboot()` を呼び出して Dreamcast を再起動します。

## 操作方法

| ボタン | 動作 |
| ------ | ---- |
| START  | すぐに再起動する |
| A      | カウントダウンを一時停止 / 再開する |

カウントダウンの状態は画面とシリアル出力（`printf`）の両方に表示されます。

## 必要な環境

- [DreamSDK](https://dreamsdk.org/)（KallistiOS 開発環境）
  - `build.bat` は `C:\DreamSDK` にインストールされていることを前提としています
- [Flycast](https://github.com/flyinghead/flycast)（エミュレータで動作確認する場合）
  - `run.bat` / `make run` は `C:\flycast\flycast.exe` を前提としています

パスが異なる場合は `build.bat`、`run.bat`、`Makefile` の `FLYCAST` を書き換えてください。

## ビルド

Windows のコマンドプロンプトから:

```bat
build.bat
```

`build.bat` は DreamSDK の bash 環境内で `make` を実行します。引数はそのまま `make` に渡されます。

```bat
build.bat clean   rem 中間ファイルと ELF を削除
build.bat dist    rem シンボルを削除した配布用 ELF を作成
```

DreamSDK のシェル内で直接ビルドする場合は `make` を実行してください。ビルドに成功すると `arch_reboot.elf` が生成されます。

## 実行

Flycast で起動します:

```bat
run.bat
```

または DreamSDK のシェル内で:

```sh
make run
```

## ファイル構成

| ファイル | 内容 |
| -------- | ---- |
| `main.c`    | サンプル本体（画面描画、コントローラ入力、カウントダウン、`arch_reboot()` 呼び出し） |
| `Makefile`  | KOS 用ビルド設定（`all` / `clean` / `run` / `dist`） |
| `build.bat` | DreamSDK 環境で `make` を実行する Windows 用スクリプト |
| `run.bat`   | ビルドした ELF を Flycast で起動する Windows 用スクリプト |

## `arch_reboot()` について

`arch_reboot()` は `<arch/arch.h>` で宣言されている KOS の関数で、Dreamcast をリセットして BIOS から再起動します。この関数は呼び出し元に戻りません。
