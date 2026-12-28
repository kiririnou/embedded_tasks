#include "hwl/buzzer.h"
#include "config.h"
#include "hwl/utils.h"
#include "stm32f4xx_hal_tim.h"
#include "tim.h"
#include "utils/log.h"

typedef struct buzzer
{
    TIM_HandleTypeDef* htim;
    uint32_t clock;
    uint32_t channel;
    uint32_t freq;
    uint8_t volume;
    hwl_buzzer_state_t state;
} hwl_buzzer_t;

// clang-format off
static hwl_buzzer_t s_buzzers[HWL_BUZZER_INST_MAX] = {
    [HWL_BUZZER_INST_1] = {
        .htim = &htim1,
        .channel = TIM_CHANNEL_1,
        .clock = CONFIG_BUZZER_CLOCK,
        .volume = 0u,
        .freq = 0u,
        .state = HWL_BUZZER_STATE_OFF,
    },
};
// clang-format on

hwl_result_t hwl_buzzer_set_freq(hwl_buzzer_inst_t inst, const uint32_t freq)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_BUZZER_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK && s_buzzers[inst].freq != freq)
    {
        s_buzzers[inst].freq = (freq == 0) ? 1 : freq;
        // this number (1000000UL) is used since it's the clock frequency after prescaler
        const uint32_t arr = (1000000UL / freq) - 1;
        __HAL_TIM_SET_AUTORELOAD(s_buzzers[inst].htim, arr);
    }

    return rc;
}

hwl_result_t hwl_buzzer_set_volume(hwl_buzzer_inst_t inst)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_BUZZER_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        s_buzzers[inst].volume = (uint32_t)(__HAL_TIM_GET_AUTORELOAD(s_buzzers[inst].htim) / 200) - 1;
        LOG_DEBUG("%s: arr: %u | ccr: %u", __func__, __HAL_TIM_GET_AUTORELOAD(s_buzzers[inst].htim), s_buzzers[inst].volume);
        __HAL_TIM_SET_COMPARE(s_buzzers[inst].htim,
                              s_buzzers[inst].channel,
                              s_buzzers[inst].volume);
    }

    return rc;
}

hwl_result_t hwl_buzzer_set_state(hwl_buzzer_inst_t inst, hwl_buzzer_state_t state)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_BUZZER_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (state >= HWL_BUZZER_STATE_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK && s_buzzers[inst].state != state)
    {
        if (state == HWL_BUZZER_STATE_ON &&
            HAL_TIM_PWM_Start(s_buzzers[inst].htim, s_buzzers[inst].channel) != HAL_OK)
            rc = HWL_RESULT_ERROR;
        else if (state == HWL_BUZZER_STATE_OFF &&
                 HAL_TIM_PWM_Stop(s_buzzers[inst].htim, s_buzzers[inst].channel) != HAL_OK)
            rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        s_buzzers[inst].state = state;
    }

    return rc;
}
