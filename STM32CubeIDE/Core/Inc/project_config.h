#ifndef PROJECT_CONFIG_H
#define PROJECT_CONFIG_H
/* Hardware-dependent settings: do not enable traffic output before measuring
 * both modules. The codes below are placeholders only: 0=00, 1=01, 2=10, 3=11. */
#define TRAFFIC_MAP_CONFIRMED 1U
#define TL1_CODE_RED   3U
#define TL1_CODE_GREEN 2U
#define TL1_CODE_AMBER 1U
#define TL1_CODE_OFF   0U
#define TL2_CODE_RED   3U
#define TL2_CODE_GREEN 2U
#define TL2_CODE_AMBER 1U
#define TL2_CODE_OFF   0U
/* Inputs: active low (GPIO pull-ups enabled). Verify against your modules. */
#define EXTERNAL_BUTTON_ACTIVE_LOW 1U
#define USER_BUTTON_ACTIVE_LOW 1U
/* PCF8574 HD44780 (common backpack): LCD address must be verified by I2C scan.
 * Setting 0 disables the LCD without preventing scheduler / traffic tests. */
#define LCD_I2C_ADDRESS 0x21U
#define LCD_HD44780_PCF8574_CONFIRMED 1U
/* TIM2 tick = 10 ms. */
#define APP_TICK_MS 10U
#endif
