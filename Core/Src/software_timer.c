#include "software_timer.h"
#include "project_config.h"
static uint32_t ticks[SOFT_TIMER_COUNT];
static uint8_t expired[SOFT_TIMER_COUNT];
void software_timer_init(void) {
    for (uint8_t i=0;i<SOFT_TIMER_COUNT;i++) {ticks[i]=0U;expired[i]=0U;}
}
void software_timer_set(uint8_t id, uint32_t duration_ms) {
    if (id>=SOFT_TIMER_COUNT) return;
    expired[id]=0U;
    ticks[id]=(duration_ms+SCH_TICK_MS-1U)/SCH_TICK_MS;
    if (ticks[id]==0U) expired[id]=1U;
}
void software_timer_cancel(uint8_t id) {
    if(id<SOFT_TIMER_COUNT) {ticks[id]=0U; expired[id]=0U;}
}
uint8_t software_timer_expired(uint8_t id) {
    if(id>=SOFT_TIMER_COUNT) return 0U;
    uint8_t value=expired[id]; expired[id]=0U; return value;
}
void software_timer_task_10ms(void) {
    for(uint8_t i=0U;i<SOFT_TIMER_COUNT;i++) {
        if(ticks[i]>0U && --ticks[i]==0U) expired[i]=1U;
    }
}
