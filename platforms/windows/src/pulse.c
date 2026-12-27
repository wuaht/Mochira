// Renders the feedback into the system cursors themselves, so it moves with the
// pointer. No mouse hooks, hidden pointer or input injection.
#define UNICODE
#define _UNICODE
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <math.h>
#include <stdint.h>

#include "feedback.h"

enum { TRAY = WM_APP + 1 };
static NOTIFYICONDATAW tray;
static HDC canvas;
static volatile LONG quitting;
#include "sound.h"
#include "medal.h"
#include "tray.h"

static const struct { WORD id; const wchar_t *name; } roles[] = {
    {32512,L"Arrow"}, {32513,L"IBeam"}, {32514,L"Wait"}, {32515,L"Crosshair"},
    {32516,L"UpArrow"}, {32631,L"NWPen"}, {32642,L"SizeNWSE"}, {32643,L"SizeNESW"},
    {32644,L"SizeWE"}, {32645,L"SizeNS"}, {32646,L"SizeAll"}, {32648,L"No"},
    {32649,L"Hand"}, {32650,L"AppStarting"}, {32651,L"Help"}, {32671,L"Pin"},
    {32672,L"Person"}};
enum { ROLES = sizeof(roles)/sizeof(*roles) };
// Large images of the user's scheme. Width 0 marks roles without one.
static Shape originals[ROLES];
// Roles that do not show their resting image.
static BOOL touched[ROLES], dirty;

// GetIconInfo returns private GDI bitmaps, but the cursor handle stays borrowed.
// shortcut: animated cursors yield their first frame, so the busy ring pauses
// during a click. Step through DrawIconEx frames if that matters.
static BOOL read_shape(HCURSOR cursor, Shape *s) {
    ICONINFO icon = {0};
    BITMAP bm;
    BOOL ok = FALSE;
    if (!GetIconInfo(cursor, &icon)) return FALSE;
    HBITMAP bitmap = icon.hbmColor ? icon.hbmColor : icon.hbmMask;
    if (!GetObjectW(bitmap, sizeof(bm), &bm)) goto done;
    int w = bm.bmWidth, h = icon.hbmColor ? bm.bmHeight : bm.bmHeight/2;
    if (w <= 0 || h <= 0 || w > MAX_CURSOR || h > MAX_CURSOR ||
        icon.xHotspot >= (DWORD)w || icon.yHotspot >= (DWORD)h) goto done;
    s->width = w;
    s->height = h;
    s->hot_x = icon.xHotspot;
    s->hot_y = icon.yHotspot;
    BITMAPINFO format = {.bmiHeader = {.biSize = sizeof(BITMAPINFOHEADER),
        .biWidth = w, .biHeight = -h, .biPlanes = 1, .biBitCount = 32,
        .biCompression = BI_RGB}};
    static uint32_t mask[2 * MAX_CURSOR * MAX_CURSOR];
    uint32_t any = 0;
    if (icon.hbmColor) {
        if (GetDIBits(canvas, icon.hbmColor, 0, h, s->pixel, &format, DIB_RGB_COLORS) != h)
            goto done;
        if (bm.bmBitsPixel == 32)
            for (int i = 0; i < w*h; ++i) any |= s->pixel[i] >> 24;
    }
    if (!any) {
        // Legacy masks have AND on top and XOR below for monochrome cursors.
        // Inverting pixels have no colour of their own and are drawn black.
        int rows = icon.hbmColor ? h : 2*h;
        format.bmiHeader.biHeight = -rows;
        format.bmiHeader.biSizeImage = 0;
        if (!icon.hbmMask ||
            GetDIBits(canvas, icon.hbmMask, 0, rows, mask, &format, DIB_RGB_COLORS) != rows)
            goto done;
        for (int i = 0; i < w*h; ++i) {
            BOOL and = mask[i] & 255, xor = !icon.hbmColor && (mask[i+w*h] & 255);
            uint32_t rgb = icon.hbmColor ? s->pixel[i] & 0xffffff : xor && !and ? 0xffffff : 0;
            s->pixel[i] = and && !xor ? 0 : 0xff000000 | rgb;
            any |= s->pixel[i];
        }
    }
    ok = any != 0;
done:
    if (icon.hbmMask) DeleteObject(icon.hbmMask);
    if (icon.hbmColor) DeleteObject(icon.hbmColor);
    return ok;
}

static BOOL replace(int role, const Shape *s) {
    BITMAPV5HEADER format = {.bV5Size = sizeof(format), .bV5Width = s->width,
        .bV5Height = -s->height, .bV5Planes = 1, .bV5BitCount = 32,
        .bV5Compression = BI_BITFIELDS, .bV5RedMask = 0xff0000, .bV5GreenMask = 0xff00,
        .bV5BlueMask = 0xff, .bV5AlphaMask = 0xff000000};
    void *bits;
    BOOL ok = FALSE;
    ICONINFO icon = {.fIcon = FALSE, .xHotspot = s->hot_x, .yHotspot = s->hot_y};
    icon.hbmColor = CreateDIBSection(NULL, (BITMAPINFO *)&format, DIB_RGB_COLORS, &bits, NULL, 0);
    icon.hbmMask = CreateBitmap(s->width, s->height, 1, 1, NULL);
    if (icon.hbmColor && icon.hbmMask) {
        CopyMemory(bits, s->pixel, sizeof(*s->pixel) * s->width * s->height);
        HCURSOR cursor = CreateIconIndirect(&icon);
        // On success the system owns and destroys the cursor.
        ok = cursor && SetSystemCursor(cursor, roles[role].id);
        if (cursor && !ok) DestroyCursor(cursor);
    }
    if (icon.hbmColor) DeleteObject(icon.hbmColor);
    if (icon.hbmMask) DeleteObject(icon.hbmMask);
    return ok;
}

// Loads the scheme's file at the given size. Windows picks the closest image.
static HCURSOR load_file(int role, int side, BOOL animated) {
    wchar_t path[MAX_PATH];
    DWORD bytes = sizeof(path);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", roles[role].name,
                     RRF_RT_REG_SZ, NULL, path, &bytes) != ERROR_SUCCESS || !path[0]) return NULL;
    int length = lstrlenW(path);
    if (animated && (length < 4 || lstrcmpiW(path+length-4, L".ani"))) return NULL;
    return LoadImageW(NULL, path, IMAGE_CURSOR, side, side, LR_LOADFROMFILE);
}

// lazer draws its cursor 30.7 units large, including the margin of our images.
static int chosen_size(void) {
    return (int)(GetSystemMetrics(SM_CYSCREEN) / 768. * 30.7 * size / 100. + .5);
}

// Shows every touched cursor at rest: the user's scheme as Windows loads it, or
// the chosen size. Fails on the secure desktop, then the next tick tries again.
static void rest(void) {
    if (!dirty) return;
    if (!size || quitting) {
        if (!SystemParametersInfoW(SPI_SETCURSORS, 0, NULL, 0)) return;
        ZeroMemory(touched, sizeof(touched));
        dirty = FALSE;
        return;
    }
    static const Pulse still = {.scale = 1.};
    static Shape frame;
    dirty = FALSE;
    for (int i = 0; i < ROLES; ++i) {
        if (!touched[i]) continue;
        // Windows scales animated cursors itself, which keeps them moving.
        HCURSOR moving = load_file(i, chosen_size(), TRUE);
        if (moving) {
            touched[i] = !SetSystemCursor(moving, roles[i].id);
            if (touched[i]) DestroyCursor(moving);
        } else {
            render(&originals[i], &still, &frame);
            touched[i] = !replace(i, &frame);
        }
        dirty |= touched[i];
    }
}

// Reads the user's scheme again after a start, a changed scheme or a new size.
static void prepare(void) {
    if (!InterlockedExchange(&reload, 0)) return;
    if (!SystemParametersInfoW(SPI_SETCURSORS, 0, NULL, 0)) {
        InterlockedExchange(&reload, 1);
        return;
    }
    dirty = FALSE;
    for (int i = 0; i < ROLES; ++i) {
        Shape *s = &originals[i];
        HCURSOR live = LoadCursorW(NULL, MAKEINTRESOURCEW(roles[i].id));
        touched[i] = FALSE;
        if (!live || !read_shape(live, s)) {
            s->width = 0;
            continue;
        }
        int shown = size ? chosen_size() : s->width;
        // Shrinking a large image keeps rotated edges sharp.
        HCURSOR file = load_file(i, min(max(shown, 96), MAX_CURSOR), FALSE);
        if (!file || !read_shape(file, s)) read_shape(live, s);
        if (file) DestroyCursor(file);
        s->ratio = (double)s->width / shown;
        if (size) touched[i] = dirty = TRUE;
    }
}

// One frame. Returns whether an animation is running.
static BOOL tick(int buttons, POINT at, HCURSOR current, double now) {
    static Pulse pulse;
    static Shape frame;
    static HCURSOR shown;
    static double scale, light, angle;
    double unit = GetSystemMetrics(SM_CYSCREEN) / 768.;
    pulse.fixed = !turning;
    BOOL running = advance(&pulse, buttons, now, at.x / unit, at.y / unit);
    // The client does not reveal lazer's condition. Players report 100 turns.
    if (pulse.spins >= 100. && medal) unlock();
    pulse.spins = 0.;
    if (!running) {
        prepare();
        rest();
        shown = NULL;
        return FALSE;
    }
    // Cursors owned by an application cannot be replaced and stay as they are.
    int role = 0;
    while (role < ROLES && LoadCursorW(NULL, MAKEINTRESOURCEW(roles[role].id)) != current) ++role;
    if (!current || role == ROLES || !originals[role].width) return TRUE;
    if (current == shown && scale == pulse.scale && light == pulse.light && angle == pulse.angle)
        return TRUE;
    render(&originals[role], &pulse, &frame);
    if (replace(role, &frame)) touched[role] = dirty = TRUE;
    shown = current;
    scale = pulse.scale;
    light = pulse.light;
    angle = pulse.angle;
    return TRUE;
}

// A separate thread keeps animating while the tray menu runs its modal loop.
static DWORD WINAPI animate(void *unused) {
    (void)unused;
    LARGE_INTEGER ticks, frequency;
    QueryPerformanceFrequency(&frequency);
    canvas = CreateCompatibleDC(NULL);
    POINT at = {0, 0};
    int previous = 0;
    while (!quitting) {
        static const int keys[] = {VK_LBUTTON, VK_RBUTTON, VK_MBUTTON, VK_XBUTTON1, VK_XBUTTON2};
        int buttons = 0;
        for (int i = 0; i < 5; ++i) buttons |= (GetAsyncKeyState(keys[i]) & 0x8000 ? 1 : 0) << i;
        QueryPerformanceCounter(&ticks);
        CURSORINFO info = {.cbSize = sizeof(info)};
        BOOL visible = GetCursorInfo(&info) && info.flags == CURSOR_SHOWING;
        if (visible) at = info.ptScreenPos;
        if (sound && visible && buttons != previous && (!buttons || buttons & ~previous)) {
            double x = (at.x - GetSystemMetrics(SM_XVIRTUALSCREEN)) /
                       (double)GetSystemMetrics(SM_CXVIRTUALSCREEN);
            tap(buttons ? 1. : .8, fmax(-.6, fmin(.6, (2.*x - 1.) * .6)));
        }
        previous = buttons;
        // DwmFlush waits for the next screen refresh.
        if (!tick(buttons, at, visible ? info.hCursor : NULL,
                  ticks.QuadPart * 1000. / frequency.QuadPart) || FAILED(DwmFlush())) Sleep(10);
    }
    dirty = TRUE;
    rest();
    DeleteDC(canvas);
    return 0;
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE prev, LPSTR cmd, int show) {
    (void)prev; (void)cmd; (void)show;
    HANDLE mutex = CreateMutexW(NULL, FALSE, L"Local\\OsuOutlinePulse");
    if (!mutex || GetLastError() == ERROR_ALREADY_EXISTS) return 1;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    WNDCLASSW cls = {.lpfnWndProc = owner, .hInstance = instance, .lpszClassName = L"MochiraTray"};
    cls.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(1));
    if (!RegisterClassW(&cls)) return 1;
    HWND control = CreateWindowExW(WS_EX_TOOLWINDOW,cls.lpszClassName,L"Mochira",
                                    WS_POPUP,0,0,0,0,NULL,NULL,instance,NULL);
    DWORD length = GetModuleFileNameW(NULL,exe,MAX_PATH);
    if (!control || !length || length >= MAX_PATH) return 1;
    StringCchPrintfW(command,MAX_PATH+4,L"\"%ls\"",exe);
    taskbar = RegisterWindowMessageW(L"TaskbarCreated");
    language();
    load();
    tray.cbSize = sizeof(tray);
    tray.hWnd = control;
    tray.uID = 1;
    tray.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    tray.uCallbackMessage = TRAY;
    tray.hIcon = LoadImageW(instance,MAKEINTRESOURCEW(2),IMAGE_ICON,GetSystemMetrics(SM_CXSMICON),GetSystemMetrics(SM_CYSMICON),LR_SHARED);
    lstrcpyW(tray.szTip, L"Mochira " VERSION);
    if (!Shell_NotifyIconW(NIM_ADD, &tray)) return 1;
    HANDLE thread = CreateThread(NULL, 0, animate, NULL, 0, NULL);
    if (!thread) {
        Shell_NotifyIconW(NIM_DELETE, &tray);
        return 1;
    }
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) DispatchMessageW(&msg);
    InterlockedExchange(&quitting, 1);
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    CloseHandle(mutex);
    return 0;
}
