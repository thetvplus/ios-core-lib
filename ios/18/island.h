#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct { double width, height; } SensorSize;
typedef struct { double x, y, w, h; } IslandRect;
typedef struct { double top, left, bottom, right; } IslandInsets;

// @island.timed
static inline bool island_timed(uint64_t phase) {
    return (phase & ~UINT64_C(1)) == 2;
}

// @island.delay
static inline double island_delay(uint64_t phase, double mitosis_headstart) {
    return phase == 3 ? mitosis_headstart : 0;
}

// @island.inset
// 0x1a7eb9b80, 0x1a7eb9b88
static inline double island_inset(uint64_t code, double normal, double alternate) {
    return code == 0xa3e || code == 0xb34 ? alternate : normal;
}

// @island.sensor
// 0x1a7eb9b30, +8, +16
static inline SensorSize island_sensor(bool even, double odd_width,
                                       double even_width, double height) {
    return (SensorSize){even ? even_width : odd_width, height};
}

// @island.bounce
// Fallback is the indirect UIEdgeInsets load at 0x1d8db0bc8.
static inline IslandRect island_bounce(IslandRect r, int64_t style, double up_y,
                                       double down_y, double pad_x, double side_x,
                                       double pad_y, IslandInsets fallback) {
    IslandInsets i = fallback;
    switch (style) {
        case 0: i = (IslandInsets){-up_y, -pad_x, -down_y, -pad_x}; break;
        case 1: i = (IslandInsets){-pad_y, -side_x, -pad_y, 0}; break;
        case 2: i = (IslandInsets){-pad_y, 0, -pad_y, -side_x}; break;
    }
    return (IslandRect){r.x + i.left, r.y + i.top,
                        r.w - (i.right + i.left), r.h - (i.bottom + i.top)};
}

// @island.behavior
// Double slots in setter order. VM addresses only, contents unresolved.
enum { ISLAND_BEHAVIOR = 2, ISLAND_RATE_REASON = 0x110019,
       ISLAND_MIN_HZ = 80, ISLAND_MAX_HZ = 120, ISLAND_PREFERRED_HZ = 120 };
typedef struct { uint64_t damping, response, impulse; } IslandSlots;
static const IslandSlots island_spring = {0x1d8fd07b0, 0x1d8fd14a0, 0x1d8fcf548};
static const IslandSlots island_tracking = {0x1d8fd14a8, 0x1d8fcf368, 0x1d8fcf590};
