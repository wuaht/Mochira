# [Mochira](../../README.md)

**独立した非公式コミュニティ作品です。osu!、ppy Pty Ltd および各チームとの所属関係はなく、許諾、協賛、推薦を受けていません。**

## ダウンロード

同じ Release の SHA256SUMS と照合してください。49 状態のうち待機とバックグラウンド処理は 48 フレームで動きます。テーマ単体ではクリックに反応しません。

[GitHub Releases](https://github.com/dm192/Osu-Outline-Complete/releases) · `sha256sum <file>` · `Get-FileHash <file>`

## Windows x64

Setup は現在のユーザー用です。配色の適用とサインイン時の起動は任意です。ポータブル版は固定フォルダーに展開し、マウス → ポインターでファイルを指定し Mochira.exe を起動します。トレイを右クリックするとバージョン、言語、自動起動、カーソルの大きさ、回転、クリック音と音量、Hamster Wheel メダル、情報、終了を選べます。5 つのマウスボタンのいずれかを押している間、色、拡縮、ドラッグ時の回転をシステムカーソルに直接描画し、終了後に現在の配色を再読み込みします。ポインターは常に表示されます。アプリ独自のカーソルは変わりません。見当たらなければ隠れたアイコンを確認します。移動や削除の前に自動起動を解除し、終了して別の配色に切り替えます。インストール版は終了後に設定から削除します。配色が変更されず有効ならバックアップを復元します。

### カーソル効果

| 設定 | 初期値 | 内容 |
| --- | --- | --- |
| カーソルの大きさ | 100 % | osu!lazer を基準に 50～200 %。アプリの実行中だけ有効です。Windows を選ぶとシステムの大きさを保ちます。 |
| ドラッグ中に回転 | オン | osu!lazer と同じく、ドラッグの方向に合わせてカーソルが回転します。 |
| クリック音 | オフ | 押したときに osu!lazer のクリック音を鳴らし、離したときは小さめに鳴らします。 |
| 効果音の音量 | 100 % | 10～100 %。クリック音とメダルの音の両方に適用されます。 |
| Hamster Wheel メダル | オン | 一度のドラッグで100回転して離すと、アプリの起動ごとに一度だけ音付きのメダル画面が表示されます。クリック音がオフでも鳴ります。クリックは背後に届きます。回転をオンにする必要があります。 |

## Linux · Xcursor

Xcursor を `~/.local/share/icons/` に展開しデスクトップ設定で Mochira を選びます。削除前に他のテーマに戻してください。表示が古ければアプリを再起動します。旧 GNOME 拡張は不要です。

### GNOME Wayland · Mutter

押すと縮み、ドラッグ中も保持し、離すと戻る機能は以下の厳密な版のみ対応します。Tools を新しい場所に展開し対応する deb を install.sh と同じ場所に置きます。一般ユーザーで実行しパッケージ操作のみ sudo を使います。手動で再ログインして検証します。同じ場所で TTY からも復旧でき、再ログインで反映されます。版が異なると次回は標準ライブラリを使います。ダウングレードは避けてください。

Ubuntu 26.04 amd64 · libmutter-18-0 `50.1-0ubuntu2.6` · gnome-shell `50.1-0ubuntu1.5`

| Install | Verify | Rollback |
| --- | --- | --- |
| `bash install.sh` | `bash verify.sh` | `bash rollback.sh` |

## ビルドと貢献

Python 3、Pillow、Inkscape、Linux では DejaVu フォントも必要です。Windows では windres 付き x64 MinGW-w64 と Inno Setup 7.1.1 を用意し、PATH または ISCC でコンパイラを指定します。Ubuntu の依存関係は CI 手順を参照してください。ルートで必要なコマンドを実行します。出力先は dist/releases です。版を省略すると開発版になります。

```sh
python3 scripts/check.py
python3 scripts/build.py theme --version 1.2.3
python3 scripts/build.py windows --version 1.2.3
python3 scripts/build.py linux --list-targets
python3 scripts/build.py linux --target auto --version 1.2.3
```

`platforms/linux/compositors/` に版別の対象、パッチ、試験、復旧処理を追加します。`platforms/linux/common/README.md` を参照し、隔離環境でウィジェットが受け取るクリックを検証します。5 言語を同期してください。名前 x.y.z と対応タグ x.y.z または vx.y.z の正式 Release 公開で CI が動きます。macOS TODO は管理者が Mac を所有していないため保留中です。

## 許諾と例

独立コードは社内利用とソース非公開での変更バイナリの無償共有が可能です。ソース、プログラムの販売や中核機能の課金には別途書面許諾が必要です。任意の独立サポートは有料にできます。画像には別条件が適用されます。英語正文が優先します。具体的な取引は法律専門家に相談してください。

[LICENSE](../../LICENSE) · [NOTICE](../../NOTICE) · [CREDITS](../../CREDITS.md) · [Malsora License 1.0](../../licenses/Malsora-1.0/ja.md) · [English](../../licenses/Malsora-1.0/en.md)

- Code — LicenseRef-Malsora-1.0
- Art — CC BY-NC-SA 4.0
- ppy/osu-resources — CC BY-NC 4.0
- ppy/osu — MIT
- Docs — CC BY-SA 4.0
- Mutter — GPL-2.0-or-later

### 著作権表示例

```
Copyright © <年、権利者>
SPDX-License-Identifier: LicenseRef-Malsora-1.0
```

### 個別例外の書式

当事者と権限、版、機能、経路、料金、期間、該当条項、条件、署名、日付を記入します。書式のみでは許諾されません。

### 版履歴

1.0 が初版です。

Malsa (dm192) & contributors · Fork — worte · AI assistance — OpenAI ChatGPT (Codex), Anthropic Claude (Claude Code)
