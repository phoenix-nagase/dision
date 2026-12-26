#include "common.h"
#include "midi_track.h"

int _SsGetSeqData(short, short);

void _SsSeqPlay(short seq, short track)
{
    MidiTrack *p = sequenceTracks[seq] + track;
    short tick = p->tick;
    int remaining = p->delta - tick;
    int sum;

    if (remaining > 0) {
        if (p->countdown > 0)
            p->countdown--;
        else if (p->countdown == 0) {
            p->countdown = tick;
            p->delta--;
        } else {
            p->delta = remaining;
        }
    } else if (p->delta <= p->tick) {
        sum = p->delta;
        do {
            do {
                _SsGetSeqData(seq, track);
            } while (!p->delta);
            sum += p->delta;
        } while (sum < p->tick);
        p->delta = sum - p->tick;
    }
}

#define TRACK_FLAGS(seq, track) (sequenceTracks[seq][track].flags)
#define SEQ_TRACK(seq, track) ((u16)(seq) | (((unsigned)(track) << 8) & 0xff00))

void _SsVmSeqKeyOff(short);
void _SsSndNextSep(short, short);

void _SsSeqGetEof(short seq, short track, u8 event)
{
    MidiTrack *p = sequenceTracks[seq] + track;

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
        /* The counted loop reads the selected pointer twice, once for
         * the live cursor and once for the saved cursor. */
        const volatile MidiTrack *loop = p;

        p->elapsed = 0;
        p->f1C = 0;
        p->delta = 0;
        if (TRACK_FLAGS(seq, track) & 0x400) {
            p->cursor = loop->alternate;
            p->saved = loop->alternate;
        } else {
            p->cursor = loop->start;
            p->saved = loop->start;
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

        if (p->nextSeq == -1) {
            _SsVmSeqKeyOff((short)SEQ_TRACK(seq, track));
        } else {
            unsigned seqTrack;

            p->playing = 0;
            _SsSndNextSep(p->nextSeq, p->nextTrack);
            seqTrack = SEQ_TRACK(seq, track);
            _SsVmSeqKeyOff((short)seqTrack);
            _SsVmSeqKeyOff((short)SEQ_TRACK(seq, track));
        }
        p->delta = p->tick;
    }
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_midiread", _SsGetSeqData);
