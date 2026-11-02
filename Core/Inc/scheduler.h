#ifndef SCHEDULER_H
#define SCHEDULER_H
#include <stdint.h>
#define SCH_INVALID_TASK_ID 0U
typedef struct {
    void (*pTask)(void);
    uint32_t Delay;     /* relative delay in 10 ms ticks */
    uint32_t Period;    /* period in ticks; 0 = one-shot */
    uint8_t RunMe;
    uint32_t TaskID;
} sTask;
void SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t delay_ticks, uint32_t period_ticks);
uint8_t SCH_Delete_Task(uint32_t task_id);
void SCH_Update(void);            /* call in TIM2 ISR; O(1) */
void SCH_Dispatch_Tasks(void);    /* call in main while(1) */
uint8_t SCH_Task_Count(void);
#endif
