#include "common.h"
#include "midi_track.h"

void _SsVmSeqKeyOff(short);
void resetVoiceReleaseOffset(void);

void _SsSndStop(short seq, short track)
{
    MidiTrack *p = (MidiTrack *)D_801CDB48[seq] + track;
    int i;

    p->flags &= ~1;
    ((MidiTrack *)D_801CDB48[seq])[track].flags &= ~2;
    ((MidiTrack *)D_801CDB48[seq])[track].flags &= ~8;
    ((MidiTrack *)D_801CDB48[seq])[track].flags &= ~0x400;
    ((MidiTrack *)D_801CDB48[seq])[track].flags |= 4;
    _SsVmSeqKeyOff((short)(seq | ((u16)track << 8)));
    resetVoiceReleaseOffset();
    p->playing = 0;
    p->elapsed = 0;
    p->f1C = 0;
    p->f18 = 0;
    p->f19 = 0;
    p->f1E = 0;
    p->f1A = 0;
    p->f1B = 0;
    p->f1F = 0;
    p->f17 = 0;
    p->loops = 0;
    p->f1C = 0;
    p->f1D = 0;
    p->f15 = 0;
    p->f16 = 0;
    p->delta = p->initialDelta;
    p->f94 = p->f8C;
    p->tick = p->initialTick;
    p->cursor = p->start;
    p->saved = p->start;
    for (i = 0; i < 16; i++) {
        p->f37[i] = i;
        p->f27[i] = 64;
        p->f60[i] = 127;
    }
    p->f5C = 127;
    p->f5E = 127;
}

void SsSeqStop(short seq)
{
    _SsSndStop(seq, 0);
}

void SsSepStop(short sep, short seq)
{
    _SsSndStop(sep, seq);
}
