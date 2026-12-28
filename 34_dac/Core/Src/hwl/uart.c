#include "hwl/uart.h"
#include "usart.h"

typedef struct
{
    UART_HandleTypeDef* huart;
} hwl_uart_t;

// clang-format off
static hwl_uart_t s_uart[HWL_UART_INST_MAX] = {
    [HWL_UART_INST_2] = {
        .huart = &huart2,
    },
};
// clang-format on

hwl_result_t hwl_uart_transmit(hwl_uart_inst_t inst, const uint8_t* data, uint16_t size,
                               uint32_t timeout)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_UART_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        if (HAL_UART_Transmit(s_uart[inst].huart, data, size, timeout) != HAL_OK)
        {
            rc = HWL_RESULT_ERROR;
        }
    }

    return rc;
}
