#include "traffic_light.h"
#include "project_config.h"
#include "main.h"
/* These four GPIOs are on GPIOB according to the supplied XNUCLEO schematic.
 * A single BSRR write updates all pins together. */
#define ALL_LIGHT_PINS (TL1_A_Pin|TL1_B_Pin|TL2_A_Pin|TL2_B_Pin)
static uint8_t ready=0U;
static uint8_t encode(LightColor color) {
    switch(color) {
       case LIGHT_RED: return TL_CODE_RED;
       case LIGHT_AMBER: return TL_CODE_AMBER;
       case LIGHT_GREEN: return TL_CODE_GREEN;
       default: return TL_CODE_OFF;
    }
}
uint8_t traffic_init(void) {
#if TRAFFIC_MAP_CONFIRMED == 0
    ready=0U;
#else
    if(TL1_A_GPIO_Port!=GPIOB || TL1_B_GPIO_Port!=GPIOB ||
       TL2_A_GPIO_Port!=GPIOB || TL2_B_GPIO_Port!=GPIOB) { ready=0U; return 0U; }
    if(TL_CODE_RED>3U || TL_CODE_AMBER>3U || TL_CODE_GREEN>3U || TL_CODE_OFF>3U ||
       TL_CODE_RED==TL_CODE_AMBER || TL_CODE_RED==TL_CODE_GREEN || TL_CODE_RED==TL_CODE_OFF ||
       TL_CODE_AMBER==TL_CODE_GREEN || TL_CODE_AMBER==TL_CODE_OFF || TL_CODE_GREEN==TL_CODE_OFF) {
       ready=0U; return 0U;
    }
    ready=1U;
    traffic_all_red();
#endif
    return ready;
}
void traffic_apply_pair(LightColor road1, LightColor road2) {
    if(!ready) return;
    /* Never intentionally allow two GREEN lights. */
    if(road1==LIGHT_GREEN && road2==LIGHT_GREEN) return;
    uint8_t a=encode(road1), b=encode(road2);
    uint32_t high=0U;
    if(a & 2U) high|=TL1_A_Pin;
    if(a & 1U) high|=TL1_B_Pin;
    if(b & 2U) high|=TL2_A_Pin;
    if(b & 1U) high|=TL2_B_Pin;
    /* Update both two-bit light codes atomically, not pin-by-pin. */
    GPIOB->BSRR=((uint32_t)(ALL_LIGHT_PINS & ~high)<<16U)|high;
}
void traffic_all_red(void) { traffic_apply_pair(LIGHT_RED,LIGHT_RED); }
