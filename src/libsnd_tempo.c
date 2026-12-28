#include "common.h"
#include "midi_track.h"

void _SsSndTempo(short seq, short track)
{
    MidiTrack *p, *list, **slot;
    int offset;
    int shift;
    MidiTrack **table;

    shift = (unsigned)seq << 16;
    table = sequenceTracks;
    /* FAKE(asm): load the track table between the two sequence index shifts. */
    __asm__ ("" : "=r"(shift) : "0"(shift), "r"(table));
    /* A sequence slot is four bytes on PSX. */
    slot = (MidiTrack **)((u8 *)table + (shift >> 14));
    /* FAKE(asm): keep the slot in t1 before advancing to the track. */
    __asm__ ("" : : "r"(slot));
    offset = track * sizeof(MidiTrack);
    /* FAKE(asm): finish the offset in t0 before reading the track list. */
    __asm__ ("" : : "r"(offset) : "memory");
    list = *slot;
    /* FAKE(asm): save the sequence in the list load delay slot. */
    __asm__ ("" : : "r"(seq), "r"(list));
    p = (MidiTrack *)((u8 *)list + offset);

    if (--p->tempoTicks < 0) {
        (*slot)[track].flags &= ~0x40;
        (*slot)[track].flags &= ~0x80;
        return;
    }
    if (p->tempoStep > 0) {
        u32 next;

        if (p->tempoTicks % p->tempoStep)
            return;
        /* FAKE(goto): both directions share the store. Equality skips it. */
        if (p->tempo > p->targetTempo)
            next = p->tempo - 1;
        else if (p->tempo < p->targetTempo)
            next = p->tempo + 1;
        else
            goto calculate;
        p->tempo = next;
    } else {
        if (p->tempo > p->targetTempo) {
            p->tempo += p->tempoStep;
            if (p->tempo < p->targetTempo)
                p->tempo = p->targetTempo;
        } else if (p->tempo < p->targetTempo) {
            p->tempo -= p->tempoStep;
            /* FAKE(goto): both directions share the store. Equality skips it. */
        if (p->tempo > p->targetTempo)
                p->tempo = p->targetTempo;
        }
    }
calculate:
    p->tick = p->resolution * p->tempo * 10 / (soundTickRate * 60);
    if (p->tick <= 0)
        p->tick = 1;
    if (p->tempoTicks == 0 || p->tempo == p->targetTempo) {
        sequenceTracks[seq][track].flags &= ~0x40;
        sequenceTracks[seq][track].flags &= ~0x80;
    }
}
