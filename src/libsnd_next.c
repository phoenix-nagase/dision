#include "common.h"
#include "midi_track.h"

void _SsSndNextSep(short a0, short a1)
{
    MidiTrack *p;

    p = &sequenceTracks[a0][a1];
    p->limit = 1;
    p->loops = 0;

    sequenceTracks[a0][a1].flags &= ~0x100;
    sequenceTracks[a0][a1].flags &= ~0x8;
    sequenceTracks[a0][a1].flags &= ~0x2;
    sequenceTracks[a0][a1].flags &= ~0x4;
    sequenceTracks[a0][a1].flags &= ~0x200;

    p->playing = 1;
    p->cursor = p->start;

    sequenceTracks[a0][a1].flags |= 1;
}
