![Mochira](assets/branding/banner.svg)

[English](docs/en/README.md) · [简体中文](docs/zh-CN/README.md) · [繁體中文](docs/zh-TW/README.md) · [日本語](docs/ja/README.md) · [한국어](docs/ko/README.md)

**Independent community project. No affiliation with, authorization, sponsorship or endorsement by osu!, ppy Pty Ltd or their teams.** Names and marks belong to their owners.

Mochira brings an outlined pointer and 48 companion states to Linux and Windows. The waiting cursors animate at about 60 frames per second. Click feedback is optional and separate from the theme.

## Choose a [release download](https://github.com/dm192/Osu-Outline-Complete/releases)

| Platform | Files | What to expect |
| --- | --- | --- |
| Windows x64 | Setup.exe or Portable.zip | 17 scheme roles and optional osu!lazer-style cursor effects |
| Linux | Linux-Xcursor.tar.gz | 12 sizes from 16 to 96 px, usable independently |
| Ubuntu 26.04 amd64 GNOME Wayland | Matching .deb and Tools.tar.gz | Native cursor scaling on the exact tested Mutter and Shell versions only |
| Developers | Matching Source.tar.xz | Patched Mutter source and build instructions |

## What this fork adds

Compared with the [original Mochira](https://github.com/dm192/Mochira), the Windows app gets closer to the osu!lazer cursor:

- Click effects are drawn into the system cursor itself, so nothing lags behind while dragging
- The osu!lazer pink tint, shrink and drag rotation, for all five mouse buttons
- Cursor size from 50 to 200 % of osu!lazer's, or the Windows size
- Optional click sound with adjustable volume
- The Hamster Wheel medal: turn the cursor 100 times in one drag and let go

Size, rotation, sound, volume and medal are set in the tray menu. The guides above describe each setting. The release downloads belong to the original project and do not include these additions. To get them, [build from source](docs/en/README.md#build-and-contribute).

## Before you install

Read the localized guide above before installing. More Linux backends are welcome. macOS is on hold because the maintainer has no Mac to test on.

## Rights and contributions

Original project by Malsa (dm192) and contributors. The additions in this fork are by worte. Made with OpenAI ChatGPT (Codex) and Anthropic Claude (Claude Code) assistance. The cursor sprite, the medal and the sounds come from [ppy/osu-resources](https://github.com/ppy/osu-resources), and the Windows effects follow the animation code of [osu!lazer](https://github.com/ppy/osu). See [credits](CREDITS.md), [changes](CHANGELOG.md) and [contribution guidelines](CONTRIBUTING.md).

[License map](LICENSE) · [Upstream notices](NOTICE) · [Malsora License 1.0](licenses/Malsora-1.0/en.md)

Independent code is source-available under Malsora. Free sharing and internal business use are allowed. Selling the code or charging for core functionality requires separate permission. Original art uses CC BY-NC-SA 4.0, the adapted ppy menu sprite, medal and sounds CC BY-NC 4.0, animation code adapted from osu!lazer [MIT](licenses/third-party/osu-MIT.txt), original documentation CC BY-SA 4.0 and Mutter patches GPL-2.0-or-later. Check each component before redistributing.
