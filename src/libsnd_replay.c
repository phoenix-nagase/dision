#include "common.h"
#include "midi_track.h"

void _SsSndReplay(short seq, short track)
{
    MidiTrack *p = (MidiTrack *)D_801CDB48[seq] + track;
    p->playing = 1;
    ((MidiTrack *)D_801CDB48[seq])[track].flags &= ~8;
}
