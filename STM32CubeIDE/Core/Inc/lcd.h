#ifndef LCD_H
#define LCD_H
#include <stdbool.h>
#include <stdint.h>
#include "stm32f1xx_hal.h"
typedef enum { LCD_CONTROLLER_UNSPECIFIED=0, LCD_CONTROLLER_HD44780 } LCD_ControllerType;
typedef struct {uint8_t i2c_address; LCD_ControllerType controller_type;} LCD_Config;
bool LCD_Init(I2C_HandleTypeDef *i2c_handle,const LCD_Config *config);
bool LCD_IsReady(void);
bool LCD_Clear(void);
bool LCD_SetCursor(uint8_t column,uint8_t row);
bool LCD_Print(const char *text);
void LCD_Service(void); /* 10 ms task, non-blocking initialization/updates */
#endif
