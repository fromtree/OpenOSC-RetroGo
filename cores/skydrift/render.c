/*
 * Sky Drifter renderer - scanline pseudo-3D canyon.
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include "skydrift.h"
#include <stddef.h>

World sd_world;

static int sin_i(unsigned idx);

/* 5x7 ASCII font for HUD text. Each glyph is 5 columns, bit0 = top row.
 * Index order is deliberate and must match font_index() below. */
static const uint8_t Font[][5] = {
    {0,0,0,0,0},              /*  0: space */
    {0x00,0x00,0x04,0x04,0x00},/*  1: !     */
    {0x00,0x60,0x60,0x00,0x00},/*  2: .     */
    {0x00,0x36,0x36,0x00,0x00},/*  3: :     */
    {0x08,0x08,0x08,0x08,0x08},/*  4: -     */
    {0x08,0x08,0x3e,0x08,0x08},/*  5: +     */
    {0x14,0x14,0x14,0x14,0x14},/*  6: =     */
    {0x3e,0x51,0x49,0x45,0x3e},/*  7: 0     */
    {0x00,0x42,0x7f,0x40,0x00},/*  8: 1     */
    {0x42,0x61,0x51,0x49,0x46},/*  9: 2     */
    {0x21,0x41,0x45,0x4b,0x31},/* 10: 3     */
    {0x18,0x14,0x12,0x7f,0x10},/* 11: 4     */
    {0x27,0x45,0x45,0x45,0x39},/* 12: 5     */
    {0x3c,0x4a,0x49,0x49,0x30},/* 13: 6     */
    {0x01,0x71,0x09,0x05,0x03},/* 14: 7     */
    {0x36,0x49,0x49,0x49,0x36},/* 15: 8     */
    {0x06,0x49,0x49,0x29,0x1e},/* 16: 9     */
    {0x7e,0x11,0x11,0x11,0x7e},/* 17: A     */
    {0x7f,0x49,0x49,0x49,0x36},/* 18: B     */
    {0x3e,0x41,0x41,0x41,0x22},/* 19: C     */
    {0x7f,0x41,0x41,0x22,0x1c},/* 20: D     */
    {0x7f,0x49,0x49,0x49,0x41},/* 21: E     */
    {0x7f,0x09,0x09,0x09,0x01},/* 22: F     */
    {0x3e,0x41,0x49,0x49,0x7a},/* 23: G     */
    {0x7f,0x08,0x08,0x08,0x7f},/* 24: H     */
    {0x00,0x41,0x7f,0x41,0x00},/* 25: I     */
    {0x20,0x40,0x41,0x3f,0x01},/* 26: J     */
    {0x7f,0x08,0x14,0x22,0x41},/* 27: K     */
    {0x7f,0x40,0x40,0x40,0x40},/* 28: L     */
    {0x7f,0x02,0x0c,0x02,0x7f},/* 29: M     */
    {0x7f,0x04,0x08,0x10,0x7f},/* 30: N     */
    {0x3e,0x41,0x41,0x41,0x3e},/* 31: O     */
    {0x7f,0x09,0x09,0x09,0x06},/* 32: P     */
    {0x3e,0x41,0x51,0x21,0x5e},/* 33: Q     */
    {0x7f,0x09,0x19,0x29,0x46},/* 34: R     */
    {0x46,0x49,0x49,0x49,0x31},/* 35: S     */
    {0x01,0x01,0x7f,0x01,0x01},/* 36: T     */
    {0x3f,0x40,0x40,0x40,0x3f},/* 37: U     */
    {0x1f,0x20,0x40,0x20,0x1f},/* 38: V     */
    {0x3f,0x40,0x38,0x40,0x3f},/* 39: W     */
    {0x63,0x14,0x08,0x14,0x63},/* 40: X     */
    {0x07,0x08,0x70,0x08,0x07},/* 41: Y     */
    {0x61,0x51,0x49,0x45,0x43},/* 42: Z     */
};

static uint8_t font_index(char c)
{
    if (c >= 'A' && c <= 'Z') return (uint8_t)(17 + (c - 'A'));
    if (c >= '0' && c <= '9') return (uint8_t)(7 + (c - '0'));
    if (c == ' ') return 0;
    if (c == '!') return 1;
    if (c == '.') return 2;
    if (c == ':') return 3;
    if (c == '-') return 4;
    if (c == '+') return 5;
    if (c == '=') return 6;
    return 0;
}

static void glyph(uint16_t *frame, char c, unsigned x, unsigned y, uint16_t color)
{
    const uint8_t *g = Font[font_index(c)];
    for (unsigned col = 0; col < 5; ++col) {
        uint8_t bits = g[col];
        if (!bits) continue;
        for (unsigned row = 0; row < 7; ++row)
            if (bits & (1u << row) && x + col < SD_WIDTH && y + row < SD_HEIGHT)
                frame[(y + row) * SD_WIDTH + x + col] = color;
    }
}

static void text(uint16_t *frame, const char *s, unsigned x, unsigned y, uint16_t color)
{
    for (; *s; ++s, x += 6)
        if (x < SD_WIDTH) glyph(frame, *s, x, y, color);
}

static void number(uint16_t *frame, int value, unsigned x, unsigned y, uint16_t color)
{
    char buf[12];
    unsigned n = 0;
    unsigned v;
    if (value < 0) { glyph(frame, '-', x, y, color); x += 6; v = (unsigned)(-value); }
    else v = (unsigned)value;
    do { buf[n++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (n) { glyph(frame, buf[--n], x, y, color); x += 6; }
}

/* Project world (x,y,z) to screen. Returns 0 if behind camera.
 * Uses the same focal=240 as the floor scanline so entities sit on it.
 * `scale` is returned as focal*32/depth (i.e. 1/32 pixel units). */
static int project(int wx, int wy, uint32_t wz, int camx, int camy, uint32_t camz,
                   int *sx, int *sy, int *scale)
{
    if (wz <= camz + 8) return 0;
    int depth = (int)(wz - camz);
    *scale = 240 * 32 / depth;
    *sx = (int)SD_WIDTH / 2 + (wx - camx) * 240 / depth;
    *sy = 96 - (wy - camy) * 240 / depth;
    return 1;
}

/* Canyon centre and half-width at a given world distance (smooth curve).
 * sin_i() returns Q8 fixed point (-256..256), so divide by 256. */
static int canyon_centre(uint32_t z)
{
    /* Two sine components: a long sweeping bend plus a tighter weaving one.
     * Amplitude ~170 world units against a half-width of ~180 gives visible
     * S-curves without ever walling the player in. */
    return (150 * sin_i(z >> 6) + 90 * sin_i((z >> 4) + 3)) / 256;
}
static int canyon_half(uint32_t z)
{
    /* Gentle width breathing for a sense of narrowing passages. */
    return 165 + (45 * sin_i((z >> 6) + 11)) / 256;
}

/* Integer sine table lookup (0..255 index -> -256..256). */
static int sin_i(unsigned idx)
{
    static const int16_t table[64] = {
        0,25,50,74,98,121,142,162,181,198,213,226,237,245,251,255,
        256,255,251,245,237,226,213,198,181,162,142,121,98,74,50,25,
        0,-25,-50,-74,-98,-121,-142,-162,-181,-198,-213,-226,-237,-245,-251,-255,
        -256,-255,-251,-245,-237,-226,-213,-198,-181,-162,-142,-121,-98,-74,-50,-25
    };
    return table[(idx >> 2) & 63];
}

static void fill_rect(uint16_t *frame, int x, int y, int w, int h, uint16_t color)
{
    for (int yy = y; yy < y + h; ++yy) {
        if (yy < 0 || yy >= (int)SD_HEIGHT) continue;
        uint16_t *row = frame + yy * SD_WIDTH;
        for (int xx = x; xx < x + w; ++xx)
            if (xx >= 0 && xx < (int)SD_WIDTH) row[xx] = color;
    }
}

static void ring(uint16_t *frame, int cx, int cy, int rx, int ry, uint16_t color)
{
    if (rx < 1 || ry < 1 || rx > 400 || ry > 400) return;
    for (int a = 0; a < 64; ++a) {
        int t = sin_i((unsigned)a * 4);
        int c = sin_i((unsigned)(a + 16) * 4);
        int x = cx + rx * c / 256;
        int y = cy + ry * t / 256;
        fill_rect(frame, x, y, 2, 2, color);
    }
}

void sd_render(uint16_t *frame)
{
    World *w = &sd_world;
    int cx = w->player_x;
    int cy = 40 + w->player_y;
    uint32_t cz = w->distance;

    /* --- sky gradient --- */
    for (int y = 0; y < 96; ++y) {
        uint16_t color = COL(4 + y / 8, 10 + y / 5, 30 + y / 3);
        uint16_t *row = frame + y * SD_WIDTH;
        for (unsigned x = 0; x < SD_WIDTH; ++x) row[x] = color;
    }
    /* sun: warm orange disc with a soft halo near the horizon */
    ring(frame, 190, 44, 15, 15, COL(24, 28, 8));   /* halo */
    ring(frame, 190, 44, 11, 11, COL(31, 42, 12));  /* body */
    fill_rect(frame, 183, 39, 14, 11, COL(31, 44, 14));

    /* distant mountain silhouettes (sin_i is Q8 -> divide by 256) */
    for (int x = 0; x < (int)SD_WIDTH; ++x) {
        int h = 20 + (12 * sin_i((unsigned)x / 3) + 8 * sin_i((unsigned)x / 2 + 5)) / 256;
        if (h < 4) h = 4;
        fill_rect(frame, x, 96 - h, 1, h, COL(6, 14, 12));
    }

    /* --- canyon floor: scanline from horizon down --- */
    /* Perspective: a floor point at depth d projects to screen row
     *   y = horizon + focal * cameraHeight / d
     * with focal = 240, cameraHeight = 40 world units, horizon = 96.
     * Inverting:  d = focal * cameraHeight / (y - horizon). */
    const int FOCAL = 240, CAM_H = 40, HORIZON = 96;
    for (int y = HORIZON + 1; y < (int)SD_HEIGHT; ++y) {
        int depth = FOCAL * CAM_H / (y - HORIZON);
        if (depth < 8) depth = 8;
        uint32_t wz = cz + (uint32_t)depth;
        int centre = canyon_centre(wz) - cx;
        int half = canyon_half(wz);
        int left = (int)SD_WIDTH / 2 + centre * FOCAL / depth - half * FOCAL / depth;
        int right = (int)SD_WIDTH / 2 + centre * FOCAL / depth + half * FOCAL / depth;
        uint16_t *row = frame + y * SD_WIDTH;

        /* walls outside the canyon: vertical rock striations scroll with
         * depth so the flanks read as canyon walls, not a flat backdrop. */
        int wall_shade = (int)((wz >> 6) & 1);
        uint16_t wall_base = wall_shade ? COL(17, 11, 7) : COL(13, 8, 5);
        uint16_t wall_seam = wall_shade ? COL(24, 16, 10) : COL(20, 13, 8);
        uint16_t edge = COL(28, 22, 10);
        int seam_phase = (int)(wz >> 3);
        for (int x = 0; x < (int)SD_WIDTH; ++x)
            row[x] = (((x + seam_phase) & 15) < 3) ? wall_seam : wall_base;

        /* floor */
        int stripe = (int)((wz >> 5) & 1);
        uint16_t floor_color = stripe ? COL(9, 18, 12) : COL(8, 16, 11);
        if (left < 0) left = 0;
        if (right > (int)SD_WIDTH) right = (int)SD_WIDTH;
        for (int x = left; x < right; ++x) row[x] = floor_color;
        /* neon edge strips */
        if (left >= 0 && left + 2 < (int)SD_WIDTH) {
            row[left] = edge; row[left + 1] = edge;
        }
        if (right > 0 && right - 2 < (int)SD_WIDTH) {
            row[right - 1] = edge; row[right - 2] = edge;
        }
    }

    /* --- entities, far to near, sorted on a local index buffer ---
     * The renderer is read-only: entity lifetime is owned by sd_step(). */
    {
        int order[MAX_ENTITIES], count = 0;
        for (int i = 0; i < MAX_ENTITIES; ++i)
            if (sd_world.entities[i].kind != E_NONE) order[count++] = i;
        /* insertion sort, descending z (far first) */
        for (int i = 1; i < count; ++i) {
            int key = order[i];
            uint32_t zkey = sd_world.entities[key].z;
            int j = i - 1;
            while (j >= 0 && sd_world.entities[order[j]].z < zkey) {
                order[j + 1] = order[j];
                --j;
            }
            order[j + 1] = key;
        }
        for (int k = 0; k < count; ++k) {
            Entity *e = &sd_world.entities[order[k]];
            int sx, sy, scale;
            int wx = canyon_centre(e->z) + e->x;
            if (!project(wx, e->y, e->z, cx, cy, cz, &sx, &sy, &scale)) continue;
            int radius = scale * 10 / 32;
            if (radius < 1) radius = 1;
            if (radius > 200) continue; /* too close / off-screen */
            switch (e->kind) {
            case E_RING:
                ring(frame, sx, sy, radius * 3, radius * 2, COL(10, 63, 55));
                ring(frame, sx, sy, radius * 2, radius, COL(4, 30, 28));
                break;
            case E_DRONE: {
                uint16_t col = COL(60, 12, 10);
                fill_rect(frame, sx - radius, sy - radius / 2, radius * 2, radius, col);
                fill_rect(frame, sx - radius / 2, sy, radius, radius, COL(40, 8, 6));
                break;
            }
            case E_BULLET:
                fill_rect(frame, sx - 1, sy - 1, 3, 3, COL(63, 55, 10));
                break;
            case E_BURST:
                ring(frame, sx, sy, radius + e->age, radius + e->age, COL(63, 30, 8));
                break;
            case E_PICKUP:
                ring(frame, sx, sy, radius, radius, COL(58, 58, 12));
                break;
            default: break;
            }
        }
    }

    /* --- player ship: fixed near bottom, banks with roll --- */
    int px = (int)SD_WIDTH / 2 + w->roll / 4;
    int py = 150;
    uint16_t ship = w->invuln && (w->tick & 4) ? COL(50, 50, 50) : COL(30, 45, 60);
    fill_rect(frame, px - 8, py, 16, 6, ship);
    fill_rect(frame, px - 14, py + 4, 28, 4, ship);
    fill_rect(frame, px - 4, py - 4, 8, 6, COL(40, 55, 70));
    fill_rect(frame, px - 2, py + 8, 4, 4, COL(63, 40, 8));

    /* --- HUD --- */
    uint16_t hud = COL(40, 60, 30);
    text(frame, "SCORE", 4, 4, hud);
    number(frame, w->score, 4, 13, COL(63, 63, 20));
    text(frame, "COMBO", 96, 4, hud);
    number(frame, w->combo, 96, 13, w->combo > 4 ? COL(63, 30, 8) : COL(63, 63, 20));
    text(frame, "LIVES", 200, 4, hud);
    number(frame, w->lives, 200, 13, COL(63, 20, 20));

    if (w->state == GS_TITLE) {
        fill_rect(frame, 24, 70, 208, 52, COL(2, 6, 14));
        text(frame, "SKY DRIFTER", 58, 78, COL(63, 55, 12));
        text(frame, "FLY THE CANYON", 50, 92, COL(30, 55, 45));
        text(frame, "START=PRESS A", 66, 106, hud);
    } else if (w->state == GS_OVER) {
        fill_rect(frame, 40, 74, 176, 46, COL(10, 2, 2));
        text(frame, "GAME OVER", 72, 80, COL(63, 20, 16));
        text(frame, "SCORE", 60, 94, hud);
        number(frame, w->score, 100, 94, COL(63, 63, 20));
        text(frame, "RESTART=A", 60, 106, hud);
    } else if (w->state == GS_PAUSE) {
        fill_rect(frame, 80, 80, 96, 20, COL(4, 8, 16));
        text(frame, "PAUSED", 100, 86, hud);
    }
}
