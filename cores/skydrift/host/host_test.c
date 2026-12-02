/*
 * Host-side logic/render harness for Sky Drifter.
 * Not part of the firmware core; built only on the development host.
 * Feeds scripted input to sd_step and dumps RGB565 frames as PPM images.
 */
#include "skydrift.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern World sd_world;

static void dump_ppm(const uint16_t *frame, const char *path)
{
    FILE *f = fopen(path, "wb");
    if (!f) return;
    fprintf(f, "P6\n%u %u\n255\n", SD_WIDTH, SD_HEIGHT);
    for (unsigned i = 0; i < SD_PIXELS; ++i) {
        uint16_t p = frame[i];
        unsigned r = (p >> 11) & 31, g = (p >> 5) & 63, b = p & 31;
        unsigned char rgb[3] = {
            (unsigned char)(r * 255 / 31),
            (unsigned char)(g * 255 / 63),
            (unsigned char)(b * 255 / 31)
        };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
}

int main(int argc, char **argv)
{
    const char *dir = argc > 1 ? argv[1] : ".";
    uint16_t *frame = malloc(SD_PIXELS * sizeof(uint16_t));
    if (!frame) return 1;

    sd_reset();
    printf("state=%d lives=%d\n", sd_world.state, sd_world.lives);

    /* title screen */
    sd_render(frame);
    char path[512];
    snprintf(path, sizeof path, "%s/frame_title.ppm", dir);
    dump_ppm(frame, path);

    /* deterministic entity-render check: inject a ring and a drone directly
     * ahead so the entity drawing path is exercised regardless of RNG. */
    sd_set_start();
    {
        Entity *r = &sd_world.entities[0];
        r->kind = E_RING; r->x = 0; r->y = 22;
        r->z = sd_world.distance + 480; r->data = 0;
        Entity *d = &sd_world.entities[1];
        d->kind = E_DRONE; d->x = -50; d->y = 18;
        d->z = sd_world.distance + 620; d->vx = 0; d->data = 0;
        sd_render(frame);
        snprintf(path, sizeof path, "%s/frame_entities.ppm", dir);
        dump_ppm(frame, path);
    }
    /* reset for a clean scripted run */
    sd_reset();
    sd_set_start();
    /* scripted run: fly forward, steer, shoot */
    for (int t = 0; t < 240; ++t) {
        uint32_t keys = 0;
        if (t > 30 && t < 60) keys |= 1u << ACT_RIGHT;
        if (t > 90 && t < 120) keys |= 1u << ACT_LEFT;
        if (t % 12 < 6) keys |= 1u << ACT_A;      /* tap fire */
        if (t > 150 && t < 200) keys |= 1u << ACT_B; /* boost */
        sd_step(keys);
        if (t == 80 || t == 160 || t == 239) {
            sd_render(frame);
            snprintf(path, sizeof path, "%s/frame_%03d.ppm", dir, t);
            dump_ppm(frame, path);
        }
    }
    printf("after run: state=%d score=%d combo=%d lives=%d rings=%d dist=%u\n",
           sd_world.state, sd_world.score, sd_world.combo, sd_world.lives,
           sd_world.rings, sd_world.distance);

    /* sanity checks */
    int ok = 1;
    if (sd_world.distance < 240 * 40) { printf("FAIL: distance too small\n"); ok = 0; }
    if (sd_world.score < 0) { printf("FAIL: negative score\n"); ok = 0; }
    if (sd_world.lives < 0 || sd_world.lives > 9) { printf("FAIL: lives out of range\n"); ok = 0; }
    for (int i = 0; i < MAX_ENTITIES; ++i) {
        Entity *e = &sd_world.entities[i];
        if (e->kind > E_PICKUP) { printf("FAIL: bad entity kind %d\n", e->kind); ok = 0; }
    }
    printf(ok ? "ALL CHECKS PASSED\n" : "CHECKS FAILED\n");
    free(frame);
    return ok ? 0 : 1;
}
