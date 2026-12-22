#ifndef MIDI_TRACK_H
#define MIDI_TRACK_H

#include "types.h"

typedef struct {
    u8 *cursor, *start, *saved, *alternate;
    u8 pad10[4];
    u8 playing;
    u8 f15, f16, f17, f18, f19, f1A, f1B;
    u8 f1C;
    u8 f1D, f1E, f1F;
    s8 limit, loops, nextSeq, nextTrack;
    u8 pad24[3];
    u8 f27[16], f37[16];
    u8 pad47[0x52 - 0x47];
    short countdown, tick;
    short initialTick;
    u8 pad58[4];
    short f5C, f5E, f60[16];
    u8 pad80[4];
    int initialDelta;
    int elapsed, f8C, delta, f94, flags;
    u8 pad9C[0xB0 - 0x9C];
} MidiTrack;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(MidiTrack, cursor) == 0, "sequence cursor");
_Static_assert(__builtin_offsetof(MidiTrack, elapsed) == 0x88, "elapsed sequence time");
_Static_assert(__builtin_offsetof(MidiTrack, f27) == 0x27, "first channel array");
_Static_assert(__builtin_offsetof(MidiTrack, f37) == 0x37, "second channel array");
_Static_assert(__builtin_offsetof(MidiTrack, f60) == 0x60, "channel halfwords");
_Static_assert(__builtin_offsetof(MidiTrack, initialDelta) == 0x84, "initial delta");
_Static_assert(sizeof(MidiTrack) == 0xB0, "sequence track stride");
_Static_assert(__builtin_offsetof(MidiTrack, limit) == 0x20, "loop limit");
_Static_assert(__builtin_offsetof(MidiTrack, tick) == 0x54, "tick interval");
_Static_assert(__builtin_offsetof(MidiTrack, flags) == 0x98, "playback flags");
#endif

extern u8 *D_801CDB48[];

#endif
