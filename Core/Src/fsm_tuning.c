#include "fsm_tuning.h"
#include "global.h"
#include "button.h"
#include "traffic_light.h"
#include "software_timer.h"
static LightDurations draft;
static uint8_t selected, feedback;
void fsm_tuning_enter(void) {
    software_timer_cancel(0U);
    traffic_all_red();
    draft=g_durations;
    selected=0U;feedback=0U;
}
uint8_t fsm_tuning_selected(void){return selected;}
uint8_t fsm_tuning_feedback(void){return feedback;}
uint8_t fsm_tuning_value(void) {
    return selected==0U?draft.red_sec:(selected==1U?draft.green_sec:draft.amber_sec);
}
void fsm_tuning_run(void) {
    if(button_pop_press(BTN_1)) {selected=(uint8_t)((selected+1U)%3U);feedback=0U;}
    if(button_pop_press(BTN_2)) {
        uint8_t *p=selected==0U?&draft.red_sec:(selected==1U?&draft.green_sec:&draft.amber_sec);
        if(*p<60U) (*p)++;
        feedback=0U;
    }
    if(button_pop_press(BTN_3)) {
        uint8_t *p=selected==0U?&draft.red_sec:(selected==1U?&draft.green_sec:&draft.amber_sec);
        if(*p>1U) (*p)--;
        feedback=0U;
    }
    if(button_pop_press(BTN_4)) {
        if(durations_valid(&draft)) {g_durations=draft;feedback=1U;}
        else feedback=2U;
    }
}
