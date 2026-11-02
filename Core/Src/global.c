#include "global.h"
#include "project_config.h"
AppMode g_current_mode = MODE_AUTOMATIC;
LightDurations g_durations = { DEFAULT_RED_SEC, DEFAULT_GREEN_SEC, DEFAULT_AMBER_SEC };
uint8_t durations_valid(const LightDurations *d) {
    if (!d) return 0U;
    if (d->green_sec < 3U || d->green_sec > 55U) return 0U;
    if (d->amber_sec < 1U || d->amber_sec > 10U) return 0U;
    if (d->red_sec < 4U || d->red_sec > 60U) return 0U;
    return (uint8_t)(d->red_sec == (uint8_t)(d->green_sec + d->amber_sec));
}
