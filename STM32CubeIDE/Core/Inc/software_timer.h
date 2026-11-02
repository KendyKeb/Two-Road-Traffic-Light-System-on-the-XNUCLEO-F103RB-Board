#ifndef SOFTWARE_TIMER_H
#define SOFTWARE_TIMER_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t ticks_remaining;
    bool is_running;
    bool expired;
} SoftwareTimer;

void SoftwareTimer_Init(SoftwareTimer *timer);
void SoftwareTimer_Start(SoftwareTimer *timer, uint32_t duration_ticks);
void SoftwareTimer_Update(SoftwareTimer *timer, uint32_t elapsed_ticks);
bool SoftwareTimer_IsExpired(const SoftwareTimer *timer);
void SoftwareTimer_Cancel(SoftwareTimer *timer);

#endif /* SOFTWARE_TIMER_H */
