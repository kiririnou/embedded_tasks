#include "player.h"
#include "hwl/buzzer.h"
#include "utils/log.h"

typedef struct
{
    hwl_buzzer_inst_t inst;
    uint8_t is_playing;
    uint32_t note_duration_ms;
    uint32_t note_start_ms;
    size_t current_playing_note;
} player_t;

static player_t s_player = {
    .inst = HWL_BUZZER_INST_1,
    .is_playing = 0u,
    .note_duration_ms = 0u,
    .note_start_ms = 0u,
    .current_playing_note = 0u,
};

result_t player_play_note(const note_t* const note, const uint32_t bpm)
{
    result_t rc = RESULT_OK;
    s_player.note_duration_ms = ((uint32_t)(bpm / 60 * 1000) / note->duration);

    LOG_DEBUG("%s: note->pitch: %u | note->duration: %u | note_duration_ms: %u | bpm: %u",
              __func__, note->pitch, note->duration, s_player.note_duration_ms, bpm);

    if (note->pitch != SILENCE)
    {
        if (hwl_buzzer_set_freq(HWL_BUZZER_INST_1, note->pitch) != HWL_RESULT_OK)
        {
            rc = RESULT_ERROR;
        }
    }

    if (rc == RESULT_OK)
    {
        const hwl_buzzer_state_t state = note->pitch != SILENCE ? HWL_BUZZER_STATE_ON : HWL_BUZZER_STATE_OFF;
        if (hwl_buzzer_set_state(s_player.inst, state) != HWL_RESULT_OK)
        {
            rc = RESULT_ERROR;
        }

    }

    return rc;
}

result_t player_play(const song_t* const song)
{
    result_t rc = RESULT_OK;
    uint32_t now = hwl_get_tick();

    if (s_player.current_playing_note != song->length + 1)
    {
        if ((uint32_t)(now - s_player.note_start_ms) >= s_player.note_duration_ms)
        {
            rc = player_play_note(&song->notes[s_player.current_playing_note], song->bpm);
            s_player.note_start_ms = now;
            s_player.current_playing_note++;
        }
    }
    else
    {
        player_stop();
    }

    return rc;
}

void player_stop(void)
{
    (void)hwl_buzzer_set_state(s_player.inst, HWL_BUZZER_STATE_OFF);
    s_player.is_playing = 0u;
}
