#include "common.h"

extern void _SsSeqPlay(short, short);

void tickSequenceTrack(short sequence, short track)
{
    _SsSeqPlay(sequence, track);
}
