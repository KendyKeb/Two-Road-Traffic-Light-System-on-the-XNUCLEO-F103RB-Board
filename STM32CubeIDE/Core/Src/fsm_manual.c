#include "fsm_manual.h"

static ManualState current_state;

void fsm_manual_init(void)
{
    current_state = MANUAL_IDLE;
}

void fsm_manual_run(void)
{
    switch (current_state) {
    case MANUAL_IDLE:
        /* TODO: Add button behavior after button polarity is verified. */
        break;
    default:
        break;
    }
}
