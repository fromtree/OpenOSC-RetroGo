/*
 * Sky Drifter game logic: flight, rings, drones, scoring.
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include "skydrift.h"
#include <string.h>

static uint16_t *frame_buffer;

/* Deterministic PRNG so gameplay is reproducible and testable. */
static uint32_t rng_state = 0x13579bdfu;
static uint32_t rnd(void)
{
    rng_state = rng_state * 1664525u + 1013904223u;
    return rng_state >> 16;
}

uint16_t *sd_frame(void) { return frame_buffer; }

void sd_reset(void)
{
    memset(&sd_world, 0, sizeof(sd_world));
    sd_world.state = GS_TITLE;
    sd_world.speed = 60;
    sd_world.lives = 3;
    rng_state = 0x13579bdfu;
}

void sd_set_start(void)
{
    sd_world.state = GS_PLAY;
}

static int spawn_slot(void)
{
    for (int i = 0; i < MAX_ENTITIES; ++i)
        if (sd_world.entities[i].kind == E_NONE) return i;
    return -1;
}

/* Keep a stream of rings, drones and pickups ahead of the player. */
static void stream_world(void)
{
    World *w = &sd_world;
    const uint32_t ahead = w->distance + 1400;
    static uint32_t next_ring, next_drone, next_pickup;
    if (next_ring < w->distance || next_ring == 0) next_ring = w->distance + 300;
    if (next_drone < w->distance || next_drone == 0) next_drone = w->distance + 700;
    if (next_pickup < w->distance || next_pickup == 0) next_pickup = w->distance + 1100;

    while (next_ring < ahead) {
        int i = spawn_slot();
        if (i < 0) break;
        Entity *e = &w->entities[i];
        e->kind = E_RING;
        e->x = (int)(rnd() % 240) - 120;
        e->y = 6 + (int)(rnd() % 26);
        e->z = next_ring;
        e->data = (uint8_t)(rnd() & 3);
        next_ring += 260 + (rnd() % 120);
    }
    while (next_drone < ahead) {
        int i = spawn_slot();
        if (i < 0) break;
        Entity *e = &w->entities[i];
        e->kind = E_DRONE;
        e->x = (int)(rnd() % 220) - 110;
        e->y = 10 + (int)(rnd() % 30);
        e->z = next_drone;
        e->vx = (rnd() & 1) ? 1 : -1;
        e->data = 0;
        next_drone += 380 + (rnd() % 260);
    }
    while (next_pickup < ahead) {
        int i = spawn_slot();
        if (i < 0) break;
        Entity *e = &w->entities[i];
        e->kind = E_PICKUP;
        e->x = (int)(rnd() % 200) - 100;
        e->y = 4 + (int)(rnd() % 20);
        e->z = next_pickup;
        next_pickup += 700 + (rnd() % 400);
    }
}

static void burst_at(int x, int y, uint32_t z)
{
    int i = spawn_slot();
    if (i < 0) return;
    Entity *e = &sd_world.entities[i];
    e->kind = E_BURST; e->x = x; e->y = y; e->z = z; e->age = 0;
}

static void hit_player(void)
{
    World *w = &sd_world;
    if (w->invuln) return;
    if (--w->lives <= 0) {
        w->lives = 0;
        w->state = GS_OVER;
        return;
    }
    w->invuln = 60;
    w->combo = 0;
    w->pop = 1;
}

void sd_step(uint32_t buttons)
{
    World *w = &sd_world;
    static uint32_t last_ring_distance;
    w->tick++;
    if (w->pop) w->pop--;

    if (w->state == GS_TITLE) {
        if (buttons & (1u << ACT_A)) { sd_reset(); sd_set_start(); }
        return;
    }
    if (w->state == GS_OVER) {
        if (buttons & (1u << ACT_A)) { sd_reset(); sd_set_start(); }
        return;
    }
    if (w->state == GS_PAUSE) {
        if (buttons & (1u << ACT_START)) w->state = GS_PLAY;
        return;
    }
    if (buttons & (1u << ACT_START)) { w->state = GS_PAUSE; return; }

    /* --- flight controls --- */
    int accel = (buttons & (1u << ACT_B)) ? 3 : 1;
    w->speed += accel;
    if (w->speed > 150) w->speed = 150;
    if (w->speed < 40) w->speed = 40;
    w->distance += (uint32_t)w->speed;

    if (buttons & (1u << ACT_LEFT))  w->player_x -= 4;
    if (buttons & (1u << ACT_RIGHT)) w->player_x += 4;
    if (buttons & (1u << ACT_UP))    w->player_y += 2;
    if (buttons & (1u << ACT_DOWN))  w->player_y -= 2;
    if (w->player_x < -150) w->player_x = -150;
    if (w->player_x > 150) w->player_x = 150;
    if (w->player_y < 0) w->player_y = 0;
    if (w->player_y > 60) w->player_y = 60;

    int target_roll = 0;
    if (buttons & (1u << ACT_LEFT)) target_roll -= 100;
    if (buttons & (1u << ACT_RIGHT)) target_roll += 100;
    w->roll += (target_roll - w->roll) / 4;

    /* --- flying --- */
    stream_world();
    if (w->invuln) w->invuln--;

    /* --- shooting --- */
    if (w->shot_cooldown) w->shot_cooldown--;
    if ((buttons & (1u << ACT_A)) && !w->shot_cooldown) {
        int i = spawn_slot();
        if (i >= 0) {
            Entity *e = &w->entities[i];
            e->kind = E_BULLET; e->x = w->player_x; e->y = 20 + w->player_y;
            e->z = w->distance + 30; e->vx = 0; e->age = 0;
            w->shot_cooldown = 6;
        }
    }

    /* --- entity update / collision --- */
    for (int i = 0; i < MAX_ENTITIES; ++i) {
        Entity *e = &w->entities[i];
        if (e->kind == E_NONE) continue;
        int dx = e->x - w->player_x;
        if (dx < 0) dx = -dx;

        if (e->kind == E_BURST) {
            if (++e->age > 12) e->kind = E_NONE;
            continue;
        }
        if (e->kind == E_BULLET) {
            e->z += 90; /* bullets outrun the ship */
            if (e->z > w->distance + 1600) e->kind = E_NONE;
            continue;
        }
        if (e->kind == E_DRONE) {
            e->x += e->vx * 2;
            if (e->x > 110 || e->x < -110) e->vx = -e->vx;
        }

        /* bullet hits drone */
        if (e->kind == E_DRONE) {
            for (int j = 0; j < MAX_ENTITIES; ++j) {
                Entity *b = &w->entities[j];
                if (b->kind != E_BULLET) continue;
                int bdx = b->x - e->x; if (bdx < 0) bdx = -bdx;
                int bdz = (int)(b->z - e->z); if (bdz < 0) bdz = -bdz;
                if (bdx < 24 && bdz < 40) {
                    burst_at(e->x, e->y, e->z);
                    w->score += 100 * (1 + w->combo / 5);
                    e->kind = E_NONE;
                    b->kind = E_NONE;
                    break;
                }
            }
            if (e->kind == E_NONE) continue;
        }

        /* player passes the entity's z plane this frame */
        if (e->z >= w->distance && e->z < w->distance + (uint32_t)w->speed + 8) {
            int dy = e->y - (20 + w->player_y); if (dy < 0) dy = -dy;
            if (e->kind == E_RING && dx < 30 && dy < 30) {
                /* threaded the ring */
                w->combo++;
                if (w->combo > w->best_combo) w->best_combo = w->combo;
                w->rings++;
                w->score += 50 * (1 + w->combo / 3);
                e->kind = E_NONE;
                w->pop = 1;
                last_ring_distance = w->distance;
            } else if (e->kind == E_PICKUP && dx < 24 && dy < 24) {
                w->score += 25;
                if (w->lives < 9) w->lives++;
                e->kind = E_NONE;
                w->pop = 1;
            } else if (e->kind == E_DRONE && dx < 26 && dy < 26) {
                hit_player();
                e->kind = E_NONE;
            } else if (e->z < w->distance + 4) {
                e->kind = E_NONE; /* missed */
            }
        }
    }

    /* --- ground collision: flying too low at speed --- */
    if (w->player_y < 3 && w->speed > 110) {
        hit_player();
        w->player_y = 10;
        w->speed = 70;
    }
    /* combo decays if too long without a ring */
    if (last_ring_distance == 0) last_ring_distance = w->distance;
    if (w->rings && w->distance - last_ring_distance > 2400) {
        w->combo = 0;
        last_ring_distance = w->distance;
    }
}
