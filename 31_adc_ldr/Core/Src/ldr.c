#include "ldr.h"
#include "stm32f4xx_hal_adc.h"
#include "stm32f4xx_hal_def.h"

void ldr_init(ldr_t* ldr, GPIO_TypeDef* port, const uint16_t pin, ADC_HandleTypeDef* hadc)
{
    if (ldr == NULL)
        return;
    if (port == NULL)
        return;
    if (hadc == NULL)
        return;

    ldr->port = port;
    ldr->pin = pin;
    ldr->hadc = hadc;
    ldr->raw_value = 0u;
}

// TODO: error handling
uint32_t ldr_get_value(ldr_t* ldr)
{
    HAL_ADC_Start(ldr->hadc);
    HAL_ADC_PollForConversion(ldr->hadc, 100);
    ldr->raw_value = HAL_ADC_GetValue(ldr->hadc);
    HAL_ADC_Stop(ldr->hadc);
    return ldr->raw_value;
}
