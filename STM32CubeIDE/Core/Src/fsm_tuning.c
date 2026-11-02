#include "fsm_tuning.h"

static TuningState current_state;

void fsm_tuning_init(void)
{
    current_state = TUNING_SELECT_DURATION;
}

void fsm_tuning_run(void)
{
    switch (current_state) {
    case TUNING_SELECT_DURATION:
        /* TODO: Add selection, increment, decrement, validation, and saving. */
        break;
    default:
        break;
    }
}
