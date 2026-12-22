#include "utils/log.h"
#include "config.h"
#include "hwl/uart.h"
#include "hwl/utils.h"
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static log_level_t s_log_level = LOG_LEVEL_DEBUG;

void log_set_level(log_level_t log_level)
{
    if (log_level >= LOG_LEVEL_MAX)
    {
        return;
    }

    s_log_level = log_level;
}

static const char* s_log_level_str[LOG_LEVEL_MAX] = {
    [LOG_LEVEL_DEBUG] = "D",
    [LOG_LEVEL_INFO] = "I",
    [LOG_LEVEL_ERROR] = "E",
};

int32_t parse_str_args(char* out_buf, size_t size, const char* fmt, ...)
{
    assert(fmt != NULL);
    assert(size != 0);
    assert(out_buf != NULL);

    va_list args;
    va_start(args, fmt);
    int32_t written = vsnprintf(out_buf, size, fmt, args);
    va_end(args);

    return written;
}

void log_write(log_level_t log_level, const char* fmt, ...)
{
    assert(fmt != NULL);
    assert(strlen(fmt) < CONFIG_LOG_BUFFER_SIZE);

    if (s_log_level > log_level)
    {
        return;
    }

    char buffer[CONFIG_LOG_BUFFER_SIZE] = {0};
    uint32_t now = hwl_get_tick();
    uint32_t pos = sprintf(buffer, "\r\n[%u] %s ", now, s_log_level_str[log_level]);

    va_list args;
    va_start(args, fmt);
    pos += vsnprintf(buffer + pos, CONFIG_LOG_BUFFER_SIZE - pos - 3, fmt, args);
    va_end(args);

    pos = pos >= CONFIG_LOG_BUFFER_SIZE - 1u
        ? CONFIG_LOG_BUFFER_SIZE - 1u
        : pos;

    // buffer[pos++] = '\r';
    // buffer[pos++] = '\n';
    buffer[pos++] = '\0';

    hwl_uart_transmit(HWL_UART_INST_2, (uint8_t*)buffer, pos, 100);
}

