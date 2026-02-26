#ifndef SHARED_DATA_H
#define SHARED_DATA_H

/*
 * shared_data.h
 * SRV – Shared data between tasks (getter/setter interface)
 * In bare-metal non-preemptive, no mutex needed.
 */

#include <stdint.h>

// ─── Press event ────────────────────────────────────────────────────────────
void     shared_set_press_event(uint32_t duration_ms, uint8_t is_long);
uint8_t  shared_consume_press_event(uint32_t *out_duration, uint8_t *out_is_long);

// ─── Statistics ─────────────────────────────────────────────────────────────
typedef struct {
    uint32_t total_presses;
    uint32_t short_presses;
    uint32_t long_presses;
    uint32_t sum_duration_ms;
} PressStats_t;

void           shared_stats_add(uint32_t duration_ms, uint8_t is_long);
PressStats_t   shared_stats_get(void);
void           shared_stats_reset(void);

#endif // SHARED_DATA_H
