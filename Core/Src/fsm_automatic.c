#include "fsm_automatic.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "global.h"
/* Only module API calls here; NO HAL functions. */
typedef enum { A_R1_GREEN, A_R1_AMBER, A_R2_GREEN, A_R2_AMBER } AutoPhase;
static AutoPhase phase;
void fsm_automatic_enter(void) {
    phase=A_R1_GREEN;
    traffic_apply_pair(LIGHT_GREEN,LIGHT_RED);
    software_timer_set(0U,(uint32_t)g_durations.green_sec*1000U);
}
void fsm_automatic_run(void) {
    if(!software_timer_expired(0U)) return;
    switch(phase) {
        case A_R1_GREEN:
            phase=A_R1_AMBER;
            traffic_apply_pair(LIGHT_AMBER,LIGHT_RED);
            software_timer_set(0U,(uint32_t)g_durations.amber_sec*1000U);
            break;
        case A_R1_AMBER:
            phase=A_R2_GREEN;
            traffic_apply_pair(LIGHT_RED,LIGHT_GREEN);
            software_timer_set(0U,(uint32_t)g_durations.green_sec*1000U);
            break;
        case A_R2_GREEN:
            phase=A_R2_AMBER;
            traffic_apply_pair(LIGHT_RED,LIGHT_AMBER);
            software_timer_set(0U,(uint32_t)g_durations.amber_sec*1000U);
            break;
        default:
            fsm_automatic_enter(); break;
    }
}
