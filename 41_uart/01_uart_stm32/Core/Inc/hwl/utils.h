#ifndef HWL_UTILS_H_
#define HWL_UTILS_H_

#include <stdint.h>

typedef enum
{
    HWL_RESULT_OK = 0u,
    HWL_RESULT_ERROR,
} hwl_result_t;

uint32_t hwl_get_tick(void);

#endif /* HWL_UTILS_H_ */
