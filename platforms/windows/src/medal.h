// lazer's medal splash for "Hamster Wheel", timed like MedalAnimation and
// DrawableMedal. A click-through OpenGL window, so it can never swallow input.
#include <GL/gl.h>
#ifndef GL_BGRA_EXT
#define GL_BGRA_EXT 0x80E1
#endif

enum { SPIN_W = 754, SPIN_H = 756, MEDAL_W = 454, MEDAL_H = 481 };
static const double BLUE[] = {.4, .8, 1.}; // #66ccff
static double fade;

static double ramp(double t, double from, double time) {
    return fmax(0., fmin(1., (t - from) / time));
}
static double elastic(double t) {
    return 1. - exp2(-10.*t) * cos(20.9439510239*t) - exp2(-11.)*t;
}
static double expo(double t) { return 1. - exp2(-10.*t) + exp2(-10.)*t; }

static void colour(double r, double g, double b, double a) {
    a *= fade;
    glColor4d(r*a, g*a, b*a, a);
}
// Zero alpha in premultiplied blending adds light.
static void glow(double a) { glColor4d(BLUE[0]*a*fade, BLUE[1]*a*fade, BLUE[2]*a*fade, 0.); }

static GLuint upload(const void *bgra, int w, int h) {
    GLuint id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_BGRA_EXT, GL_UNSIGNED_BYTE, bgra);
    return id;
}

typedef struct { GLuint id; double w, h; } Label;

// White text of the given line height, measured in lazer units.
static Label label(const wchar_t *text, double height, int weight, double unit) {
    HDC dc = CreateCompatibleDC(NULL);
    HFONT font = CreateFontW((int)(height*unit*1.15), 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET,
                             0, 0, ANTIALIASED_QUALITY, 0, L"Segoe UI");
    SIZE size = {0};
    SelectObject(dc, font);
    GetTextExtentPoint32W(dc, text, lstrlenW(text), &size);
    BITMAPINFO format = {.bmiHeader = {.biSize = sizeof(BITMAPINFOHEADER), .biWidth = size.cx,
        .biHeight = -size.cy, .biPlanes = 1, .biBitCount = 32, .biCompression = BI_RGB}};
    uint32_t *px = NULL;
    HBITMAP dib = CreateDIBSection(dc, &format, DIB_RGB_COLORS, (void **)&px, NULL, 0);
    Label out = {0, size.cx/unit, size.cy/unit};
    if (dib) {
        HGDIOBJ old = SelectObject(dc, dib);
        SetTextColor(dc, 0xffffff);
        SetBkColor(dc, 0);
        TextOutW(dc, 0, 0, text, lstrlenW(text));
        GdiFlush();
        for (int i = 0; i < size.cx*size.cy; ++i) px[i] = (px[i] & 255) * 0x01010101u;
        out.id = upload(px, size.cx, size.cy);
        SelectObject(dc, old);
        DeleteObject(dib);
    }
    DeleteDC(dc);
    DeleteObject(font);
    return out;
}

static void quad(GLuint id, double x, double y, double w, double h) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id);
    glBegin(GL_QUADS);
    glTexCoord2d(0, 0); glVertex2d(x, y);
    glTexCoord2d(1, 0); glVertex2d(x+w, y);
    glTexCoord2d(1, 1); glVertex2d(x+w, y+h);
    glTexCoord2d(0, 1); glVertex2d(x, y+h);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

// A ring whose opacity runs from a to b, for discs, borders and soft edges.
static void band(double r0, double a, double r1, double b, const double *rgb, int light) {
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 180; ++i) {
        double c = cos(i * 3.14159265358979 / 90), s = sin(i * 3.14159265358979 / 90);
        if (light) glow(a); else colour(rgb[0], rgb[1], rgb[2], a);
        glVertex2d(r0*c, r0*s);
        if (light) glow(b); else colour(rgb[0], rgb[1], rgb[2], b);
        glVertex2d(r1*c, r1*s);
    }
    glEnd();
}

static void draw(double t, double half, double unit, GLuint spin, GLuint medal, const Label text[3]) {
    static const double white[] = {1, 1, 1}, body[] = {5/255., 38/255., 47/255.}; // #05262f
    double top = 385.;
    // The dim flashes white first.
    double flash = 1. - ramp(t, 0, 400);
    colour(flash, flash, flash, 60/255. + (.25 - 60/255.) * flash);
    glRectd(-half, -top, half, top);

    glPushMatrix();
    glRotated(360. * t / 40000., 0, 0, 1);
    colour(1, 1, 1, .1 * ramp(t, 200, 800)); // The sprite itself is black.
    quad(spin, -450, -450, 900, 900);
    glPopMatrix();

    double strip = 1. - pow(1. - ramp(t, 800, 900), 5.), shown = ramp(t, 800, 900);
    for (int side = -1; side <= 1; side += 2) {
        double near_x = side*200., far_x = side*(200. + (half-200.) * strip);
        glBegin(GL_QUADS);
        colour(1, 1, 1, shown); glVertex2d(near_x, -2.5); glVertex2d(near_x, 2.5);
        colour(1, 1, 1, 0); glVertex2d(far_x, 2.5); glVertex2d(far_x, -2.5);
        for (int k = -1; k <= 1; k += 2) {
            glow(.35*shown); glVertex2d(near_x, k*2.5);
            glow(0); glVertex2d(near_x, k*50.); glVertex2d(far_x, k*50.); glVertex2d(far_x, k*2.5);
        }
        glEnd();
    }

    double disc = ramp(t, 200, 400);
    for (int i = 0; i < 300; ++i) {
        double life = t/500. + i/300., age = life - floor(life);
        // A stateless hash gives every particle a random direction per life.
        uint32_t seed = ((uint32_t)floor(life)*300 + i) * 1654435761u;
        seed = (seed ^ seed >> 15) * 2246822519u;
        seed ^= seed >> 13;
        double angle = seed * (6.283185307 / 4294967296.), r = 200. + 200.*age;
        glBegin(GL_TRIANGLE_FAN);
        glow(disc * (1. - age));
        glVertex2d(r*cos(angle), r*sin(angle));
        glow(0);
        for (int k = 0; k <= 10; ++k)
            glVertex2d(r*cos(angle) + 5*cos(k*.6283185307), r*sin(angle) + 5*sin(k*.6283185307));
        glEnd();
    }

    double scale = .8 + .2 * elastic(ramp(t, 200, 800)), px = 1. / unit;
    glPushMatrix();
    glScaled(scale, scale, 1);
    band(200, .5*disc, 225, .15*disc, NULL, 1);
    band(225, .15*disc, 250, 0, NULL, 1);
    band(0, disc, 197, disc, body, 0);
    glPushMatrix();
    glRotated(360. * t / 20000., 0, 0, 1);
    colour(1, 1, 1, .25 * disc);
    // 420 units wide, cut off by the border.
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, spin);
    glBegin(GL_TRIANGLE_FAN);
    glTexCoord2d(.5, .5); glVertex2d(0, 0);
    for (int i = 0; i <= 180; ++i) {
        double c = cos(i * 3.14159265358979 / 90), s = sin(i * 3.14159265358979 / 90);
        glTexCoord2d(.5 + c*197/420, .5 + s*197/420);
        glVertex2d(197*c, 197*s);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
    band(195-px, 0, 195, disc, white, 0);
    band(195, disc, 200, disc, white, 0);
    band(200, disc, 200+px, 0, white, 0);

    // Icon, then "medal unlocked", then name and description.
    double unlocked = expo(ramp(t, 1700, 900)), full = expo(ramp(t, 2600, 900));
    double size = 1. - .24*unlocked - .16*full;
    glTranslated(0, -30.*unlocked - 30.*full, 0);
    glScaled(size, size, 1);
    double pop = elastic(ramp(t, 800, 900));
    colour(1, 1, 1, disc * ramp(t, 800, 900));
    quad(medal, -93*pop, -98.5*pop, 186*pop, 197*pop);
    const double place[3][4] = {{108.5, .76, 1700, 900}, {166, .6, 2600, 1000}, {204, .6, 2600, 1800}};
    for (int i = 0; i < 3; ++i) {
        double w = text[i].w/place[i][1], h = text[i].h/place[i][1], a = ramp(t, place[i][2], place[i][3]);
        if (i == 2) colour(.6, 14/15., 1, a); else colour(1, 1, 1, a); // #99eeff
        quad(text[i].id, -w/2, place[i][0], w, h);
    }
    glPopMatrix();
}

static DWORD WINAPI splash(void *unused) {
    (void)unused;
    POINT at = {0, 0};
    MONITORINFO monitor = {.cbSize = sizeof(monitor)};
    GetCursorPos(&at);
    if (!GetMonitorInfoW(MonitorFromPoint(at, MONITOR_DEFAULTTOPRIMARY), &monitor)) return 1;
    int w = monitor.rcMonitor.right - monitor.rcMonitor.left;
    int h = monitor.rcMonitor.bottom - monitor.rcMonitor.top;
    WNDCLASSW cls = {.style = CS_OWNDC, .lpfnWndProc = DefWindowProcW,
                     .hInstance = GetModuleHandleW(NULL), .lpszClassName = L"MochiraMedal"};
    RegisterClassW(&cls);
    // One row taller than the screen: an exact fit may be promoted to exclusive
    // full screen, which has no transparency.
    HWND hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_NOACTIVATE |
                                WS_EX_TOOLWINDOW, cls.lpszClassName, L"Mochira", WS_POPUP,
                                monitor.rcMonitor.left, monitor.rcMonitor.top, w, h+1,
                                NULL, NULL, cls.hInstance, NULL);
    HDC dc = hwnd ? GetDC(hwnd) : NULL;
    PIXELFORMATDESCRIPTOR pfd = {.nSize = sizeof(pfd), .nVersion = 1, .dwFlags = PFD_DRAW_TO_WINDOW |
        PFD_SUPPORT_OPENGL | PFD_SUPPORT_COMPOSITION | PFD_DOUBLEBUFFER,
        .iPixelType = PFD_TYPE_RGBA, .cColorBits = 32, .cAlphaBits = 8};
    HGLRC gl = dc && SetPixelFormat(dc, ChoosePixelFormat(dc, &pfd), &pfd) ? wglCreateContext(dc) : NULL;
    DWORD spin_bytes, medal_bytes;
    const BYTE *spin_alpha = resource(4, &spin_bytes);
    const void *medal_bgra = resource(5, &medal_bytes);
    uint32_t *black = HeapAlloc(GetProcessHeap(), 0, SPIN_W*SPIN_H*4);
    if (gl && wglMakeCurrent(dc, gl) && black && spin_bytes == SPIN_W*SPIN_H &&
        medal_bytes == MEDAL_W*MEDAL_H*4) {
        // An empty blur region is the documented way to composite per-pixel alpha.
        HRGN empty = CreateRectRgn(0, 0, -1, -1);
        DWM_BLURBEHIND blur = {.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION, .fEnable = TRUE,
                               .hRgnBlur = empty};
        DwmEnableBlurBehindWindow(hwnd, &blur);
        DeleteObject(empty);
        SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
        double unit = h / 768.;
        for (int i = 0; i < SPIN_W*SPIN_H; ++i) black[i] = (uint32_t)spin_alpha[i] << 24;
        GLuint spin = upload(black, SPIN_W, SPIN_H), medal = upload(medal_bgra, MEDAL_W, MEDAL_H);
        Label text[] = {label(L"MEDAL UNLOCKED", 24, FW_LIGHT, unit),
                        label(L"Hamster Wheel", 20, FW_BOLD, unit),
                        label(L"Feeling dizzy yet?", 16, FW_NORMAL, unit)};
        glViewport(0, 1, w, h);
        glOrtho(-w/unit/2, w/unit/2, 384, -384, -1, 1);
        glEnable(GL_BLEND);
        glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
        fanfare();
        ULONGLONG begin = GetTickCount64();
        LARGE_INTEGER ticks, frequency, first;
        QueryPerformanceFrequency(&frequency);
        QueryPerformanceCounter(&first);
        double skipped = 0., end = 10000.;
        BOOL held = TRUE;
        while (!quitting && GetTickCount64() - begin < 15000) {
            MSG msg;
            while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
            QueryPerformanceCounter(&ticks);
            double t = (ticks.QuadPart - first.QuadPart) * 1000. / frequency.QuadPart + skipped;
            // As in lazer, the first click plays the animation out, the next one
            // dismisses. Clicks still reach the window below.
            BOOL down = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
            if (down && !held) {
                if (t < 2600.) { skipped += 4400. - t; t = 4400.; }
                else end = fmin(end, t);
            }
            held = down;
            if (t >= end + 200.) break;
            fade = ramp(t, 0, 200) * (1. - ramp(t, end, 200));
            glClearColor(0, 0, 0, 0);
            glClear(GL_COLOR_BUFFER_BIT);
            draw(t, w/unit/2, unit, spin, medal, text);
            SwapBuffers(dc);
            if (!IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_SHOWNOACTIVATE);
            if (FAILED(DwmFlush())) Sleep(10);
        }
    }
    if (black) HeapFree(GetProcessHeap(), 0, black);
    if (gl) {
        wglMakeCurrent(NULL, NULL);
        wglDeleteContext(gl);
    }
    if (hwnd) DestroyWindow(hwnd);
    return 0;
}

// Once per run. Only the animation thread calls this.
static void unlock(void) {
    static BOOL shown;
    HANDLE thread = shown ? NULL : CreateThread(NULL, 0, splash, NULL, 0, NULL);
    if (!thread) return;
    shown = TRUE;
    CloseHandle(thread);
}
