#include "common.h"
#include "midi_track.h"

int _SsVmGetSeqVol(int, short *, short *);
int _SsVmSetSeqVol(short, u16, u16, int);

#define TRACK_FLAGS(seq, track) (((MidiTrack *)D_801CDB48[seq])[track].flags)

void _SsSndCrescendo(short seq, short track)
{
    MidiTrack *p = (MidiTrack *)D_801CDB48[seq] + track;
    short l, r;
    int delta, left, right;

    if (++p->changeTick > p->changeDuration) {
        TRACK_FLAGS(seq, track) &= ~0x10;
    } else {
        delta = p->volumeChange * p->changeTick / p->changeDuration;
        delta -= p->appliedChange;
        if (delta != 0) {
            p->appliedChange += delta;
            _SsVmGetSeqVol((short)(seq | ((u16)track << 8)), &l, &r);
            left = (u16)l + delta;
            if (left >= 128)
                left = 127;
            if (left < 0)
                left = 0;
            right = (u16)r + delta;
            if (right >= 128)
                right = 127;
            if (right < 0)
                right = 0;
            _SsVmSetSeqVol((short)(seq | ((u16)track << 8)), left, right, 1);
            if ((left == 127 && right == 127) || (left == 0 && right == 0))
                TRACK_FLAGS(seq, track) &= ~0x10;
        }
    }
    _SsVmGetSeqVol((short)(seq | ((u16)track << 8)), &p->f5C, &p->f5E);
}
