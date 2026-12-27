# [Mochira](../../README.md)

**独立社区作品。与 osu!、ppy Pty Ltd 及其团队没有任何隶属关系，未获其授权、赞助或背书。**

## 下载

对照同一 Release 的 SHA256SUMS 校验文件。49 种状态中，等待与后台忙碌采用 48 帧动画。只安装主题不会产生点击反馈。

[GitHub Releases](https://github.com/dm192/Osu-Outline-Complete/releases) · `sha256sum <file>` · `Get-FileHash <file>`

## Windows x64

运行安装器即可为当前用户安装。应用方案和开机自启均可选。便携版请解压到固定目录，在“鼠标 → 指针”中指定文件，再运行 Mochira.exe。右键托盘图标可查看版本、切换语言、自启、光标大小、旋转、点击音效及音量、Hamster Wheel 奖章、打开关于或退出。按住五个鼠标按键中的任意一个时，程序将着色、缩放和拖动旋转直接绘制到系统光标中，结束后重新加载当前方案，指针始终可见。应用自绘的光标保持不变。找不到图标时检查隐藏区域。移动或删除便携版前先关闭自启、退出并切换方案。安装版先退出再从设置卸载，仍完整使用本方案时会恢复备份。

### 光标效果

| 设置 | 默认 | 作用 |
| --- | --- | --- |
| 光标大小 | 100 % | 50 至 200 %，以 osu!lazer 为基准，仅在程序运行时生效。选择 Windows 可保留系统大小。 |
| 拖动时旋转 | 开启 | 光标随拖动方向旋转，与 osu!lazer 相同。 |
| 点击音效 | 关闭 | 按下时播放 osu!lazer 的点击音效，松开时音量较小。 |
| 音效音量 | 100 % | 10 至 100 %，同时用于点击音效和奖章音效。 |
| Hamster Wheel 奖章 | 开启 | 一次拖动中旋转满 100 圈后松开，会显示带音效的奖章画面，每次启动程序仅一次，关闭点击音效时也会播放。点击可穿透。需要开启旋转。 |

## Linux · Xcursor

把 Xcursor 包解压到 `~/.local/share/icons/`，在桌面设置中选择 Mochira。移除前先换回其他主题。对缓存指针的应用请重启。旧 GNOME 扩展已停用，无需安装。

### GNOME Wayland · Mutter

按下缩小、长按拖动保持、松开恢复仅支持下列精确版本。将 Tools 解压到新目录，把配套 deb 放在 install.sh 旁。以桌面用户运行，仅包管理步骤请求 sudo。手动注销再登录后验证。回滚也在此目录执行，可从 TTY 操作，之后重新登录。版本不匹配时下次登录回到系统库。请勿为兼容而降级。

Ubuntu 26.04 amd64 · libmutter-18-0 `50.1-0ubuntu2.6` · gnome-shell `50.1-0ubuntu1.5`

| Install | Verify | Rollback |
| --- | --- | --- |
| `bash install.sh` | `bash verify.sh` | `bash rollback.sh` |

## 构建与贡献

需要 Python 3、Pillow、Inkscape。Linux 另需 DejaVu 字体。Windows 需要带 windres 的 x64 MinGW-w64 和 Inno Setup 7.1.1，将编译器加入 PATH 或设置 ISCC。Ubuntu 按 CI 配方安装对应构建依赖。在仓库根目录按需运行以下命令，产物位于 dist/releases。省略版本号可构建开发版。

```sh
python3 scripts/check.py
python3 scripts/build.py theme --version 1.2.3
python3 scripts/build.py windows --version 1.2.3
python3 scripts/build.py linux --list-targets
python3 scripts/build.py linux --target auto --version 1.2.3
```

在 `platforms/linux/compositors/` 下按版本添加目标、补丁、测试和回滚方案。参阅 `platforms/linux/common/README.md`。在隔离环境统计真实控件收到的点击。同步维护五种语言。手动发布名称为 x.y.z、标签为 x.y.z 或 vx.y.z 的正式 Release 会触发 CI。macOS TODO 暂缓，因为维护者没有 Mac 电脑。

## 许可与示例

独立代码允许企业内部使用、免费分享修改版二进制且无须公开源码。出售源码、程序或对核心功能收费须另获书面许可。可选的独立支持服务可收费。美术限制另行适用。许可英文原文为准，具体交易建议请法律专业人士审核。

[LICENSE](../../LICENSE) · [NOTICE](../../NOTICE) · [CREDITS](../../CREDITS.md) · [Malsora License 1.0](../../licenses/Malsora-1.0/zh-CN.md) · [English](../../licenses/Malsora-1.0/en.md)

- Code — LicenseRef-Malsora-1.0
- Art — CC BY-NC-SA 4.0
- ppy/osu-resources — CC BY-NC 4.0
- ppy/osu — MIT
- Docs — CC BY-SA 4.0
- Mutter — GPL-2.0-or-later

### 版权模板

```
Copyright © <年份、权利人>
SPDX-License-Identifier: LicenseRef-Malsora-1.0
```

### 独立例外模板

列明双方及授权资格、版本、功能、渠道、费用、期限、涉及条款、条件、签名和日期。空白模板不产生授权。

### 版本历史

1.0 为首版。

Malsa (dm192) & contributors · Fork — worte · AI assistance — OpenAI ChatGPT (Codex), Anthropic Claude (Claude Code)
