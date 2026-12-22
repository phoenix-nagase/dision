#include "common.h"
#include "midi_track.h"

int _SsReadDeltaValue(short seq, short track)
{
    MidiTrack *p = (MidiTrack *)D_801CDB48[seq] + track;
    unsigned int value;
    unsigned int byte;
    int delta;

    value = *p->cursor++;
    if (!value)
        return 0;
    if (value & 0x80) {
        value &= 0x7F;
        do {
            byte = *p->cursor++;
            value = (value << 7) + (byte & 0x7F);
        } while (byte & 0x80);
    }
    delta = value * 10;
    p->elapsed += delta;
    return delta;
}
