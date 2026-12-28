#ifndef MIDI_TRACK_H
#define MIDI_TRACK_H

#include "types.h"

typedef struct {
    u8 *cursor, *start, *saved, *alternate;
    u8 *eventBoundary;
    u8 playing;
    u8 f15, runningStatus, statusLowNibble, f18, f19, f1A, f1B;
    u8 f1C;
    u8 f1D, f1E, f1F;
    s8 limit, loops, nextSeq, nextTrack;
    u8 pad24[2];
    s8 bank;
    u8 f27[16], f37[16];
    u8 pad47;
    short volumeChange, appliedChange;
    short f4C, tempoStep, resolution;
    short countdown, tick;
    short initialTick;
    short left, right;
    short leftSnapshot, rightSnapshot, gainTable[16];
    u8 pad80[4];
    int initialDelta;
    int elapsed, initialTempo, delta;
    u32 tempo;
    int flags;
    int changeDuration, changeTick;
    int fA4, tempoTicks;
    u32 targetTempo;
} MidiTrack;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(MidiTrack, eventBoundary) == 0x10, "sequence boundary");
_Static_assert(__builtin_offsetof(MidiTrack, cursor) == 0, "sequence cursor");
_Static_assert(__builtin_offsetof(MidiTrack, elapsed) == 0x88, "elapsed sequence time");
_Static_assert(__builtin_offsetof(MidiTrack, bank) == 0x26, "voice bank");
_Static_assert(__builtin_offsetof(MidiTrack, f27) == 0x27, "first channel array");
_Static_assert(__builtin_offsetof(MidiTrack, f37) == 0x37, "second channel array");
_Static_assert(__builtin_offsetof(MidiTrack, gainTable) == 0x60, "channel halfwords");
_Static_assert(__builtin_offsetof(MidiTrack, initialDelta) == 0x84, "initial delta");
_Static_assert(__builtin_offsetof(MidiTrack, volumeChange) == 0x48, "volume slope");
_Static_assert(__builtin_offsetof(MidiTrack, left) == 0x58, "left volume");
_Static_assert(__builtin_offsetof(MidiTrack, changeTick) == 0xA0, "volume step");
_Static_assert(__builtin_offsetof(MidiTrack, tempoStep) == 0x4E, "tempo step");
_Static_assert(__builtin_offsetof(MidiTrack, resolution) == 0x50, "tick resolution");
_Static_assert(__builtin_offsetof(MidiTrack, tempoTicks) == 0xA8, "tempo ticks left");
_Static_assert(__builtin_offsetof(MidiTrack, targetTempo) == 0xAC, "tempo target");
_Static_assert(sizeof(MidiTrack) == 0xB0, "sequence track stride");
_Static_assert(__builtin_offsetof(MidiTrack, limit) == 0x20, "loop limit");
_Static_assert(__builtin_offsetof(MidiTrack, tick) == 0x54, "tick interval");
_Static_assert(__builtin_offsetof(MidiTrack, flags) == 0x98, "playback flags");
#endif

/* The boot sequence reader calls the first five slots. The remaining
 * SDK slots are guest addresses with no established boot handlers. */
typedef struct {
    void (*noteOn)(s16, s16, u8, u8);
    void (*programChange)(s16, s16, u8);
    void (*pitchBend)(s16, s16);
    void (*metaEvent)(s16, s16, u8);
    void (*controlChange)(s16, s16, u8);
    u32 otherControls[12];
    u32 dataEntry[20];
} MidiCallbacks;

#if defined(__clang__) && __SIZEOF_POINTER__ == 4
_Static_assert(__builtin_offsetof(MidiCallbacks, controlChange) == 0x10, "control dispatch");
_Static_assert(__builtin_offsetof(MidiCallbacks, dataEntry) == 0x44, "data entry dispatch");
_Static_assert(sizeof(MidiCallbacks) == 0x94, "MIDI callback storage");
#endif

extern MidiCallbacks SsFCALL;

extern int soundManagerBusy;
extern u32 activeSequenceMask;
extern int soundTickRate;
extern MidiTrack *sequenceTracks[32];
extern short sequenceCount;
extern short tracksPerSequence;

#endif
