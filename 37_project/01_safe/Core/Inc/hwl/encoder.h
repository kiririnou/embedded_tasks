#ifndef HWL_ENCODER_H_
#define HWL_ENCODER_H_

#include "hwl/utils.h"

typedef enum
{
    HWL_ENCODER_INST_1 = 0u,
    HWL_ENCODER_INST_MAX,
} hwl_encoder_inst_t;

hwl_result_t hwl_encoder_init(hwl_encoder_inst_t inst);
hwl_result_t hwl_encoder_deinit(hwl_encoder_inst_t inst);
hwl_result_t hwl_encoder_reset_counter(hwl_encoder_inst_t inst);
hwl_result_t hwl_encoder_get_value(hwl_encoder_inst_t inst, uint32_t* value);
hwl_result_t hwl_encoder_button_read(hwl_encoder_inst_t inst, uint8_t* value);

#endif /* HWL_ENCODER_H_ */
