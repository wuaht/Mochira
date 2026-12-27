# [Mochira](../../README.md)

**獨立社群作品。與 osu!、ppy Pty Ltd 及其團隊沒有任何隸屬關係，未獲其授權、贊助或背書。**

## 下載

對照同一 Release 的 SHA256SUMS 校驗檔案。49 種狀態中，等待與後臺忙碌採用 48 幀動畫。只安裝主題不會產生點選反饋。

[GitHub Releases](https://github.com/dm192/Osu-Outline-Complete/releases) · `sha256sum <file>` · `Get-FileHash <file>`

## Windows x64

執行安裝器即可為當前使用者安裝。應用方案和開機自啟均可選。便攜版請解壓到固定目錄，在“滑鼠 → 指標”中指定檔案，再執行 Mochira.exe。右鍵托盤圖示可檢視版本、切換語言、自啟、游標大小、旋轉、點擊音效及音量、Hamster Wheel 獎章、開啟關於或退出。按住五個滑鼠按鍵中的任意一個時，程式將著色、縮放和拖曳旋轉直接繪製到系統游標中，結束後重新載入目前方案，指標始終可見。應用自繪的游標保持不變。找不到圖示時檢查隱藏區域。移動或刪除便攜版前先關閉自啟、退出並切換方案。安裝版先退出再從設定解除安裝，仍完整使用本方案時會恢復備份。

### 游標效果

| 設定 | 預設 | 作用 |
| --- | --- | --- |
| 游標大小 | 100 % | 50 至 200 %，以 osu!lazer 為基準，僅在程式執行時生效。選擇 Windows 可保留系統大小。 |
| 拖曳時旋轉 | 開啟 | 游標隨拖曳方向旋轉，與 osu!lazer 相同。 |
| 點擊音效 | 關閉 | 按下時播放 osu!lazer 的點擊音效，放開時音量較小。 |
| 音效音量 | 100 % | 10 至 100 %，同時用於點擊音效和獎章音效。 |
| Hamster Wheel 獎章 | 開啟 | 一次拖曳中旋轉滿 100 圈後放開，會顯示帶音效的獎章畫面，每次啟動程式僅一次，關閉點擊音效時也會播放。點擊可穿透。需要開啟旋轉。 |

## Linux · Xcursor

把 Xcursor 包解壓到 `~/.local/share/icons/`，在桌面設定中選擇 Mochira。移除前先換回其他主題。對快取指標的應用請重啟。舊 GNOME 擴充套件已停用，無需安裝。

### GNOME Wayland · Mutter

按下縮小、長按拖動保持、鬆開恢復僅支援下列精確版本。將 Tools 解壓到新目錄，把配套 deb 放在 install.sh 旁。以桌面使用者執行，僅包管理步驟請求 sudo。手動登出再登入後驗證。回滾也在此目錄執行，可從 TTY 操作，之後重新登入。版本不匹配時下次登入回到系統庫。請勿為相容而降級。

Ubuntu 26.04 amd64 · libmutter-18-0 `50.1-0ubuntu2.6` · gnome-shell `50.1-0ubuntu1.5`

| Install | Verify | Rollback |
| --- | --- | --- |
| `bash install.sh` | `bash verify.sh` | `bash rollback.sh` |

## 構建與貢獻

需要 Python 3、Pillow、Inkscape。Linux 另需 DejaVu 字型。Windows 需要帶 windres 的 x64 MinGW-w64 和 Inno Setup 7.1.1，將編譯器加入 PATH 或設定 ISCC。Ubuntu 按 CI 配方安裝對應構建依賴。在倉庫根目錄按需執行以下命令，產物位於 dist/releases。省略版本號可構建開發版。

```sh
python3 scripts/check.py
python3 scripts/build.py theme --version 1.2.3
python3 scripts/build.py windows --version 1.2.3
python3 scripts/build.py linux --list-targets
python3 scripts/build.py linux --target auto --version 1.2.3
```

在 `platforms/linux/compositors/` 下按版本新增目標、補丁、測試和回滾方案。參閱 `platforms/linux/common/README.md`。在隔離環境統計真實控制元件收到的點選。同步維護五種語言。手動釋出名稱為 x.y.z、標籤為 x.y.z 或 vx.y.z 的正式 Release 會觸發 CI。macOS TODO 暫緩，因為維護者沒有 Mac 電腦。

## 許可與示例

獨立程式碼允許企業內部使用、免費分享修改版二進位制且無須公開原始碼。出售原始碼、程式或對核心功能收費須另獲書面許可。可選的獨立支援服務可收費。美術限制另行適用。許可英文原文為準，具體交易建議請法律專業人士稽核。

[LICENSE](../../LICENSE) · [NOTICE](../../NOTICE) · [CREDITS](../../CREDITS.md) · [Malsora License 1.0](../../licenses/Malsora-1.0/zh-TW.md) · [English](../../licenses/Malsora-1.0/en.md)

- Code — LicenseRef-Malsora-1.0
- Art — CC BY-NC-SA 4.0
- ppy/osu-resources — CC BY-NC 4.0
- ppy/osu — MIT
- Docs — CC BY-SA 4.0
- Mutter — GPL-2.0-or-later

### 版權模板

```
Copyright © <年份、權利人>
SPDX-License-Identifier: LicenseRef-Malsora-1.0
```

### 獨立例外模板

列明雙方及授權資格、版本、功能、渠道、費用、期限、涉及條款、條件、簽名和日期。空白模板不產生授權。

### 版本歷史

1.0 為首版。

Malsa (dm192) & contributors · Fork — worte · AI assistance — OpenAI ChatGPT (Codex), Anthropic Claude (Claude Code)
