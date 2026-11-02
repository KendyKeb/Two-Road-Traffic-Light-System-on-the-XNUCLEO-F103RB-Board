#ifndef DHT20_H
#define DHT20_H

#include <stdbool.h>

#include "stm32f1xx_hal.h"

bool DHT20_Init(I2C_HandleTypeDef *i2c_handle);
bool DHT20_StartMeasurement(void);
bool DHT20_ReadMeasurement(float *temperature_c, float *humidity_percent);
bool DHT20_GetTemperature(float *temperature_c);
bool DHT20_GetHumidity(float *humidity_percent);

#endif /* DHT20_H */
