#undef NDEBUG
#include <assert.h>
#include <math.h>
#include <string.h>
#include "../ios/10/signal.h"
#include "../ios/12/hud.h"
#include "../ios/18/deck.h"
#include "../ios/18/dock.h"
#include "../ios/18/home.h"
#include "../ios/18/island.h"
#include "../ios/18/media.h"
#include "../ios/18/status.h"
#include "../ios/18/volume.h"
#include "../ios/27/duo.h"

static bool near_value(double a, double b) { return fabs(a - b) < 1e-10; }
static bool bolt(double v) { return v < 1; }
static bool low(double v) { return v < 0.2; }
static void reset(int64_t *raw) { *raw = 2; }
static int notified;
static void notify(bool flag) { notified += flag ? 1 : -1; }

static void classic(void) {
    Signal10 state = {0};
    assert(!signal_update(&state, -86, -3, 1, notify));
    assert(state.raw == -86 && !state.bars);
    assert(signal_update(&state, -86, 9, 2, notify));
    assert(state.bars == 5 && notified == 1 && state.show_raw);
    assert(!signal_update(&state, -86, 2, 2, notify));
    assert(signal_update(&state, -87, 2, 2, notify));
    assert(signal_update(&state, -87, 2, 0, notify) && notified == 0);

    float v = 0.625f;
    assert(!hud_progress(&v, NAN) && !hud_progress(&v, -1));
    assert(!hud_progress(&v, 1.001f) && !hud_progress(&v, v) && v == 0.625f);
    assert(hud_progress(&v, 0) && hud_progress(&v, 1) && v == 1);
    HudBlock blocks[HUD_STEPS];
    assert(hud_blocks(blocks, false, false, 0) == 0);
    assert(hud_blocks(blocks, true, false, 0) == 16);
    assert(blocks[15].threshold == 1 && blocks[15].x == 121);
    assert(hud_blocks(blocks, true, true, 150) == 16 && blocks[1].x == 142);
    assert(hud_timeout(3) == 3 && hud_timeout(2) == 1.5);
}

static void volume(void) {
    assert(volume_gate(-1, 1, 0) == VOL_DENY && volume_gate(-1, 0, 0) == VOL_ALLOW);
    assert(volume_gate(0, 1, 0) == VOL_DELEGATE && !volume_gate(0, 1, 1));
    assert(!volume_gate(2, 2, 0) && volume_event(0, 0, 0) == -1);
    assert(volume_event(2, 0, 0) == 1 && volume_event(2, 0, 1) == 2);
    assert(volume_event(2, 3, 0) == 2);
    VolMotion m = volume_motion(4, 0, 0);
    assert(m.shape.damping == 0.9 && m.position.damping == 0.9 && m.impulse == 0.12);
    assert(volume_motion(0, 1, 0).position.damping == 1);
    assert(volume_motion(1, 4, 0).shape.response == 2.75);
    assert(volume_motion(2, 0, 2).shape.response == 1.22487);
    assert(volume_motion(2, 0, 1).shape.response == 0.54439);
    assert(volume_motion(3, 2, 1).shape.response == 0.408);
    assert(near_value(volume_deflation_interval(1.5), 0.27));
    assert(volume_size(2, 0, false, 3).h == 133. / 3);
    assert(volume_size(2, 0, true, 3).w == 47);
    assert(volume_size(1, 4, false, 2).w == 157);
    assert(volume_size(1, 2, true, 2).w == 238);
    assert(isnan(volume_size(0, 0, false, 1).w));
    assert(volume_factor(12, 7, 47) == 0.5 && volume_factor(17, 7, 47) == 1);
    assert(volume_factor(0, 7, 47) == 0 && volume_radius(7, 0, 0.3191) == 3.5);
    double min = volume_minwidth(40, 0.92, 4);
    assert(min == 36 && volume_minwidth(2, 0.92, 4) == -2);
    VolTrack a = volume_elastic(1.5, 1, 1, 100, 40, 0.27, 25, min);
    assert(a.length == 100 && a.width == 40 && a.shift == 0);
    VolTrack b = volume_elastic(-0.5, 1, 0, 100, 40, 0.27, 25, min);
    assert(b.length == 136.5 && b.width == 32 && b.shift == 38.5);
    assert(volume_elastic(1.5, 2, 1, 100, 40, 0.27, 0, min).shift == -38.5);
}

static void geometry(void) {
    assert(near_value(deck_depth(2, 4, 0.5, 0), -0.065));
    assert(near_value(deck_scale(-0.5), 0.94));
    double x = deck_leading(400, -0.1, 0.75, 1, false, false, 10);
    assert(near_value(deck_inverse(x * 0.75, 400, 0.75, false), -0.1));
    assert(near_value(deck_leading(400, -0.1, 0.75, 2, true, true, 10), (x + 10) * 2));
    assert(near_value(deck_inverse(417, 400, 1, true), log(1. / 400) / 9));
    assert(near_value(deck_inverse(-18, 400, 1, false), log(1. / 400) / 9 - 1. / 400));
    assert(deck_inverse(0, 0, 1, false) == 0);
    DeckFrame f = deck_frame((DeckFrame){2, 4, 100, 200}, 1, 0.75);
    assert(f.x == 14.5 && f.y == 29 && f.w == 75 && f.h == 150);

    Pill p = home_defaults(400, 800);
    assert(p.min == 143 && p.max == 206);
    assert(home_width(p, 600, 400, 800, near_value) == 174.5);
    assert(home_width(p, 900, 400, 800, near_value) > p.max);
    int64_t raw = 1;
    assert(home_presence(1, false, &raw, false, reset) == 2 && raw == 1);
    assert(home_presence(0, true, &raw, false, reset) == 1 && raw == 2);
    assert(home_transition(0, 2, 1, 0) == HOME_UNHIDE);
    assert(home_transition(2, 1, 0, 1) == HOME_HIDE);
    assert(home_transition(2, 1, 0, 0) == HOME_PROMINENT_THIN);
    assert(home_transition(1, 2, 0, 0) == HOME_THIN_PROMINENT);
    assert(home_transition(2, 2, 0, 0) == HOME_LUMA);
    assert(!dock_inset(dock_se().radius) && dock_inset(0.5));
    DockInsets i = {1, 2, 3, 4}, zero = {0};
    DockMetrics d = dock_metrics((DockFrame){0, 0, 400, 96}, i, i, i, 4, 9, false);
    assert(d.list.x == 11 && d.highlight.x == 2 && d.highlight.y == 0);
    assert(d.layer[0].w == 388 && d.layer[1].h == 88 && d.layer[2].x == 4);
    d = dock_metrics((DockFrame){0, 0, 96, 400}, i, i, zero, 4, 9, true);
    assert(d.highlight.x == 1 && d.highlight.w == 6 && d.list.y == 1);
    assert(island_timed(2) && island_timed(3) && !island_timed(UINT64_MAX));
    assert(island_delay(3, 2) == 2 && !island_delay(2, 2));
    assert(island_inset(0xb34, 1, 2) == 2 && island_sensor(true, 3, 4, 5).width == 4);
    IslandRect r = {0, 0, 90, 20};
    IslandInsets fallback = {0};
    IslandRect up = island_bounce(r, 0, 8, 2, 3, 5, 4, fallback);
    assert(up.x == -3 && up.y == -8 && up.w == 96 && up.h == 30);
    assert(island_bounce(r, 1, 8, 2, 3, 5, 4, fallback).x == -5);
    assert(island_bounce(r, 2, 8, 2, 3, 5, 4, fallback).x == 0);
    assert(island_spring.damping != island_tracking.damping && ISLAND_MIN_HZ == 80);
    assert(status_fill(true, true, 1) == FILL_YELLOW && status_fill(false, true, 1) == FILL_RED);
    assert(status_fill(false, false, -1) == FILL_GREEN);
    double charge = 1;
    assert(status_charge(&charge, 1, 1, bolt, low) == 0);
    assert(status_charge(&charge, 2, 1, bolt, low) == 3 && charge == 1);
    assert(status_charge(&charge, NAN, 1, bolt, low) == 15 && charge == 0);
    assert(status_percent(charge) == 1 && status_percent(0.25) == 25);
    assert(status_alpha_duration(false, 1) == 0.25 && status_alpha_duration(true, 0) == 0.5);
}

static int trace;
static int64_t mode;
static void elapsed(double d) { assert(d == 0.5); trace = 1; mode = 2; }
static void layout(void) { trace = trace * 10 + 2; }
static bool tracking(void) { trace = trace * 10 + 3; return false; }
static void throttle(void) { trace = trace * 10 + 4; }

static void media(void) {
    MediaCalls m = {elapsed, layout, tracking, throttle, layout, throttle};
    media_change(&m, 0.5f, &mode);
    assert(trace == 134);
    media_cancel(&m);
    assert(trace == 13424);
    assert(!media_pause(false, -1, true, true) && media_pause(true, 1, true, true));
    assert(media_pause(false, 0, true, true) && !media_pause(false, NAN, true, true));
    assert(media_seek(-2, 8) == 0 && media_seek(20, 8) == 8);
    assert(isnan(media_seek(4, NAN)) && media_seek(NAN, 9) == 0);
}

static void duo(void) {
    DuoBattery b = {2, 0.25, false};
    assert(!duo_battery(&b, false, 30, 1, true) && b.percent == 0.25);
    assert(duo_battery(&b, true, 1, -1, true) == 6 && b.state == 2 && !b.percent);
    assert(duo_battery(&b, true, 2, 3, false) == 7 && b.state == 4 && b.percent == 0.02);
    assert(duo_battery(&b, true, 120, 5, true) == 6 && b.state == 4 && b.percent == 1.2);
    DuoWifi w = {0};
    assert(duo_wifi(&w, true, false, true, 5, 1, "x", 3));
    assert(w.mode == 4 && w.signal == 2 && w.bars == 3);
    assert(!duo_wifi(&w, true, true, false, 5, 0, NULL, 0));
    assert(w.mode == 0 && !*w.name && w.signal == 2);
    assert(duo_wifi(&w, true, false, true, 3, 0, NULL, 0) && w.signal == 1 && w.bars == 3);
    DuoCell c = {0};
    DuoService s = {.text = "A"};
    assert(duo_cell(&c, true, true, 5, 4, s, true, false, false, false));
    assert(c.signal == 2 && !*c.service.badge);
    assert(!duo_cell(&c, true, true, 1, 0, (DuoService){0}, true, true, false, true));
    assert(!c.enabled && c.sos && !c.sos_available && c.bars == 4 && !strcmp(c.service.text, "A"));
    DuoAux a = {0};
    duo_aux(&a, true, 3, true, 1);
    duo_aux(&a, true, 0, false, 0);
    assert(!a.sync && a.slow_sync && !a.satellite && a.connected);
    assert(duo_metrics(1, 0, 0, 4, 3).b == 10.33);
    assert(duo_metrics(1, 1, 0, 4, 3).gap == 2);
    assert(duo_metrics(2, 2, 1, 4, 3).dot == 3.33);
    assert(duo_metrics(0, 2, 0, 4, 3).f1 == 1);
    DuoPoint p = duo_arc(0, duo_defaults.ring, duo_defaults.dot, duo_defaults.gap);
    assert(fabs(p.x + 9.973649) < 1e-6 && p.y == duo_arc(3, 38, 4, 3).y);
    DuoChild children[] = {{1, 1, 0}, {0, 2, 4}, {2, 3, 0}, {3, 3, 0}, {0, 4, 6}};
    DuoPoint out[5];
    duo_ring(children, 5, out, 7, 10, 30);
    assert(out[0].y == 21 && out[1].y == 12 && out[2].y == 13 && out[3].y == 30);
    duo_ring(children, 1, out, 7, 10, 30);
    assert(out[0].y == 31);
}

int main(void) {
    classic();
    volume();
    geometry();
    media();
    duo();
    return 0;
}
