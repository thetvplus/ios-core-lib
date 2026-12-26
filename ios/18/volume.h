#pragma once
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

enum { VOL_BASE, VOL_INITIAL, VOL_COMPACT, VOL_INTERACTING, VOL_DEFLATING };
enum { VOL_DELEGATE = -1, VOL_DENY = 0, VOL_ALLOW = 1 };
typedef struct { double w, h; } VolSize;
typedef struct { double response, damping; } VolSpring;
typedef struct { VolSpring shape, position; double impulse; } VolMotion;
typedef struct { double length, width, shift; } VolTrack;

// @volume.gate
static inline int volume_gate(int64_t from, int64_t to, uint8_t blocked) {
    if (blocked == 1 || from == to || (from == -1 && to != VOL_BASE))
        return VOL_DENY;
    return from == VOL_BASE ? VOL_DELEGATE : VOL_ALLOW;
}

// @volume.event
// -1 means no send. Both transitions pass animated=YES.
static inline int volume_event(int32_t appear, int64_t current, uint8_t flag) {
    if (appear != 2) return -1;
    return current || flag == 1 ? VOL_COMPACT : VOL_INITIAL;
}

// @volume.defaults
// Flattened values of settings objects, response in seconds.
static const VolSpring vol_normal = {0.408, 1}, vol_position = {0.5, 0.92};
static const VolSpring vol_enter = {0.8, 0.9};
static const VolSpring vol_deflate = {2.75, 0.9};
static const VolSpring vol_hide = {0.54439, 1}, vol_compact_hide = {1.22487, 1};
static const double vol_exit_impulse = 0.12;
static const double vol_corner[2] = {0.3438, 0.3191};
static const double vol_dismiss = 1, vol_post_dismiss = 0.7f;
static const double vol_compact_stretch = 0.182, vol_interacting_stretch = 0.105;
static const double vol_dim_alpha = 0.18f, vol_legibility = 0.12f;
static inline double volume_deflation_interval(double settling_duration) {
    return settling_duration * 0.18;
}

static const VolSize vol_sizes[2][3] = {
    {{209, 32}, {238, 5}, {260, 37}},
    {{47, 148}, {7, 134}, {58, 170}}
};

// @volume.motion
// Non-nil settings. Missing position retains shape (+0x31c, inferred).
// Both objects receive the same frame rate request, not a measured FPS.
enum { VOL_MIN_HZ = 80, VOL_MAX_HZ = 120, VOL_PREFERRED_HZ = 120,
       VOL_RATE_REASON = 0x11001d };
static inline VolMotion volume_motion(int64_t from, int64_t to, uint8_t flags) {
    if (from == VOL_BASE && to == VOL_INITIAL)
        return (VolMotion){vol_enter, {0.4777, vol_normal.damping}, 0};
    if (from == VOL_DEFLATING && to == VOL_BASE)
        return (VolMotion){{0.5, vol_deflate.damping},
                           {1, vol_deflate.damping}, vol_exit_impulse};
    VolSpring shape = vol_normal;
    if (from == VOL_INITIAL && to == VOL_DEFLATING) shape = vol_deflate;
    if (to == VOL_BASE)
        shape = from == VOL_COMPACT && !(flags & 1) ? vol_compact_hide : vol_hide;
    return (VolMotion){shape, shape, 0};
}

// @volume.size
// axis 1 = landscape, 2 = portrait. Only the five phone states are defined.
static inline VolSize volume_size(unsigned axis, unsigned state,
                                  bool reduce_motion, double scale) {
    if (axis < 1 || axis > 2 || state > 4 || !(scale > 0))
        return (VolSize){NAN, NAN};
    unsigned slot = state == VOL_COMPACT ? 1 : state == VOL_INTERACTING ? 2 : 0;
    VolSize size = vol_sizes[axis - 1][slot];
    double k = reduce_motion ? 1 : state == VOL_BASE ? 0.3f :
               state == VOL_DEFLATING ? 0.75 : 1;
    return (VolSize){round(size.w * k * scale) / scale,
                     round(size.h * k * scale) / scale};
}

// @volume.factor
static inline double volume_factor(double minor, double compact, double regular) {
    if (!(minor > 0 && compact > 0 && regular > 0)) return 0;
    double t = (minor - compact) / (regular - compact);
    return fmax(0, fmin(1, 4 * t));
}

// @volume.radius
static inline double volume_radius(double minor, double t, double fraction) {
    return minor * fma(1 - t, 0.5, t * fraction);
}

// @volume.minwidth
static inline double volume_minwidth(double width, double squish, double min_loss) {
    return fmin(width * squish, width - min_loss);
}

// @volume.elastic
// Input = presentationValue. last_kind is _lastDriverUpdate + 0x18.
// Output precedes axis swap, RTL and frame placement. No saturation of q.
static inline VolTrack volume_elastic(double u, int64_t mode, int64_t last_kind,
                                     double length, double width, double drift,
                                     double stretch, double min_width) {
    if (mode != 2 && (mode != 1 || last_kind == 1))
        u = fmax(0, fmin(1, u));
    double e = length * (u > 0 ? fmax(u - 1, 0) : u);
    double l = length + (1 - drift) * fabs(e);
    double q = l > 0 && stretch > 0 ? fabs(e / stretch) : 0;
    return (VolTrack){l, width * (1 - q) + min_width * q, -e * (drift + 0.5)};
}
