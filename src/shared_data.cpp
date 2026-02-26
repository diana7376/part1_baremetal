/*
 * shared_data.cpp
 * SRV – Shared data implementation
 */

#include "shared_data.h"
#include <string.h>

// ─── Press event (single-slot, consumed once) ───────────────────────────────
static volatile uint8_t  event_pending   = 0;
static volatile uint32_t event_duration  = 0;
static volatile uint8_t  event_is_long   = 0;

void shared_set_press_event(uint32_t duration_ms, uint8_t is_long) {
    event_duration = duration_ms;
    event_is_long  = is_long;
    event_pending  = 1;
}

uint8_t shared_consume_press_event(uint32_t *out_duration, uint8_t *out_is_long) {
    if (!event_pending) return 0;
    *out_duration = event_duration;
    *out_is_long  = event_is_long;
    event_pending = 0;
    return 1;
}

// ─── Statistics ─────────────────────────────────────────────────────────────
static PressStats_t stats;

void shared_stats_add(uint32_t duration_ms, uint8_t is_long) {
    stats.total_presses++;
    stats.sum_duration_ms += duration_ms;
    if (is_long) stats.long_presses++;
    else         stats.short_presses++;
}

PressStats_t shared_stats_get(void) { return stats; }

void shared_stats_reset(void) {
    memset(&stats, 0, sizeof(stats));
}
