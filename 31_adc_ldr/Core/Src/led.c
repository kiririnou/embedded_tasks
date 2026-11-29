#include "led.h"
#include "stm32f4xx_hal_gpio.h"

void led_init(led_t* led, GPIO_TypeDef* port, uint16_t pin, const uint32_t update_half_period)
{
    if (led == NULL)
        return;
    if (port == NULL)
        return;

    led->port = port;
    led->pin = pin;
    led->state = 0u;
    led->last_update_ms = 0u;
    led->update_half_period = update_half_period;
    led_set_state(led, led->state);
}

void led_heartbeat(led_t* led, const uint32_t now)
{
    if ((uint32_t)(now - led->last_update_ms) >= led->update_half_period)
    {
        HAL_GPIO_TogglePin(led->port, led->pin);
        led->last_update_ms = now;
    }
}

void led_set_state(led_t* led, uint8_t state)
{
    if (led == NULL)
        return;
    if (led->state == state)
        return;
    led->state = state;
    HAL_GPIO_WritePin(led->port, led->pin, led->state);
}
