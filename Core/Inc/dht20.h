#ifndef DHT20_H
#define DHT20_H
#include <stdint.h>
void dht20_init(void);
void dht20_request_task(void); /* scheduled every 2 seconds */
uint8_t dht20_valid(void);
float dht20_temperature(void);
float dht20_humidity(void);
#endif
