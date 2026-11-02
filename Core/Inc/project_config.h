#ifndef PROJECT_CONFIG_H
#define PROJECT_CONFIG_H

/* 10 ms scheduler tick. All SCH_Add_Task delays/periods are in TICKS. */
#define SCH_TICK_MS                 10U
#define SCH_MAX_TASKS              16U
#define SOFT_TIMER_COUNT            2U

/* IMPORTANT: Keep at 0 until you have tested all 4 raw combinations
 * of BOTH light modules (D3-D4 and D5-D6). App_Init() refuses to run
 * the traffic control application until explicitly confirmed. */
#define TRAFFIC_MAP_CONFIRMED       0U

/* Measured A/B binary codes: code = (A << 1) | B.
 * VALUES BELOW ARE PLACEHOLDERS, NOT VERIFIED HARDWARE FACTS!
 * Change them from your measurement table, then set CONFIRMED=1. */
#define TL_CODE_RED                 0U
#define TL_CODE_AMBER               1U
#define TL_CODE_GREEN               2U
#define TL_CODE_OFF                 3U

/* Pressed logic level: default assumes pull-up input (pressed = 0).
 * Verify on real board, especially the USER button PC13. */
#define BUTTON_ACTIVE_LOW           1U /* external GROVE buttons */
#define USER_BUTTON_ACTIVE_LOW      1U /* onboard PC13 can differ */
#define BUTTON_DEBOUNCE_SAMPLES     3U

/* LCD adapter/backpack MUST be checked against your actual part.
 * 0 = PCF8574 HD44780 16x2 (usual backpack)
 * 1 = ST7032 / Grove 16x2 controller at 0x3E
 * Addresses are 7-bit; HAL driver shifts them << 1. */
#define LCD_BACKEND                 0U
#define LCD_I2C_ADDRESS             0x27U
#define LCD_COLUMNS                16U

/* Simple symmetrical 2-road timing model:
 * RED = GREEN + AMBER (for each road). */
#define DEFAULT_GREEN_SEC          10U
#define DEFAULT_AMBER_SEC           3U
#define DEFAULT_RED_SEC            13U

#endif
