#ifndef BUTTON_H
#define BUTTON_H
#include <stdbool.h>
#include <stdint.h>
typedef enum { BUTTON_1=0,BUTTON_2,BUTTON_3,BUTTON_4,BUTTON_USER,BUTTON_COUNT } ButtonId;
void Button_Init(void);
void Button_Scan(void); /* called every 10 ms */
bool Button_IsPressed(ButtonId button);
bool Button_WasPressed(ButtonId button); /* consumes one debounced press */
#endif
