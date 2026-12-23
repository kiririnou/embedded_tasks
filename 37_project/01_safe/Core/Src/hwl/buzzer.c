#include "hwl/buzzer.h"
#include "config.h"
#include "hwl/utils.h"
#include "tim.h"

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
        .htim = &htim4,
        .channel = TIM_CHANNEL_2,
        .clock = CONFIG_BUZZER_CLOCK,
        .volume = CONFIG_BUZZER_VOLUME,
        .freq = CONFIG_BUZZER_FREQ,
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
        uint32_t prescaler = (s_buzzers[inst].clock / (1000 * s_buzzers[inst].freq)) - 1;
        __HAL_TIM_SET_PRESCALER(s_buzzers[inst].htim, prescaler);
    }

    return rc;
}

hwl_result_t hwl_buzzer_set_volume(hwl_buzzer_inst_t inst, const uint32_t volume)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_BUZZER_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK && s_buzzers[inst].volume != volume)
    {
        s_buzzers[inst].volume = volume;
        __HAL_TIM_SET_COMPARE(s_buzzers[inst].htim, s_buzzers[inst].channel, s_buzzers[inst].volume);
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

    if ( rc == HWL_RESULT_OK)
    {
        s_buzzers[inst].state = state;
    }

    return rc;
}
