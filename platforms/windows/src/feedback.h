// Shared by the Win32 renderer and platform-independent pixel tests.
#pragma once
#include <math.h>
#include <stdint.h>

// A 256 px cursor rotated around a corner and stretched by the elastic release.
enum { MAX_CURSOR = 256, SIDE = 400 };
// Straight (not premultiplied) BGRA, rows packed to the width.
typedef struct {
    int width, height, hot_x, hot_y;
    double ratio; // Pixels of this image per pixel on the screen.
    uint32_t pixel[SIDE * SIDE];
} Shape;

typedef struct {
    int buttons, fixed; // Fixed cursors never rotate.
    double now, start, from, scale, light;
    enum { STILL, HELD, ROTATING } drag;
    double x, y, origin_x, origin_y;
    int elastic;
    double spins; // Full turns when the buttons were last released.
    double angle, turn_from, turn_to, turn_start, turn_time;
} Pulse;

static void turn(Pulse *p, double to, double time, int elastic) {
    p->turn_from = p->angle;
    p->turn_to = to;
    p->turn_start = p->now;
    p->turn_time = time;
    p->elastic = elastic;
}

static void rotate(Pulse *p, double x, double y, double elapsed) {
    int moved = x != p->x || y != p->y;
    p->x = x;
    p->y = y;
    double dx = x - p->origin_x, dy = y - p->origin_y, distance = hypot(dx, dy);
    if (moved && distance > 80.) p->drag = ROTATING;
    if (moved && p->drag == ROTATING && distance > 0.) {
        double degrees = atan2(-dx, dy) * 57.295779513082321 + 24.3;
        turn(p, p->angle + remainder(degrees - p->angle, 360.), 120., 0);
    }
    if (distance > 60.) {
        // lazer moves the centre by .04/frame time per frame, which depends on
        // the frame rate. This is its speed at 240 updates/s (60 Hz default).
        double t = 1. - exp(-.0023 * elapsed);
        p->origin_x += t * dx;
        p->origin_y += t * dy;
    }
}

// Times in milliseconds, positions in lazer's units (screen height = 768).
// Match MenuCursorContainer's OutQuint, OutElastic and OutElasticQuarter.
// Returns 0 once the cursor is back at rest.
static int advance(Pulse *p, int buttons, double now, double x, double y) {
    double elapsed = now - p->now;
    p->now = now;
    double t = p->turn_time ? fmin(1., (now - p->turn_start) / p->turn_time) : 1.;
    double ease = !p->elastic ? 1. - pow(1. - t, 5.) :
        1. - exp2(-10.*t) * cos(5.23598775598*t) + exp2(-10.) * cos(5.23598775598) * t;
    p->angle = p->turn_from + (p->turn_to - p->turn_from) * ease;
    int turning = t < 1.;

    if (buttons != p->buttons) {
        if (buttons & ~p->buttons) {
            p->start = now;
            p->from = 1.;
            if (!p->fixed && p->drag != ROTATING) {
                p->drag = HELD;
                p->x = p->origin_x = x;
                p->y = p->origin_y = y;
            }
        } else if (!buttons) {
            t = fmin(1., (now - p->start) / 800.);
            p->from = .9 + .1 * pow(1. - t, 5.);
            p->start = now;
            p->drag = STILL;
            p->spins = fabs(p->angle) / 360.;
            if (p->angle) {
                turn(p, 0., 400. * (.5 + fabs(p->angle / 960.)), 1);
                turning = 1;
            }
        }
        p->buttons = buttons;
    }
    if (p->drag) rotate(p, x, y, elapsed);
    if (!buttons && !p->from) return turning;
    t = fmin(1., (now - p->start) / (buttons ? 800. : 500.));
    double fade = pow(1. - t, 5.);
    p->light = buttons ? 1. - fade : fade;
    if (buttons) {
        p->scale = .9 + .1 * fade;
    } else if (t < 1.) {
        p->scale = 1. - (1. - p->from) * exp2(-10.*t) * cos(20.9439510239*t);
    } else {
        p->scale = 1.;
        p->from = 0.;
        return turning;
    }
    return 1;
}

// Bilinear in premultiplied space, so transparent pixels cannot bleed colour.
// Adds to the output.
static void sample(const Shape *s, double u, double v, double out[4]) {
    int x = (int)floor(u), y = (int)floor(v);
    double fx = u-x, fy = v-y;
    for (int k = 0; k < 4; ++k) {
        int i = x + (k&1), j = y + (k>>1);
        if (i < 0 || j < 0 || i >= s->width || j >= s->height) continue;
        uint32_t c = s->pixel[j*s->width + i];
        double a = (c>>24)/255. * (k&1 ? fx : 1.-fx) * (k>>1 ? fy : 1.-fy);
        out[0] += a * (c & 255)/255.;
        out[1] += a * (c>>8 & 255)/255.;
        out[2] += a * (c>>16 & 255)/255.;
        out[3] += a;
    }
}

// Scale, rotate and tint around the hotspot, which stays the click point.
static void render(const Shape *s, const Pulse *p, Shape *dst) {
    static const double pink[] = {170/255., 102/255., 1.}; // osu! Pink #ff66aa, BGR
    double c = cos(p->angle / 57.295779513082321), n = sin(p->angle / 57.295779513082321);
    double zoom = p->scale / s->ratio;
    // Average enough samples to use every source pixel when shrinking.
    int grid = (int)fmax(1., fmin(8., ceil(1. / zoom)));
    double left = 0., top = 0., right = 0., bottom = 0.;
    for (int k = 0; k < 4; ++k) {
        double x = ((k&1 ? s->width : 0) - s->hot_x - .5) * zoom;
        double y = ((k>>1 ? s->height : 0) - s->hot_y - .5) * zoom;
        left = fmin(left, c*x - n*y);
        right = fmax(right, c*x - n*y);
        top = fmin(top, n*x + c*y);
        bottom = fmax(bottom, n*x + c*y);
    }
    dst->hot_x = (int)ceil(-left);
    dst->hot_y = (int)ceil(-top);
    dst->width = (int)fmin(SIDE, dst->hot_x + ceil(right) + 1);
    dst->height = (int)fmin(SIDE, dst->hot_y + ceil(bottom) + 1);
    for (int y = 0; y < dst->height; ++y) {
        for (int x = 0; x < dst->width; ++x) {
            double v[4] = {0};
            for (int k = 0; k < grid*grid; ++k) {
                double dx = (x - dst->hot_x + (k%grid + .5)/grid - .5) / zoom;
                double dy = (y - dst->hot_y + (k/grid + .5)/grid - .5) / zoom;
                sample(s, c*dx + n*dy + s->hot_x, c*dy - n*dx + s->hot_y, v);
            }
            for (int i = 0; i < 4; ++i) v[i] /= grid*grid;
            // Screen the pink over the cursor at 50 %, the opacity of lazer's
            // additive sprite. White lines stay white, the body stays translucent.
            double glow = .5 * p->light * fmin(1., 2. * v[3]), alpha = v[3];
            uint32_t out = 0;
            if (alpha > 0.) {
                for (int i = 0; i < 3; ++i) {
                    v[i] += glow * pink[i] * (1. - v[i]/v[3]);
                    alpha = fmax(alpha, v[i]);
                }
                for (int i = 0; i < 3; ++i)
                    out |= (uint32_t)(fmin(1., v[i]/alpha)*255. + .5) << 8*i;
                out |= (uint32_t)(fmin(1., alpha)*255. + .5) << 24;
            }
            dst->pixel[y*dst->width + x] = out;
        }
    }
}
