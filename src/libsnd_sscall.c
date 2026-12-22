#include "common.h"
#include "midi_track.h"

extern int D_801CDB3C;
extern u32 D_801CDB40;
extern short D_801CE3C8, D_801CE3CA;

void _SsVmFlush(void);
void tickSequenceTrack(short, short);
void _SsSndCrescendo(short, short);
void _SsSndTempo(short, short);
void _SsSndPause(short, short);
void _SsSndReplay(short, short);
void _SsSndStop(short, short);

#define TRACK_FLAGS(seq, track) (((MidiTrack *)D_801CDB48[seq])[track].flags)

void SsSeqCalledTbyT(void)
{
    int i, j;

    if (D_801CDB3C == 1)
        return;
    D_801CDB3C = 1;
    _SsVmFlush();
    i = 0;
    if (D_801CE3C8 > 0) {
        do {
            if (D_801CDB40 & (1u << i)) {
                j = 0;
                if (D_801CE3CA > 0) {
                    do {
                        if (TRACK_FLAGS(i, j) & 1) {
                            tickSequenceTrack(i, j);
                            if (TRACK_FLAGS(i, j) & 0x10)
                                _SsSndCrescendo(i, j);
                            if (TRACK_FLAGS(i, j) & 0x20)
                                _SsSndCrescendo(i, j);
                            if (TRACK_FLAGS(i, j) & 0x40)
                                _SsSndTempo(i, j);
                            if (TRACK_FLAGS(i, j) & 0x80)
                                _SsSndTempo(i, j);
                        }
                        if (TRACK_FLAGS(i, j) & 2)
                            _SsSndPause(i, j);
                        if (TRACK_FLAGS(i, j) & 8)
                            _SsSndReplay(i, j);
                        if (TRACK_FLAGS(i, j) & 4) {
                            _SsSndStop(i, j);
                            TRACK_FLAGS(i, j) = 0;
                        }
                    } while (++j < D_801CE3CA);
                }
            }
        } while (++i < D_801CE3C8);
    }
    D_801CDB3C = 0;
}
