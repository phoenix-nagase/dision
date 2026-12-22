#include "common.h"
#include "midi_track.h"

void _SsVmFlush(void);
void tickSequenceTrack(short, short);
void _SsSndCrescendo(short, short);
void _SsSndTempo(short, short);
void _SsSndPause(short, short);
void _SsSndReplay(short, short);
void _SsSndStop(short, short);

#define TRACK_FLAGS(seq, track) (sequenceTracks[seq][track].flags)

void SsSeqCalledTbyT(void)
{
    int i, j;

    if (soundManagerBusy == 1)
        return;
    soundManagerBusy = 1;
    _SsVmFlush();
    i = 0;
    if (sequenceCount > 0) {
        do {
            if (activeSequenceMask & (1u << i)) {
                j = 0;
                if (tracksPerSequence > 0) {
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
                    } while (++j < tracksPerSequence);
                }
            }
        } while (++i < sequenceCount);
    }
    soundManagerBusy = 0;
}
