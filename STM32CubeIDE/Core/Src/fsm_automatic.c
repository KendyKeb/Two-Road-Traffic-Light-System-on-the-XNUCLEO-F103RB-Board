#include "fsm_automatic.h"
#include "global.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "project_config.h"
static AutomaticState current_state;
static SoftwareTimer phase;
static uint32_t duration_ticks(uint32_t ms) {return (ms+APP_TICK_MS-1U)/APP_TICK_MS;}
static void enter(AutomaticState state)
{
    current_state=state;
    switch(state) {
    case AUTO_R1_RED_R2_GREEN:
        TrafficLight_SetPair(LIGHT_RED,LIGHT_GREEN);
        SoftwareTimer_Start(&phase,duration_ticks(green_duration_ms));break;
    case AUTO_R1_RED_R2_AMBER:
        TrafficLight_SetPair(LIGHT_RED,LIGHT_AMBER);
        SoftwareTimer_Start(&phase,duration_ticks(amber_duration_ms));break;
    case AUTO_R1_GREEN_R2_RED:
        TrafficLight_SetPair(LIGHT_GREEN,LIGHT_RED);
        SoftwareTimer_Start(&phase,duration_ticks(green_duration_ms));break;
    case AUTO_R1_AMBER_R2_RED:
        TrafficLight_SetPair(LIGHT_AMBER,LIGHT_RED);
        SoftwareTimer_Start(&phase,duration_ticks(amber_duration_ms));break;
    }
}
void fsm_automatic_init(void)
{
    SoftwareTimer_Init(&phase);
    if(TrafficLight_IsReady())enter(AUTO_R1_RED_R2_GREEN);
    else current_state=AUTO_R1_RED_R2_GREEN;
}
void fsm_automatic_tick(void) { SoftwareTimer_Update(&phase,1U); }
void fsm_automatic_run(void)
{
    if(!TrafficLight_IsReady() || !SoftwareTimer_IsExpired(&phase))return;
    switch(current_state) {
    case AUTO_R1_RED_R2_GREEN:enter(AUTO_R1_RED_R2_AMBER);break;
    case AUTO_R1_RED_R2_AMBER:enter(AUTO_R1_GREEN_R2_RED);break;
    case AUTO_R1_GREEN_R2_RED:enter(AUTO_R1_AMBER_R2_RED);break;
    case AUTO_R1_AMBER_R2_RED:enter(AUTO_R1_RED_R2_GREEN);break;
    default: TrafficLight_SetPair(LIGHT_RED,LIGHT_RED);break;
    }
}
