#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int32_t raw, bars;
    bool enabled, show_raw;
} Signal10;

// @signal.update
// Data +0x64, +0x68, +0x7b5. notify models the send at +0x88.
static inline bool signal_update(Signal10 *s, int32_t raw, int32_t bars,
                                 uint8_t flags, void (*notify)(bool)) {
    bool enabled = (flags >> 1) & 1;
    bool dirty = false;
    bars = bars > 5 ? 5 : bars > 0 ? bars : 0;
    if (enabled != s->enabled) {
        s->enabled = enabled;
        dirty = s->show_raw != enabled;
        s->show_raw = enabled;
        if (notify) notify(enabled);
    }
    if (raw != s->raw) {
        s->raw = raw;
        dirty |= s->show_raw;
    }
    if (bars != s->bars) {
        s->bars = bars;
        dirty |= !s->show_raw;
    }
    return dirty;
}
