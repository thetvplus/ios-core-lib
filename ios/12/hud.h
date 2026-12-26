#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    double x, y, width, height;
    float threshold;
} HudBlock;

// @hud.frame
enum { HUD_SIDE = 155, HUD_RADIUS = 9 };

// @hud.count
enum { HUD_STEPS = 16 };

// @hud.step
static inline float hud_step(void) {
    return 0.0625f;
}

// @hud.progress
// true -> dispatch the tail send. FCMP rejects unordered inputs.
static inline bool hud_progress(float *progress, float value) {
    if (!(value <= 1.f && value >= 0.f) || *progress == value) return false;
    *progress = value;
    return true;
}

// @hud.blocks
// After removing old children. RTL x0 comes from 0x1007e3f68.
static inline unsigned hud_blocks(HudBlock out[HUD_STEPS], bool draw,
                                  bool rtl, double rtl_x0) {
    if (!draw) return 0;
    double x = rtl ? rtl_x0 : 1;
    unsigned count = 0;
    for (float v = hud_step(); v <= 1.f; v += hud_step()) {
        out[count++] = (HudBlock){x, 1, 7, 5, v};
        x += rtl ? -8 : 8;
    }
    return count;
}

// @hud.timeout
static inline double hud_timeout(uint32_t mode) {
    return mode == 3 ? 3 : 1.5;
}
