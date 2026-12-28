#ifndef PLAYER_H_
#define PLAYER_H_

#include "common.h"
#include "song.h"

result_t player_init(void);
result_t player_play(const song_t* const song);
void player_stop(void);

#endif /* PLAYER_H_ */
