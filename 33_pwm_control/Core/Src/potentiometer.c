#include "potentiometer.h"
#include "config.h"
#include "stm32f4xx_hal_adc.h"
#include "tim.h"

uint8_t potentiometer_init(potentiometer_t* pot, ADC_HandleTypeDef* hadc)
{
    if (hadc == NULL)
        return HAL_ERROR;

    pot->hadc = hadc;
#if CONFIG_ADC_USE_INTERRUPTS == 1u
    HAL_NVIC_EnableIRQ(ADC_IRQn);
    if (HAL_ADC_Start_IT(pot->hadc) != HAL_OK)
        return HAL_ERROR;
    if (HAL_TIM_Base_Start(&htim3) != HAL_OK)
        return HAL_ERROR;
#endif
    return HAL_OK;
}

#if CONFIG_ADC_USE_INTERRUPTS == 1u
static volatile uint8_t s_adc_ready = 0u;
static volatile uint16_t s_adc_value = 0u;

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    s_adc_value = HAL_ADC_GetValue(hadc);
    s_adc_ready = 1u;
}

uint16_t potentiometer_get_value(potentiometer_t* pot)
{
    if (s_adc_ready == 1u)
    {
        pot->value = s_adc_value;
        s_adc_ready = 0u;
    }
    return pot->value;
}
#else
uint8_t potentiometer_read(potentiometer_t* pot, uint16_t* adc_val)
{
    uint8_t rc = HAL_OK;
    if (pot == NULL)
    {
        rc = HAL_ERROR;
        goto exit;
    }

    if (pot->hadc == NULL)
    {
        rc = HAL_ERROR;
        goto exit;
    }

    if (adc_val == NULL)
    {
        rc = HAL_ERROR;
        goto exit;
    }

    if ((rc = HAL_ADC_Start(pot->hadc)) != HAL_OK)
    {
        goto exit;
    }

    rc = HAL_ADC_PollForConversion(pot->hadc, 1);
    if (rc == HAL_OK)
    {
        *adc_val = HAL_ADC_GetValue(pot->hadc);
    }

    rc = HAL_ADC_Stop(pot->hadc);

exit:
    return rc;
}
#endif
