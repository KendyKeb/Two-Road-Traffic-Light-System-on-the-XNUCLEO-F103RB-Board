#include "scheduler.h"
#include "project_config.h"
#include "stm32f1xx_hal.h"

static sTask tasks[SCH_MAX_TASKS];
static volatile uint8_t task_count = 0U;
static uint32_t next_task_id = 1U;

/* Preserve IRQ state so helpers can be called from a task or main.
 * No callbacks execute while interrupts are disabled. */
static uint32_t lock_irq(void) {
    uint32_t saved = __get_PRIMASK();
    __disable_irq();
    return saved;
}
static void unlock_irq(uint32_t saved) {
    __set_PRIMASK(saved);
}

void SCH_Init(void) {
    uint32_t saved = lock_irq();
    task_count = 0U;
    next_task_id = 1U;
    unlock_irq(saved);
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t delay_ticks, uint32_t period_ticks) {
    if (!pFunc) return SCH_INVALID_TASK_ID;
    uint32_t saved = lock_irq();
    if (task_count >= SCH_MAX_TASKS) { unlock_irq(saved); return SCH_INVALID_TASK_ID; }
    uint32_t remaining = delay_ticks;
    uint8_t pos = 0U;
    /* Equal deadlines: insert after existing tasks so order is stable. */
    while (pos < task_count && remaining >= tasks[pos].Delay) {
        remaining -= tasks[pos].Delay;
        pos++;
    }
    for (uint8_t j = task_count; j > pos; --j) tasks[j] = tasks[j-1U];
    if (pos < task_count) tasks[pos+1U].Delay -= remaining;
    uint32_t id = next_task_id++;
    if (id == SCH_INVALID_TASK_ID) id = next_task_id++;
    tasks[pos] = (sTask){ .pTask = pFunc, .Delay = remaining,
        .Period = period_ticks, .RunMe = (uint8_t)(remaining == 0U), .TaskID = id };
    task_count++;
    unlock_irq(saved);
    return id;
}

static void remove_index(uint8_t idx) {
    /* Caller has masked interrupts. Give next task this gap. */
    if ((uint8_t)(idx+1U) < task_count) tasks[idx+1U].Delay += tasks[idx].Delay;
    for (uint8_t j=idx; (uint8_t)(j+1U)<task_count; ++j) tasks[j]=tasks[j+1U];
    task_count--;
    if (task_count > 0U && tasks[0].Delay == 0U) tasks[0].RunMe = 1U;
}

uint8_t SCH_Delete_Task(uint32_t task_id) {
    if (task_id == SCH_INVALID_TASK_ID) return 0U;
    uint32_t saved = lock_irq();
    for (uint8_t i=0U; i<task_count; ++i) {
        if (tasks[i].TaskID == task_id) { remove_index(i); unlock_irq(saved); return 1U; }
    }
    unlock_irq(saved);
    return 0U;
}

void SCH_Update(void) {
    /* ISR: strictly constant work; ONLY inspect the first task. */
    if (task_count == 0U) return;
    if (tasks[0].Delay > 0U) --tasks[0].Delay;
    if (tasks[0].Delay == 0U) tasks[0].RunMe = 1U;
}

void SCH_Dispatch_Tasks(void) {
    for (;;) {
        sTask ready;
        uint32_t saved = lock_irq();
        if (task_count == 0U || tasks[0].RunMe == 0U) {
            unlock_irq(saved); break;
        }
        ready = tasks[0];
        remove_index(0U);
        unlock_irq(saved);
        ready.pTask();
        if (ready.Period != 0U) {
            /* Reschedule after completion; bounded task runtimes required. */
            (void)SCH_Add_Task(ready.pTask, ready.Period, ready.Period);
        }
    }
}
uint8_t SCH_Task_Count(void) {
    uint32_t saved=lock_irq();
    uint8_t n=task_count;
    unlock_irq(saved);
    return n;
}
