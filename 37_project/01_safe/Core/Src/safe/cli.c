#include "safe/cli.h"
#include "config.h"
#include "hwl/utils.h"
#include "hwl/uart.h"
#include "utils/log.h"
#include <math.h>
#include <string.h>

static char primary_buffer[CONFIG_CLI_BUFFER_SIZE] = "\x1B[0GPassword: 0000";
static char secondary_buffer[CONFIG_CLI_BUFFER_SIZE] = {0};
static uint8_t blink = 1u;
static uint8_t blink_state = 0u;
static uint8_t last_state = 0u;
static uint32_t last_update_timestamp = 0u;

result_t cli_print_password(uint32_t password, uint32_t pos)
{
    result_t rc = RESULT_OK;

    const uint32_t now = hwl_get_tick();
    const uint32_t elapsed = (uint32_t)(now - last_update_timestamp);
    if (blink == 1u && elapsed >= CONFIG_CLI_BLINK_HALF_PERIOD_MS)
    {
        last_state = blink_state;
        blink_state ^= 1u;
        LOG_DEBUG("cli: blink_state: %u | last_state: %u | now: %u | last_update: %u", blink_state, last_state, now, last_update_timestamp);
        last_update_timestamp = now;
    }

    for (size_t idx = CONFIG_SAFE_PASSWORD_LENGTH; idx > 0u; idx--)
    {
        const size_t digit_idx = idx - 1u;
        const size_t buffer_pos = CONFIG_CLI_BUFFER_SIZE - digit_idx - 1u;
        if (blink_state == 1u && (digit_idx == (CONFIG_SAFE_PASSWORD_LENGTH - pos - 1u)))
        {
            primary_buffer[buffer_pos] = ' ';
        }
        else
        {
            primary_buffer[buffer_pos] = '0' + ((password % (uint32_t)pow(10, idx)) / (uint32_t)pow(10, idx - 1));
        }
    }

    if (memcmp(primary_buffer, secondary_buffer, CONFIG_CLI_BUFFER_SIZE) != 0)
    {
        LOG_DEBUG("cli: buffer update");
        hwl_uart_transmit(HWL_UART_INST_2, (uint8_t*)primary_buffer, CONFIG_CLI_BUFFER_SIZE, 10);
        memcpy(secondary_buffer, primary_buffer, CONFIG_CLI_BUFFER_SIZE);
    }

    return rc;
}
