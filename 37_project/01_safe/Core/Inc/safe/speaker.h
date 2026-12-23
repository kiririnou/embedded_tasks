#ifndef SPEAKER_H_
#define SPEAKER_H_

#include "common.h"
#include <stdint.h>

#define SPEAKER_SIGNAL_SUCCESS 500u
#define SPEAKER_SIGNAL_FAILURE 2000u

result_t speaker_init(void);
result_t speaker_poll(void);
result_t speaker_play(const uint32_t duration_ms);
void speaker_stop(void);
uint8_t speaker_is_playing(void);

#endif /* SPEAKER_H_ */
