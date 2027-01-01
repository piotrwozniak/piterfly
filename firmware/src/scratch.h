/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Andre Rezemini (the SLOOP ram branch, github.com/andrerezemini/sloop-lab) */
/* One scratch for the main loop's short-lived buffers that are never alive at the same time:
 *   st     the storage payload (storage.c st_buf): filled and consumed inside one st_load / st_save /
 *          st_current call and its caller's next lines (dsu_boot, fm6_bank_scan read it right after);
 *   vis    the visualiser's frame snapshot (ui_vis.c vis_l / vis_r): refilled by every vis_draw;
 *   snap   the HOME oscilloscope's (ui_draw.c graph_scope): refilled by every call;
 * None is touched by the audio interrupt or by TIMER5's poll; none is read after a return to the main
 * loop; a flash access never happens inside a draw, nor a draw inside a flash access. 3,840 B instead
 * of 6,912 (2.7 beta: the update's buffers stay its own, ota.c as in 2.6). Each user asserts its size against its own constant. */
#pragma once
#include <stdint.h>
static union {
    uint8_t st[4096 - 256];                  /* ST_PAYLOAD_MAX (storage.c) */
    int16_t vis[2][512];                     /* VIS_FFT (ui_vis.c): left, right */
    char speech[161];                        /* UI only, consumed within sr_dial, sr_step or sr_frame */
    int16_t snap[512];                       /* SCOPE_N (ui_draw.c) */
} main_scratch
#ifdef __APPLE__
__attribute__((aligned(4)));
#else
__attribute__((section(".noinit.scratch"),aligned(4)));
#endif
/* The editor may hold the project staging buffer across USB requests. */
static uint8_t project_stage_busy;
static uint32_t project_stage_ms;
static int project_stage_locked(uint32_t now) { return project_stage_busy && now-project_stage_ms<15000u; }
