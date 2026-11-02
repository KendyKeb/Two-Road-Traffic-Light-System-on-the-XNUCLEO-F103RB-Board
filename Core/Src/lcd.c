#include "lcd.h"
#include "project_config.h"
#include "i2c.h"
#include <string.h>
/* Select LCD_BACKEND in project_config.h after inspecting your actual LCD.
 * PCF8574 backpack uses P0=RS P1=RW P2=EN P3=backlight P4..P7=data.
 * ST7032 uses a control byte 0x80 (command) / 0x40 (data). */
#define LCD_ADDR ((uint16_t)(LCD_I2C_ADDRESS<<1U))
static char target[2][LCD_COLUMNS+1U];
static uint8_t init_step=0U, ready=0U, current_row=0U, current_col=0U;
static uint16_t power_ticks=0U;
static HAL_StatusTypeDef send_bytes(uint8_t *data, uint16_t n) {
    return HAL_I2C_Master_Transmit(&hi2c1,LCD_ADDR,data,n,20U);
}
#if LCD_BACKEND == 0
static HAL_StatusTypeDef write_nibble(uint8_t high_nibble, uint8_t rs) {
    uint8_t d=(uint8_t)((high_nibble&0xF0U)|0x08U|(rs?0x01U:0U));
    uint8_t data[3]={d,(uint8_t)(d|0x04U),d};
    return send_bytes(data,3U);
}
static HAL_StatusTypeDef write_byte(uint8_t v, uint8_t rs) {
    HAL_StatusTypeDef a=write_nibble(v,rs);
    return (a==HAL_OK)?write_nibble((uint8_t)(v<<4U),rs):a;
}
#else
static HAL_StatusTypeDef write_byte(uint8_t v, uint8_t rs) {
    uint8_t data[2]={rs?0x40U:0x80U,v};
    return send_bytes(data,2U);
}
#endif
void lcd_init(void) {
    for(uint8_t r=0U;r<2U;r++) {
        for(uint8_t c=0U;c<LCD_COLUMNS;c++) target[r][c]=' ';
        target[r][LCD_COLUMNS]='\0';
    }
    init_step=0U;ready=0U;current_row=0U;current_col=0U;power_ticks=0U;
}
uint8_t lcd_ready(void) {return ready;}
void lcd_set_lines(const char *line1, const char *line2) {
    const char *lines[2]={line1,line2};
    for(uint8_t r=0U;r<2U;r++) {
        uint8_t c=0U;
        if(lines[r]) while(c<LCD_COLUMNS && lines[r][c]) {target[r][c]=lines[r][c];c++;}
        while(c<LCD_COLUMNS) target[r][c++]=' ';
        target[r][LCD_COLUMNS]='\0';
    }
}
void lcd_task_10ms(void) {
    if(!ready) {
        /* LCD power-up grace period: 200 ms, no blocking delay. */
        if(power_ticks++<20U) return;
#if LCD_BACKEND == 0
        /* 4-bit startup followed by display configuration; one step per 10 ms. */
        static const uint8_t commands[]={0x28U,0x08U,0x01U,0x06U,0x0CU};
        HAL_StatusTypeDef s=HAL_OK;
        if(init_step<3U) s=write_nibble(0x30U,0U);
        else if(init_step==3U) s=write_nibble(0x20U,0U);
        else if(init_step<9U) s=write_byte(commands[init_step-4U],0U);
        else {ready=1U;return;}
#else
        /* Minimal ST7032 compatible init, 10 ms between commands. */
        static const uint8_t commands[]={0x38U,0x39U,0x14U,0x70U,0x56U,0x6CU,0x38U,0x0CU,0x01U,0x06U};
        HAL_StatusTypeDef s=HAL_OK;
        if(init_step<sizeof(commands)) s=write_byte(commands[init_step],0U);
        else {ready=1U;return;}
#endif
        if(s==HAL_OK) init_step++; /* retry if disconnected */
        return;
    }
    /* Refresh one character per scheduler tick; avoids a long I2C burst. */
    uint8_t addr=(current_row==0U?0x80U:0xC0U);
    if(write_byte((uint8_t)(addr+current_col),0U)!=HAL_OK) return;
    if(write_byte((uint8_t)target[current_row][current_col],1U)!=HAL_OK) return;
    current_col++;
    if(current_col>=LCD_COLUMNS) {current_col=0U;current_row^=1U;}
}
