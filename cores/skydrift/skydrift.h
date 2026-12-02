/*
 * Sky Drifter - a pseudo-3D canyon flight game for OpenOSC-RetroGo.
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef SKYDRIFT_H
#define SKYDRIFT_H

#include <stdint.h>

/* Fixed render resolution. 256x192 (4:3) is upscaled by the host Scaler
 * to fill 320x240 exactly. The RGB565 frame lives in the core's .bss. */
#define SD_WIDTH  256u
#define SD_HEIGHT 192u
#define SD_PIXELS (SD_WIDTH * SD_HEIGHT)

/* Action bit indices (match enum RgAction in retrogo/core.h). */
enum {
    ACT_UP, ACT_DOWN, ACT_LEFT, ACT_RIGHT, ACT_A, ACT_B,
    ACT_START, ACT_SELECT, ACT_X, ACT_Y, ACT_L, ACT_R
};

#define COL(r, g, b) ((uint16_t)(((uint16_t)(r) << 11) | ((uint16_t)(g) << 5) | (uint16_t)(b)))

/* ---- shared world state ------------------------------------------------ */
enum EntityKind { E_NONE, E_RING, E_DRONE, E_BULLET, E_BURST, E_PICKUP };
#define MAX_ENTITIES 24

typedef struct {
    uint8_t  kind;
    int16_t  x;      /* lateral world offset from canyon centre */
    int16_t  y;      /* height above canyon floor */
    uint32_t z;      /* absolute world distance */
    int16_t  vx;     /* lateral drift */
    uint8_t  age;
    uint8_t  data;   /* kind-specific: ring index, drone phase, hue */
} Entity;

typedef enum { GS_TITLE, GS_PLAY, GS_OVER, GS_PAUSE } GameState;

typedef struct {
    GameState state;
    uint32_t  distance;   /* travelled world distance */
    int       speed;      /* current forward speed */
    int       player_x;   /* lateral position */
    int       player_y;   /* height above floor */
    int       roll;       /* visual bank, -100..100 */
    int       lives;
    int       score;
    int       combo;      /* consecutive rings */
    int       best_combo;
    int       rings;
    int       shot_cooldown;
    int       invuln;     /* frames of invulnerability */
    int       pop;        /* screen-space feedback flash */
    int       tick;
    Entity    entities[MAX_ENTITIES];
} World;

extern World sd_world;

/* ---- renderer ---------------------------------------------------------- */
void sd_render(uint16_t *frame);

/* ---- game logic -------------------------------------------------------- */
void     sd_reset(void);
void     sd_set_start(void);
void     sd_step(uint32_t buttons);
uint16_t *sd_frame(void);

#endif /* SKYDRIFT_H */
