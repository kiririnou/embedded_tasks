#include "hwl/servo.h"
#include "tim.h"

typedef struct
{
    TIM_HandleTypeDef* htim;
    uint32_t chan;
} hwl_servo_t;

// clang-format off
static hwl_servo_t s_servos[HWL_SERVO_INST_MAX] = {
    [HWL_SERVO_INST_1] = {
        .htim = &htim10,
        .chan = TIM_CHANNEL_1,
    },
};
// clang-format on

hwl_result_t hwl_servo_init(hwl_servo_inst_t inst)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_SERVO_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        if (HAL_TIM_PWM_Start(s_servos[inst].htim, s_servos[inst].chan) != HAL_OK)
        {
            rc = HWL_RESULT_ERROR;
        }
    }

    return rc;
}

hwl_result_t hwl_servo_deinit(hwl_servo_inst_t inst)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_SERVO_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        if (HAL_TIM_PWM_Stop(s_servos[inst].htim, s_servos[inst].chan) != HAL_OK)
        {
            rc = HWL_RESULT_ERROR;
        }
    }

    return rc;
}

hwl_result_t hwl_servo_set_duty_cycle(hwl_servo_inst_t inst, uint32_t duty_cycle)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_SERVO_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        __HAL_TIM_SET_COMPARE(s_servos[inst].htim, s_servos[inst].chan, duty_cycle);
    }

    return rc;
}
