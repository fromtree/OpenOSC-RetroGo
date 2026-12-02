/*
 * Sky Drifter core adapter - maps the game onto the Retro-Go core ABI.
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include "retrogo/core.h"
#include "skydrift.h"
#include <stddef.h>
#include <string.h>

/* RGB565 frame buffer in the core's MODULE window (.bss). 256x192 = 96 KiB.
 * The host Scaler upscales this to a letterbox-free 320x240. */
static uint16_t frame[SD_PIXELS];

enum RgResult rg_open(const RgHost *host, uint32_t bytes)
{
    (void)bytes; /* the game needs no ROM data; all content is built-in */
    if (!host || !host->read_rom || !host->seconds) return RG_BAD_ROM;
    /* Video mode (256x192 @ ~60 Hz) comes from manifest.json; the host seeds
     * its default video state from the core header, so no set_video call is
     * required (and ABI 1 has no set_video service). */
    sd_reset();
    return RG_OK;
}

enum RgResult rg_run(uint32_t buttons, const uint16_t **pixels)
{
    sd_step(buttons);
    sd_render(frame);
    *pixels = frame;
    return RG_OK;
}

/* --- save / load: persist the World state (all POD, no pointers) ------- */
/* ABI 3 gives a workspace; ABI 1 cores may use their BSS. We serialise into
 * the caller's buffer directly, with a version word and a checksum. */
struct SaveBlob {
    uint32_t magic;
    uint32_t version;
    World world;
    uint32_t checksum;
};
#define SAVE_MAGIC   0x53444759u  /* "SDGY" */
#define SAVE_VERSION 1u

static uint32_t blob_checksum(const struct SaveBlob *b)
{
    const uint8_t *p = (const uint8_t *)b;
    uint32_t sum = 0;
    for (size_t i = 0; i < offsetof(struct SaveBlob, checksum); ++i)
        sum = sum * 31u + p[i];
    return sum;
}

uint32_t rg_save(enum RgSaveKind kind, void *out, uint32_t capacity)
{
    if (kind != RG_STATE) return 0; /* only instant snapshots */
    if (capacity < sizeof(struct SaveBlob)) return sizeof(struct SaveBlob);
    struct SaveBlob *b = (struct SaveBlob *)out;
    b->magic = SAVE_MAGIC;
    b->version = SAVE_VERSION;
    b->world = sd_world;
    b->checksum = 0;
    b->checksum = blob_checksum(b);
    return sizeof(struct SaveBlob);
}

enum RgResult rg_load(enum RgSaveKind kind, const void *data, uint32_t size)
{
    if (kind != RG_STATE) return RG_BAD_SAVE;
    if (size != sizeof(struct SaveBlob)) return RG_BAD_SAVE;
    const struct SaveBlob *b = (const struct SaveBlob *)data;
    if (b->magic != SAVE_MAGIC || b->version != SAVE_VERSION) return RG_BAD_SAVE;
    if (b->checksum != blob_checksum(b)) return RG_BAD_SAVE;
    sd_world = b->world;
    sd_world.invuln = 30; /* brief grace period after restoring */
    return RG_OK;
}
