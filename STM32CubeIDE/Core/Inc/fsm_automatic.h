#ifndef FSM_AUTOMATIC_H
#define FSM_AUTOMATIC_H

typedef enum {
    AUTO_R1_RED_R2_GREEN = 0,
    AUTO_R1_RED_R2_AMBER,
    AUTO_R1_GREEN_R2_RED,
    AUTO_R1_AMBER_R2_RED
} AutomaticState;

void fsm_automatic_init(void);
void fsm_automatic_run(void);

#endif /* FSM_AUTOMATIC_H */
