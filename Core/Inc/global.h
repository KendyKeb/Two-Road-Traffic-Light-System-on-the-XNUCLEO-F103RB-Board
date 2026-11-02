#ifndef GLOBAL_H
#define GLOBAL_H
#include <stdint.h>
typedef enum { MODE_AUTOMATIC = 0, MODE_MANUAL, MODE_TUNING } AppMode;
typedef enum { ROAD_1 = 0, ROAD_2 = 1 } RoadId;
typedef enum { LIGHT_RED = 0, LIGHT_AMBER, LIGHT_GREEN, LIGHT_OFF } LightColor;
typedef struct { uint8_t red_sec, green_sec, amber_sec; } LightDurations;
extern AppMode g_current_mode;
extern LightDurations g_durations;
uint8_t durations_valid(const LightDurations *d);
#endif
