#include "button.h"
#include "button_fsm.h"
#include "stm32f4xx_hal_gpio.h"

uint8_t button_init(button_t* btn, GPIO_TypeDef* port, uint16_t pin)
{
    if (btn == NULL)
        return HAL_ERROR;
    if (port == NULL)
        return HAL_ERROR;

    btn->port = port;
    btn->pin = pin;
    button_fsm_init(&btn->fsm);

    return HAL_OK;
}

uint8_t button_register_callback(button_t* btn, button_event_t ev, button_event_cb_t cb)
{
    if (btn == NULL)
        return HAL_ERROR;
    if (cb == NULL)
        return HAL_ERROR;

    button_fsm_register_callback(&btn->fsm, ev, cb);
    return HAL_OK;
}

void button_poll(button_t* btn, uint32_t now, void* ctx)
{
    uint8_t raw = HAL_GPIO_ReadPin(btn->port, btn->pin) == GPIO_PIN_RESET;
    button_fsm_poll(&btn->fsm, raw, now, ctx);
}
