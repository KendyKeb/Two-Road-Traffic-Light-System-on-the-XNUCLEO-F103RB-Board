#include "software_timer.h"

#include <stddef.h>

void SoftwareTimer_Init(SoftwareTimer *timer)
{
    if (timer == NULL) {
        return;
    }

    timer->ticks_remaining = 0U;
    timer->is_running = false;
    timer->expired = false;
}

void SoftwareTimer_Start(SoftwareTimer *timer, uint32_t duration_ticks)
{
    if (timer == NULL) {
        return;
    }

    timer->ticks_remaining = duration_ticks;
    timer->expired = (duration_ticks == 0U);
    timer->is_running = (duration_ticks != 0U);
}

void SoftwareTimer_Update(SoftwareTimer *timer, uint32_t elapsed_ticks)
{
    if ((timer == NULL) || !timer->is_running || (elapsed_ticks == 0U)) {
        return;
    }

    if (elapsed_ticks >= timer->ticks_remaining) {
        timer->ticks_remaining = 0U;
        timer->is_running = false;
        timer->expired = true;
    } else {
        timer->ticks_remaining -= elapsed_ticks;
    }
}

bool SoftwareTimer_IsExpired(const SoftwareTimer *timer)
{
    return (timer != NULL) && timer->expired;
}

void SoftwareTimer_Cancel(SoftwareTimer *timer)
{
    if (timer == NULL) {
        return;
    }

    timer->ticks_remaining = 0U;
    timer->is_running = false;
    timer->expired = false;
}
