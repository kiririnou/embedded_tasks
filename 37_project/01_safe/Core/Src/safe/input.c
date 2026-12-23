#include "safe/input.h"
#include "config.h"
#include "hwl/encoder.h"
#include "utils/log.h"
#include <stdlib.h>

#define BUTTON_PRESSED 1u
#define BUTTON_RELEASED 0u

typedef enum button_state
{
    BUTTON_STATE_IDLE = 0u,
    BUTTON_STATE_PRESSED,
    BUTTON_STATE_HELD,
    BUTTON_STATE_RELEASED,
    BUTTON_STATE_MAX,
} button_state_t;

typedef enum button_event
{
    BUTTON_EVENT_HANDLED = 0u,
    BUTTON_EVENT_SHORT_PRESS,
    BUTTON_EVENT_MAX,
} button_event_t;

typedef struct
{
    hwl_encoder_inst_t inst;
    int32_t base_direction;
    uint32_t last_read_update_ms;
    uint32_t raw_input;
    uint32_t last_input;
    uint32_t stable_input;
    input_on_action_callback on_confirm_cb;
    input_on_action_callback on_change_cb;
    input_on_action_callback on_button_press_cb;
    button_state_t button_state;
    button_event_t button_event;
    uint32_t button_debounce_ms;
    uint8_t change_happened;
} input_t;

static input_t s_input = {
    .inst = HWL_ENCODER_INST_1,
    .base_direction = 0,
    .last_read_update_ms = 0u,
    .raw_input = 0u,
    .last_input = 0u,
    .stable_input = 0u,
    .on_confirm_cb = NULL,
    .on_button_press_cb = NULL,
    .change_happened = 0u,
};

result_t input_init(input_on_action_callback on_confirm_cb, input_on_action_callback on_change_cb,
                    input_on_action_callback on_button_press_cb)
{
    result_t rc = RESULT_OK;
    if (hwl_encoder_init(s_input.inst) != HWL_RESULT_OK)
    {
        rc = RESULT_ERROR;
    }

    if (rc == RESULT_OK)
    {
        if (on_confirm_cb != NULL)
        {
            s_input.on_confirm_cb = on_confirm_cb;
        }

        if (on_change_cb != NULL)
        {
            s_input.on_change_cb = on_change_cb;
        }

        if (on_button_press_cb != NULL)
        {
            s_input.on_button_press_cb = on_button_press_cb;
        }
    }

    return rc;
}

result_t input_deinit(void)
{
    result_t rc = RESULT_OK;

    if (hwl_encoder_deinit(s_input.inst) != HWL_RESULT_OK)
    {
        rc = RESULT_ERROR;
    }

    return rc;
}

result_t input_reset(void)
{
    LOG_DEBUG("input reset triggered");
    result_t rc = RESULT_OK;
    if (hwl_encoder_reset_counter(s_input.inst) != HWL_RESULT_OK)
    {
        rc = RESULT_ERROR;
    }

    if (rc == RESULT_OK)
    {
        s_input.base_direction = 0;
        s_input.raw_input = 0u;
        s_input.stable_input = 0u;
        s_input.last_input = 0u;
        s_input.last_read_update_ms = 0u;
        LOG_DEBUG("input reset successfully:\ndirection: %u | current_input: %u | "
                  "stable_input: %u | last_input: %u | last_read_update_ms: %u",
                  s_input.base_direction,
                  s_input.raw_input,
                  s_input.stable_input,
                  s_input.last_input,
                  s_input.last_read_update_ms);
    }
    return rc;
}

static int32_t input_determine_direction()
{
    int32_t direction = 0;

    // first rotation won't give proper delta,
    // so they need to be processed separately
    if (s_input.last_input == 0u)
    {
        if (s_input.stable_input == CONFIG_SAFE_INPUT_FIRST_CLOCKWISE_VALUE)
            direction = 1;
        else if (s_input.stable_input == CONFIG_SAFE_INPUT_FIRST_COUNTERCLOCKWISE_VALUE)
            direction = -1;
    }
    else
    {
        int32_t delta = s_input.stable_input - s_input.last_input;
        // additinal cases for round trips
        if (delta > 0 || delta == -CONFIG_SAFE_INPUT_FIRST_COUNTERCLOCKWISE_VALUE)
            direction = 1;
        else if (delta < 0 || delta == -CONFIG_SAFE_INPUT_FIRST_CLOCKWISE_VALUE)
            direction = -1;
    }
    return direction;
}

static uint32_t filter_input(uint32_t in)
{
    uint32_t out = 0u;
    const uint32_t fraction = in % CONFIG_ENCODER_COUNTER_PER_SINGLE_ROTATION;
    const uint32_t normalized = in - fraction;

    // return last value since it haven't gone whole step up or down
    if (fraction != 0)
    {
        out = s_input.stable_input;
    }
    else
    {
        out = normalized / CONFIG_ENCODER_COUNTER_PER_SINGLE_ROTATION;
    }

    return out;
}

result_t input_read(void)
{
    result_t rc = RESULT_OK;

    const uint32_t now = hwl_get_tick();
    if ((uint32_t)(now - s_input.last_read_update_ms) >= CONFIG_ENCODER_BUTTON_DEBOUNCE)
    {
        if (hwl_encoder_get_value(s_input.inst, &s_input.raw_input) != HWL_RESULT_OK)
        {
            rc = RESULT_ERROR;
        }
        else
        {
            uint32_t normalized_input = filter_input(s_input.raw_input);

            if (normalized_input != s_input.stable_input)
            {
                LOG_DEBUG("read current_input: %u", s_input.raw_input);
                s_input.last_input = s_input.stable_input;
                s_input.stable_input = normalized_input;
                s_input.change_happened = 1u;
            }
        }
        s_input.last_read_update_ms = now;
    }
    return rc;
}

uint32_t input_get_raw_input(void)
{
    return s_input.raw_input;
}

uint32_t input_get_stable_input(void)
{
    return s_input.stable_input;
}

uint32_t input_get_last_input(void)
{
    return s_input.last_input;
}

int32_t input_get_direction(void)
{
    return s_input.base_direction;
}

static button_event_t input_button_debounce(uint8_t raw)
{
    if (s_input.button_event != BUTTON_EVENT_HANDLED)
        return s_input.button_event;

    const uint32_t now = hwl_get_tick();
    const uint32_t time_diff = (uint32_t)(now - s_input.button_debounce_ms);
    if (time_diff >= CONFIG_BUTTON_DEBOUNCE_MS)
    {
        s_input.button_debounce_ms = now;
        const uint8_t is_pressed = (raw == BUTTON_PRESSED);

        switch (s_input.button_state)
        {
        case BUTTON_STATE_IDLE:
        {
            if (is_pressed)
            {
                s_input.button_state = BUTTON_STATE_PRESSED;
            }
        }
        break;
        case BUTTON_STATE_PRESSED:
        {
            if (is_pressed == BUTTON_PRESSED)
            {
                s_input.button_state = BUTTON_STATE_PRESSED;
            }
            else
            {
                s_input.button_state = BUTTON_STATE_RELEASED;
                s_input.button_event = BUTTON_EVENT_SHORT_PRESS;
            }
        }
        break;
        case BUTTON_STATE_RELEASED:
        {
            if (s_input.button_event == BUTTON_EVENT_HANDLED)
            {
                s_input.button_state = BUTTON_STATE_IDLE;
            }
        }
        break;
        default:
            break;
        }
    }
    return s_input.button_event;
}

result_t input_button_read(void)
{
    result_t rc = RESULT_OK;

    uint8_t raw = 0u;
    if (hwl_encoder_button_read(s_input.inst, &raw) != HWL_RESULT_OK)
    {
        rc = RESULT_ERROR;
    }

    if (rc == RESULT_OK)
    {
        button_event_t ev = input_button_debounce(raw);
        if (ev == BUTTON_EVENT_SHORT_PRESS && s_input.on_button_press_cb != NULL)
        {
            s_input.on_button_press_cb();
            s_input.button_event = BUTTON_EVENT_HANDLED;
        }
    }

    return rc;
}

result_t input_poll(void)
{
    result_t rc = RESULT_OK;

    if ((rc = input_read()) == RESULT_OK)
    {
        const int32_t current_direction = input_determine_direction();

        if (s_input.base_direction == 0)
        {
            s_input.base_direction = current_direction;
        }
        else if (s_input.base_direction != 0 && s_input.base_direction != current_direction)
        {
            LOG_DEBUG("commit: base_direction: %d | current_direction: %d | stable_input: %u | "
                      "last_input: %u",
                      s_input.base_direction,
                      current_direction,
                      s_input.stable_input,
                      s_input.last_input);

            if (s_input.on_confirm_cb != NULL)
            {
                s_input.on_confirm_cb();
            }
        }
        else
        {
            if (s_input.change_happened == 1u && s_input.on_change_cb != NULL)
            {
                s_input.on_change_cb();
                s_input.change_happened = 0u;
            }
        }
    }

    if (rc == RESULT_OK)
    {
        rc = input_button_read();
    }

    return rc;
}
