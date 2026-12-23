#ifndef HWL_BUZZER_H_
#define HWL_BUZZER_H_

#include "hwl/utils.h"
#include "tim.h"

#include <stdint.h>

typedef enum
{
    HWL_BUZZER_STATE_OFF = 0u,
    HWL_BUZZER_STATE_ON,
    HWL_BUZZER_STATE_MAX,
} hwl_buzzer_state_t;

typedef enum
{
    HWL_BUZZER_INST_1 = 0u,
    HWL_BUZZER_INST_MAX,
} hwl_buzzer_inst_t;

hwl_result_t hwl_buzzer_init(hwl_buzzer_inst_t buzzer, TIM_HandleTypeDef* htim, uint32_t timer_freq,
                             uint32_t channel);
hwl_result_t hwl_buzzer_set_freq(hwl_buzzer_inst_t buzzer, const uint32_t freq);
hwl_result_t hwl_buzzer_set_volume(hwl_buzzer_inst_t buzzer, const uint32_t volume);
hwl_result_t hwl_buzzer_set_state(hwl_buzzer_inst_t buzzer, hwl_buzzer_state_t state);

#endif /* HWL_BUZZER_H_ */
