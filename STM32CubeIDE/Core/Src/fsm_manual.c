#include "fsm_manual.h"
#include "button.h"
#include "traffic_light.h"
static ManualState current_state;
void fsm_manual_init(void)
{
    current_state=MANUAL_IDLE;
    (void)TrafficLight_SetPair(LIGHT_RED,LIGHT_RED);
}
void fsm_manual_run(void)
{
    if(Button_WasPressed(BUTTON_1)) current_state=MANUAL_R1_GREEN;
    else if(Button_WasPressed(BUTTON_2))current_state=MANUAL_R1_AMBER;
    else if(Button_WasPressed(BUTTON_3))current_state=MANUAL_R2_GREEN;
    else if(Button_WasPressed(BUTTON_4))current_state=MANUAL_R2_AMBER;
    else return;
    switch(current_state) {
    case MANUAL_R1_GREEN:(void)TrafficLight_SetPair(LIGHT_GREEN,LIGHT_RED);break;
    case MANUAL_R1_AMBER:(void)TrafficLight_SetPair(LIGHT_AMBER,LIGHT_RED);break;
    case MANUAL_R2_GREEN:(void)TrafficLight_SetPair(LIGHT_RED,LIGHT_GREEN);break;
    case MANUAL_R2_AMBER:(void)TrafficLight_SetPair(LIGHT_RED,LIGHT_AMBER);break;
    default:break;
    }
}
