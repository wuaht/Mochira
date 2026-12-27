# Working on this repository

- Theme assets and compositor animation are independent. Keep the currently installed theme and desktop settings untouched unless separately requested.
- Review docs/zh-CN/history.md before changing cursor rendering. The legacy extension is retired.
- Do not hide the native pointer, inhibit cursor visibility, grab input, or write user input. Effects must be a non-reactive visual layer only. On Windows they are rendered into the system cursors (SetSystemCursor) during a click, and at rest when a cursor size is chosen, because a separate window always lags behind the pointer. Always restore the scheme with SPI_SETCURSORS on exit.
- Regressions must count clicks delivered to application widgets, not just animation callbacks. Run them in an isolated GNOME Wayland session with synthetic inputs. Avoid testing on the active desktop or force-logging out the user.
- Do not package generated outputs or user-specific GNOME settings in commits. Preserve upstream artwork attribution and its CC BY-NC 4.0 terms.
- Keep Linux backends in platforms/linux/compositors. Store patches, targets and build recipes only. Never vendor a complete compositor in Git.
- Keep all five documentation and Windows locale files in sync. Run python3 scripts/check.py.
- The original art, upstream sprite, software, docs and Mutter patch have separate terms. See LICENSE.
