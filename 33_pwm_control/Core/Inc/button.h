#ifndef BUTTON_H_
#define BUTTON_H_

#include "button_fsm.h"
#include "stm32f4xx_hal.h"
#include <stdint.h>

typedef struct
{
    GPIO_TypeDef* port;
    uint16_t pin;
    button_fsm_t fsm;

} button_t;

uint8_t button_init(button_t* btn, GPIO_TypeDef* port, uint16_t pin);
uint8_t button_register_callback(button_t* btn, button_event_t ev, button_event_cb_t cb);
void button_poll(button_t* btn, uint32_t now, void* ctx);

#endif /* BUTTON_H_ */
