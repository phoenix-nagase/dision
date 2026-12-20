#include "common.h"

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_ssstop", _SsSndStop);

void _SsSndStop(short, short);

void SsSeqStop(short seq)
{
    _SsSndStop(seq, 0);
}

void SsSepStop(short sep, short seq)
{
    _SsSndStop(sep, seq);
}
