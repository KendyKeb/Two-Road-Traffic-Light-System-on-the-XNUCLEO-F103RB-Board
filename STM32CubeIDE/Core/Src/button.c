#include "button.h"
#include "main.h"
#include "project_config.h"
typedef struct {uint8_t stable, last, streak, event;} ButtonData;
static ButtonData btn[BUTTON_COUNT];
static GPIO_TypeDef * const ports[BUTTON_COUNT]={BTN_1_GPIO_Port,BTN_2_GPIO_Port,BTN_3_GPIO_Port,BTN_4_GPIO_Port,BTN_USER_GPIO_Port};
static const uint16_t pins[BUTTON_COUNT]={BTN_1_Pin,BTN_2_Pin,BTN_3_Pin,BTN_4_Pin,BTN_USER_Pin};
static uint8_t read_pressed(uint8_t i)
{
    uint8_t level = HAL_GPIO_ReadPin(ports[i], pins[i]) == GPIO_PIN_SET;
    uint8_t active_low = (i == BUTTON_USER) ? USER_BUTTON_ACTIVE_LOW : EXTERNAL_BUTTON_ACTIVE_LOW;
    return active_low ? !level : level;
}
void Button_Init(void)
{
    for (uint8_t i=0U;i<BUTTON_COUNT;i++) {
        btn[i].stable = read_pressed(i);
        btn[i].last=btn[i].stable;
        btn[i].streak=0U;
        btn[i].event=0U;
    }
}
void Button_Scan(void)
{
    for (uint8_t i=0U;i<BUTTON_COUNT;i++) {
        uint8_t v=read_pressed(i);
        if (v != btn[i].last) {btn[i].last=v;btn[i].streak=1U;}
        else if (btn[i].streak<3U) btn[i].streak++;
        if (btn[i].streak>=3U && v!=btn[i].stable) {
            btn[i].stable=v;
            if (v) btn[i].event=1U;
        }
    }
}
bool Button_IsPressed(ButtonId button)
{
    return (button<BUTTON_COUNT) && (btn[button].stable != 0U);
}
bool Button_WasPressed(ButtonId button)
{
    if (button>=BUTTON_COUNT) return false;
    uint8_t event=btn[button].event; btn[button].event=0U;
    return event!=0U;
}
