#include "fsm_tuning.h"
#include "global.h"
#include "button.h"
#include "traffic_light.h"
static TuningField field;
static uint32_t working[3];
static uint8_t invalid;
void fsm_tuning_init(void)
{
    field=TUNE_RED;
    working[TUNE_RED]=red_duration_ms;
    working[TUNE_GREEN]=green_duration_ms;
    working[TUNE_AMBER]=amber_duration_ms;
    invalid=0U;
    (void)TrafficLight_SetPair(LIGHT_RED,LIGHT_RED);
}
static uint8_t valid(void)
{
    return working[TUNE_GREEN]>=3000U && working[TUNE_GREEN]<=60000U &&
           working[TUNE_AMBER]>=1000U && working[TUNE_AMBER]<=10000U &&
           working[TUNE_RED]==working[TUNE_GREEN]+working[TUNE_AMBER] &&
           working[TUNE_RED]<=70000U;
}
void fsm_tuning_run(void)
{
    if(Button_WasPressed(BUTTON_1)){field=(TuningField)((field+1)%3);invalid=0U;}
    if(Button_WasPressed(BUTTON_2)){
        if(working[field]<70000U) working[field]+=1000U;
        invalid=0U;
    }
    if(Button_WasPressed(BUTTON_3)){
        if(working[field]>1000U)working[field]-=1000U;
        invalid=0U;
    }
    if(Button_WasPressed(BUTTON_4)){
        if(valid()) {
            red_duration_ms=working[TUNE_RED];
            green_duration_ms=working[TUNE_GREEN];
            amber_duration_ms=working[TUNE_AMBER];
            invalid=0U;
        } else invalid=1U;
    }
}
TuningField fsm_tuning_field(void){return field;}
uint32_t fsm_tuning_value_ms(void){return working[field];}
uint8_t fsm_tuning_error(void){return invalid;}
