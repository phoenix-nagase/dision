#include "common.h"
#include "midi_track.h"

void _SsSndReplay(short seq, short track)
{
    MidiTrack *p = sequenceTracks[seq] + track;
    p->playing = 1;
    sequenceTracks[seq][track].flags &= ~8;
}
