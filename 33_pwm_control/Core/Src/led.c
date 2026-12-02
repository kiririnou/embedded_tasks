#include "led.h"
#include "stm32f4xx_hal_gpio.h"

uint8_t led_init(led_t* led, GPIO_TypeDef* port, uint16_t pin, const uint32_t update_half_period)
{
    if (led == NULL)
        return HAL_ERROR;
    if (port == NULL)
        return HAL_ERROR;

    led->port = port;
    led->pin = pin;
    led->state = 0u;
    led->last_update_ms = 0u;
    led->update_half_period = update_half_period;
    return led_set_state(led, led->state);
}

uint8_t led_set_state(led_t* led, uint8_t state)
{
    if (led == NULL)
        return HAL_ERROR;

    if (led->state != state)
    {
        led->state = state;
        HAL_GPIO_WritePin(led->port, led->pin, led->state);
    }
    return HAL_OK;
}

void led_heartbeat(led_t* led, const uint32_t now)
{
    if ((uint32_t)(now - led->last_update_ms) >= led->update_half_period)
    {
        led_set_state(led, !led->state);
        led->last_update_ms = now;
    }
}
