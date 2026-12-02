#include "traffic_light.h"
#include "main.h"
#include "project_config.h"
#include <stdint.h>
static uint8_t enabled;
static TrafficLightState state1=LIGHT_OFF, state2=LIGHT_OFF;
static uint8_t mapping_valid(const uint8_t *m)
{
    for (uint8_t i=0;i<4;i++) {
        if(m[i]>3U)return 0U;
        for(uint8_t j=0;j<i;j++)if(m[i]==m[j])return 0U;
    }
    return 1U;
}
static uint8_t encode(uint8_t road, TrafficLightState state)
{
    const uint8_t map1[]={TL1_CODE_RED,TL1_CODE_GREEN,TL1_CODE_AMBER,TL1_CODE_OFF};
    const uint8_t map2[]={TL2_CODE_RED,TL2_CODE_GREEN,TL2_CODE_AMBER,TL2_CODE_OFF};
    return (road==0U)?map1[state]:map2[state];
}
/* All four signal pins are on GPIOB in this verified CubeMX pin layout.
 * Update both roads atomically using GPIO BSRR; called outside ISR. */
static void write_pair(TrafficLightState a, TrafficLightState b)
{
    uint32_t all = (uint32_t)(TL1_A_Pin|TL1_B_Pin|TL2_A_Pin|TL2_B_Pin);
    uint8_t x=encode(0U,a), y=encode(1U,b);
    uint32_t set = (((x>>1U)&1U) ? TL1_A_Pin:0U)
                 | ((x&1U) ? TL1_B_Pin:0U)
                 | (((y>>1U)&1U) ? TL2_A_Pin:0U)
                 | ((y&1U) ? TL2_B_Pin:0U);
    GPIOB->BSRR=((all & ~set)<<16U)|set;
}
void TrafficLight_Init(void)
{
    const uint8_t m1[]={TL1_CODE_RED,TL1_CODE_GREEN,TL1_CODE_AMBER,TL1_CODE_OFF};
    const uint8_t m2[]={TL2_CODE_RED,TL2_CODE_GREEN,TL2_CODE_AMBER,TL2_CODE_OFF};
    enabled=(TRAFFIC_MAP_CONFIRMED && mapping_valid(m1) && mapping_valid(m2));
    if(enabled){write_pair(LIGHT_RED,LIGHT_RED);state1=LIGHT_RED;state2=LIGHT_RED;}
    /* When disabled the GPIO output combination is UNKNOWN. Disconnect traffic
       light modules for initial board testing until real codes are measured. */
}
bool TrafficLight_IsReady(void) {return enabled!=0U;}
bool TrafficLight_SetPair(TrafficLightState a, TrafficLightState b)
{
    if(!enabled || (int)a<(int)LIGHT_RED || (int)a>(int)LIGHT_OFF ||
       (int)b<(int)LIGHT_RED || (int)b>(int)LIGHT_OFF) return false;
    if(a==LIGHT_GREEN && b==LIGHT_GREEN) return false;
    /* All-red interlock, then apply requested pair simultaneously. */
    write_pair(LIGHT_RED,LIGHT_RED);
    write_pair(a,b);
    state1=a;state2=b;
    return true;
}
bool TrafficLight_SetState(TrafficRoad road, TrafficLightState state)
{
    if(road==TRAFFIC_ROAD_1) return TrafficLight_SetPair(state,state2);
    if(road==TRAFFIC_ROAD_2) return TrafficLight_SetPair(state1,state);
    return false;
}
