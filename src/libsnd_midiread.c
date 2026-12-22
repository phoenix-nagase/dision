#include "common.h"

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_midiread", _SsSeqPlay);

typedef struct {
    u8 *cursor, *start, *saved, *alternate;
    u8 pad10[4];
    u8 playing;
    u8 pad15[7];
    u8 f1C;
    u8 pad1D[3];
    s8 limit, loops, nextSeq, nextTrack;
    u8 pad24[0x52 - 0x24];
    short countdown, tick;
    u8 pad56[0x88 - 0x56];
    int f88, f8C, delta, f94, flags;
    u8 pad9C[0xB0 - 0x9C];
} MidiTrack;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MidiTrack) == 0xB0, "sequence track stride");
_Static_assert(__builtin_offsetof(MidiTrack, limit) == 0x20, "loop limit");
_Static_assert(__builtin_offsetof(MidiTrack, tick) == 0x54, "tick interval");
_Static_assert(__builtin_offsetof(MidiTrack, flags) == 0x98, "playback flags");
#endif

extern u8 *D_801CDB48[];
#define TRACK_FLAGS(seq, track) (((MidiTrack *)D_801CDB48[seq])[track].flags)

void _SsVmSeqKeyOff(short);
void _SsSndNextSep(short, short);

void _SsSeqGetEof(short seq, short track, u8 event)
{
    MidiTrack *p = (MidiTrack *)D_801CDB48[seq] + track;

    (void)event;
    p->loops++;
    if (!p->limit) {
        p->f88 = 0;
        p->f1C = 0;
        p->delta = 0;
        if (TRACK_FLAGS(seq, track) & 0x400)
            p->cursor = p->alternate;
        else
            p->cursor = p->start;
    } else if (p->loops < p->limit) {
        p->f88 = 0;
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
