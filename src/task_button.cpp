/*
 * task_button.cpp
 * Task 1 – Detect & measure button press duration (bare-metal)
 *
 * Recurenta : 20 ms  (fast enough for reliable debounce + press detection)
 * Offset    : 0 ms
 *
 * Behaviour:
 *   - Calls btn_drv_tick() to advance the debounce state machine.
 *   - On press (fell): records start time.
 *   - On release (rose): calculates duration, lights Green or Red LED,
 *     and publishes the event via shared_data.
 *   - Green LED stays ON for 300 ms after a short press (non-blocking timer).
 *   - Red   LED stays ON for 300 ms after a long  press.
 */

#include "tasks.h"
#include "btn_drv.h"
#include "led_drv.h"
#include "shared_data.h"
#include "hw_config.h"
#include <Arduino.h>

#define LED_ON_DURATION_MS  300

static uint32_t press_start_ms  = 0;
static uint32_t led_off_timer   = 0;
static uint8_t  led_is_long     = 0;

void Task_ButtonMeasure(void) {
    btn_drv_tick();   // advance debounce

    // ── LED auto-off timer ─────────────────────────────────────────────────
    if (led_off_timer > 0) {
        // decrement by recurence period (20 ms)
        if (led_off_timer <= 20) {
            led_off_timer = 0;
            if (led_is_long) led_red_off();
            else             led_green_off();
        } else {
            led_off_timer -= 20;
        }
    }

    // ── Edge detection ────────────────────────────────────────────────────
    if (btn_fell()) {
        press_start_ms = millis();
    }

    if (btn_rose()) {
        uint32_t duration = millis() - press_start_ms;
        uint8_t  is_long  = (duration >= PRESS_SHORT_THRESHOLD_MS) ? 1 : 0;

        // Light the correct LED
        if (is_long) {
            led_red_on();
            led_is_long = 1;
        } else {
            led_green_on();
            led_is_long = 0;
        }
        led_off_timer = LED_ON_DURATION_MS;

        // Publish event for Task2
        shared_set_press_event(duration, is_long);
    }
}
