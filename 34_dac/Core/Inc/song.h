#ifndef SONG_H_
#define SONG_H_

#include "note.h"
#include <stdint.h>
#define SONG_MAX_LENGTH 500

typedef struct
{
    note_t notes[SONG_MAX_LENGTH];
    uint32_t length;
    uint32_t bpm;
} song_t;

#endif /* SONG_H_ */
