#include "scheduler.h"
#ifndef SCH_HOST_TEST
#include "stm32f1xx_hal.h"
#define SCH_LOCK() __get_PRIMASK()
#define SCH_DISABLE() __disable_irq()
#define SCH_RESTORE(mask) do { if ((mask) == 0U) __enable_irq(); } while (0)
#else
#define SCH_LOCK() 0U
#define SCH_DISABLE() ((void)0)
#define SCH_RESTORE(mask) ((void)(mask))
#endif
#include <stddef.h>

static sTask tasks[SCH_MAX_TASKS];
static volatile uint8_t count;
static uint32_t next_id;

/* The list is sorted by deadlines, Delay is relative. IRQ must be masked. */
static uint8_t insert_task(sTask task, uint32_t delay)
{
    if (count >= SCH_MAX_TASKS) return 0U;
    uint8_t index = 0U;
    while (index < count && delay >= tasks[index].Delay) {
        delay -= tasks[index].Delay;
        index++;
    }
    for (uint8_t j = count; j > index; --j) tasks[j] = tasks[j-1U];
    if (index < count) tasks[index + 1U].Delay -= delay;
    task.Delay = delay;
    task.RunMe = 0U;
    tasks[index] = task;
    count++;
    return 1U;
}

void SCH_Init(void)
{
    uint32_t mask = SCH_LOCK(); SCH_DISABLE();
    count = 0U; next_id = 1U;
    SCH_RESTORE(mask);
}
uint32_t SCH_Add_Task(void (*fn)(void), uint32_t delay, uint32_t period)
{
    if (fn == NULL) return SCH_INVALID_TASK_ID;
    uint32_t mask = SCH_LOCK(); SCH_DISABLE();
    if (count >= SCH_MAX_TASKS) { SCH_RESTORE(mask); return 0U; }
    sTask t = { fn, 0U, period, 0U, next_id++ };
    if (next_id == 0U) next_id = 1U; /* wrap; exceptionally rare */
    uint32_t id = t.TaskID;
    (void)insert_task(t,delay);
    SCH_RESTORE(mask);
    return id;
}
uint8_t SCH_Delete_Task(uint32_t id)
{
    if (id == 0U) return 0U;
    uint32_t mask = SCH_LOCK(); SCH_DISABLE();
    for (uint8_t i = 0U; i < count; ++i) {
        if (tasks[i].TaskID != id) continue;
        if (i + 1U < count) tasks[i+1U].Delay += tasks[i].Delay;
        for (uint8_t j = i; j+1U < count; ++j) tasks[j] = tasks[j+1U];
        count--;
        SCH_RESTORE(mask);
        return 1U;
    }
    SCH_RESTORE(mask);
    return 0U;
}
void SCH_Update(void)
{
    /* O(1): only head is inspected; no task is run in the ISR. */
    if (count == 0U) return;
    if (tasks[0].Delay > 0U) tasks[0].Delay--;
    if (tasks[0].Delay == 0U) tasks[0].RunMe = 1U;
}
void SCH_Dispatch_Tasks(void)
{
    /* At most SCH_MAX_TASKS callbacks per pass avoids starving the main loop. */
    for (uint8_t n=0U;n<SCH_MAX_TASKS;n++) {
        uint32_t mask=SCH_LOCK(); SCH_DISABLE();
        if (count == 0U || tasks[0].Delay != 0U) {
            SCH_RESTORE(mask); break;
        }
        sTask task = tasks[0];
        for (uint8_t j=0U;j+1U<count;j++) tasks[j]=tasks[j+1U];
        count--;
        SCH_RESTORE(mask);
        task.pTask();
        if (task.Period > 0U) {
            mask=SCH_LOCK(); SCH_DISABLE();
            /* Preserve the original TaskID of a periodic task. */
            if (!insert_task(task,task.Period)) {
                /* Scheduling overflow. See test plan; no dynamic allocation. */
            }
            SCH_RESTORE(mask);
        }
    }
}
uint8_t SCH_Get_Count(void)
{
    uint32_t mask=SCH_LOCK(); SCH_DISABLE();
    uint8_t n=count;
    SCH_RESTORE(mask); return n;
}
