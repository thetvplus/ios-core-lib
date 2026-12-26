#pragma once
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct { double x, y, w, h; } DeckFrame;

// @deck.depth
// x2=index, x3=count. Preserve FNMSUB / FMADD / FMSUB rounding.
static inline double deck_depth(uint64_t index, uint64_t count,
                                double progress, double scroll_min) {
    double span = fma((double)count, 0.13, -0.13);
    return fma(-0.13, (double)index, fma(span, progress, scroll_min));
}

// @deck.scale
static inline double deck_scale(double depth) {
    return 1 + depth * 0.12;
}

// @deck.switcher
static inline double deck_switcher(double transform_scale, double card_scale) {
    return (transform_scale - 1) + card_scale;
}

// @deck.frame
// Positive CGRect dimensions. Frame scaling is centered, translation precedes it.
static inline DeckFrame deck_frame(DeckFrame frame, double transform_scale,
                                   double card_scale) {
    double k = deck_switcher(transform_scale, card_scale);
    frame.x += fma(-frame.w, k, frame.w) * 0.5;
    frame.y += fma(-frame.h, k, frame.h) * 0.5;
    frame.w *= k;
    frame.h *= k;
    return frame;
}

// @deck.leading
// adjust is the conjunction of the two external scroll predicates.
// scaleForIndex: is a distinct send from _switcherCardScale.
static inline double deck_leading(double width, double depth, double card_scale,
                                  double index_scale, bool adjust, bool rtl,
                                  double offset) {
    double x = fma(width, exp(9 * depth), -18);
    x = fma(width, -0.5 * (1 - card_scale), x) / card_scale;
    if (adjust) x -= rtl ? -offset : offset;
    return x * index_scale;
}

// @deck.inverse
// Input is the location in container coordinates. Linear continuation below -17.
static inline double deck_inverse(double location, double width,
                                  double card_scale, bool rtl) {
    if (!(width > 0)) return 0;
    double x = fma(width, 0.5 * (1 - card_scale), rtl ? width - location : location);
    if (x > -17) return log((x + 18) / width) / 9;
    return log(1 / width) / 9 + x / width - (-17 / width);
}
