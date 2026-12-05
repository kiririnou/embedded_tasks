#include "app.h"
#include "adc.h"
#include "button.h"
#include "config.h"
#include "log.h"
#include "map.h"
#include "potentiometer.h"
#include "pwm.h"
#include "tim.h"
#include <stdint.h>

static uint32_t s_now = 0u;
static uint32_t s_last_update = 0u;

static potentiometer_t s_pot = {0};
static pwm_t s_pwm_led = {0};
static pwm_t s_pwm_dc_motor = {0};
static button_t s_btn = {0};

typedef struct
{
    uint8_t led;
    uint8_t dc_motor;
} active_device_t;

static active_device_t active_device = {
    .led = 1u,
    .dc_motor = 0u,
};

static void button_handler_short(button_event_t ev, void* ctx)
{
    active_device_t* ad = (active_device_t*)ctx;
    ad->led = !ad->led;
    ad->dc_motor = !ad->dc_motor;
    log_write("btn: short press | active_device: led: %u , dc_motor: %u",
              ad->led,
              ad->dc_motor);
}

uint8_t app_init(void)
{
    if (potentiometer_init(&s_pot, &hadc1) != HAL_OK)
    {
        log_write("potentiometer: Failed to init");
        return HAL_ERROR;
    }

    if (pwm_init(&s_pwm_led, &htim1, TIM_CHANNEL_1, 1000, 25, 4070) != HAL_OK)
    {
        log_write("pwm: Failed to init pwm");
        return HAL_ERROR;
    }

    if (pwm_start(&s_pwm_led) != HAL_OK)
    {
        log_write("pwm: Failed to start pwm led");
        return HAL_ERROR;
    }

    if (pwm_init(&s_pwm_dc_motor, &htim2, TIM_CHANNEL_1, 1000, 25, 4070) != HAL_OK)
    {
        log_write("pwm: Failed to init pwm dc motor");
        return HAL_ERROR;
    }

    if (pwm_start(&s_pwm_dc_motor) != HAL_OK)
    {
        log_write("pwm: Failed to start pwm dc motor");
        return HAL_ERROR;
    }

    if (button_init(&s_btn, GPIOA, GPIO_PIN_15) != HAL_OK)
    {
        log_write("button: Failed to init");
        return HAL_ERROR;
    }

    if (button_register_callback(&s_btn, BUTTON_EVENT_SHORT, button_handler_short) != HAL_OK)
    {
        log_write("button: Failed to register callback");
        return HAL_ERROR;
    }

    return HAL_OK;
}

void app_run(void)
{
    s_now = HAL_GetTick();

    button_poll(&s_btn, s_now, (void*)&active_device);

#if CONFIG_ADC_USE_INTERRUPTS == 1u
    uint16_t adc_value = potentiometer_get_value(&s_pot);
    uint16_t ccr = map(adc_value, 0, 4095, 0, 1000);
    if (active_device.led == 1u)
    {
        if (pwm_set_ccr(&s_pwm_led, ccr) != HAL_OK)
            log_write("pwm: Failed to set led ccr");
    }
    else if (active_device.dc_motor == 1u)
    {
        if (pwm_set_ccr(&s_pwm_dc_motor, ccr) != HAL_OK)
            log_write("pwm: Failed to set dc motor ccr");
    }
#else
    uint16_t adc_value = 0u;
    if (potentiometer_read(&s_pot, &adc_value) == HAL_OK)
    {
        uint32_t ccr = map(adc_value, 0, 4095, 0, 1000);
        if (active_device.led == 1u)
        {
            if (pwm_set_ccr(&s_pwm_led, ccr) != HAL_OK)
                log_write("pwm: Failed to set led ccr");
        }
        else if (active_device.dc_motor == 1u)
        {
            if (pwm_set_ccr(&s_pwm_dc_motor, ccr) != HAL_OK)
                log_write("pwm: Failed to set dc motor ccr");
        }
    }
#endif

    if ((uint32_t)(s_now - s_last_update) >= 1000u)
    {
        s_last_update = s_now;
        log_write("adc_value: %u", adc_value);
    }
}
