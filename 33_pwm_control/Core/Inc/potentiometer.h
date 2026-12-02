#ifndef POTENTIOMETER_H_
#define POTENTIOMETER_H_

#include "config.h"
#include "stm32f4xx_hal.h"
#include <stdint.h>

typedef struct
{
    ADC_HandleTypeDef* hadc;
    uint16_t value;
} potentiometer_t;

uint8_t potentiometer_init(potentiometer_t* pot, ADC_HandleTypeDef* hadc);
#if CONFIG_ADC_USE_INTERRUPTS == 1u
uint16_t potentiometer_get_value(potentiometer_t* pot);
#else
uint8_t potentiometer_read(potentiometer_t* pot, uint16_t* adc_val);
#endif

#endif /* POTENTIOMETER_H_ */
