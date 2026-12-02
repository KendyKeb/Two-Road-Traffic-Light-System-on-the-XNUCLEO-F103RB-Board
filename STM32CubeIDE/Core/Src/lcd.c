#include "lcd.h"
#include <string.h>
/* Supported wiring: PCF8574 P0=RS P1=RW P2=E P3=backlight, P4..P7=data.
 * Do not activate this driver with unverified address/backpack wiring. */
static I2C_HandleTypeDef *bus;
static uint16_t addr;
static uint8_t phase,online,cur_row,cur_col,scan_index;
static char desired[2][16],shadow[2][16];
static uint8_t send_expander(uint8_t bits)
{
    return HAL_I2C_Master_Transmit(bus,addr,&bits,1U,10U)==HAL_OK;
}
static uint8_t nibble(uint8_t bits,uint8_t rs)
{
    uint8_t value=(uint8_t)((bits&0xF0U)|0x08U|(rs?0x01U:0U));
    return send_expander((uint8_t)(value|0x04U)) && send_expander((uint8_t)(value&~0x04U));
}
static uint8_t byte_out(uint8_t v,uint8_t rs)
{
    return nibble(v,rs) && nibble((uint8_t)(v<<4U),rs);
}
bool LCD_Init(I2C_HandleTypeDef *h,const LCD_Config *c)
{
    bus=h;phase=0U;online=0U;scan_index=0U;cur_col=0U;cur_row=0U;
    memset(desired,' ',sizeof(desired));memset(shadow,0,sizeof(shadow));
    if(!h || !c || c->controller_type!=LCD_CONTROLLER_HD44780 || c->i2c_address==0U || c->i2c_address>0x7FU) return false;
    addr=(uint16_t)(c->i2c_address<<1U);
    return HAL_I2C_IsDeviceReady(bus,addr,1U,10U)==HAL_OK;
}
bool LCD_IsReady(void) {return online!=0U;}
void LCD_Service(void)
{
    if(bus==NULL || addr==0U) return;
    if(!online){
        /* One step every 10 ms, first wait about 50 ms after startup. */
        if(phase<5U){phase++;return;}
        uint8_t ok=1U;
        switch(phase) {
        case 5: case 6: case 7: ok=nibble(0x30U,0U);break;
        case 8: ok=nibble(0x20U,0U);break;
        case 9: ok=byte_out(0x28U,0U);break; /* 4-bit, 2 lines */
        case 10: ok=byte_out(0x0CU,0U);break;/* display on */
        case 11: ok=byte_out(0x06U,0U);break;/* increment */
        case 12: ok=byte_out(0x01U,0U);break;/* clear */
        case 13: break; /* allow clear command to finish */
        default:online=1U;return;
        }
        if(!ok){bus=NULL;return;} /* hardware problem: stop retry flood */
        phase++;return;
    }
    /* Send a single changed character per 10ms tick; bounded I2C traffic. */
    for(uint8_t i=0U;i<32U;i++) {
        uint8_t k=(uint8_t)((scan_index+i)%32U);
        uint8_t row=k/16U,col=k%16U;
        if(desired[row][col]==shadow[row][col])continue;
        if(!byte_out((uint8_t)(0x80U+(row?0x40U:0x00U)+col),0U))return;
        if(!byte_out((uint8_t)desired[row][col],1U))return;
        shadow[row][col]=desired[row][col];scan_index=(uint8_t)((k+1U)%32U);return;
    }
}
bool LCD_Clear(void)
{
    if(bus==NULL)return false;
    memset(desired,' ',sizeof(desired));cur_row=0U;cur_col=0U;return true;
}
bool LCD_SetCursor(uint8_t col,uint8_t row)
{
    if(bus==NULL || col>=16U || row>=2U)return false;
    cur_col=col;cur_row=row;return true;
}
bool LCD_Print(const char *s)
{
    if(bus==NULL || s==NULL)return false;
    while(*s && cur_col<16U)desired[cur_row][cur_col++]=*s++;
    return true;
}
