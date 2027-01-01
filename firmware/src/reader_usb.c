/* SPDX-License-Identifier: GPL-3.0-only */
/* Main loop only. Keep the loader and the shared protocol implementation independent. */
#define ANN_MAX 160u
#define ANN_NAME "piterfly " PITERFLY_VERSION
#include "ann_words.h"
#include "announce.c"
_Static_assert(SXQ >= (ANN_MAX + 9u) / 3u, "reader frame exceeds USB queue");
_Static_assert(sizeof ANN_NAME + sizeof ANN_WORDS_URL <= ANN_MAX, "reader identity too long");

static uint32_t reader_export_until;
static int reader_busy(void);
static int ann_wire_send(const uint8_t *p, uint32_t n)
{
    /* Only the main loop produces packets. TIMER5 can only free space.
     * Reserve the entire frame so ota_wire_send never reaches its wait. */
    if (!usb.config || usb.suspended || usb.ota_req || sx_busy || reader_busy() ||
        so_w - so_r + (n + 2u)/3u > SXQ)
        return -1;
    return ota_wire_send(p, n);
}

static int reader_take(const uint8_t *p, uint32_t n)
{
    static uint32_t resets;
    if (resets != usb.resets || fm1_ms-ann.heard > ANN_GONE_MS) {
        resets=usb.resets;
        ann.on=ann.later_set=0;
    }
    if (!ann_frame(p,n,fm1_ms)) return 0;
    ota_frame_done();
    return 1;
}

static void reader_calibrate(const char *action, const char *name)
{
    const uint8_t *p;
    uint32_t n;
    if (ota_frame_get(&p,&n)) reader_take(p,n);
    ann_tick(fm1_ms);
    if (ann_where())
        ann_say(action, name, ANN_NOW);
}

static void sr_dial(uint32_t k, const char *label, const char *value, const char *unit);
static void sr_step(uint32_t index, int on);
static void sr_message(const char *a, const char *b);
