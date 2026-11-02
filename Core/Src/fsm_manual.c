#include "fsm_manual.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"
void fsm_manual_enter(void) {
    software_timer_cancel(0U);
    traffic_all_red();
}
void fsm_manual_run(void) {
    /* One button selects one fully specified safe road pair. */
    if(button_pop_press(BTN_1)) traffic_apply_pair(LIGHT_GREEN,LIGHT_RED);
    else if(button_pop_press(BTN_2)) traffic_apply_pair(LIGHT_AMBER,LIGHT_RED);
    else if(button_pop_press(BTN_3)) traffic_apply_pair(LIGHT_RED,LIGHT_GREEN);
    else if(button_pop_press(BTN_4)) traffic_apply_pair(LIGHT_RED,LIGHT_AMBER);
}
