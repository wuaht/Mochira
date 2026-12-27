# [Mochira](../../README.md)

**Unofficial community work. No affiliation with, authorization, sponsorship or endorsement by osu!, ppy Pty Ltd or their teams.**

## Downloads

Compare the file digest with SHA256SUMS on the same Release. The 49 states include 48-frame wait and progress animations. A theme alone does not react to clicks.

[GitHub Releases](https://github.com/dm192/Osu-Outline-Complete/releases) · `sha256sum <file>` · `Get-FileHash <file>`

## Windows x64

Run Setup for your account. Applying the scheme and starting at sign-in are optional. For portable use, extract the ZIP to a permanent folder, assign cursor files in Mouse → Pointers and run Mochira.exe. Right-click the tray icon for version, language, startup, cursor size, rotation, click sound and its volume, the Hamster Wheel medal, About and Exit. While any of the five mouse buttons is held, the app renders the tint, scaling and drag rotation into the system cursors and then reloads your scheme. The pointer is never hidden. Cursors drawn by individual applications stay unchanged. If the tray icon is missing, check hidden icons. Before moving or deleting a portable copy, turn off startup, exit and select another scheme. Exit before uninstalling Setup through Settings. An unchanged active scheme is restored from backup.

### Cursor effects

| Setting | Default | Effect |
| --- | --- | --- |
| Cursor size | 100 % | 50 to 200 %, relative to osu!lazer. Lasts while the app runs. Windows keeps the system size. |
| Rotate while dragging | On | The cursor turns with the drag direction, like in osu!lazer. |
| Click sound | Off | Plays osu!lazer's click sound on press and, more quietly, on release. |
| Sound volume | 100 % | 10 to 100 %. Applies to the click and medal sounds. |
| Hamster Wheel medal | On | Turn the cursor 100 full times in one drag and let go. The splash with its own sound appears once per app start, even with the click sound off. Clicks pass through. Needs rotation. |

## Linux · Xcursor

Extract the Xcursor archive under `~/.local/share/icons/` and choose Mochira in desktop settings. To remove it, select another theme first. Restart applications that cache cursors. The retired GNOME extension is unnecessary.

### GNOME Wayland · Mutter

Native press, hold, drag and release scaling requires the exact versions below. Extract Tools in a new folder and put its matching deb beside install.sh. Run as the desktop user. Only package management prompts for sudo. Sign out manually and back in before verification. Roll back from the same directory, even from a TTY, then sign in again. A version mismatch falls back to stock on the next login. Do not downgrade to force compatibility.

Ubuntu 26.04 amd64 · libmutter-18-0 `50.1-0ubuntu2.6` · gnome-shell `50.1-0ubuntu1.5`

| Install | Verify | Rollback |
| --- | --- | --- |
| `bash install.sh` | `bash verify.sh` | `bash rollback.sh` |

## Build and contribute

Use Python 3, Pillow and Inkscape. Linux also needs DejaVu fonts. Windows needs x64 MinGW-w64 with windres and Inno Setup 7.1.1 on PATH or set ISCC to the compiler. Install the matching Ubuntu build dependencies using the CI recipe. Run the relevant command at the repository root. Output goes to dist/releases. Omit the version for a development build.

```sh
python3 scripts/check.py
python3 scripts/build.py theme --version 1.2.3
python3 scripts/build.py windows --version 1.2.3
python3 scripts/build.py linux --list-targets
python3 scripts/build.py linux --target auto --version 1.2.3
```

Add versioned targets, patches, tests and rollback under `platforms/linux/compositors/`. See `platforms/linux/common/README.md`. Test clicks delivered to real widgets in isolation. Keep all five languages synchronized. Publishing a stable Release named x.y.z with matching tag x.y.z or vx.y.z triggers CI. macOS TODO is pending because the maintainer has no Mac.

## Rights and examples

Independent code permits internal business use and free modified binaries without source disclosure. Selling source, binaries or access to core functions needs written permission. Optional paid support is allowed. Artwork restrictions remain separate. The English license controls. Obtain legal review for specific transactions.

[LICENSE](../../LICENSE) · [NOTICE](../../NOTICE) · [CREDITS](../../CREDITS.md) · [Malsora License 1.0](../../licenses/Malsora-1.0/en.md) · [English](../../licenses/Malsora-1.0/en.md)

- Code — LicenseRef-Malsora-1.0
- Art — CC BY-NC-SA 4.0
- ppy/osu-resources — CC BY-NC 4.0
- ppy/osu — MIT
- Docs — CC BY-SA 4.0
- Mutter — GPL-2.0-or-later

### Copyright template

```
Copyright © <year, rights holder>
SPDX-License-Identifier: LicenseRef-Malsora-1.0
```

### Separate exception template

Identify parties and authority, versions, functions, channels, fees, term, affected clauses, conditions, signatures and date. A blank template grants nothing.

### Version history

1.0 is the initial release.

Malsa (dm192) & contributors · Fork — worte · AI assistance — OpenAI ChatGPT (Codex), Anthropic Claude (Claude Code)
