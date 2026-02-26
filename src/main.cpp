/*
 * ============================================================
 *  LAB 3 – PART 1: Non-Preemptive Bare-Metal Scheduler
 *  Platform : Arduino Mega (AVR ATmega2560)
 *
 *  Circuit (from schema):
 *    D3  – Push button (INPUT_PULLUP)
 *    D9  – Yellow LED + 220Ω resistor → GND
 *    D11 – Red    LED + 220Ω resistor → GND
 *    D12 – Green  LED + 220Ω resistor → GND
 *
 *  Scheduler:
 *    Timer1 generates an interrupt every 1 ms.
 *    ISR calls os_seq_scheduler_loop() which decrements
 *    each task's recurrence counter and fires the task
 *    when it reaches zero.
 *
 *  Tasks:
 *    Task1 – ButtonMeasure  rec=20 ms  offset=0  ms
 *    Task2 – Statistics     rec=20 ms  offset=5  ms
 *    Task3 – Report         rec=10000ms offset=10 ms
 * ============================================================
 */

#include <Arduino.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>

#include "hw_config.h"
#include "led_drv.h"
#include "btn_drv.h"
#include "shared_data.h"
#include "tasks.h"

// ─────────────────────────────────────────────────────────────────────────────
//  STDIO redirect to Serial (printf → Serial)
// ─────────────────────────────────────────────────────────────────────────────
static int uart_putchar(char c, FILE *stream) {
    (void)stream;
    Serial.write(c);
    return 0;
}
static FILE uart_stdout;

// ─────────────────────────────────────────────────────────────────────────────
//  Scheduler types & configuration
// ─────────────────────────────────────────────────────────────────────────────
typedef struct {
    void (*task_func)(void);
    int rec;       // recurrence in ms
    int offset;    // initial offset in ms
    int rec_cnt;   // current countdown
} Task_t;

enum {
    TASK_BUTTON_ID = 0,
    TASK_STATS_ID,
    TASK_REPORT_ID,
    MAX_OF_TASKS
};

// Task table – initialised in setup via os_seq_scheduler_setup()
static Task_t tasks[MAX_OF_TASKS];

// ─────────────────────────────────────────────────────────────────────────────
//  Scheduler API
// ─────────────────────────────────────────────────────────────────────────────
static void os_seq_scheduler_task_init(Task_t *task,
                                       void (*fn)(void),
                                       int rec, int offset)
{
    task->task_func = fn;
    task->rec       = rec;
    task->offset    = offset;
    task->rec_cnt   = offset;   // first activation delayed by offset
}

static void os_seq_scheduler_setup(void) {
    os_seq_scheduler_task_init(&tasks[TASK_BUTTON_ID], Task_ButtonMeasure, 20,     0);
    os_seq_scheduler_task_init(&tasks[TASK_STATS_ID],  Task_Statistics,    20,     5);
    os_seq_scheduler_task_init(&tasks[TASK_REPORT_ID], Task_Report,        10000, 10);
}

// Called from ISR every 1 ms
static void os_seq_scheduler_loop(void) {
    for (int i = 0; i < MAX_OF_TASKS; i++) {
        if (--tasks[i].rec_cnt <= 0) {
            tasks[i].rec_cnt = tasks[i].rec;
            tasks[i].task_func();
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Timer 1 – CTC mode, 1 ms interrupt (16 MHz / prescaler 8 / OCR1A 1999)
// ─────────────────────────────────────────────────────────────────────────────
static void timer1_init(void) {
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11);  // CTC, prescaler 8
    OCR1A  = 1999;                          // 16 000 000 / 8 / 2000 = 1000 Hz
    TIMSK1 = (1 << OCIE1A);
}

ISR(TIMER1_COMPA_vect) {
    os_seq_scheduler_loop();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Arduino setup / loop
// ─────────────────────────────────────────────────────────────────────────────
void setup(void) {
    Serial.begin(115200);

    // Wire printf to Serial
    fdev_setup_stream(&uart_stdout, uart_putchar, NULL, _FDEV_SETUP_WRITE);
    stdout = &uart_stdout;

    led_drv_init();
    btn_drv_init();
    os_seq_scheduler_setup();
    timer1_init();

    sei();  // enable global interrupts

    printf("=== Lab3 Part1: Bare-Metal Sequential Scheduler ===\n");
    printf("Button on D%d  |  Green D%d  |  Red D%d  |  Yellow D%d\n",
           PIN_BUTTON, PIN_LED_GREEN, PIN_LED_RED, PIN_LED_YELLOW);
    printf("Report every 10 s.  Press the button!\n\n");
}

void loop(void) {
    // Everything is driven by the Timer1 ISR.
    // loop() is intentionally empty – sleep could be added here.
}
