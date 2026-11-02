#ifndef APP_H
#define APP_H
#include <stdint.h>
uint8_t App_Init(void); /* call after MX_GPIO_Init, MX_I2C1_Init, MX_TIM2_Init */
#endif
