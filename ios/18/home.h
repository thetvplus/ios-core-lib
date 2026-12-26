#pragma once
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct { double min, max, height, edge; } Pill;
enum { HOME_NONE, HOME_HIDE, HOME_UNHIDE, HOME_THIN_PROMINENT,
       HOME_PROMINENT_THIN, HOME_LUMA };

// @home.defaults
static inline Pill home_defaults(double short_edge, double long_edge) {
    return (Pill){round(short_edge * 0.3574), round(long_edge * 0.2571), 5, 8};
}

// @home.width
// same = external comparison helper. Extrapolation is intentional.
static inline double home_width(Pill p, double width, double short_edge,
                                double long_edge, bool (*same)(double, double)) {
    if (same(width, short_edge)) return p.min;
    if (same(width, long_edge)) return p.max;
    return fma(width - short_edge, (p.max - p.min) / (long_edge - short_edge), p.min);
}

// @home.presence
// resetAttentionLostTimeout can change the ivar. Reload it after dispatch.
static inline int home_presence(uint64_t count, bool enabled, int64_t *raw,
                                bool allows_auto_hide, void (*reset)(int64_t *)) {
    if (count) return 2;
    if (!enabled || !*raw) return 0;
    if (!allows_auto_hide && reset) reset(raw);
    return *raw == 1 ? 2 : *raw == 2 ? 1 : 0;
}

// @home.transition
// CCMP uses NZCV=0 when style==0. Presence zero participates in visibility.
static inline int home_transition(int64_t from_style, int64_t to_style,
                                   int64_t from_presence, int64_t to_presence) {
    bool from = from_style != 0 && from_presence == 0;
    bool to = to_style != 0 && to_presence == 0;
    if (!from) return to ? HOME_UNHIDE : HOME_NONE;
    if (!to) return HOME_HIDE;
    if (from_style == 1) return HOME_THIN_PROMINENT;
    return to_style == 1 ? HOME_PROMINENT_THIN : HOME_LUMA;
}

// @home.times
static const double home_hide = 0.6, home_unhide = 0.25;
static const double home_owner_hide = 0.25, home_owner_unhide = 0.25;
