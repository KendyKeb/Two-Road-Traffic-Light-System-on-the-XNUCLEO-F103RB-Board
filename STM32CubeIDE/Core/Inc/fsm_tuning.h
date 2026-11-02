#ifndef FSM_TUNING_H
#define FSM_TUNING_H

typedef enum {
    TUNING_SELECT_DURATION = 0
} TuningState;

void fsm_tuning_init(void);
void fsm_tuning_run(void);

#endif /* FSM_TUNING_H */
