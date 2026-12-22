#ifndef MIDI_TRACK_H
#define MIDI_TRACK_H

#include "types.h"

typedef struct {
    u8 *cursor, *start, *saved, *alternate;
    u8 pad10[4];
    u8 playing;
    u8 pad15[7];
    u8 f1C;
    u8 pad1D[3];
    s8 limit, loops, nextSeq, nextTrack;
    u8 pad24[0x52 - 0x24];
    short countdown, tick;
    u8 pad56[0x88 - 0x56];
    int elapsed, f8C, delta, f94, flags;
    u8 pad9C[0xB0 - 0x9C];
} MidiTrack;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(MidiTrack, cursor) == 0, "sequence cursor");
_Static_assert(__builtin_offsetof(MidiTrack, elapsed) == 0x88, "elapsed sequence time");
_Static_assert(sizeof(MidiTrack) == 0xB0, "sequence track stride");
_Static_assert(__builtin_offsetof(MidiTrack, limit) == 0x20, "loop limit");
_Static_assert(__builtin_offsetof(MidiTrack, tick) == 0x54, "tick interval");
_Static_assert(__builtin_offsetof(MidiTrack, flags) == 0x98, "playback flags");
#endif

extern u8 *D_801CDB48[];

#endif
