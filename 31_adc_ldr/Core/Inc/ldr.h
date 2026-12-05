#ifndef LDR_H_
#define LDR_H_

#include "stm32f4xx_hal.h"

typedef struct
{
    GPIO_TypeDef* port;
    uint16_t pin;
    ADC_HandleTypeDef* hadc;
    uint32_t raw_value;
} ldr_t;

void ldr_init(ldr_t* ldr, GPIO_TypeDef* port, const uint16_t pin, ADC_HandleTypeDef* hadc);
uint32_t ldr_get_value(ldr_t* ldr);

#endif /* LDR_H_ */
