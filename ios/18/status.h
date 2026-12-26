#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

enum { FILL_CUSTOM, FILL_YELLOW, FILL_RED, FILL_GREEN };

// @status.fill
static inline int status_fill(bool saver, bool low, int64_t charging_state) {
    if (saver) return FILL_YELLOW;
    if (low) return FILL_RED;
    return charging_state ? FILL_GREEN : FILL_CUSTOM;
}

// @status.wifi
enum { WIFI_BARS = 3 };

// @status.cell
enum { TOP_CELL_BARS = 4, BOTTOM_CELL_BARS = 4 };

// @status.charge
// Compare the raw input before clamping. The two predicates are host sends.
enum { BAT_FILL = 1, BAT_TEXT = 2, BAT_BOLT_NO_ANIM = 4, BAT_LOW_ANIM = 8 };
static const double status_low_duration = 0.25;
static inline unsigned status_charge(double *stored, double incoming, uint8_t flag,
                                     bool (*bolt)(double), bool (*low)(double)) {
    if (*stored == incoming) return 0;
    bool old_bolt = bolt(*stored), old_low = low(*stored);
    *stored = fmin(1, fmax(incoming, 0));
    unsigned effects = BAT_FILL | BAT_TEXT;
    if (old_bolt != bolt(*stored)) effects |= BAT_BOLT_NO_ANIM;
    if (flag == 1 && old_low != low(*stored)) effects |= BAT_LOW_ANIM;
    return effects;
}

// @status.percent
// Argument to localizedStringWithFormat: before locale-dependent rounding.
static inline double status_percent(double charge) {
    double value = charge * 100;
    return value < 1 ? 1 : value;
}

static inline double status_alpha_duration(bool visible, double alpha) {
    if (visible) return alpha < 1 ? 0.5 : 0;
    return alpha > 0 ? 0.25 : 0;
}
