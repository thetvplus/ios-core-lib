#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

typedef struct {
    void (*elapsed)(double);
    void (*layout)(void);
    bool (*tracking)(void);
    void (*throttle)(void);
    void (*pause_update)(void);
    void (*refresh)(void);
} MediaCalls;

// @media.change
// Read mode after elapsed(), tracking after layout().
static inline void media_change(const MediaCalls *m, float slider, const int64_t *mode) {
    m->elapsed((double)slider);
    if (*mode != 2) m->layout();
    if (!m->tracking()) m->throttle();
}

// @media.cancel
static inline void media_cancel(const MediaCalls *m) {
    m->pause_update();
    m->refresh();
}

// @media.pause
static inline bool media_pause(bool tracking, float rate, bool enabled, bool item) {
    return tracking || rate == 0.f || !enabled || !item;
}

// @media.seek
// FMAXNM then FCSEL MI. Return argument to changePositionToElapsedInterval:.
static inline double media_seek(double elapsed, double duration) {
    double v = fmax(elapsed, 0);
    return v < duration ? v : duration;
}
