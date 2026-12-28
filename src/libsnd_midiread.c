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

int _SsReadDeltaValue(short seq, short track);

int _SsGetSeqData(short seq, short track)
{
    /* FAKE(asm): s3 keeps the current track across callbacks. */
    register MidiTrack *p __asm__("$19");
    MidiTrack **slot;
    int off;
    /* FAKE(asm): load the sequence base into v1. */
    register MidiTrack *base __asm__("$3");
    int index = seq;
    MidiTrack *flagTrack;
    u8 event, data;
    int status;
    u8 velocity;
    int result;

    /* FAKE(asm): sign-extend the sequence before addressing the table. */
    __asm__ ("" : : "r"(index));
    {
        MidiTrack **table = sequenceTracks;
        slot = &table[index];
    }
    off = track * sizeof(MidiTrack);
    /* FAKE(asm): form the byte offset before loading the slot. */
    __asm__ ("" : : "r"(off), "r"(slot) : "memory");
    base = *slot;
    p = (MidiTrack *)((u8 *)base + off);
    event = *p->cursor++;
    result = 0;

    /* Reload the slot after advancing the live cursor. */
    flagTrack = (MidiTrack *)((unsigned long)off + (unsigned long)*slot);
    if ((flagTrack->flags & 0x401) == 0x401 && p->cursor == p->eventBoundary + 1) {
        _SsSeqGetEof(seq, track, p->eventBoundary[1]);
        return -1;
    }

    if (event & 0x80) {
        p->statusLowNibble = event & 15;
        status = event & 0xF0;
        switch (status) {
        case 0x90:
            p->runningStatus = status;
            event = *p->cursor++;
            velocity = *p->cursor++;
            p->delta = _SsReadDeltaValue(seq, track);
            SsFCALL.noteOn(seq, track, event, velocity);
            break;
        case 0xB0: {
            int high = (unsigned)track << 16;
            /* FAKE(asm): extend the sequence in a0 and defer the track
             * arithmetic shift until the callback jump. */
            register int seqArg __asm__("$4") = seq;
            __asm__ ("" : : "r"(high), "r"(seqArg));
            p->runningStatus = status;
            data = *p->cursor++;
            SsFCALL.controlChange(seqArg, high >> 16, data);
        }
            break;
        case 0xC0: {
            int high = (unsigned)track << 16;
            /* FAKE(asm): extend the sequence in a0 and defer the track
             * arithmetic shift until the callback jump. */
            register int seqArg __asm__("$4") = seq;
            __asm__ ("" : : "r"(high), "r"(seqArg));
            p->runningStatus = status;
            data = *p->cursor++;
            SsFCALL.programChange(seqArg, high >> 16, data);
        }
            break;
        case 0xE0:
            p->runningStatus = status;
            p->cursor++;
            /* FAKE(asm): finish the cursor update before pitch dispatch. */
            __asm__ ("" : : "r"(p->cursor) : "memory");
            SsFCALL.pitchBend(seq, track);
            break;
        case 0xF0:
            p->runningStatus = 0xFF;
            data = *p->cursor++;
            if (data == 0x2F) {
                /* FAKE(goto): both event encodings share the end handler. */
                goto endTrack;
            } else {
                SsFCALL.metaEvent(seq, track, data);
            }
            break;
        default:
            return result;
        }
    } else {
        switch (p->runningStatus) {
        case 0x90:
            velocity = *p->cursor++;
            p->delta = _SsReadDeltaValue(seq, track);
            SsFCALL.noteOn(seq, track, event, velocity);
            break;
        case 0xB0:
            {
                /* FAKE(asm): extend both arguments before the callback load. */
                register int seqArg __asm__("$4") = seq;
                register int trackArg __asm__("$5") = track;
                __asm__ ("" : : "r"(seqArg), "r"(trackArg));
                SsFCALL.controlChange(seqArg, trackArg, event);
            }
            break;
        case 0xC0:
            SsFCALL.programChange(seq, track, event);
            break;
        case 0xE0:
            SsFCALL.pitchBend(seq, track);
            break;
        case 0xFF:
            {
                /* FAKE(asm): keep the byte mask on the running event in s2. */
                register int value __asm__("$18") = event;
                __asm__ ("" : "=r"(value) : "0"(value));
                data = value & 0xFF;
            }
            if (data == 0x2F) {
endTrack:
                result = 1;
                _SsSeqGetEof(seq, track, 0x2F);
            } else {
                SsFCALL.metaEvent(seq, track, data);
            }
            break;
        default:
            return result;
        }
    }
    return result;
}
