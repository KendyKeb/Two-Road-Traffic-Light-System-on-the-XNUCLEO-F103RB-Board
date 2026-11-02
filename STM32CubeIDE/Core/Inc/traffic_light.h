#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

#include <stdbool.h>

typedef enum {
    LIGHT_RED,
    LIGHT_GREEN,
    LIGHT_AMBER,
    LIGHT_OFF
} TrafficLightState;

typedef enum {
    TRAFFIC_ROAD_1 = 0,
    TRAFFIC_ROAD_2
} TrafficRoad;

void TrafficLight_Init(void);
bool TrafficLight_SetState(TrafficRoad road, TrafficLightState state);

#endif /* TRAFFIC_LIGHT_H */
