#ifndef SCHEDULER_H
#define SCHEDULER_H
#include <stdint.h>
#define SCH_INVALID_TASK_ID 0U
#define SCH_MAX_TASKS 16U
typedef struct {
    void (*pTask)(void);
    uint32_t Delay;  /* relative to previous task, units TIM2 ticks */
    uint32_t Period; /* ticks; zero means one-shot */
    uint8_t RunMe;
    uint32_t TaskID;
} sTask;
void SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t delay, uint32_t period);
uint8_t SCH_Delete_Task(uint32_t taskID);
void SCH_Update(void);           /* O(1), invoked ONLY in TIM2 IRQ */
void SCH_Dispatch_Tasks(void);   /* main loop */
uint8_t SCH_Get_Count(void);
#endif
