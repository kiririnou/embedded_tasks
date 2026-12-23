#ifndef HWL_LED_H_
#define HWL_LED_H_

#include "hwl/utils.h"
#include "stm32f4xx_hal.h"

typedef enum
{
    HWL_LED_INST_HEARTBEAT = 0u,
    HWL_LED_INST_POS_1,
    HWL_LED_INST_POS_2,
    HWL_LED_INST_POS_3,
    HWL_LED_INST_POS_4,
    HWL_LED_INST_MAX,
} hwl_led_inst_t;

hwl_result_t hwl_led_init(hwl_led_inst_t led, uint32_t half_period);
hwl_result_t hwl_led_set_state(hwl_led_inst_t led, uint8_t state);
hwl_result_t hwl_led_toggle(hwl_led_inst_t led);

#endif /* HWL_LED_H_ */
