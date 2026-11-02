#include "app.h"

#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include "global.h"

void App_Init(void)
{
    /* FSM setup only; hardware modules remain inactive in this skeleton. */
    fsm_automatic_init();
    fsm_manual_init();
    fsm_tuning_init();
}

void App_Run(void)
{
    switch (current_mode) {
    case MODE_AUTOMATIC:
        fsm_automatic_run();
        break;
    case MODE_MANUAL:
        fsm_manual_run();
        break;
    case MODE_TUNING:
        fsm_tuning_run();
        break;
    default:
        /* Keep the application idle for an invalid mode. */
        break;
    }
}
