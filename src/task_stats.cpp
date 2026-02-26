/*
 * task_stats.cpp
 * Task 2 – Contorizare & statistics + yellow LED blink (bare-metal)
 *
 * Recurenta : 20 ms  (same as Task1 – must check event every tick)
 * Offset    : 5 ms   (run slightly after Task1 so event is already posted)
 */

#include "tasks.h"
#include "shared_data.h"
#include "led_drv.h"
#include <Arduino.h>

#define BLINKS_SHORT  5
#define BLINKS_LONG   10

void Task_Statistics(void) {
    // Advance yellow blink state machine (1 call per 20 ms, but blink tick
    // counts ms – we advance it 20 steps to compensate).
    for (uint8_t i = 0; i < 20; i++) led_yellow_blink_tick();

    uint32_t duration = 0;
    uint8_t  is_long  = 0;

    if (shared_consume_press_event(&duration, &is_long)) {
        shared_stats_add(duration, is_long);

        // Trigger yellow blink – only if not already blinking
        if (!led_yellow_blink_busy()) {
            led_yellow_blink_start(is_long ? BLINKS_LONG : BLINKS_SHORT);
        }
    }
}
