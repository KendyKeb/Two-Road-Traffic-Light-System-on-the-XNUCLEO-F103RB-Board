#ifndef FSM_MANUAL_H
#define FSM_MANUAL_H
typedef enum { MANUAL_IDLE=0, MANUAL_R1_GREEN, MANUAL_R1_AMBER, MANUAL_R2_GREEN, MANUAL_R2_AMBER } ManualState;
void fsm_manual_init(void);
void fsm_manual_run(void);
#endif
