#ifndef HWL_UART_H_
#define HWL_UART_H_

#include "hwl/utils.h"
#include <stdint.h>

typedef enum
{
    HWL_UART_INST_2 = 0u,
    HWL_UART_INST_MAX,
} hwl_uart_inst_t;

hwl_result_t hwl_uart_transmit(hwl_uart_inst_t inst, const uint8_t* data, uint16_t size,
                               uint32_t timeout);

#endif /* HWL_UART_H_ */
