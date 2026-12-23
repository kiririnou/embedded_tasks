#ifndef SAFE_ENCODER_H_
#define SAFE_ENCODER_H_

#include "common.h"
#include <stdint.h>

typedef void (*input_on_action_callback)(void);

result_t input_init(input_on_action_callback on_confirm_cb, input_on_action_callback on_change_cb,
                    input_on_action_callback on_button_press);
result_t input_deinit(void);
result_t input_reset(void);
result_t input_poll(void);
result_t input_read(void);

uint32_t input_get_raw_input(void);
uint32_t input_get_stable_input(void);
uint32_t input_get_last_input(void);
int32_t input_get_direction(void);

#endif /* SAFE_ENCODER_H_ */
