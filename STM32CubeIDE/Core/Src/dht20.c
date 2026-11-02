#include "dht20.h"

bool DHT20_Init(I2C_HandleTypeDef *i2c_handle)
{
    (void)i2c_handle;
    /* TODO: Add non-blocking sensor initialization after hardware verification. */
    return false;
}

bool DHT20_StartMeasurement(void)
{
    /* TODO: Start a measurement without blocking the main loop. */
    return false;
}

bool DHT20_ReadMeasurement(float *temperature_c, float *humidity_percent)
{
    (void)temperature_c;
    (void)humidity_percent;
    /* TODO: Read and validate a completed measurement. */
    return false;
}

bool DHT20_GetTemperature(float *temperature_c)
{
    (void)temperature_c;
    /* TODO: Return the latest valid temperature after the driver is implemented. */
    return false;
}

bool DHT20_GetHumidity(float *humidity_percent)
{
    (void)humidity_percent;
    /* TODO: Return the latest valid humidity after the driver is implemented. */
    return false;
}
