#ifndef LED_H_
#define LED_H_

#include "stm32f4xx_hal.h"

typedef struct
{
    GPIO_TypeDef* port;
    uint16_t pin;
    uint8_t state;
    uint32_t last_update_ms;
    uint32_t update_half_period;
} led_t;

uint8_t led_init(led_t* led, GPIO_TypeDef* port, uint16_t pin, const uint32_t update_half_period);
uint8_t led_set_state(led_t* led, uint8_t state);
void led_heartbeat(led_t* led, const uint32_t now);

#endif /* LED_H_ */
