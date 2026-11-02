#ifndef GLOBAL_H
#define GLOBAL_H

#include <stdint.h>

typedef enum {
    MODE_AUTOMATIC = 0,
    MODE_MANUAL,
    MODE_TUNING
} SystemMode;

/* Durations are expressed in milliseconds. Defaults are for initial testing. */
#define DEFAULT_RED_DURATION_MS   (10000U)
#define DEFAULT_GREEN_DURATION_MS (7000U)
#define DEFAULT_AMBER_DURATION_MS (3000U)

extern SystemMode current_mode;
extern uint32_t red_duration_ms;
extern uint32_t green_duration_ms;
extern uint32_t amber_duration_ms;

#endif /* GLOBAL_H */
