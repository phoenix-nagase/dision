#include "common.h"
#include "midi_track.h"

extern void _SsVmSeqKeyOff(short);

void _SsSndPause(short a0, short a1)
{
    MidiTrack *p;

    p = &sequenceTracks[a0][a1];
    _SsVmSeqKeyOff((short)(a0 | (a1 << 8)));
    p->playing = 0;
    sequenceTracks[a0][a1].flags &= ~2;
}
