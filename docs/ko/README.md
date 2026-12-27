# [Mochira](../../README.md)

**독립적인 비공식 커뮤니티 작품입니다. osu!, ppy Pty Ltd 및 해당 팀과 소속 관계가 없으며 이들의 허가, 후원 또는 보증을 받지 않았습니다.**

## 다운로드

같은 Release의 SHA256SUMS와 대조하십시오. 49개 상태 중 대기와 백그라운드 작업은 48프레임으로 움직입니다. 테마만으로는 클릭에 반응하지 않습니다.

[GitHub Releases](https://github.com/dm192/Osu-Outline-Complete/releases) · `sha256sum <file>` · `Get-FileHash <file>`

## Windows x64

Setup은 현재 사용자용입니다. 구성표 적용과 로그인 시 시작은 선택 사항입니다. 휴대용은 고정 폴더에 압축을 풀고 마우스 → 포인터에서 파일을 지정한 뒤 Mochira.exe를 실행합니다. 트레이 아이콘을 우클릭하면 버전, 언어, 자동 시작, 커서 크기, 회전, 클릭 소리와 크기, Hamster Wheel 메달, 정보, 종료를 사용할 수 있습니다. 마우스 버튼 다섯 개 중 하나를 누르는 동안 색상, 크기, 드래그 회전 효과를 시스템 커서에 직접 그리고, 끝나면 현재 구성표를 다시 불러옵니다. 포인터는 항상 표시됩니다. 앱 고유 커서는 바뀌지 않습니다. 아이콘이 없다면 숨겨진 아이콘을 확인하십시오. 휴대용 이동이나 삭제 전 자동 시작을 끄고 종료한 뒤 다른 구성표를 선택하십시오. 설치판은 종료한 뒤 설정에서 제거합니다. 적용된 구성표가 그대로면 백업을 복원합니다.

### 커서 효과

| 설정 | 기본값 | 설명 |
| --- | --- | --- |
| 커서 크기 | 100 % | osu!lazer 기준 50~200 %. 앱이 실행되는 동안만 적용됩니다. Windows를 선택하면 시스템 크기를 유지합니다. |
| 드래그할 때 회전 | 켜짐 | osu!lazer처럼 드래그 방향에 따라 커서가 회전합니다. |
| 클릭 소리 | 꺼짐 | 누를 때 osu!lazer의 클릭 소리를 재생하고, 놓을 때는 더 작게 재생합니다. |
| 소리 크기 | 100 % | 10~100 %. 클릭 소리와 메달 소리에 모두 적용됩니다. |
| Hamster Wheel 메달 | 켜짐 | 한 번의 드래그로 100바퀴를 돌린 뒤 놓으면 앱 시작마다 한 번 소리와 함께 메달 화면이 표시됩니다. 클릭 소리가 꺼져 있어도 재생됩니다. 클릭은 그대로 통과합니다. 회전이 켜져 있어야 합니다. |

## Linux · Xcursor

Xcursor를 `~/.local/share/icons/`에 풀고 바탕 화면 설정에서 Mochira를 선택합니다. 삭제 전 다른 테마로 바꾸십시오. 이전 모양을 기억하는 앱은 다시 시작하십시오. 이전 GNOME 확장은 필요 없습니다.

### GNOME Wayland · Mutter

누르면 작아지고 드래그 중 유지되며 놓으면 돌아오는 기능은 아래 버전과 정확히 일치해야 합니다. Tools를 새 폴더에 풀고 해당 deb를 install.sh 옆에 둡니다. 일반 사용자로 실행하며 패키지 작업만 sudo를 요청합니다. 직접 다시 로그인한 뒤 확인하십시오. 같은 폴더에서 TTY로도 복구할 수 있으며 다시 로그인하면 적용됩니다. 버전이 다르면 다음 로그인부터 기본 라이브러리를 사용합니다. 강제로 다운그레이드하지 마십시오.

Ubuntu 26.04 amd64 · libmutter-18-0 `50.1-0ubuntu2.6` · gnome-shell `50.1-0ubuntu1.5`

| Install | Verify | Rollback |
| --- | --- | --- |
| `bash install.sh` | `bash verify.sh` | `bash rollback.sh` |

## 빌드 및 기여

Python 3, Pillow, Inkscape가 필요하며 Linux에서는 DejaVu 글꼴도 필요합니다. Windows에서는 windres가 포함된 x64 MinGW-w64와 Inno Setup 7.1.1을 준비하고 PATH 또는 ISCC로 컴파일러를 지정하십시오. Ubuntu 의존성은 CI 절차를 참고하십시오. 루트에서 필요한 명령을 실행하면 dist/releases에 저장됩니다. 버전을 생략하면 개발판이 됩니다.

```sh
python3 scripts/check.py
python3 scripts/build.py theme --version 1.2.3
python3 scripts/build.py windows --version 1.2.3
python3 scripts/build.py linux --list-targets
python3 scripts/build.py linux --target auto --version 1.2.3
```

`platforms/linux/compositors/`에 버전별 대상, 패치, 테스트, 복구 절차를 추가합니다. `platforms/linux/common/README.md`를 참고하여 격리 환경에서 위젯이 받은 클릭을 검증합니다. 5개 언어를 동기화하십시오. 이름이 x.y.z이고 태그가 x.y.z 또는 vx.y.z인 정식 Release를 게시하면 CI가 실행됩니다. macOS TODO는 관리자가 Mac을 가지고 있지 않아 보류 중입니다.

## 허락과 예시

독립 코드는 기업 내부 사용과 소스 공개 없이 수정 바이너리 무료 공유가 가능합니다. 소스나 프로그램 판매 및 핵심 기능 과금에는 별도 서면 허락이 필요합니다. 선택적인 별도 지원은 유료로 제공할 수 있습니다. 그림에는 별도 제한이 적용됩니다. 영문 원문이 우선하며 구체적인 거래는 법률 전문가와 검토하십시오.

[LICENSE](../../LICENSE) · [NOTICE](../../NOTICE) · [CREDITS](../../CREDITS.md) · [Malsora License 1.0](../../licenses/Malsora-1.0/ko.md) · [English](../../licenses/Malsora-1.0/en.md)

- Code — LicenseRef-Malsora-1.0
- Art — CC BY-NC-SA 4.0
- ppy/osu-resources — CC BY-NC 4.0
- ppy/osu — MIT
- Docs — CC BY-SA 4.0
- Mutter — GPL-2.0-or-later

### 저작권 양식

```
Copyright © <연도, 권리자>
SPDX-License-Identifier: LicenseRef-Malsora-1.0
```

### 별도 예외 양식

당사자와 권한, 버전, 기능, 경로, 요금, 기간, 해당 조항, 조건, 서명 및 날짜를 기재합니다. 빈 양식은 허락을 부여하지 않습니다.

### 버전 기록

1.0이 첫 버전입니다.

Malsa (dm192) & contributors · Fork — worte · AI assistance — OpenAI ChatGPT (Codex), Anthropic Claude (Claude Code)
