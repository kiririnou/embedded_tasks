#ifndef PWM_H_
#define PWM_H_

#include "stm32f4xx_hal.h"

typedef struct
{
    TIM_HandleTypeDef* htim;
    uint32_t chan;
    uint32_t ccr;
    uint32_t limit_ccr_min;
    uint32_t limit_ccr_max;
} pwm_t;

uint8_t pwm_init(pwm_t* pwm, TIM_HandleTypeDef* htim, uint32_t chan, uint32_t ccr,
                 uint32_t limit_ccr_min, uint32_t limit_ccr_max);
uint8_t pwm_start(pwm_t* pwm);
uint8_t pwm_stop(pwm_t* pwm);
uint8_t pwm_set_ccr(pwm_t* pwm, uint32_t ccr);

#endif /* PWM_H_ */
