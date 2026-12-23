#include "safe/display.h"
#include "config.h"
#include "hwl/display_7_segment.h"
#include "hwl/led.h"
#include "utils/log.h"

typedef struct
{
    hwl_led_inst_t inst;
    uint8_t state;
    uint32_t last_update_ms;
    uint32_t half_period_ms;
} display_led_t;

// clang-format off
static display_led_t s_position_display[DISPLAY_POSITION_MAX] = {
    [DISPLAY_POSITION_1] = {
        .inst = HWL_LED_INST_POS_1,
        .state = 0u,
        .last_update_ms = 0u,
        .half_period_ms = CONFIG_DISPLAY_POSITION_BLINK_HALF_PERIOD_MS,
    },
    [DISPLAY_POSITION_2] = {
        .inst = HWL_LED_INST_POS_2,
        .state = 0u,
        .last_update_ms = 0u,
        .half_period_ms = CONFIG_DISPLAY_POSITION_BLINK_HALF_PERIOD_MS,
    },
    [DISPLAY_POSITION_3] = {
        .inst = HWL_LED_INST_POS_3,
        .state = 0u,
        .last_update_ms = 0u,
        .half_period_ms = CONFIG_DISPLAY_POSITION_BLINK_HALF_PERIOD_MS,
    },
    [DISPLAY_POSITION_4] = {
        .inst = HWL_LED_INST_POS_4,
        .state = 0u,
        .last_update_ms = 0u,
        .half_period_ms = CONFIG_DISPLAY_POSITION_BLINK_HALF_PERIOD_MS,
    },
};
// clang-format on

result_t display_init(void)
{
    result_t rc = RESULT_OK;

    for (size_t idx = 0; idx < DISPLAY_POSITION_MAX; ++idx)
    {
        if ((rc = display_set_position(idx, s_position_display[idx].state)) != RESULT_OK)
        {
            break;
        }
    }

    return rc;
}

result_t display_set_position(display_position_t pos, uint8_t state)
{
    result_t rc = RESULT_OK;

    if (pos >= DISPLAY_POSITION_MAX)
    {
        rc = RESULT_ERROR;
    }

    if (rc == RESULT_OK && state != s_position_display[pos].state)
    {
        LOG_DEBUG("display_set_pos: pos: %u | state: %u", pos, state);
        if (hwl_led_set_state(s_position_display[pos].inst, state) != HWL_RESULT_OK)
        {
            rc = RESULT_ERROR;
        }
        else
        {
            s_position_display[pos].state = state;
        }
    }

    return rc;
}

result_t display_reset_position(void)
{
    result_t rc = RESULT_OK;

    for (size_t idx = 0; idx < DISPLAY_POSITION_MAX; ++idx)
    {
        if ((rc = display_set_position(idx, 0u)) != RESULT_OK)
        {
            break;
        }
    }

    return rc;
}

result_t display_toggle_position(display_position_t pos)
{
    result_t rc = RESULT_OK;

    if (pos >= DISPLAY_POSITION_MAX)
    {
        rc = RESULT_ERROR;
    }

    if (rc == RESULT_OK)
    {
        rc = display_set_position(pos, !s_position_display[pos].state);
    }

    return rc;
}

result_t display_blink_position(display_position_t pos)
{
    result_t rc = RESULT_OK;

    if (pos >= DISPLAY_POSITION_MAX)
    {
        rc = RESULT_ERROR;
    }

    const uint32_t now = hwl_get_tick();
    if (rc == RESULT_OK && ((uint32_t)(now - s_position_display[pos].last_update_ms) >=
                            s_position_display[pos].half_period_ms))
    {
        rc = display_toggle_position(pos);
        s_position_display[pos].last_update_ms = now;
    }

    return rc;
}

// for 7 segment digit
result_t display_show_digit(uint8_t digit)
{
    result_t rc = RESULT_OK;

    if (digit >= 10)
    {
        rc = RESULT_ERROR;
    }

    if (rc == RESULT_OK)
    {
        if (hwl_display_7_segment_set_digit(HWL_DISPLAY_7_SEGMENT_INST_1, digit) != HWL_RESULT_OK)
        {
            rc = RESULT_ERROR;
        }
    }

    return rc;
}

result_t display_reset_digit(void)
{
    result_t rc = RESULT_OK;

    if (hwl_display_7_segment_reset(HWL_DISPLAY_7_SEGMENT_INST_1) != HWL_RESULT_OK)
    {
        rc = RESULT_ERROR;
    }

    return rc;
}
