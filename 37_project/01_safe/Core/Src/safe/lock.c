#include "safe/lock.h"
#include "hwl/servo.h"
#include <stdint.h>

#define LOCK_DUTY_CYCLE_LOCKED 125u
#define LOCK_DUTY_CYCLE_UNLOCKED 225u

result_t lock_init(void)
{
    result_t rc = RESULT_OK;

    if (hwl_servo_init(HWL_SERVO_INST_1) != HWL_RESULT_OK)
    {
        rc = RESULT_ERROR;
    }

    if (hwl_servo_set_duty_cycle(HWL_SERVO_INST_1, LOCK_DUTY_CYCLE_LOCKED) != HWL_RESULT_OK)
    {
        rc = RESULT_ERROR;
    }

    return rc;
}

result_t lock_deinit(void)
{
    result_t rc = RESULT_OK;

    if (hwl_servo_deinit(HWL_SERVO_INST_1) != HWL_RESULT_OK)
    {
        rc = RESULT_ERROR;
    }

    return rc;
}

result_t lock_unlock(void)
{
    result_t rc = RESULT_OK;

    if (hwl_servo_set_duty_cycle(HWL_SERVO_INST_1, LOCK_DUTY_CYCLE_UNLOCKED) != HWL_RESULT_OK)
    {
        rc = RESULT_ERROR;
    }

    return rc;
}
