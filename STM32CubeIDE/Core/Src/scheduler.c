#include "scheduler.h"

void SCH_Init(void)
{
    /* TODO: Initialize a bounded task list and task ID counter. */
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t delay, uint32_t period)
{
    (void)pFunc;
    (void)delay;
    (void)period;
    /* TODO: Insert using relative delays; reserve ID 0 for failure. */
    return SCH_INVALID_TASK_ID;
}

uint8_t SCH_Delete_Task(uint32_t taskID)
{
    (void)taskID;
    /* TODO: Remove a task and preserve the identity of remaining tasks. */
    return 0U;
}

void SCH_Update(void)
{
    /* TODO: Decrement only the next relative delay (O(1) tick update). */
}

void SCH_Dispatch_Tasks(void)
{
    /* TODO: Dispatch due tasks and reschedule periodic tasks. */
}
