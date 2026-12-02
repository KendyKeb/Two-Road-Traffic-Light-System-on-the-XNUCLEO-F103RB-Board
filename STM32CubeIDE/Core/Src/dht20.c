#include "dht20.h"
#include <stdint.h>
#define DHT_ADDR (0x38U<<1U)
static I2C_HandleTypeDef *bus;
static uint8_t ready,pending,valid;
static float last_temp,last_hum;
static uint8_t crc8(const uint8_t *data, uint8_t length)
{
    uint8_t crc=0xFFU;
    for(uint8_t i=0;i<length;i++) {
        crc^=data[i];
        for(uint8_t bit=0;bit<8U;bit++) crc=(crc&0x80U)?(uint8_t)((crc<<1U)^0x31U):(uint8_t)(crc<<1U);
    }
    return crc;
}
bool DHT20_Init(I2C_HandleTypeDef *h)
{
    bus=h;ready=0U;pending=0U;valid=0U;
    if(!h || HAL_I2C_IsDeviceReady(h,DHT_ADDR,1U,10U)!=HAL_OK) return false;
    /* DHT20 status bit 3 indicates calibration enabled. If not calibrated,
       report unready instead of guessing vendor-specific calibration commands. */
    uint8_t status=0U;
    if(HAL_I2C_Master_Receive(h,DHT_ADDR,&status,1U,20U)!=HAL_OK) return false;
    ready=(status & 0x08U)!=0U;
    return ready!=0U;
}
bool DHT20_StartMeasurement(void)
{
    if(!ready || pending) return false;
    uint8_t command[3]={0xACU,0x33U,0x00U};
    if(HAL_I2C_Master_Transmit(bus,DHT_ADDR,command,3U,20U)!=HAL_OK) return false;
    pending=1U; return true;
}
bool DHT20_ReadMeasurement(float *temperature_c,float *humidity_percent)
{
    if(!pending || !ready) return false;
    uint8_t data[7]={0};
    if(HAL_I2C_Master_Receive(bus,DHT_ADDR,data,7U,20U)!=HAL_OK) {pending=0U;return false;}
    if((data[0]&0x80U)!=0U) return false; /* busy: caller may retry */
    pending=0U;
    if(crc8(data,6U)!=data[6]) return false;
    uint32_t humidity=((uint32_t)data[1]<<12U)|((uint32_t)data[2]<<4U)|(data[3]>>4U);
    uint32_t temp=(((uint32_t)data[3]&0x0FU)<<16U)|((uint32_t)data[4]<<8U)|data[5];
    last_hum=(float)humidity*(100.0f/1048576.0f);
    last_temp=(float)temp*(200.0f/1048576.0f)-50.0f;
    valid=1U;
    if(temperature_c) *temperature_c=last_temp;
    if(humidity_percent) *humidity_percent=last_hum;
    return true;
}
bool DHT20_GetTemperature(float *p){if(!valid||!p)return false;*p=last_temp;return true;}
bool DHT20_GetHumidity(float *p){if(!valid||!p)return false;*p=last_hum;return true;}
