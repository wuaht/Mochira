// Feed real cursor images through the exact animation and renderer used by Mochira.
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "../platforms/windows/src/feedback.h"
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

static Shape shape, result;

static void timing(void) {
    Pulse p = {0};
    assert(!advance(&p, 0, 0, 0, 0));
    assert(advance(&p, 1, 10, 0, 0) && p.scale == 1 && p.light == 0);
    assert(advance(&p, 1, 50, 0, 0));
    double partial = p.scale;
    assert(partial > .97 && partial < .99);
    assert(advance(&p, 0, 50, 0, 0) && p.scale == partial && p.light == 1);
    assert(advance(&p, 0, 125, 0, 0) && p.scale > 1);
    assert(advance(&p, 2, 150, 0, 0) && p.scale == 1 && p.light == 0);
    assert(advance(&p, 3, 200, 0, 0) && p.light == 0);
    assert(advance(&p, 1, 1000, 0, 0) && p.scale == .90 && p.light == 1);
    assert(advance(&p, 1, 5000, 0, 0) && p.scale == .90);
    assert(advance(&p, 0, 5001, 0, 0) && p.light == 1);
    assert(!advance(&p, 0, 5501, 0, 0) && p.scale == 1 && p.light == 0 && p.angle == 0);
}

// Moves at one unit per millisecond, then holds still.
static double drag(Pulse *p, double *now, double x, double y, int steps) {
    for (int i = 0; i < steps; ++i) {
        *now += 4;
        assert(advance(p, 1, *now, p->x + 4*x, p->y + 4*y));
    }
    for (int i = 0; i < 50; ++i) assert(advance(p, 1, *now += 4, p->x, p->y));
    return p->angle;
}

static void rotation(void) {
    Pulse p = {0};
    double now = 1000;
    // Moving without a button and small drags never rotate.
    assert(!advance(&p, 0, now, 500, 500) && !advance(&p, 0, now += 4, 900, 900));
    advance(&p, 1, now += 4, 100, 100);
    assert(drag(&p, &now, 1, 0, 19) == 0 && p.drag == HELD);
    // The tip points back at the centre: 180 + 24.3 degrees when moving up,
    // reached the short way round.
    assert(fabs(drag(&p, &now, 0, -1, 1000) - (24.3 - 180)) < 3);
    double up = p.angle;
    assert(fabs(drag(&p, &now, 1, 0, 1000) - (24.3 - 90)) < 3 && p.angle > up);
    // Release returns and comes to rest at exactly zero.
    int running = 1;
    for (int i = 0; i < 200 && running; ++i) running = advance(&p, 0, now += 4, p.x, p.y);
    assert(!running && p.angle == 0 && p.drag == STILL);
}

// Five turns per second, sampled at a typical 144 Hz.
static void spinning(void) {
    Pulse p = {0};
    double now = 1000;
    advance(&p, 1, now, 100, 0);
    for (int i = 0; i < 144*21; ++i) {
        double a = i * 5 * 6.283185307179586 / 144;
        advance(&p, 1, now += 1000./144, 100*cos(a), 100*sin(a));
    }
    assert(p.spins == 0 && p.angle/360 > 103 && p.angle/360 < 106);
    advance(&p, 0, now += 7, p.x, p.y);
    assert(p.spins > 103 && p.spins < 106);
}

// A cursor with rotation turned off still shrinks and glows.
static void fixed(void) {
    Pulse p = {.fixed = 1};
    double now = 1000;
    advance(&p, 16, now, 0, 0);
    for (int i = 0; i < 300; ++i) advance(&p, 16, now += 4, 5*i, 0);
    assert(p.angle == 0 && p.drag == STILL && p.light == 1 && p.scale == .9);
}

// Drawing a large image small keeps its coverage and the click point.
static void shrinking(void) {
    shape.width = shape.height = 96;
    shape.hot_x = shape.hot_y = 40;
    shape.ratio = 96/43.;
    double source = 0, drawn = 0;
    for (int i = 0; i < 96*96; ++i) {
        // Fine stripes would vanish or flicker without averaging.
        shape.pixel[i] = i%96 % 2 ? 0xffffffff : 0;
        source += shape.pixel[i] >> 24;
    }
    for (int turn = 0; turn < 360; turn += 45) {
        Pulse p = {.scale = 1, .angle = turn};
        render(&shape, &p, &result);
        drawn = 0;
        for (int i = 0; i < result.width*result.height; ++i) drawn += result.pixel[i] >> 24;
        assert(fabs(drawn * shape.ratio * shape.ratio / source - 1) < .03);
        uint32_t middle = result.pixel[result.hot_y*result.width + result.hot_x] >> 24;
        assert(middle > 64 && middle < 192);
    }
}

static int emit(const Shape *s) {
    int32_t header[] = {s->width, s->height, s->hot_x, s->hot_y};
    size_t n = (size_t)s->width * s->height;
    return fwrite(header, 4, 4, stdout) == 4 && fwrite(s->pixel, 4, n, stdout) == n;
}

int main(void) {
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    timing();
    rotation();
    spinning();
    fixed();
    shrinking();
    uint8_t header[3];
    while (fread(header, 1, 3, stdin) == 3) {
        int n = header[0];
        shape.width = shape.height = n;
        shape.hot_x = header[1];
        shape.hot_y = header[2];
        shape.ratio = 1;
        size_t read = fread(shape.pixel, 4, (size_t)n*n, stdin);
        assert(n && read == (size_t)n*n);
        Pulse states[] = {{.scale = 1}, {.scale = .9, .light = 1}, {.scale = 1, .angle = 90},
                          {.scale = .9, .light = 1, .angle = -65.7}};
        for (int i = 0; i < 4; ++i) {
            render(&shape, &states[i], &result);
            if (!emit(&result)) return 1;
        }
    }
    return ferror(stdin) || ferror(stdout);
}
