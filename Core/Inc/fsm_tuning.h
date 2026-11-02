#ifndef FSM_TUNING_H
#define FSM_TUNING_H
#include <stdint.h>
void fsm_tuning_enter(void);
void fsm_tuning_run(void);
uint8_t fsm_tuning_selected(void);  /* 0=RED, 1=GREEN, 2=AMBER */
uint8_t fsm_tuning_value(void);
uint8_t fsm_tuning_feedback(void); /* 0=editing, 1=saved, 2=invalid */
#endif
