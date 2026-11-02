#ifndef FSM_MANUAL_H
#define FSM_MANUAL_H

typedef enum {
    MANUAL_IDLE = 0
} ManualState;

void fsm_manual_init(void);
void fsm_manual_run(void);

#endif /* FSM_MANUAL_H */
