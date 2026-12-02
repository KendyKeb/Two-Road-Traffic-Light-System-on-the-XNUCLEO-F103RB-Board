#include "app.h"
#include "main.h"
#include "project_config.h"
#include "global.h"
#include "scheduler.h"
#include "button.h"
#include "traffic_light.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include "dht20.h"
#include "lcd.h"
#include <stdio.h>
#include <string.h>
extern TIM_HandleTypeDef htim2;
extern I2C_HandleTypeDef hi2c1;
static uint8_t sensor_ok,lcd_ok;
static uint8_t read_retries;
static uint32_t sensor_read_task_id;
static void app_tick(void) {fsm_automatic_tick();}
static void app_lcd_service(void){if(lcd_ok)LCD_Service();}
static void app_heartbeat(void) {HAL_GPIO_TogglePin(LED_1_GPIO_Port,LED_1_Pin);}
static void app_sensor_finish(void)
{
    float t,h;
    sensor_read_task_id=0U;
    if(DHT20_ReadMeasurement(&t,&h))return;
    if(read_retries<3U){
        read_retries++;
        sensor_read_task_id=SCH_Add_Task(app_sensor_finish,10U,0U);
    }
}
static void app_sensor_probe(void)
{
    if(!sensor_ok) sensor_ok=DHT20_Init(&hi2c1);
}
static void app_sensor_start(void)
{
    if(sensor_ok && sensor_read_task_id==0U && DHT20_StartMeasurement()) {
        read_retries=0U;
        sensor_read_task_id=SCH_Add_Task(app_sensor_finish,10U,0U); /* 100 ms */
    }
}
static void line(uint8_t row,const char *text)
{
    char buf[17];
    memset(buf,' ',16);buf[16]='\0';
    size_t n=strlen(text);if(n>16U)n=16U;
    memcpy(buf,text,n);
    (void)LCD_SetCursor(0U,row);
    (void)LCD_Print(buf);
}
static void app_display(void)
{
    if(!lcd_ok || !LCD_IsReady())return;
    char a[24],b[24];
    if(current_mode==MODE_TUNING) {
        const char *fields[]={"RED","GREEN","AMBER"};
        (void)snprintf(a,sizeof(a),"TUNE %-5s %2lus",fields[fsm_tuning_field()],
            (unsigned long)(fsm_tuning_value_ms()/1000U));
        (void)snprintf(b,sizeof(b),"B4:Save %s",fsm_tuning_error()?"INVALID":"B1:Next");
    } else {
        (void)snprintf(a,sizeof(a),"%s R1/R2",current_mode==MODE_AUTOMATIC?"AUTO":"MANUAL");
        float t,h;
        if(sensor_ok && DHT20_GetTemperature(&t) && DHT20_GetHumidity(&h))
            (void)snprintf(b,sizeof(b),"T:%2dC H:%2d%%",(int)t,(int)h);
        else (void)snprintf(b,sizeof(b),"T:--C H:--%%");
    }
    line(0U,a);line(1U,b);
}
static uint8_t add(void(*fn)(void),uint32_t delay,uint32_t period)
{
    return SCH_Add_Task(fn,delay,period)!=SCH_INVALID_TASK_ID;
}
bool App_Init(void)
{
    SCH_Init();
    Button_Init();
    TrafficLight_Init();
    sensor_ok=0U; /* probe later, after sensor power-on settles */
    LCD_Config config={LCD_I2C_ADDRESS,LCD_CONTROLLER_HD44780};
    lcd_ok=LCD_HD44780_PCF8574_CONFIRMED ? LCD_Init(&hi2c1,&config) : 0U;
    current_mode=MODE_AUTOMATIC;
    fsm_manual_init(); /* force all-red before entering automatic below */
    fsm_automatic_init();
    return add(Button_Scan,0U,1U) && add(app_tick,0U,1U) &&
           add(App_Run,0U,1U) && add(app_lcd_service,0U,1U) &&
           add(app_heartbeat,0U,50U) && add(app_display,10U,50U) &&
           add(app_sensor_probe,50U,200U) && add(app_sensor_start,100U,200U);
}
void App_Run(void)
{
    if(Button_WasPressed(BUTTON_USER)) {
        if(current_mode==MODE_AUTOMATIC){ current_mode=MODE_MANUAL;fsm_manual_init(); }
        else if(current_mode==MODE_MANUAL){current_mode=MODE_TUNING;fsm_tuning_init();}
        else {current_mode=MODE_AUTOMATIC;fsm_automatic_init();}
        return;
    }
    switch(current_mode) {
    case MODE_AUTOMATIC:fsm_automatic_run();break;
    case MODE_MANUAL:fsm_manual_run();break;
    case MODE_TUNING:fsm_tuning_run();break;
    default:current_mode=MODE_AUTOMATIC;fsm_automatic_init();break;
    }
}
