#ifndef HWL_DISPLAY_7_SEGMENT_H_
#define HWL_DISPLAY_7_SEGMENT_H_

#include "hwl/utils.h"
#include <stdint.h>

typedef enum
{
    HWL_DISPLAY_7_SEGMENT_INST_1 = 0u,
    HWL_DISPLAY_7_SEGMENT_INST_MAX,
} hwl_display_7_segment_inst_t;

hwl_result_t hwl_display_7_segment_reset(hwl_display_7_segment_inst_t inst);
hwl_result_t hwl_display_7_segment_set_digit(hwl_display_7_segment_inst_t inst, uint8_t digit);

#endif /* HWL_DISPLAY_7_SEGMENT_H_ */
