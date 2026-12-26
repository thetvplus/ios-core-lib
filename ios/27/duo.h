#pragma once
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct { int64_t state; double percent; bool saver; } DuoBattery;
typedef struct { int64_t mode, signal, bars; const char *name; } DuoWifi;
typedef struct { const char *text, *suffix, *alternate, *badge; } DuoService;
typedef struct {
    int64_t signal, bars;
    DuoService service;
    bool enabled, sos, sos_available, wifi_calling, bootstrap;
} DuoCell;
typedef struct { bool sync, slow_sync, satellite, connected; } DuoAux;
typedef struct {
    double cover, inner, expanded, bottom, size, dot, gap, ring;
    double wifi_size, wifi_weight, wifi_y;
} DuoSettings;
typedef struct { double dot, gap, a, b; uint8_t f0, f1; } DuoMetrics;
typedef struct { double x, y; } DuoPoint;
typedef struct { uint8_t tag; double offset, height; } DuoChild;

// @duo.battery
// Bit mask identifies writes, including writes of an unchanged value.
enum { DUO_STATE = 1, DUO_PERCENT = 2, DUO_SAVER = 4 };
static inline unsigned duo_battery(DuoBattery *v, bool changed, int64_t capacity,
                                    int64_t state, bool saver) {
    static const uint8_t map[] = {0, 1, 3, 4, 0};
    if (!changed) return 0;
    double d = (double)capacity / 100;
    bool valid = (uint64_t)state <= 4;
    if (valid) v->state = map[state];
    v->percent = d > 0.01 ? d : 0;
    v->saver = saver;
    return DUO_PERCENT | DUO_SAVER | (valid ? DUO_STATE : 0);
}

// @duo.wifi
// mode and name precede both early exits. Return value requests a tint update.
static inline bool duo_wifi(DuoWifi *v, bool changed, bool style_changed,
                            bool enabled, int64_t status, int64_t type,
                            const char *name, int64_t bars) {
    int mode = 0;
    if (enabled) {
        if (status == 1) mode = 3;
        if (status == 4) mode = 2;
        if (status == 2 || status == 3 || status == 5)
            mode = type == 1 ? 4 : 1;
    }
    v->mode = mode;
    v->name = name ? name : "";
    if (!mode) return false;
    if (changed) {
        if (status == 5) v->bars = bars;
        v->signal = status == 5 ? 2 : status == 3;
    }
    return style_changed || changed;
}

// @duo.cell
// v is the selected top/bottom lane. Stable entry snapshot, data path only.
// Service fields and bars survive a disable. SOS is independent of enabled.
static inline bool duo_cell(DuoCell *v, bool changed, bool enabled, int64_t status,
                            int64_t bars, DuoService s, bool bootstrap,
                            bool shows_sos, bool available, bool wifi_calling) {
    if (!changed) return false;
    bool active = enabled && status != 0 && (!bootstrap || status == 5);
    if (active) {
        v->signal = status == 5 ? 2 : status == 3;
        v->bars = bars;
        v->service = (DuoService){s.text ? s.text : "", s.suffix ? s.suffix : "",
                                  s.alternate ? s.alternate : "", s.badge ? s.badge : ""};
    }
    v->enabled = active;
    v->sos = shows_sos && status == 1;
    v->sos_available = available;
    v->wifi_calling = wifi_calling;
    v->bootstrap = bootstrap;
    return active;
}

// @duo.aux
// applyUpdate: +0x290..+0x334. Disabled parents suppress the dependent setters.
static inline void duo_aux(DuoAux *v, bool changed, uint64_t activity,
                           bool satellite, int64_t connection_status) {
    if (!changed) return;
    v->sync = activity & 1;
    if (v->sync) v->slow_sync = (activity >> 1) & 1;
    v->satellite = satellite;
    if (satellite) v->connected = connection_status == 1;
}

// @duo.defaults
static const DuoSettings duo_defaults = {
    5.333333333333333, 19.666666666666668, 43, 2.3333333333333335,
    47, 4, 3, 38, 16, 4, 1.33
};

// @duo.metrics
// Swift context offsets in argument names. Result stores +0, +8, +16, +32, +33.
static inline DuoMetrics duo_metrics(uint8_t b_da, uint8_t b_70, uint64_t q_60,
                                     double dot, double gap) {
    if ((b_70 & 1) || q_60)
        return (DuoMetrics){3.33, b_da == 1 ? 2 : 1.67, 0, 0, 1, 0};
    if (b_da == 1) return (DuoMetrics){2.67, 1.67, 6, 10.33, 0, 0};
    return (DuoMetrics){dot, gap, 0, 0, 1, 1};
}

// @duo.arc
// Center relative to the bounds midpoint. Trig helper inferred.
static inline DuoPoint duo_arc(int64_t index, double ring, double dot, double gap) {
    double r = ring * 0.5;
    double angle = ((double)index - 1.5) * (dot + gap) / r;
    return (DuoPoint){r * sin(angle), r * cos(angle)};
}

// @duo.ring
// Child heights supplied by measurement. Last tag 0 wins, independent of tag 1 order.
static inline void duo_ring(const DuoChild *child, uint64_t count, DuoPoint *out,
                            double mid_x, double min_y, double mid_y) {
    double anchor = mid_y;
    for (uint64_t i = 0; i < count; ++i) {
        if (child[i].tag != 0) continue;
        double y = min_y + child[i].offset;
        out[i] = (DuoPoint){mid_x, y};
        anchor = y + child[i].height;
    }
    for (uint64_t i = 0; i < count; ++i) {
        if (child[i].tag == 0) continue;
        double y = mid_y;
        if (child[i].tag == 1) y = anchor + child[i].offset;
        if (child[i].tag == 2) y = min_y + child[i].offset;
        out[i] = (DuoPoint){mid_x, y};
    }
}
