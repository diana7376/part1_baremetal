/*
 * task_report.cpp
 * Task 3 – Periodic STDIO report every 10 s (bare-metal)
 *
 * Recurenta : 10000 ms
 * Offset    : 10 ms
 */

#include "tasks.h"
#include "shared_data.h"
#include <stdio.h>
#include <Arduino.h>

void Task_Report(void) {
    PressStats_t s = shared_stats_get();

    uint32_t avg_ms = 0;
    if (s.total_presses > 0) {
        avg_ms = s.sum_duration_ms / s.total_presses;
    }

    printf("\n========== PRESS REPORT ==========\n");
    printf("Total presses   : %lu\n",  (unsigned long)s.total_presses);
    printf("Short presses   : %lu\n",  (unsigned long)s.short_presses);
    printf("Long  presses   : %lu\n",  (unsigned long)s.long_presses);
    printf("Average duration: %lu ms\n", (unsigned long)avg_ms);
    printf("==================================\n\n");

    shared_stats_reset();
}
