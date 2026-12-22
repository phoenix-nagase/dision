#include "common.h"
#include "midi_track.h"

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_midiread", _SsSeqPlay);

#define TRACK_FLAGS(seq, track) (((MidiTrack *)D_801CDB48[seq])[track].flags)

void _SsVmSeqKeyOff(short);
void _SsSndNextSep(short, short);

void _SsSeqGetEof(short seq, short track, u8 event)
{
    MidiTrack *p = (MidiTrack *)D_801CDB48[seq] + track;

    (void)event;
    p->loops++;
    if (!p->limit) {
        p->elapsed = 0;
        p->f1C = 0;
        p->delta = 0;
        if (TRACK_FLAGS(seq, track) & 0x400)
            p->cursor = p->alternate;
        else
            p->cursor = p->start;
    } else if (p->loops < p->limit) {
        p->elapsed = 0;
        p->f1C = 0;
        p->delta = 0;
        if (TRACK_FLAGS(seq, track) & 0x400) {
            p->cursor = p->alternate;
            p->saved = p->alternate;
        } else {
            p->cursor = p->start;
            p->saved = p->start;
        }
    } else {
        TRACK_FLAGS(seq, track) &= ~1;
        TRACK_FLAGS(seq, track) &= ~8;
        TRACK_FLAGS(seq, track) &= ~2;
        TRACK_FLAGS(seq, track) |= 0x200;
        TRACK_FLAGS(seq, track) |= 4;
        p->playing = 0;
        if (TRACK_FLAGS(seq, track) & 0x400)
            p->saved = p->alternate;
        else
            p->saved = p->start;
        if (p->nextSeq != -1) {
            p->playing = 0;
            _SsSndNextSep(p->nextSeq, p->nextTrack);
            _SsVmSeqKeyOff((short)(seq | ((u16)track << 8)));
        }
        _SsVmSeqKeyOff((short)(seq | ((u16)track << 8)));
        p->delta = p->tick;
    }
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_midiread", _SsGetSeqData);
