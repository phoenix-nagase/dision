/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 5 word(s) differ */
#include "common.h"

extern void _SsSndStop(short, int);

void SsSeqStop(short seq)
{
    _SsSndStop(seq, 0);
}
