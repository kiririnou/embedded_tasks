#include "pwm.h"

#define PWM_CCR_MIN 0u
#define PWM_CCR_MAX 1000u

uint8_t pwm_init(pwm_t* pwm, TIM_HandleTypeDef* htim, uint32_t chan, uint32_t ccr,
                 uint32_t limit_ccr_min, uint32_t limit_ccr_max)
{
    if (pwm == NULL)
        return HAL_ERROR;
    if (htim == NULL)
        return HAL_ERROR;

    pwm->htim = htim;
    pwm->chan = chan;
    pwm->ccr = ccr;
    pwm->limit_ccr_min = limit_ccr_min;
    pwm->limit_ccr_max = limit_ccr_max;
    return HAL_OK;
}

uint8_t pwm_start(pwm_t* pwm)
{
    if (pwm == NULL)
        return HAL_ERROR;
    return HAL_TIM_PWM_Start(pwm->htim, pwm->chan);
}

uint8_t pwm_stop(pwm_t* pwm)
{
    if (pwm == NULL)
        return HAL_ERROR;
    return HAL_TIM_PWM_Stop(pwm->htim, pwm->chan);
}

uint8_t pwm_set_ccr(pwm_t* pwm, uint32_t ccr)
{
    if (pwm == NULL)
        return HAL_ERROR;

    if (pwm->ccr != ccr)
    {
        if (ccr < pwm->limit_ccr_min)
            pwm->ccr = PWM_CCR_MIN;
        else if (ccr > pwm->limit_ccr_max)
            pwm->ccr = PWM_CCR_MAX;
        else
            pwm->ccr = ccr;
        __HAL_TIM_SET_COMPARE(pwm->htim, pwm->chan, pwm->ccr);
    }
    return HAL_OK;
}
