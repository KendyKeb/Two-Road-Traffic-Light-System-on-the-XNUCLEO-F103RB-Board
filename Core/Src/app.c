#include "app.h"
#include "global.h"
#include "scheduler.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "dht20.h"
#include "lcd.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include "project_config.h"
#include <stdio.h>

/* Common tasks remain installed; changing modes only changes the FSM
 * and resets the relevant software timer(s). */
static void app_fsm_task_10ms(void) {
    if(button_pop_press(BTN_USER)) {
        if(g_current_mode==MODE_AUTOMATIC) {
            g_current_mode=MODE_MANUAL;
            fsm_manual_enter();
        } else if(g_current_mode==MODE_MANUAL) {
            g_current_mode=MODE_TUNING;
            fsm_tuning_enter();
        } else {
            g_current_mode=MODE_AUTOMATIC;
            software_timer_cancel(0U);
            fsm_automatic_enter();
        }
        /* Clear stale events from before the mode changed. */
        for(uint8_t i=0U;i<4U;i++) (void)button_pop_press((ButtonId)i);
        return;
    }
    switch(g_current_mode) {
        case MODE_AUTOMATIC: fsm_automatic_run();break;
        case MODE_MANUAL: fsm_manual_run();break;
        case MODE_TUNING: fsm_tuning_run();break;
        default: break;
    }
}
static void app_lcd_content_task(void) {
    char row1[17],row2[17];
    if(g_current_mode==MODE_TUNING) {
        const char *names[]={"RED", "GREEN", "AMBER"};
        uint8_t selected=fsm_tuning_selected();
        snprintf(row1,sizeof(row1),"SET %-5s %2us",names[selected],(unsigned)fsm_tuning_value());
        if(fsm_tuning_feedback()==1U) snprintf(row2,sizeof(row2),"SAVED USER=EXIT");
        else if(fsm_tuning_feedback()==2U) snprintf(row2,sizeof(row2),"INVALID: R=G+A");
        else snprintf(row2,sizeof(row2),"B1 SEL B2+ B3-");
    } else {
        snprintf(row1,sizeof(row1),"%s R%02u G%02u A%02u",
            g_current_mode==MODE_AUTOMATIC?"AUT":"MAN",
            (unsigned)(g_durations.red_sec % 100U),
            (unsigned)(g_durations.green_sec % 100U),
            (unsigned)(g_durations.amber_sec % 100U));
        if(dht20_valid()) {
            int t=(int)dht20_temperature(), h=(int)dht20_humidity();
            snprintf(row2,sizeof(row2),"TEMP:%2dC HUM:%2d%%",t,h);
        } else snprintf(row2,sizeof(row2),"DHT20: WAITING");
    }
    lcd_set_lines(row1,row2);
}
uint8_t App_Init(void) {
    if(!durations_valid(&g_durations)) return 0U;
    if(!traffic_init()) return 0U; /* must calibrate mapping first */
    button_init();software_timer_init();dht20_init();lcd_init();
    g_current_mode=MODE_AUTOMATIC;
    fsm_automatic_enter();
    SCH_Init();
    /* A 10 ms TIM2 scheduler tick: delay/period are in ticks. */
    if(!SCH_Add_Task(software_timer_task_10ms,1U,1U)) return 0U;
    if(!SCH_Add_Task(button_task_10ms,1U,1U)) return 0U;
    if(!SCH_Add_Task(app_fsm_task_10ms,1U,1U)) return 0U;
    if(!SCH_Add_Task(lcd_task_10ms,1U,1U)) return 0U;
    if(!SCH_Add_Task(app_lcd_content_task,1U,50U)) return 0U;
    if(!SCH_Add_Task(dht20_request_task,200U,200U)) return 0U;
    return 1U;
}
