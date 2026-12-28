#ifndef NOTE_H_
#define NOTE_H_

// these are rounded values for notes frequencies
#include <stdint.h>
typedef enum
{
    SILENCE = 0,

    // Octave 3
    Db3 = 139,
    D3  = 147,
    Eb3 = 156,
    E3  = 165,
    F3  = 175,
    Gb3 = 185,
    G3  = 196,
    Ab3 = 208,
    A3  = 220,
    Bb3 = 233,
    B3  = 247,

    // Octave 4
    C4  = 262,
    Db4 = 277,
    D4  = 294,
    Eb4 = 311,
    E4  = 330,
    F4  = 349,
    Gb4 = 370,
    G4  = 392,
    Ab4 = 415,
    A4  = 440,
    Bb4 = 466,
    B4  = 494,

    // Octave 5
    C5  = 523,
    Db5 = 554,
    D5  = 587,
    Eb5 = 622,
    E5  = 659,
    F5  = 698,
    Gb5 = 740,
    G5  = 784,
    Ab5 = 831,
    A5  = 880,
    Bb5 = 932,
    B5  = 988,

    // Octave 6
    C6  = 1047,
    Db6 = 1109,
    D6  = 1175,
    Eb6 = 1245,
    E6  = 1319,
    F6  = 1397,
    Gb6 = 1480,
    G6  = 1568,
    Ab6 = 1661,
    A6  = 1760,
    Bb6 = 1865,
    B6  = 1976,

    // Octave 7
    C7  = 2093,
    Db7 = 2217,
    D7  = 2349,
    Eb7 = 2489,
    E7  = 2637,
    F7  = 2794,
    Gb7 = 2960,

} note_pitch_t;

typedef enum
{
    WHOLE = 1,
    HALF = 2,
    QUARTER = 4,
    EIGHTH = 8,
    SIXTEENTH = 16,
    THIRTY_SECOND = 32,
} note_duration_t;

typedef struct
{
    note_pitch_t pitch;
    uint32_t duration;
} note_t;

#endif /* NOTE_H_ */
