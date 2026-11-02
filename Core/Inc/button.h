#ifndef BUTTON_H
#define BUTTON_H
#include <stdint.h>
typedef enum { BTN_1=0, BTN_2, BTN_3, BTN_4, BTN_USER, BUTTON_COUNT } ButtonId;
void button_init(void);
void button_task_10ms(void);
uint8_t button_pop_press(ButtonId id);
#endif
