#include "common.h"
#include "midi_track.h"

void _SsVmSeqKeyOff(short);
void resetVoiceReleaseOffset(void);

void _SsSndStop(short seq, short track)
{
    MidiTrack *p = sequenceTracks[seq] + track;
    int i;

    p->flags &= ~1;
    sequenceTracks[seq][track].flags &= ~2;
    sequenceTracks[seq][track].flags &= ~8;
    sequenceTracks[seq][track].flags &= ~0x400;
    sequenceTracks[seq][track].flags |= 4;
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
    p->statusLowNibble = 0;
    p->loops = 0;
    p->f1C = 0;
    p->f1D = 0;
    p->f15 = 0;
    p->runningStatus = 0;
    p->delta = p->initialDelta;
    p->tempo = p->initialTempo;
    p->tick = p->initialTick;
    p->cursor = p->start;
    p->saved = p->start;
    for (i = 0; i < 16; i++) {
        p->f37[i] = i;
        p->f27[i] = 64;
        p->gainTable[i] = 127;
    }
    p->leftSnapshot = 127;
    p->rightSnapshot = 127;
}

void SsSeqStop(short seq)
{
    _SsSndStop(seq, 0);
}

void SsSepStop(short sep, short seq)
{
    _SsSndStop(sep, seq);
}
