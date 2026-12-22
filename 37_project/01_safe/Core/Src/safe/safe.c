#include "safe/safe.h"
#include "utils/heartbeat.h"
#include "config.h"
#include "math.h"
#include "safe/cli.h"
#include "safe/display.h"
#include "safe/input.h"
#include "safe/lock.h"
#include "safe/speaker.h"
#include "stdint.h"
#include "utils/log.h"

typedef enum
{
    SAFE_STATE_LOCKED = 0u,
    SAFE_STATE_FAILING,
    SAFE_STATE_FAILED,
    SAFE_STATE_UNLOCKING,
    SAFE_STATE_UNLOCKED,
} safe_state_t;

typedef struct
{
    uint8_t attempt;
    uint8_t current_input_idx;
    uint32_t current_input;
    safe_state_t state;
} safe_t;

static safe_t s_safe = {
    .attempt = 0u,
    .current_input_idx = 0u,
    .current_input = 0u,
};

static void safe_on_input_confirm(void)
{
    LOG_DEBUG("safe: input confirmed: %u", input_get_last_input());
    if (s_safe.current_input_idx < CONFIG_SAFE_PASSWORD_LENGTH)
    {
        if (display_set_position(s_safe.current_input_idx, 1u) != RESULT_OK)
        {
            LOG_ERROR("safe: Failed to set position display");
        }

        s_safe.current_input +=
            input_get_last_input() *
            (uint32_t)pow(10, CONFIG_SAFE_PASSWORD_LENGTH - s_safe.current_input_idx++ - 1);

        if (input_reset() != RESULT_OK)
        {
            LOG_ERROR("safe: Failed to reset input");
        }
        
        if (display_show_digit(input_get_stable_input()) != RESULT_OK)
        {
            LOG_DEBUG("safe: Failed to reset digit display");
        }
    }
}

static void safe_on_input_change(void)
{
    LOG_DEBUG("safe: input change");
    LOG_DEBUG("input::direction: %d", input_get_direction());
    LOG_DEBUG("input::raw input: %u", input_get_raw_input());
    LOG_DEBUG("input::stable input: %u", input_get_stable_input());
    LOG_DEBUG("input::last input: %u", input_get_last_input());
    if (display_show_digit(input_get_stable_input()) != RESULT_OK)
    {
        LOG_ERROR("safe: failed to display digit");
    }
}

static void safe_failed_attempt_reset(void)
{
    s_safe.attempt++;
    s_safe.current_input = 0u;
    s_safe.current_input_idx = 0u;

    if (display_reset_position() != RESULT_OK)
    {
        LOG_ERROR("safe: Failed to reset display position");
    }

    if (display_show_digit(0) != RESULT_OK)
    {
        LOG_ERROR("safe: Failed to set display digit");
    }

    if (input_reset() != RESULT_OK)
    {
        LOG_ERROR("safe: Failed to reset input");
    }
}

static void safe_on_input_button_press(void)
{
    LOG_DEBUG("safe: input button press");
    safe_failed_attempt_reset();
}

static void safe_unlock(void)
{
    LOG_INFO("safe: Unlock");

    if (speaker_play(SPEAKER_SIGNAL_SUCCESS) != RESULT_OK)
    {
        LOG_ERROR("safe: Failed to run speaker");
    }

    if (lock_unlock() != RESULT_OK)
    {
        LOG_ERROR("safe: Failed to unlock lock");
    }
}

result_t safe_init(void)
{
    result_t rc = RESULT_OK;
    log_set_level(LOG_LEVEL_INFO);

    rc = input_init(&safe_on_input_confirm, &safe_on_input_change, &safe_on_input_button_press);

    if (rc == RESULT_OK)
    {
        rc = display_init();
    }

    if (rc == RESULT_OK)
    {
        rc = display_show_digit(0);
    }

    if (rc == RESULT_OK)
    {
        rc = speaker_init();
    }

    if (rc == RESULT_OK)
    {
        rc = lock_init();
    }

    return rc;
}

void safe_deinit(void)
{
    speaker_stop();

    if (display_reset_position() != RESULT_OK)
    {
        LOG_ERROR("safe: Failed to turn of position display");
    }

    if (display_reset_digit() != RESULT_OK)
    {
        LOG_ERROR("safe: Failed to reset digit display");
    }

    if (lock_deinit() != RESULT_OK)
    {
        LOG_ERROR("safe: Failed to deinit lock");
    }

    if (input_deinit() != RESULT_OK)
    {
        LOG_ERROR("safe: Failed to deinit input");
    }
}

result_t safe_run(void)
{
    result_t rc = RESULT_OK;
    heartbeat_led();

    switch (s_safe.state)
    {
    case SAFE_STATE_LOCKED:
        cli_print_password(s_safe.current_input + input_get_stable_input() *
                (uint32_t)pow(10, CONFIG_SAFE_PASSWORD_LENGTH - s_safe.current_input_idx - 1), s_safe.current_input_idx);

        if (rc == RESULT_OK)
        {
            rc = display_blink_position(s_safe.current_input_idx);
        }

        if (rc == RESULT_OK)
        {
            if (input_poll() != RESULT_OK)
            {
                LOG_ERROR("safe: Failed to read input");
                rc = RESULT_ERROR;
            }
        }

        if (s_safe.attempt >= CONFIG_SAFE_NUM_OF_ATTEMPTS)
        {
            LOG_ERROR("safe: %d incorrect attempts. Safe is locked.", CONFIG_SAFE_NUM_OF_ATTEMPTS);
            speaker_play(SPEAKER_SIGNAL_FAILURE);
            s_safe.state = SAFE_STATE_FAILING;
        }

        if (s_safe.current_input_idx == CONFIG_SAFE_PASSWORD_LENGTH)
        {
            if (s_safe.current_input == CONFIG_SAFE_PASSWORD)
            {
                safe_unlock();
                s_safe.state = SAFE_STATE_UNLOCKING;
            }
            else
            {
                safe_failed_attempt_reset();
                LOG_INFO("safe: Incorrect password. Current attempt: %u", s_safe.attempt);
            }
        }
        break;
    case SAFE_STATE_FAILING:
        if (rc == RESULT_OK)
        {
            rc = speaker_poll();
        }

        if (speaker_is_playing() != 1u)
        {
            s_safe.state = SAFE_STATE_FAILED;
        }
        break;
    case SAFE_STATE_UNLOCKING:
        if (rc == RESULT_OK)
        {
            rc = speaker_poll();
        }

        if (speaker_is_playing() != 1u)
        {
            s_safe.state = SAFE_STATE_UNLOCKED;
        }
        break;
    case SAFE_STATE_FAILED:
    case SAFE_STATE_UNLOCKED:
        rc = RESULT_ERROR;
        break;
    }

    return rc;
}
