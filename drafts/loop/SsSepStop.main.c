/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 6 word(s) differ */
#include "common.h"

extern void _SsSndStop(short, short);

void SsSepStop(short a, short b)
{
    _SsSndStop(a, b);
}
