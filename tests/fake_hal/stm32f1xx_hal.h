#ifndef FAKE_HAL_H
#define FAKE_HAL_H
#include <stdint.h>
typedef enum { HAL_OK=0, HAL_ERROR=1 } HAL_StatusTypeDef;
typedef enum { GPIO_PIN_RESET=0, GPIO_PIN_SET=1 } GPIO_PinState;
typedef struct {volatile uint32_t BSRR;} GPIO_TypeDef;
extern GPIO_TypeDef fake_port_a, fake_port_b, fake_port_c;
#define GPIOA (&fake_port_a)
#define GPIOB (&fake_port_b)
#define GPIOC (&fake_port_c)
#define GPIO_PIN_0 (1U<<0)
#define GPIO_PIN_1 (1U<<1)
#define GPIO_PIN_2 (1U<<2)
#define GPIO_PIN_3 (1U<<3)
#define GPIO_PIN_4 (1U<<4)
#define GPIO_PIN_5 (1U<<5)
#define GPIO_PIN_8 (1U<<8)
#define GPIO_PIN_10 (1U<<10)
#define GPIO_PIN_13 (1U<<13)
typedef struct {int fake;} I2C_HandleTypeDef;
uint32_t __get_PRIMASK(void);
void __disable_irq(void);
void __set_PRIMASK(uint32_t saved);
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *,uint16_t);
HAL_StatusTypeDef HAL_I2C_Master_Transmit(I2C_HandleTypeDef *,uint16_t,uint8_t *,uint16_t,uint32_t);
HAL_StatusTypeDef HAL_I2C_Master_Receive(I2C_HandleTypeDef *,uint16_t,uint8_t *,uint16_t,uint32_t);
#endif
