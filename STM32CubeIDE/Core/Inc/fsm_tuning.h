#ifndef FSM_TUNING_H
#define FSM_TUNING_H
#include <stdint.h>
typedef enum { TUNING_SELECT_DURATION=0 } TuningState;
typedef enum {TUNE_RED=0,TUNE_GREEN,TUNE_AMBER} TuningField;
void fsm_tuning_init(void);
void fsm_tuning_run(void);
TuningField fsm_tuning_field(void);
uint32_t fsm_tuning_value_ms(void);
uint8_t fsm_tuning_error(void);
#endif
