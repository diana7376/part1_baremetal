#ifndef TASKS_H
#define TASKS_H

/*
 * tasks.h
 * Application task function prototypes for Part 1 (bare-metal)
 */

void Task_ButtonMeasure(void);   /* Task 1 – detect & measure button press */
void Task_Statistics(void);      /* Task 2 – update stats & blink yellow   */
void Task_Report(void);          /* Task 3 – periodic STDIO report          */

#endif // TASKS_H
