#ifndef HWL_SERVO_H_
#define HWL_SERVO_H_

#include "hwl/utils.h"

typedef enum
{
    HWL_SERVO_INST_1 = 0u,
    HWL_SERVO_INST_MAX,
} hwl_servo_inst_t;

hwl_result_t hwl_servo_init(hwl_servo_inst_t inst);
hwl_result_t hwl_servo_deinit(hwl_servo_inst_t inst);
hwl_result_t hwl_servo_set_duty_cycle(hwl_servo_inst_t inst, uint32_t duty_cycle);

#endif /* HWL_SERVO_H_ */
