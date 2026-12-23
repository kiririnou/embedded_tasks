#include "hwl/led.h"

typedef struct
{
    GPIO_TypeDef* port;
    uint16_t pin;
} hwl_led_t;

// clang-format off
static hwl_led_t s_leds[] = {
    [HWL_LED_INST_HEARTBEAT] = {
        .port = GPIOC,
        .pin = GPIO_PIN_13,
    },
    [HWL_LED_INST_POS_1] = {
        .port = GPIOB,
        .pin = GPIO_PIN_15,
    },
    [HWL_LED_INST_POS_2] = {
        .port = GPIOA,
        .pin = GPIO_PIN_11,
    },
    [HWL_LED_INST_POS_3] = {
        .port = GPIOB,
        .pin = GPIO_PIN_13,
    },
    [HWL_LED_INST_POS_4] = {
        .port = GPIOB,
        .pin = GPIO_PIN_12,
    },
};
// clang-format on

hwl_result_t hwl_led_set_state(hwl_led_inst_t led, uint8_t state)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (led >= HWL_LED_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        HAL_GPIO_WritePin(s_leds[led].port, s_leds[led].pin, state);
    }

    return rc;
}

hwl_result_t hwl_led_toggle(hwl_led_inst_t led)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (led >= HWL_LED_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        HAL_GPIO_TogglePin(s_leds[led].port, s_leds[led].pin);
    }

    return rc;
}
