#include "hwl/encoder.h"
#include "tim.h"

typedef struct
{
    TIM_HandleTypeDef* htim;
    GPIO_TypeDef* port;
    uint16_t pin;
    uint8_t direction;
} hwl_encoder_t;

// clang-format off
static hwl_encoder_t s_encoders[] = {
    [HWL_ENCODER_INST_1] = {
        .htim = &htim1,
        .port = GPIOA,
        .pin = GPIO_PIN_10,
        .direction = 0u,
    },
};
// clang-format on

hwl_result_t hwl_encoder_init(hwl_encoder_inst_t inst)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_ENCODER_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        __HAL_TIM_SET_AUTORELOAD(s_encoders[inst].htim, 39u);
        __HAL_TIM_SET_COUNTER(s_encoders[inst].htim, 0u);
        if (HAL_TIM_Encoder_Start(s_encoders[inst].htim, TIM_CHANNEL_ALL) != HAL_OK)
        {
            rc = HWL_RESULT_ERROR;
        }
    }

    return rc;
}

hwl_result_t hwl_encoder_deinit(hwl_encoder_inst_t inst)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_ENCODER_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        if (HAL_TIM_Encoder_Stop(s_encoders[inst].htim, TIM_CHANNEL_ALL) != HAL_OK)
        {
            rc = HWL_RESULT_ERROR;
        }
    }

    return rc;
}

hwl_result_t hwl_encoder_reset_counter(hwl_encoder_inst_t inst)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_ENCODER_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        if (HAL_TIM_Encoder_Stop(s_encoders[inst].htim, TIM_CHANNEL_ALL) != HAL_OK)
        {
            rc = HWL_RESULT_ERROR;
        }
    }

    if (rc == HWL_RESULT_OK)
    {
        __HAL_TIM_SET_COUNTER(s_encoders[inst].htim, 0u);
        if (HAL_TIM_Encoder_Start(s_encoders[inst].htim, TIM_CHANNEL_ALL) != HAL_OK)
        {
            rc = HWL_RESULT_ERROR;
        }
    }
    return rc;
}

hwl_result_t hwl_encoder_get_value(hwl_encoder_inst_t inst, uint32_t* value)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_ENCODER_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (value == NULL)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        // TODO: ptr should point to volatile?
        *value = __HAL_TIM_GET_COUNTER(s_encoders[inst].htim);
    }

    return rc;
}

hwl_result_t hwl_encoder_button_read(hwl_encoder_inst_t inst, uint8_t* value)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_ENCODER_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (value == NULL)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        // TODO: ideally should keep flag in struct for setting pullup/pulldown
        *value = (HAL_GPIO_ReadPin(s_encoders[inst].port, s_encoders[inst].pin) == GPIO_PIN_RESET);
    }

    return rc;
}
