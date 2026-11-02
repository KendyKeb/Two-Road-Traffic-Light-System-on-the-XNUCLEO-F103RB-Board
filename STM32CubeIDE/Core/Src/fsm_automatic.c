#include "fsm_automatic.h"

static AutomaticState current_state;

void fsm_automatic_init(void)
{
    current_state = AUTO_R1_RED_R2_GREEN;
}

void fsm_automatic_run(void)
{
    switch (current_state) {
    case AUTO_R1_RED_R2_GREEN:
        /* TODO: Add a timed transition after safe output mappings are verified. */
        break;
    case AUTO_R1_RED_R2_AMBER:
        /* TODO: Add the next timed transition. */
        break;
    case AUTO_R1_GREEN_R2_RED:
        /* TODO: Add a timed transition after safe output mappings are verified. */
        break;
    case AUTO_R1_AMBER_R2_RED:
        /* TODO: Add the next timed transition. */
        break;
    default:
        /* Keep the FSM inert if its state is invalid. */
        break;
    }
}
