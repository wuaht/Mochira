// LicenseRef-Malsora-1.0. This hidden owner is independent of the animation thread.
#include <strsafe.h>
#include "text.h"

static const wchar_t *langs[] = {L"English",L"简体中文",L"繁體中文",L"日本語",L"한국어"};
static const wchar_t *tags[] = {L"en",L"zh-CN",L"zh-TW",L"ja",L"ko"};
static const wchar_t settings[] = L"Software\\Mochira";
static const wchar_t runKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static int lang;
static DWORD choice;
static volatile DWORD sound, medal, turning, size; // Size in percent of lazer's, 0 for Windows.
static volatile LONG reload = 1;
static const BYTE volumes[] = {100,75,50,25,10}, sizes[] = {0,50,75,100,125,150,200};
static UINT taskbar;
static wchar_t exe[MAX_PATH], command[MAX_PATH+4];
static BOOL inDialog;
#define T(k) text[lang][TXT_##k]

static void language(void) {
    DWORD bytes = sizeof(choice);
    if (RegGetValueW(HKEY_CURRENT_USER, settings, L"Language", RRF_RT_REG_DWORD,
                     NULL, &choice, &bytes) != ERROR_SUCCESS || choice > 5) choice = 0;
    if (choice) { lang = (int)choice-1; return; }
    LANGID id = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(id)) {
    case LANG_CHINESE:
        lang = SUBLANGID(id) == SUBLANG_CHINESE_SIMPLIFIED ||
               SUBLANGID(id) == SUBLANG_CHINESE_SINGAPORE ? 1 : 2;
        break;
    case LANG_JAPANESE: lang = 3; break;
    case LANG_KOREAN: lang = 4; break;
    default: lang = 0;
    }
}

static DWORD setting(const wchar_t *name, DWORD fallback) {
    DWORD value, bytes = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, settings, name, RRF_RT_REG_DWORD,
                        NULL, &value, &bytes) == ERROR_SUCCESS ? value : fallback;
}

static void load(void) {
    sound = setting(L"Sound", 0) != 0;
    medal = setting(L"Medal", 1) != 0;
    turning = setting(L"Rotate", 1) != 0;
    size = min(setting(L"Size", 100), 200);
    volume = min(setting(L"Volume", 100), 100);
}

static void fail(HWND hwnd);
static void save(HWND hwnd, const wchar_t *name, DWORD value) {
    if (RegSetKeyValueW(HKEY_CURRENT_USER,settings,name,REG_DWORD,
                        &value,sizeof(value)) != ERROR_SUCCESS) fail(hwnd);
    load();
}

static BOOL starts(void) {
    wchar_t value[MAX_PATH+4];
    DWORD bytes = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, runKey, L"Mochira", RRF_RT_REG_SZ,
                        NULL, value, &bytes) == ERROR_SUCCESS && !lstrcmpiW(value, command);
}

static void fail(HWND hwnd) {
    MessageBoxW(hwnd,T(error),L"Mochira",MB_OK|MB_ICONWARNING);
}

static void openLocal(HWND hwnd, const wchar_t *relative) {
    wchar_t path[MAX_PATH];
    StringCchCopyW(path,MAX_PATH,exe);
    wchar_t *end = wcsrchr(path,L'\\');
    if (!end) return;
    end[1] = 0;
    wchar_t editor[MAX_PATH], arg[MAX_PATH+2];
    UINT n = GetSystemDirectoryW(editor, MAX_PATH);
    if (!n || n >= MAX_PATH ||
        FAILED(StringCchCatW(editor,MAX_PATH,L"\\notepad.exe")) ||
        FAILED(StringCchCatW(path,MAX_PATH,relative)) ||
        FAILED(StringCchPrintfW(arg,MAX_PATH+2,L"\"%ls\"",path)) ||
        (INT_PTR)ShellExecuteW(hwnd,L"open",editor,arg,NULL,SW_SHOW) <= 32)
        fail(hwnd);
}

static void about(HWND hwnd) {
    if (inDialog) return;
    inDialog = TRUE;
    wchar_t body[1400];
    StringCchPrintfW(body,1400,L"Mochira  %ls %ls\n© %ls\nFork: worte\n%ls: OpenAI ChatGPT (Codex), Anthropic Claude (Claude Code)\n\n"
                    L"Malsora License 1.0 · CC BY-NC-SA 4.0\nppy/osu-resources · CC BY-NC 4.0\nppy/osu · MIT\n\n%ls",
                    T(version),VERSION,T(author),T(ai),T(notice));
    MSGBOXPARAMSW box = {.cbSize=sizeof(box),.hwndOwner=hwnd,.hInstance=GetModuleHandleW(NULL),
        .lpszText=body,.lpszCaption=T(about),.dwStyle=MB_OK|MB_USERICON,.lpszIcon=MAKEINTRESOURCEW(1)};
    MessageBoxIndirectW(&box);
    inDialog = FALSE;
}

static void menu(HWND hwnd) {
    enum { START=1, SOUND, MEDAL, ROTATE, ABOUT, PROJECT, LICENSES, CREDITS, EXIT_APP, LANG_BASE=20, SIZE_BASE=30, VOLUME_BASE=40 };
    HMENU popup = CreatePopupMenu(), sub = CreatePopupMenu(), loud = CreatePopupMenu(), large = CreatePopupMenu();
    if (!popup || !sub || !loud || !large) {
        if (popup) DestroyMenu(popup);
        if (sub) DestroyMenu(sub);
        if (loud) DestroyMenu(loud);
        if (large) DestroyMenu(large);
        return;
    }
    wchar_t title[100];
    StringCchPrintfW(title,100,L"%ls  %ls",T(version),VERSION);
    AppendMenuW(popup,MF_GRAYED,0,L"Mochira");
    AppendMenuW(popup,MF_GRAYED,0,title);
    AppendMenuW(popup,MF_SEPARATOR,0,NULL);
    AppendMenuW(popup,starts()?MF_CHECKED:0,START,T(start));
    for (int i=0;i<(int)sizeof(sizes);i++) {
        wchar_t percent[8] = L"Windows";
        if (sizes[i]) StringCchPrintfW(percent,8,L"%u %%",sizes[i]);
        AppendMenuW(large,MF_STRING|(sizes[i]==size?MF_CHECKED:0),SIZE_BASE+i,percent);
    }
    AppendMenuW(popup,MF_POPUP,(UINT_PTR)large,T(size));
    AppendMenuW(popup,turning?MF_CHECKED:0,ROTATE,T(rotate));
    AppendMenuW(popup,sound?MF_CHECKED:0,SOUND,T(sound));
    for (int i=0;i<(int)sizeof(volumes);i++) {
        wchar_t percent[8];
        StringCchPrintfW(percent,8,L"%u %%",volumes[i]);
        AppendMenuW(loud,MF_STRING|(volumes[i]==volume?MF_CHECKED:0),VOLUME_BASE+i,percent);
    }
    AppendMenuW(popup,MF_POPUP,(UINT_PTR)loud,T(volume));
    AppendMenuW(popup,medal?MF_CHECKED:0,MEDAL,T(medal));
    for (int i=0;i<=5;i++) AppendMenuW(sub,MF_STRING,LANG_BASE+i,i?langs[i-1]:T(auto));
    CheckMenuRadioItem(sub,LANG_BASE,LANG_BASE+5,LANG_BASE+choice,MF_BYCOMMAND);
    AppendMenuW(popup,MF_POPUP,(UINT_PTR)sub,T(language));
    AppendMenuW(popup,MF_SEPARATOR,0,NULL);
    AppendMenuW(popup,MF_STRING,ABOUT,T(about));
    AppendMenuW(popup,MF_STRING,PROJECT,T(project));
    AppendMenuW(popup,MF_STRING,LICENSES,T(license));
    AppendMenuW(popup,MF_STRING,CREDITS,T(credits));
    AppendMenuW(popup,MF_SEPARATOR,0,NULL);
    AppendMenuW(popup,MF_STRING,EXIT_APP,T(quit));
    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    int selected = TrackPopupMenu(popup,TPM_RIGHTBUTTON|TPM_RETURNCMD,pt.x,pt.y,0,hwnd,NULL);
    PostMessageW(hwnd,WM_NULL,0,0);
    DestroyMenu(popup);
    if (selected >= VOLUME_BASE) {
        save(hwnd,L"Volume",volumes[selected-VOLUME_BASE]);
        tap(1.,0.);
    } else if (selected >= SIZE_BASE) {
        save(hwnd,L"Size",sizes[selected-SIZE_BASE]);
        InterlockedExchange(&reload,1);
    } else if (selected >= LANG_BASE) {
        DWORD value = selected-LANG_BASE;
        if (RegSetKeyValueW(HKEY_CURRENT_USER,settings,L"Language",REG_DWORD,
                            &value,sizeof(value)) != ERROR_SUCCESS) fail(hwnd);
        language();
    } else if (selected == START) {
        LSTATUS rc = starts() ? RegDeleteKeyValueW(HKEY_CURRENT_USER,runKey,L"Mochira") :
            RegSetKeyValueW(HKEY_CURRENT_USER,runKey,L"Mochira",REG_SZ,command,
                            (lstrlenW(command)+1)*sizeof(wchar_t));
        if (rc != ERROR_SUCCESS) fail(hwnd);
    } else if (selected == SOUND) save(hwnd,L"Sound",!sound);
    else if (selected == ROTATE) save(hwnd,L"Rotate",!turning);
    else if (selected == MEDAL) save(hwnd,L"Medal",!medal);
    else if (selected == ABOUT) about(hwnd);
    else if (selected == PROJECT) {
        if ((INT_PTR)ShellExecuteW(hwnd,L"open",L"https://github.com/dm192/Osu-Outline-Complete",
                                  NULL,NULL,SW_SHOW) <= 32) fail(hwnd);
    } else if (selected == LICENSES) {
        wchar_t relative[100];
        StringCchPrintfW(relative,100,L"licenses\\Malsora-1.0\\%ls.md",tags[lang]);
        openLocal(hwnd,relative);
    } else if (selected == CREDITS) openLocal(hwnd,L"NOTICE");
    else if (selected == EXIT_APP) DestroyWindow(hwnd);
}

static LRESULT CALLBACK owner(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    if (taskbar && msg == taskbar) {
        if (!Shell_NotifyIconW(NIM_ADD,&tray)) SetTimer(hwnd,2,1000,NULL);
        return 0;
    }
    switch (msg) {
    case WM_TIMER:
        if (Shell_NotifyIconW(NIM_ADD,&tray)) KillTimer(hwnd,2);
        return 0;
    case WM_SETTINGCHANGE:
        language();
        if (w == SPI_SETCURSORS) InterlockedExchange(&reload,1);
        return 0;
    // Windows reloads its cursors, and the size follows the screen height.
    case WM_DISPLAYCHANGE: InterlockedExchange(&reload,1); return 0;
    case TRAY:
        if (!inDialog && l == WM_RBUTTONUP) menu(hwnd);
        else if (l == WM_LBUTTONDBLCLK) about(hwnd);
        return 0;
    case WM_DESTROY:
        KillTimer(hwnd,2);
        Shell_NotifyIconW(NIM_DELETE,&tray);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd,msg,w,l);
}
