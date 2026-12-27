#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../.."
python3 platforms/windows/build.py
cc=${MINGW_CC:-x86_64-w64-mingw32-gcc}
(cd build && "${WINDRES:-x86_64-w64-mingw32-windres}" --preprocessor="$cc" \
    --preprocessor-arg=-E --preprocessor-arg=-xc app.rc -O coff -o app.o)
"$cc" -Ibuild -Wall -Wextra -Werror -O2 -s -mwindows platforms/windows/src/pulse.c build/app.o \
    -o dist/Windows/Mochira.exe -lgdi32 -ldwmapi -lwinmm -lmsacm32 -lopengl32 -lshell32 -ladvapi32 -lm
python3 tests/windows.py
"${CC:-cc}" -Wall -Wextra -Werror -O2 tests/pulse.c -lm -o dist/pulse-test
python3 tests/pulse.py dist/pulse-test
python3 scripts/bundle.py windows
