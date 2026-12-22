#include "safe/speaker.h"
#include "config.h"
#include "hwl/buzzer.h"
#include "utils/log.h"

typedef struct
{
    hwl_buzzer_inst_t inst;
    uint8_t is_playing;
    uint32_t chirp_duration_ms;
    uint32_t chirp_time_start;
} speaker_t;

static speaker_t s_speaker = {
    .inst = HWL_BUZZER_INST_1,
    .is_playing = 0u,
    .chirp_duration_ms = 0u,
    .chirp_time_start = 0u,
};

result_t speaker_init(void)
{
    result_t rc = RESULT_OK;
    if (hwl_buzzer_set_freq(HWL_BUZZER_INST_1, CONFIG_BUZZER_FREQ) != HWL_RESULT_OK)
    {
        LOG_ERROR("speaker: Failed to set speaker frequency");
        rc = RESULT_ERROR;
    }

    if (hwl_buzzer_set_volume(HWL_BUZZER_INST_1, CONFIG_BUZZER_VOLUME) != HWL_RESULT_OK)
    {
        LOG_ERROR("speaker: Failed to set speaker volume");
        rc = RESULT_ERROR;
    }
    return rc;
}

result_t speaker_poll(void)
{
    result_t rc = RESULT_OK;
    const uint32_t now = hwl_get_tick();
    if ((s_speaker.is_playing == 1u) && (s_speaker.chirp_duration_ms != 0u) &&
        ((uint32_t)(now - s_speaker.chirp_time_start) >= s_speaker.chirp_duration_ms))
    {
        if (hwl_buzzer_set_state(s_speaker.inst, HWL_BUZZER_STATE_OFF) != HWL_RESULT_OK)
        {
            LOG_ERROR("speaker: Failed to set state (%u)", HWL_BUZZER_STATE_OFF);
            rc = RESULT_ERROR;
        }
        s_speaker.is_playing = 0u;
    }
    return rc;
}

result_t speaker_play(const uint32_t duration_ms)
{
    result_t rc = RESULT_OK;
    s_speaker.chirp_duration_ms = duration_ms;
    if (hwl_buzzer_set_state(s_speaker.inst, HWL_BUZZER_STATE_ON) != HWL_RESULT_OK)
    {
        LOG_ERROR("speaker: Failed to set state (%u)", HWL_BUZZER_STATE_ON);
        rc = RESULT_ERROR;
    }

    if (rc == RESULT_OK)
    {
        s_speaker.is_playing = 1u;
        s_speaker.chirp_time_start = hwl_get_tick();
    }
    return rc;
}

void speaker_stop(void)
{
    (void)hwl_buzzer_set_state(s_speaker.inst, HWL_BUZZER_STATE_OFF);
    s_speaker.is_playing = 0u;
}

uint8_t speaker_is_playing(void)
{
    return s_speaker.is_playing;
}
