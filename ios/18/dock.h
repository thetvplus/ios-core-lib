#pragma once
#include <stdbool.h>

typedef struct { double top, left, bottom, right; } DockInsets;
typedef struct { double height, radius; DockInsets background, list; } Dock;
typedef struct { double x, y, w, h; } DockFrame;
typedef struct { DockFrame list, highlight, layer[3]; } DockMetrics;

// @dock.se
// Non-floating screen types 0/1. Block 0x1d8001f88 joins at 0x1d8001c78.
static inline Dock dock_se(void) {
    return (Dock){96, 0, {4, 0, 0, 0}, {4, 0, 0, 0}};
}

// @dock.inset
static inline bool dock_inset(double background_radius) {
    return background_radius > 0;
}

// @dock.metrics
// Resolved insets after edge conversion. Positive bounds, minX/minY inferred.
// The list moves independently of the highlight and all three background frames.
static inline DockMetrics dock_metrics(DockFrame r, DockInsets list, DockInsets bg,
                                       DockInsets over, double highlight_height,
                                       double offset, bool suppress_offset) {
    DockFrame l = {r.x + list.left, r.y + list.top,
                   r.w - (list.left + list.right), r.h - (list.top + list.bottom)};
    DockFrame h = l;
    if (r.w < r.h) {
        h.x -= 1;
        h.w = highlight_height + 2;
        if (!suppress_offset) l.y += offset;
    } else {
        h.y -= 1;
        h.h = highlight_height + 2;
        if (!suppress_offset) l.x += offset;
    }
    DockFrame b = {r.x + bg.left + over.left, r.y + bg.top + over.top,
                   r.w - (bg.left + bg.right) - (over.left + over.right),
                   r.h - (bg.top + bg.bottom) - (over.top + over.bottom)};
    return (DockMetrics){l, h, {b, b, b}};
}
