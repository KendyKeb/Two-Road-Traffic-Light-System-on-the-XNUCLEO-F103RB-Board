#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H
#include "global.h"
#include <stdint.h>
uint8_t traffic_init(void);  /* 0 until mapping was confirmed */
void traffic_apply_pair(LightColor road1, LightColor road2);
void traffic_all_red(void);
#endif
